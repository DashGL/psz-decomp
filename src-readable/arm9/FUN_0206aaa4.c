// FUN_0206aaa4 - readable. matched: src/arm9/FUN_0206aaa4.c
/* Store touch-panel calibration parameters and precompute fixed-point X/Y reciprocal dot scales via divider. */
#include "psz_arm_tail_v1.h"

void TP_SetCalibrateParam(const s16 *cal_values)
{
    u32 irq_state;
    int dot_size;

    if (!cal_values) {
        g_TpWork.cal_enabled = 0;
        return;
    }
    irq_state = AT1_OS_DisableInterrupts();
    dot_size = cal_values[2];
    if (dot_size) {
        AT1_REG_DIVCNT = 0;
        AT1_REG_DIV_NUMER_32 = 0x10000000;
        AT1_REG_DIV_DENOM_U64 = AT1_U32(dot_size);
        g_TpWork.cal_x0 = cal_values[0];
        g_TpWork.cal_x_dot_size = cal_values[2];
        while (AT1_CP_IsDivBusy()) {}
        g_TpWork.cal_x_dot_inv = AT1_REG_DIV_RESULT_S32;
    } else {
        g_TpWork.cal_x0 = 0;
        g_TpWork.cal_x_dot_size = 0;
        g_TpWork.cal_x_dot_inv = 0;
    }
    dot_size = cal_values[3];
    if (dot_size) {
        AT1_REG_DIVCNT = 0;
        AT1_REG_DIV_NUMER_32 = 0x10000000;
        AT1_REG_DIV_DENOM_U64 = AT1_U32(dot_size);
        g_TpWork.cal_y0 = cal_values[1];
        g_TpWork.cal_y_dot_size = cal_values[3];
        while (AT1_CP_IsDivBusy()) {}
        g_TpWork.cal_y_dot_inv = AT1_REG_DIV_RESULT_S32;
    } else {
        g_TpWork.cal_y0 = 0;
        g_TpWork.cal_y_dot_size = 0;
        g_TpWork.cal_y_dot_inv = 0;
    }
    AT1_OS_RestoreInterrupts(irq_state);
    g_TpWork.cal_enabled = 1;
}
