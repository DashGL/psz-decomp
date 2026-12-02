// FUN_0206a0ec - readable. matched: src/arm9/FUN_0206a0ec.c
/* Store callback and user argument in a sound alarm slot and return its new generation. */
#include <psz_nns_g3d.h>

u8 SND_AlarmSetCallback(s32 alarm_no, s32 callback_addr, s32 callback_arg)
{
    SndAlarmSlot *slot_ptr = &g_SndAlarmTable[alarm_no];

    slot_ptr->callback = NNS3D_TO_ALARM_CB(callback_addr);
    slot_ptr->arg = NNS3D_TO_PTR(callback_arg);
    return ++slot_ptr->generation;
}
