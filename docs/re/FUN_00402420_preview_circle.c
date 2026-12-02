/* Ghidra 12.1.4 via REA, excerpt of FUN_00402420 (decode preview, called once per preview frame while
   this+0x1cc4 == 1). Only the geometry part is reproduced; the rest builds/shows the canvas.
   this+0x3e70 = current video frame Mat (rows @+0x3e78 = Hv, cols @+0x3e7c = Wv)
   this+0x3e38 = preview canvas Mat sized to picture control 0x3ff (rows @+0x3e40 = Hc, cols @+0x3e44 = Wc) */

  DAT_0071264c = (float)(int)Wv / (float)(int)Wc;            /* scale canvas->video */
  if (DAT_0071264c < (float)Hv / (float)Hc) {                /* video relatively taller: pillarbox */
    DAT_0071264c = (float)Hv / (float)Hc;
    dh = Hc;  dw = (Wv * Hc) / Hv;                           /* this+0x3ef8, this+0x3ef4 */
    if (this[0x3ee1] != 0) {                                 /* first preview frame after "Decode Video" */
      DAT_00712664 = Hc >> 1;                                /* r  */
      DAT_00712660 = (int)(sqrt((double)(dw*dw + Hc*Hc)) * 0.5);  /* r_max */
      DAT_00712658 = Hc >> 1;                                /* cy */
      DAT_0071265c = Wc >> 1;                                /* cx */
      _DAT_00712650 = 0;                                     /* y0 (letterbox offset) */
      _DAT_00712654 = (Wc - dw) >> 1;                        /* x0 (pillarbox offset) */
      this[0x3ee1] = 0;
    }
    this[0x3ee0] = 0;
  }
  else {                                                     /* video relatively wider: letterbox */
    dw = Wc;  dh = (Hv * Wc) / Wv;
    if (this[0x3ee1] != 0) {
      DAT_00712664 = Wc >> 1;                                /* r  */
      DAT_00712660 = (int)(sqrt((double)(Wc*Wc + dh*dh)) * 0.5);
      DAT_0071265c = Wc >> 1;                                /* cx */
      DAT_00712658 = Hc >> 1;                                /* cy */
      _DAT_00712654 = 0;                                     /* x0 */
      _DAT_00712650 = (Hc - dh) >> 1;                        /* y0 */
      this[0x3ee1] = 0;
    }
    this[0x3ee0] = 1;
  }
  /* frame is cv::resize'd (interpolation arg 4 = INTER_LANCZOS4; preview only) to dw x dh, centred on the canvas,
     cv::setMouseCallback(window, FUN_00402390), then: */
  cv::circle(canvas, Point(DAT_0071265c, DAT_00712658), DAT_00712664, Scalar(255,0,0)?, 2, 8, 0);
  /* NOTE: the circle colour scalar (FUN_00409c80 with 0x406fe000 = 255.0) is not material to conversion. */
