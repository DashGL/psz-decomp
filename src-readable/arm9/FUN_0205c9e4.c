// FUN_0205c9e4 - readable. matched: src/arm9/FUN_0205c9e4.c
/* Compute the 16-bit full-circle angle index (0..65535) for fixed-point (y, x) via octant reduction and LUT. */
#include "psz_arm_tail_v1.h"

u16 AT1_FX_Atan2Idx(int y, int x)
{
    int numerator, base_angle, add_lut;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                numerator = y;
                base_angle = 0;
                add_lut = 1;
            } else if (x < y) {
                numerator = x;
                x = y;
                base_angle = FX_ATAN_IDX_90;
                add_lut = 0;
            } else
                return FX_ATAN_IDX_45;
        } else if (x < 0) {
            x = AT1_INT(0u - AT1_U32(x));
            if (x < y) {
                numerator = x;
                x = y;
                base_angle = FX_ATAN_IDX_90;
                add_lut = 1;
            } else if (x > y) {
                numerator = y;
                base_angle = FX_ATAN_IDX_180;
                add_lut = 0;
            } else
                return FX_ATAN_IDX_135;
        } else
            return FX_ATAN_IDX_90;
    } else if (y < 0) {
        y = AT1_INT(0u - AT1_U32(y));
        if (x < 0) {
            x = AT1_INT(0u - AT1_U32(x));
            if (x > y) {
                numerator = y;
                base_angle = FX_ATAN_IDX_NEG_180;
                add_lut = 1;
            } else if (x < y) {
                numerator = x;
                x = y;
                base_angle = FX_ATAN_IDX_NEG_90;
                add_lut = 0;
            } else
                return FX_ATAN_IDX_225;
        } else if (x > 0) {
            if (x < y) {
                numerator = x;
                x = y;
                base_angle = FX_ATAN_IDX_NEG_90;
                add_lut = 1;
            } else if (x > y) {
                numerator = y;
                base_angle = 0;
                add_lut = 0;
            } else
                return FX_ATAN_IDX_315;
        } else
            return FX_ATAN_IDX_270;
    } else {
        if (x >= 0)
            return 0;
        else
            return FX_ATAN_IDX_180;
    }
    if (!x)
        return 0;
    if (add_lut)
        return AT1_U16(base_angle + g_FxAtanIdxTable[AT1_FX_Div(numerator, x) >> 5]);
    return AT1_U16(base_angle - g_FxAtanIdxTable[AT1_FX_Div(numerator, x) >> 5]);
}
