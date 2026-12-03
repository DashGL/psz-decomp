// FUN_02007208 - readable. matched: src/arm9/FUN_02007208.c
/* Compute 2^power in MSL decimal format using exact lookup constants and recursive squaring. */
#include "psz_arm_tail_v1.h"

void MSL_DecimalPow2(At1MslDigitDecimal *out, int power)
{
    At1MslDigitDecimal factor, product;

    switch (power) {
    case -64: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg64, -20); return;
    case -53: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg53, -16); return;
    case -32: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg32, -10); return;
    case -16: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg16, -5); return;
    case -8: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg8, -3); return;
    case -7: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg7, -3); return;
    case -6: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg6, -2); return;
    case -5: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg5, -2); return;
    case -4: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg4, -2); return;
    case -3: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg3, -1); return;
    case -2: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg2, -1); return;
    case -1: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Neg1, -1); return;
    case 0: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Zero, 0); return;
    case 1: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos1, 0); return;
    case 2: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos2, 0); return;
    case 3: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos3, 0); return;
    case 4: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos4, 1); return;
    case 5: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos5, 1); return;
    case 6: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos6, 1); return;
    case 7: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos7, 2); return;
    case 8: AT1_MSL_DEC_FROM_STR(out, g_MslPow2Pos8, 2); return;
    default: break;
    }
    MSL_DecimalPow2(&factor, AT1_MSL_HALF_POW(power));
    MSL_DecimalMul(out, &factor, &factor);
    if (!(power & 1))
        return;
    product = *out;
    if (power > 0)
        AT1_MSL_DEC_FROM_STR(&factor, g_MslPow2Pos1, 0);
    else
        AT1_MSL_DEC_FROM_STR(&factor, g_MslPow2Neg1, -1);
    MSL_DecimalMul(out, &product, &factor);
}
