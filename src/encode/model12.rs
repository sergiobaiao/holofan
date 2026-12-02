//! Model 12 frame packer, ported from docs/re/model12_ref.py (model12.md §4).
pub const W: usize = 112;
pub const H: usize = 512;
pub const FRAME_SIZE: usize = 0x1F800;
const ROW_IN: usize = W * 3;
const ROW_OUT: usize = 252;
const PLANES: [(u32, usize); 6] = [(7, 0), (6, 42), (5, 84), (4, 126), (3, 168), (2, 210)];

/// `polar_rgb`: 512 rows (angle) x 112 px (radius) x RGB, after gamma. Returns one FRAME_SIZE frame.
/// Stateless: vendor write offset `+0x3e08` returns to 0 every frame (§4).
pub fn pack_model12(polar_rgb: &[u8]) -> Vec<u8> {
    assert_eq!(polar_rgb.len(), W * H * 3);
    let mut p = polar_rgb.to_vec();
    // 4a. centre zeroing (vendor quirk patterns)
    for i in 0..H {
        let keep = [i % 24 == 0, i % 6 == 0, i % 3 == 0, i % 2 == 1, i % 12 != 0];
        for (px, k) in keep.iter().enumerate() {
            if !k {
                p[i * ROW_IN + 3 * px..][..3].fill(0);
            }
        }
    }
    // 4b. bit-plane transpose; polar row 0 -> last 252 bytes
    let mut out = vec![0u8; FRAME_SIZE];
    for i in 0..H {
        let base = FRAME_SIZE - ROW_OUT * (i + 1);
        for g in 0..14 {
            for k in 0..3 {
                let s = &p[i * ROW_IN + 24 * g + 8 * k..][..8];
                let d = base + 41 - 3 * g - k;
                for (bit, off) in PLANES {
                    out[d + off] = (0..8).fold(0, |acc, t| acc | (((s[t] >> bit) & 1) << t));
                }
            }
        }
    }
    // 4c. nibble interleave of bytes 2..41 in every 42-byte chunk
    let ilv = |hi: u8, lo: u8| (0..4).fold(0u8, |acc, t| acc | ((hi >> t) & 1) << (2 * t + 1) | ((lo >> t) & 1) << (2 * t));
    for chunk in out.chunks_exact_mut(42) {
        for q in chunk[2..].chunks_exact_mut(4) {
            let [a, b, c, d] = [q[0], q[1], q[2], q[3]];
            q.copy_from_slice(&[ilv(a >> 4, c >> 4), ilv(a & 15, c & 15), ilv(b >> 4, d >> 4), ilv(b & 15, d & 15)]);
        }
    }
    out
}
