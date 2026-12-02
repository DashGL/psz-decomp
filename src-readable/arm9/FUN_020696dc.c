// FUN_020696dc - readable. matched: src/arm9/FUN_020696dc.c
/* Register an ARM9 sound alarm callback and enqueue the ARM7 alarm setup command. */
#include <psz_nns_g3d.h>

void SND_SetupAlarm(u32 alarm_no, u32 tick_delay, u32 tick_period, s32 callback_addr, u32 callback_arg)
{
    SND_PushCommand(SND_CMD_SETUP_ALARM, alarm_no, tick_delay, tick_period,
                    SND_AlarmSetCallback(alarm_no, callback_addr, callback_arg));
}
