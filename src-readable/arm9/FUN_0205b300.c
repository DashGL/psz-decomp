// FUN_0205b300 - readable. matched: src/arm9/FUN_0205b300.c
/* Invert a 4x3 fixed-point affine transformation matrix using hardware inverse divider; return 0 or -1 if singular. */
#include "psz_arm_tail_v1.h"

int AT1_MTX_Inverse43(const int *src_mtx, int *dst_mtx)
{
    int temp_mtx[12], *out_mtx;
    int minor_a, minor_b, minor_c;
    int det;
    int minor_e, minor_f, minor_g, minor_h, inv_det;

    if (src_mtx == dst_mtx)
        out_mtx = temp_mtx;
    else
        out_mtx = dst_mtx;
    minor_a = AT1_FX_MINOR(src_mtx[4], src_mtx[8], src_mtx[5], src_mtx[7], 2048);
    minor_b = AT1_FX_MINOR(src_mtx[3], src_mtx[8], src_mtx[5], src_mtx[6], 2048);
    minor_c = AT1_FX_MINOR(src_mtx[3], src_mtx[7], src_mtx[4], src_mtx[6], 2048);
    det = AT1_FX_DET3(src_mtx[0], minor_a, src_mtx[1], minor_b, src_mtx[2], minor_c);
    if (!det)
        return -1;
    AT1_FX_InvAsync(det);
    minor_e = AT1_FX_MINOR(src_mtx[1], src_mtx[8], src_mtx[7], src_mtx[2], 0);
    minor_f = AT1_FX_MINOR(src_mtx[1], src_mtx[5], src_mtx[4], src_mtx[2], 0);
    minor_g = AT1_FX_MINOR(src_mtx[0], src_mtx[8], src_mtx[6], src_mtx[2], 0);
    minor_h = AT1_FX_MINOR(src_mtx[0], src_mtx[5], src_mtx[3], src_mtx[2], 0);
    inv_det = AT1_FX_GetDivResult();
    out_mtx[0] = AT1_FX_SCALE(inv_det, minor_a);
    out_mtx[1] = AT1_FX_NEG(AT1_FX_SCALE(inv_det, minor_e));
    out_mtx[2] = AT1_FX_SCALE(inv_det, minor_f);
    out_mtx[3] = AT1_FX_NEG(AT1_FX_SCALE(inv_det, minor_b));
    out_mtx[4] = AT1_FX_SCALE(inv_det, minor_g);
    out_mtx[5] = AT1_FX_NEG(AT1_FX_SCALE(inv_det, minor_h));
    out_mtx[6] = AT1_FX_SCALE(inv_det, minor_c);
    out_mtx[7] = AT1_FX_NEG(AT1_FX_SCALE(inv_det, AT1_FX_MINOR(src_mtx[0], src_mtx[7], src_mtx[6], src_mtx[1], 0)));
    out_mtx[8] = AT1_FX_SCALE(inv_det, AT1_FX_MINOR(src_mtx[0], src_mtx[4], src_mtx[3], src_mtx[1], 0));
    out_mtx[9] = AT1_FX_DOT3_NEG(out_mtx[0], src_mtx[9], out_mtx[3], src_mtx[10], out_mtx[6], src_mtx[11]);
    out_mtx[10] = AT1_FX_DOT3_NEG(out_mtx[1], src_mtx[9], out_mtx[4], src_mtx[10], out_mtx[7], src_mtx[11]);
    out_mtx[11] = AT1_FX_DOT3_NEG(out_mtx[2], src_mtx[9], out_mtx[5], src_mtx[10], out_mtx[8], src_mtx[11]);
    if (out_mtx == temp_mtx)
        AT1_MI_Copy48B(temp_mtx, dst_mtx);
    return 0;
}
