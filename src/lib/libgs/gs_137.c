#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "psyq/libgs_int.h"

/* GsSetRefView2L: GsSetRefView2 for view points beyond 16 bits. Instead of
 * scaling the points down, each sine and cosine ONE * a / sqrt(b) is taken as
 * a quotient of square roots while a * a has room left for 12 fraction bits
 * (12 - Lzc(a * a) < 0), and otherwise as csqrt((a * a << n) / (b >> m)) with
 * the sign of a. */
int GsSetRefView2L(GsRVIEW2 *pv)
{
    GsRVIEW2 scaled; /* 32 bytes; nothing uses it */
    MATRIX matrices[2];
    MATRIX unused; /* 32 bytes; nothing uses it */
    VECTOR translation;
    u_long dist_sq, square;
    short s, c;
    int shift;

    GsWSMATRIX = GsIDMATRIX2;
    gte_rotate_z_matrix(&GsWSMATRIX, -pv->rz);
    dist_sq = (pv->vrx - pv->vpx) * (pv->vrx - pv->vpx) +
                (pv->vry - pv->vpy) * (pv->vry - pv->vpy) +
                (pv->vrz - pv->vpz) * (pv->vrz - pv->vpz);
    if (dist_sq == 0)
        return 1;

    square = (pv->vpy - pv->vry) * (pv->vpy - pv->vry);
    shift = 12 - Lzc(square);
    if (shift < 0) {
        s = -((pv->vpy - pv->vry) * ONE) / SquareRoot0(dist_sq);
    } else if (pv->vpy - pv->vry >= 0) {
        s = -csqrt((square << (12 - shift)) / (dist_sq >> shift));
    } else {
        s = csqrt((square << (12 - shift)) / (dist_sq >> shift));
    }
    square = (pv->vrx - pv->vpx) * (pv->vrx - pv->vpx) +
             (pv->vrz - pv->vpz) * (pv->vrz - pv->vpz);
    shift = 12 - Lzc(square);
    if (shift < 0) {
        c = (SquareRoot0(square) * ONE) / SquareRoot0(dist_sq);
    } else {
        c = csqrt((square << (12 - shift)) / (dist_sq >> shift));
    }
    Gssub_make_matrix(&matrices[0], s, c, 'x');
    MulMatrix(&GsWSMATRIX, &matrices[0]);

    if (square) {
        dist_sq = square;
        square = (pv->vrx - pv->vpx) * (pv->vrx - pv->vpx);
        shift = 12 - Lzc(square);
        if (shift < 0) {
            s = -((pv->vrx - pv->vpx) * ONE) / SquareRoot0(dist_sq);
        } else if (pv->vrx - pv->vpx >= 0) {
            s = -csqrt((square << (12 - shift)) / (dist_sq >> shift));
        } else {
            s = csqrt((square << (12 - shift)) / (dist_sq >> shift));
        }
        square = (pv->vrz - pv->vpz) * (pv->vrz - pv->vpz);
        shift = 12 - Lzc(square);
        if (shift < 0) {
            c = ((pv->vrz - pv->vpz) * ONE) / SquareRoot0(dist_sq);
        } else if (pv->vrz - pv->vpz >= 0) {
            c = csqrt((square << (12 - shift)) / (dist_sq >> shift));
        } else {
            c = -csqrt((square << (12 - shift)) / (dist_sq >> shift));
        }
        Gssub_make_matrix(&matrices[0], s, c, 'y');
        MulMatrix(&GsWSMATRIX, &matrices[0]);
    }

    translation.vx = -pv->vpx;
    translation.vy = -pv->vpy;
    translation.vz = -pv->vpz;
    ApplyMatrixLV(&GsWSMATRIX, &translation, (VECTOR *)GsWSMATRIX.t);

    if (pv->super != WORLD) {
        GsGetLw(pv->super, &matrices[0]);
        TransposeMatrix(&matrices[0], &matrices[1]);
        ApplyMatrixLV(&matrices[1], (VECTOR *)matrices[0].t, &translation);
        matrices[1].t[0] = -translation.vx;
        matrices[1].t[1] = -translation.vy;
        matrices[1].t[2] = -translation.vz;
        GsMulCoord2(&GsWSMATRIX, &matrices[1]);
        GsWSMATRIX = matrices[1];
    }
    GsWSMATRIX_ORG = GsWSMATRIX;
    return 0;
}
