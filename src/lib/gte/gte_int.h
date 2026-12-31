/*
 * LIBGTE's internal sine table, which rsin and rcos read, rsin's quadrant step, and the
 * routines that load single GTE registers, which libgte.h does not declare.
 */
#ifndef _GTE_INT_H_
#define _GTE_INT_H_

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

/*
 * Quarter-wave sine table (defined in sincos.c), angle 4096 per turn, value in 4096ths:
 * round(sin(i * 2*pi / 4096) * 4096) for i = 0..1024 (0..90 deg).
 */
extern short rsin_tbl[1025];

/* Sine of an angle in [0, 4095] by quadrant from rsin_tbl (geo_00.c). */
extern int sin_1(int a);

/* reg03.c */
void SetVertex0(SVECTOR *v0);
void SetVertex1(SVECTOR *v1);
void SetVertex2(SVECTOR *v2);
void SetVertexTri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
void SetRGBfifo(CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2);
void SetIR123(long ir1, long ir2, long ir3);
void SetIR0(long ir0);
void SetSZfifo3(long sz1, long sz2, long sz3);
void SetSZfifo4(long sz0, long sz1, long sz2, long sz3);
void SetSXSYfifo(long sxy0, long sxy1, long sxy2);
void SetRii(long r11r12, long r22r23, long r33);
void SetMAC123(long mac1, long mac2, long mac3);
void SetData32(long lzcs);
void SetDQA(long dqa);
void SetDQB(long dqb);

/* Internal polygon subdivision and depth-cue helper entry points. */
long RotAverageNclipColorDpq3_1(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2,
                                SVECTOR *n0, SVECTOR *n1, SVECTOR *n2,
                                CVECTOR *color, long *xy0, long *xy1, long *xy2,
                                CVECTOR *c0, CVECTOR *c1, CVECTOR *c2,
                                long *otz, long *flag);
POLY_F3 *RCpolyF3A(POLY_F3 *packet, DIVPOLYGON3 *divp, int depth, CRVECTOR3 *work);
POLY_F4 *RCpolyF4A(POLY_F4 *packet, DIVPOLYGON4 *divp, int depth, CRVECTOR4 *work);
POLY_FT3 *RCpolyFT3A(POLY_FT3 *packet, DIVPOLYGON3 *divp, int depth, CRVECTOR3 *work);
POLY_FT4 *RCpolyFT4A(POLY_FT4 *packet, DIVPOLYGON4 *divp, int depth, CRVECTOR4 *work);
POLY_G3 *RCpolyG3A(POLY_G3 *packet, DIVPOLYGON3 *divp, int depth, CRVECTOR3 *work);
POLY_G4 *RCpolyG4A(POLY_G4 *packet, DIVPOLYGON4 *divp, int depth, CRVECTOR4 *work);
POLY_GT3 *RCpolyGT3A(POLY_GT3 *packet, DIVPOLYGON3 *divp, int depth, CRVECTOR3 *work);
POLY_GT4 *RCpolyGT4A(POLY_GT4 *packet, DIVPOLYGON4 *divp, int depth, CRVECTOR4 *work);

#endif /* _GTE_INT_H_ */
