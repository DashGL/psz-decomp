// FUN_02067ebc - readable. matched: src/arm9/FUN_02067ebc.c
/* Arm Hardware Timer 1 to fire an interrupt when the head OSAlarm reaches its expiration tick. */
#include "psz_nitro_arm_v5.h"

void OSi_SetTimer(OSAlarm *alarm)
{
    s64 cur_tick = OS_GetTick();
    s64 delta_tick;
    u16 reload_val;
    N5_REG_TM1CNT_H = 0;
    delta_tick = alarm->fire - cur_tick;
    OSi_SetTimerCallback(1, OSi_AlarmHandler, 0);
    if (delta_tick < 0)
        reload_val = OS_ALARM_EXPIRED_RELOAD;
    else if (delta_tick < 0x10000)
        reload_val = ~delta_tick;
    else
        reload_val = 0;
    N5_REG_TM1CNT_L = reload_val;
    N5_REG_TM1CNT_H = OS_TIMER_CTRL_ENABLE_IRQ_DIV64;
    OS_EnableIrqMask(OS_IE_TIMER1);
}
