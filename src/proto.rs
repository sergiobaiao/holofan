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

const UP_HEAD: &[u8] = b"B2DDDDED";
const UP_TAIL: &[u8] = b"C0EEBDF9E5B7";

/// Upload header frame; payload = bare file name.
pub fn encode_upload_header(name: &[u8]) -> Vec<u8> {
    let n = name.len();
    let mut out = UP_HEAD.to_vec();
    out.push((n / 15) as u8);
    out.push((n / 3 % 5) as u8 + b'j');
    out.push((n % 15 % 3) as u8 + b'c');
    out.extend_from_slice(name);
    out.extend_from_slice(UP_TAIL);
    out
}

/// Spec 8.2 key over the whole header frame.
pub fn upload_key(frame: &[u8]) -> u32 {
    let mut c = [0u8; 8];
    for &b in frame {
        for (k, ck) in c.iter_mut().enumerate() {
            if b & (0x80 >> k) != 0 {
                *ck = ck.wrapping_add(1);
            }
        }
    }
    let c: Vec<u32> = c.iter().map(|&v| v as u32).collect();
    let sum = (c[1].wrapping_mul(13))
        .wrapping_add((c[3] | 0x5A).wrapping_mul(31))
        .wrapping_add(c[7])
        .wrapping_add((c[5] | 0xC3).wrapping_mul(79))
        .wrapping_add(c[0].wrapping_mul(11))
        .wrapping_add(c[2].wrapping_mul(21))
        .wrapping_add((c[4] | 0xA5).wrapping_mul(53))
        .wrapping_add(c[6])
        .wrapping_add(c[5])
        .wrapping_add(c[4])
        .wrapping_add(c[3])
        .wrapping_add(0x8089A2);
    sum | (c[7] * 256 + c[6]).wrapping_mul(0x8000)
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum UploadReply {
    Ok,
    SdError,
    Busy,
    Refused,
    IllegalDevice,
    Other(u8),
}

/// Spec 8.2 step 3. Malformed -> IllegalDevice.
pub fn parse_upload_reply(buf: &[u8], key: u32) -> UploadReply {
    if buf.len() != 28 || !buf.starts_with(UP_HEAD) || !buf.ends_with(UP_TAIL) {
        return UploadReply::IllegalDevice;
    }
    if (buf[8] as u32 * 5 + buf[9] as u32) * 3 + buf[10] as u32 != 0x1A6 {
        return UploadReply::IllegalDevice;
    }
    let s = buf[11];
    if s == 0 {
        return match buf[12] {
            0 => UploadReply::Ok,
            1 => UploadReply::SdError,
            2 => UploadReply::Busy,
            4 => UploadReply::Refused,
            o => UploadReply::Other(o),
        };
    }
    let got = u32::from_be_bytes([buf[12], buf[13], buf[14], buf[15]]);
    if s & 0x7F <= 0x3F && got == key {
        UploadReply::Ok
    } else {
        UploadReply::IllegalDevice
    }
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Status {
    pub raw: [u8; 16],
    pub model: u8,
    /// raw[0]: 0-based list index of the playing video. Observed (docs/re/live-notes.md).
    pub current: u8,
    /// raw[7] != 0. Inferred (vendor code; owner's fan has a clock face and raw[7] was always 1).
    pub is_clock: bool,
    /// raw[5] != 0 (0 = single loop). Observed live.
    pub list_loop: bool,
    /// raw[4]: 0 high, 1 medium (2+ low per vendor code, not observed). Observed live.
    pub brightness: u8,
}

/// `data` = CtlMsg.data of an 'i' message: (len,name)* then 16 status bytes.
pub fn parse_list(data: &[u8]) -> (Vec<String>, Status) {
    let mut raw = [0u8; 16];
    let split = data.len().saturating_sub(16);
    if data.len() >= 16 {
        raw.copy_from_slice(&data[split..]);
    }
    let mut names = Vec::new();
    let mut i = 0;
    while i < split {
        let n = data[i] as usize;
        if n > 127 || i + 1 + n > split {
            break;
        }
        names.push(String::from_utf8_lossy(&data[i + 1..i + 1 + n]).into_owned());
        i += 1 + n;
    }
    (names, Status { raw, model: raw[1], current: raw[0], is_clock: raw[7] != 0, list_loop: raw[5] != 0, brightness: raw[4] })
}

/// Spec §8.1 device model table.
pub fn model_name(m: u8) -> &'static str {
    const T: [&str; 21] = [
        "45cm-F4(17.7 inch)", "65cm-F4(25.6 inch)", "85cm-F4(33.5 inch)", "85cm-F6(33.5 inch)", "115cm-F6(45.3 inch)",
        "56cm-F4(22 inch)", "18cm-F2(7.1 inch)", "52cm-F4(20.5 inch)", "30cm-F2(11.8 inch)", "100cm-F6(39.4 inch)",
        "80cm-F4(31.5 inch)", "14cm-ND(5.6 inch)", "42cm-F2(16.5 inch)", "32cm-F2(12.6 inch)", "70cm-F6(27.1 inch)",
        "28cm-F2(11.0 inch)", "14cm-SD(5.6 inch)", "65cm-HD(25.6 inch)", "10cm-SD(4.0 inch)", "10cm-ND(4.0 inch)", "60cm-F6(23.6 inch)",
    ];
    T.get(m as usize).copied().unwrap_or("3D Circle")
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Command {
    Prev,
    PlayPause,
    Next,
    SingleLoop,
    ListLoop,
    BrightUp,
    BrightDown,
    RotateCw,
    RotateCcw,
    Power,
    FormatDisk,
    ClearCache,
    PlaySeconds(u8),
    VideoA(u8),
    VideoB(u8),
    ClockTime(u32),
    ClockOn(bool),
    NeedleWhite(bool),
    Dial(u8),
    Wifi { ssid: String, password: String },
}

impl Command {
    pub fn payload(&self) -> Vec<u8> {
        use Command::*;
        match self {
            Prev => b"d".to_vec(),
            PlayPause => b"e".to_vec(),
            Next => b"c".to_vec(),
            SingleLoop => b"g".to_vec(),
            ListLoop => b"h".to_vec(),
            BrightUp => b"m".to_vec(),
            BrightDown => b"l".to_vec(),
            RotateCw => b"p".to_vec(),
            RotateCcw => b"q".to_vec(),
            Power => b"a".to_vec(),
            FormatDisk => b"j".to_vec(),
            ClearCache => b"k".to_vec(),
            PlaySeconds(s) => vec![b'C', (*s).clamp(5, 30)],
            VideoA(i) => vec![b'A', *i],
            VideoB(i) => vec![b'B', *i],
            ClockTime(t) => vec![b'b', *t as u8, (*t >> 8) as u8, (*t >> 16) as u8, 1],
            ClockOn(on) => vec![b'b', *on as u8, 0, 0, 2],
            NeedleWhite(w) => vec![b'b', *w as u8, 0, 0, 3],
            Dial(d) => vec![b'b', *d, 0, 0, 4],
            Wifi { ssid, password } => {
                let mut v = vec![b's', ssid.len() as u8];
                v.extend_from_slice(ssid.as_bytes());
                v.extend_from_slice(password.as_bytes());
                v
            }
        }
    }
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

    #[test]
    fn decode_ctl_real_frame_payload() {
        assert!(decode_ctl(REAL_LIST_FRAME).unwrap().data.starts_with(b"\x06B-LOGO"));
    }

    #[test]
    fn decode_ctl_garbage_is_none() {
        assert!(decode_ctl(b"").is_none());
        assert!(decode_ctl(&[0u8; 27]).is_none());
        assert!(decode_ctl(b"C0EEB7C9BAA3C0EEBDF9E5B7").is_none());
    }

    #[test] fn upload_header_test_bin() {
        assert_eq!(encode_upload_header(b"TEST.BIN"), b"B2DDDDED\x00leTEST.BINC0EEBDF9E5B7".to_vec());
    }
    #[test] fn upload_key_test_bin() { assert_eq!(upload_key(&encode_upload_header(b"TEST.BIN")), 0x0685_FB22); }
    #[test] fn reply_ok_plain()  { assert_eq!(parse_upload_reply(b"B2DDDDED\x00ke\x00\x00\x00\x00\x00C0EEBDF9E5B7", 0), UploadReply::Ok); }
    #[test] fn reply_busy()      { assert_eq!(parse_upload_reply(b"B2DDDDED\x00ke\x00\x02\x00\x00\x00C0EEBDF9E5B7", 0), UploadReply::Busy); }
    #[test] fn reply_sd_error()  { assert_eq!(parse_upload_reply(b"B2DDDDED\x00ke\x00\x01\x00\x00\x00C0EEBDF9E5B7", 0), UploadReply::SdError); }
    #[test] fn reply_keyed_ok()  { assert_eq!(parse_upload_reply(b"B2DDDDED\x00ke\x01\x06\x85\xfb\x22C0EEBDF9E5B7", 0x0685_FB22), UploadReply::Ok); }
    #[test] fn reply_keyed_bad() { assert_eq!(parse_upload_reply(b"B2DDDDED\x00ke\x01\x06\x85\xfb\x23C0EEBDF9E5B7", 0x0685_FB22), UploadReply::IllegalDevice); }
    #[test] fn reply_bad_len_chars() { assert_eq!(parse_upload_reply(b"B2DDDDED le    C0EEBDF9E5B7", 0), UploadReply::IllegalDevice); }
    #[test] fn reply_garbage_no_panic() {
        assert_eq!(parse_upload_reply(b"", 0), UploadReply::IllegalDevice);
        assert_eq!(parse_upload_reply(b"B2DDDDED", 0), UploadReply::IllegalDevice);
    }
    #[test] fn list_real_frame() {
        let m = decode_ctl(REAL_LIST_FRAME).unwrap();
        let (names, st) = parse_list(&m.data);
        assert_eq!(names, ["B-LOGO","BAILALIN","CINTHIA","JOAO"]); assert_eq!(st.model, 12);
    }
    // Raw blocks recorded live 2026-12-02 (docs/re/live-notes.md); only the 16 status bytes matter.
    fn st(raw: [u8; 16]) -> Status { parse_list(&raw).1 }
    const BASE: [u8; 16] = [1, 12, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0];
    #[test] fn status_list_loop_high_clock() {
        let s = st(BASE);
        assert!(s.list_loop && s.brightness == 0 && s.is_clock && s.current == 1);
    }
    #[test] fn status_current_while_playing_holofan() {
        let s = st([3, 12, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0]);
        assert_eq!((s.current, s.list_loop), (3, false));
    }
    #[test] fn status_single_loop() { let mut r = BASE; r[5] = 0; assert!(!st(r).list_loop); }
    #[test] fn status_brightness_medium() { let mut r = BASE; r[4] = 1; assert_eq!(st(r).brightness, 1); }
    #[test] fn list_short_no_panic() {
        let (n, st) = parse_list(b"\x05ab");
        assert!(n.is_empty()); assert_eq!(st.raw, [0u8; 16]);
        let _ = parse_list(b"");
    }
    #[test] fn model_names() {
        assert_eq!(model_name(12), "42cm-F2(16.5 inch)");
        assert_eq!(model_name(0), "45cm-F4(17.7 inch)");
        assert_eq!(model_name(20), "60cm-F6(23.6 inch)");
        assert_eq!(model_name(21), "3D Circle");
    }
    #[test] fn command_payloads() {
        assert_eq!(Command::Next.payload(), b"c"); assert_eq!(Command::PlaySeconds(40).payload(), b"C\x1e");
        assert_eq!(Command::ClockTime(3600+60+1).payload(), [0x62,0x4d,0x0e,0x00,1]);
        assert_eq!(Command::Dial(3).payload(), [0x62,3,0,0,4]);
    }
}
