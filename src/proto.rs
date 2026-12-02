const CTL_HEAD: &[u8] = b"C0EEB7C9BAA3";
const CTL_TAIL: &[u8] = b"C0EEBDF9E5B7";

pub struct CtlMsg {
    pub kind: u8,
    pub data: Vec<u8>,
}

/// Outgoing control frame. Payload length n is split into three length chars.
pub fn encode_ctl(payload: &[u8]) -> Vec<u8> {
    let n = payload.len();
    assert!(n < 323 * 256, "ctl payload too long");
    let mut out = CTL_HEAD.to_vec();
    out.push((n / 323) as u8);
    out.push((n / 17 % 19) as u8 + b'c');
    out.push((n % 17) as u8 + b'b');
    out.extend_from_slice(payload);
    out.extend_from_slice(CTL_TAIL);
    out
}

/// Incoming control frame. Returns None on bad markers or length check.
pub fn decode_ctl(buf: &[u8]) -> Option<CtlMsg> {
    if buf.len() < 28 || !buf.starts_with(CTL_HEAD) || !buf.ends_with(CTL_TAIL) {
        return None;
    }
    let raw = (buf[12] as u32 * 19 + buf[13] as u32) * 17 + buf[14] as u32;
    if raw != buf.len() as u32 + 0x6da {
        return None;
    }
    Some(CtlMsg {
        kind: buf[15],
        data: buf[16..buf.len() - CTL_TAIL.len()].to_vec(),
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    // Captured from the owner's fan 2026-12-02.
    const REAL_LIST_FRAME: &[u8] = b"C0EEB7C9BAA3\x00eni\x06B-LOGO\x08BAILALIN\x07CINTHIA\x04JOAO\x00\x0c\x00\x01\x00\x01\x01\x01\x00\x00\x00\x00\x00\x00\x00\x00C0EEBDF9E5B7";

    #[test]
    fn encode_ctl_one_byte() {
        assert_eq!(encode_ctl(b"e"), b"C0EEB7C9BAA3\x00cceC0EEBDF9E5B7".to_vec());
    }

    #[test]
    fn encode_ctl_clock_cmd() {
        assert_eq!(
            encode_ctl(&[0x62, 0x10, 0x0e, 0, 1]),
            b"C0EEB7C9BAA3\x00cgb\x10\x0e\x00\x01C0EEBDF9E5B7".to_vec()
        );
    }

    #[test]
    fn encode_ctl_len_400() {
        assert_eq!(&encode_ctl(&[b'x'; 400])[12..15], b"\x01gk");
    }

    #[test]
    fn decode_ctl_real_list_frame() {
        let m = decode_ctl(REAL_LIST_FRAME).unwrap();
        assert_eq!(m.kind, b'i');
        assert_eq!(m.data.len(), 73 - 28);
    }

    #[test]
    fn decode_ctl_rejects_bad_len() {
        let mut f = encode_ctl(b"ie");
        f[14] += 1;
        assert!(decode_ctl(&f).is_none());
    }
}
