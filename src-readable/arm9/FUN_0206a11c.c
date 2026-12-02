// FUN_0206a11c - readable. matched: src/arm9/FUN_0206a11c.c
/* Dispatch a sound alarm callback if the token generation still matches the alarm slot. */
#include <psz_nns_g3d.h>

void SND_AlarmDispatch(s32 alarm_token)
{
    SndAlarmSlot *slot_ptr = &g_SndAlarmTable[alarm_token & 255];

    if (((alarm_token >> 8) & 255) != slot_ptr->generation)
        return;
    if (slot_ptr->callback)
        slot_ptr->callback(slot_ptr->arg);
}
