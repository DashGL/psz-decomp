// FUN_0206af70 - readable. matched: src/arm9/FUN_0206af70.c
/* Compute touch-panel calibration origin and dot-size scale factors from two raw/screen reference points. */
#include "psz_arm_tail_v1.h"

u32 TP_CalcCalibrateParam(At1TpCalibrateParam *cal, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                          u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)
{
    s32 raw_dy, scr_dy, quotient;
    u32 irq_state;

    if (raw_x1 >= 4096 || raw_y1 >= 4096 || raw_x2 >= 4096 || raw_y2 >= 4096)
        return 1;
    if (dx1 >= 256 || dx2 >= 256 || dy1 >= 192 || dy2 >= 192)
        return 1;
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2)
        return 1;

    irq_state = AT1_OS_DisableInterrupts();
    At1_CpSetDiv32_32(AT1_U32(raw_x1 - raw_x2) << 8, AT1_U32(dx1 - dx2));
    raw_dy = raw_y1 - raw_y2;
    scr_dy = dy1 - dy2;
    quotient = At1_CpGetDivResult32();
    At1_CpSetDiv32_32(AT1_U32(raw_dy) << 8, AT1_U32(scr_dy));

    if (quotient >= 0x8000 || quotient < -0x8000) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 1;
    }
    cal->x_dot_size = AT1_S16(quotient);
    quotient = AT1_TP_CAL_OFFSET(raw_x1, raw_x2, cal->x_dot_size, dx1 + dx2);
    if (quotient >= 0x8000 || quotient < -0x8000) {
        AT1_OS_RestoreInterrupts(irq_state);
        return 1;
    }
    cal->x0 = AT1_S16(quotient);

    quotient = At1_CpGetDivResult32();
    AT1_OS_RestoreInterrupts(irq_state);
    if (quotient >= 0x8000 || quotient < -0x8000)
        return 1;
    cal->y_dot_size = AT1_S16(quotient);
    quotient = AT1_TP_CAL_OFFSET(raw_y1, raw_y2, cal->y_dot_size, dy1 + dy2);
    if (quotient >= 0x8000 || quotient < -0x8000)
        return 1;
    cal->y0 = AT1_S16(quotient);
    return 0;
}
