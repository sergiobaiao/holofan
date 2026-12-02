//! Circle editing helpers. All coordinates are SOURCE-video pixels.
use crate::encode::Circle;

pub const MIN_R: f32 = 16.0;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Hit {
    Ring,
    Inside,
    Outside,
}

fn resize(c: Circle, r: f32, w: u32, h: u32) -> Circle {
    Circle { r: r.clamp(MIN_R, w.max(h) as f32), ..c }
}

/// Largest centred circle.
pub fn default_circle(w: u32, h: u32) -> Circle {
    Circle { cx: w as f32 / 2.0, cy: h as f32 / 2.0, r: w.min(h) as f32 / 2.0 }
}

/// Move by (dx, dy); centre stays inside the frame.
pub fn drag_move(c: Circle, dx: f32, dy: f32, w: u32, h: u32) -> Circle {
    Circle { cx: (c.cx + dx).clamp(0.0, w as f32), cy: (c.cy + dy).clamp(0.0, h as f32), r: c.r }
}

/// Ring dragged to `p`: radius = distance centre->p, clamped to [MIN_R, max(w,h)].
pub fn drag_ring(c: Circle, p: (f32, f32), w: u32, h: u32) -> Circle {
    resize(c, (p.0 - c.cx).hypot(p.1 - c.cy), w, h)
}

/// Mouse wheel: +-5 % per notch (`notches` > 0 grows).
pub fn wheel(c: Circle, notches: f32, w: u32, h: u32) -> Circle {
    resize(c, c.r * (1.0 + 0.05 * notches), w, h)
}

/// `tol` = ring grab half-width in source px (capped at r/2 so small circles stay movable).
pub fn hit(c: Circle, p: (f32, f32), tol: f32) -> Hit {
    let d = (p.0 - c.cx).hypot(p.1 - c.cy);
    let tol = tol.min(c.r * 0.5);
    if (d - c.r).abs() <= tol {
        Hit::Ring
    } else if d < c.r {
        Hit::Inside
    } else {
        Hit::Outside
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn default_circle_centred() {
        assert_eq!(default_circle(1920, 1080), Circle { cx: 960.0, cy: 540.0, r: 540.0 });
    }

    #[test]
    fn drag_move_clamps_center_inside_frame() {
        let c = Circle { cx: 900.0, cy: 500.0, r: 300.0 };
        let m = drag_move(c, 5000.0, -5000.0, 1920, 1080);
        assert_eq!((m.cx, m.cy, m.r), (1920.0, 0.0, 300.0));
        let m = drag_move(c, 10.0, 20.0, 1920, 1080);
        assert_eq!((m.cx, m.cy), (910.0, 520.0));
    }

    #[test]
    fn drag_ring_resizes() {
        let c = Circle { cx: 960.0, cy: 540.0, r: 300.0 };
        assert_eq!(drag_ring(c, (960.0 + 350.0, 540.0), 1920, 1080).r, 350.0);
        assert_eq!(drag_ring(c, (960.0, 540.0 + 1.0), 1920, 1080).r, MIN_R);
        assert_eq!(drag_ring(c, (960.0 + 9999.0, 540.0), 1920, 1080).r, 1920.0);
    }

    #[test]
    fn small_circle_still_movable() {
        let c = Circle { cx: 100.0, cy: 100.0, r: 20.0 };
        assert_eq!(hit(c, (105.0, 100.0), 12.0 / 0.36), Hit::Inside);
    }

    #[test]
    fn wheel_and_hit() {
        let c = Circle { cx: 100.0, cy: 100.0, r: 100.0 };
        assert!((wheel(c, 1.0, 400, 400).r - 105.0).abs() < 1e-3);
        assert!((wheel(c, -1.0, 400, 400).r - 95.0).abs() < 1e-3);
        assert_eq!(hit(c, (100.0, 100.0), 10.0), Hit::Inside);
        assert_eq!(hit(c, (205.0, 100.0), 10.0), Hit::Ring);
        assert_eq!(hit(c, (300.0, 100.0), 10.0), Hit::Outside);
    }
}
