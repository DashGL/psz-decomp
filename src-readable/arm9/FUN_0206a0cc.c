// FUN_0206a0cc - readable. matched: src/arm9/FUN_0206a0cc.c
/* Bump a sound alarm slot's generation counter to invalidate in-flight alarm tokens. */
#include <psz_nns_g3d.h>

u32 SND_AlarmCancel(u32 alarm_no)
{
    SndAlarmSlot *slot_ptr = &g_SndAlarmTable[alarm_no];
    u32 next_gen = slot_ptr->generation + 1;

    slot_ptr->generation = next_gen;
    return next_gen;
}
