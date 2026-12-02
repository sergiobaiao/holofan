/// Fan circle in source-video pixels.
#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Circle {
    pub cx: f32,
    pub cy: f32,
    pub r: f32,
}

/// `cvLinearPolar` (model12.md §2): dst row = angle `row*2*pi/out_h` (0 = +x, clockwise on screen),
/// dst col = radius `col*r/out_w`. Same channel order as `src_bgr`.
/// ponytail: bilinear, vendor uses OpenCV INTER_CUBIC (spec §9a: looks the same, not byte-exact).
/// Points outside the source are left at 0 (BORDER_TRANSPARENT on a zeroed dst, §2).
pub fn polar(src_bgr: &[u8], w: u32, h: u32, c: Circle, out_w: usize, out_h: usize) -> Vec<u8> {
    let (w, h) = (w as usize, h as usize);
    let mut dst = vec![0u8; out_w * out_h * 3];
    for row in 0..out_h {
        let a = row as f64 * 2.0 * std::f64::consts::PI / out_h as f64;
        let (sin, cos) = a.sin_cos();
        for col in 0..out_w {
            let rr = c.r as f64 * col as f64 / out_w as f64;
            let x = (rr * cos + c.cx as f64) as f32;
            let y = (rr * sin + c.cy as f64) as f32;
            if !(x >= 0.0 && y >= 0.0 && x <= (w - 1) as f32 && y <= (h - 1) as f32) {
                continue;
            }
            let (x0, y0) = (x as usize, y as usize);
            let (x1, y1) = ((x0 + 1).min(w - 1), (y0 + 1).min(h - 1));
            let (fx, fy) = (x - x0 as f32, y - y0 as f32);
            let px = |xx: usize, yy: usize, ch: usize| src_bgr[(yy * w + xx) * 3 + ch] as f32;
            for ch in 0..3 {
                let top = px(x0, y0, ch) * (1.0 - fx) + px(x1, y0, ch) * fx;
                let bot = px(x0, y1, ch) * (1.0 - fx) + px(x1, y1, ch) * fx;
                dst[(row * out_w + col) * 3 + ch] = (top * (1.0 - fy) + bot * fy + 0.5) as u8;
            }
        }
    }
    dst
}
