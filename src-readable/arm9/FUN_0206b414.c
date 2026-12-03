// FUN_0206b414 - readable. matched: src/arm9/FUN_0206b414.c
/* Handle ARM7 Power Management PXI reply packets for PMIC registers, backlight, LED, and battery. */
#include "psz_nitro_arm_v5.h"

void PMi_CommonCallback(s32 tag, u32 data, s32 err)
{
    u16 reply_cmd;
    u16 reply_val;
    if (err) {
        PMi_InvokeCallback(PM_RESULT_ERROR);
        return;
    }
    reply_cmd = N5_U16((data & PM_PXI_CMD_MASK) >> PM_PXI_CMD_SHIFT);
    reply_val = data & PM_PXI_VAL_MASK;
    if (reply_cmd >= PM_PXI_CMD_READ_REG_MIN && reply_cmd <= PM_PXI_CMD_READ_REG_MAX) {
        u32 slot_idx = reply_cmd - PM_PXI_CMD_READ_REG_MIN;
        u16 *out_slot = g_PmRegSlots[slot_idx].out_ptr;
        u16 reg_val = N5_U8(reply_val);
        if (out_slot)
            *out_slot = reg_val;
        g_PmRegSlots[slot_idx].done = 1;
        reply_val = 0;
    } else if (reply_cmd == PM_PXI_CMD_BACKLIGHT_ACK)
        g_PmWork.backlight_ack = 1;
    else if (reply_cmd == PM_PXI_CMD_LED_ACK)
        g_PmWork.led_ack = 1;
    else if (reply_cmd == PM_PXI_CMD_BATTERY_ACK) {
        if (g_PmWork.battery_out)
            *g_PmWork.battery_out = reply_val;
        reply_val = 0;
    }
    PMi_InvokeCallback(reply_val);
}
