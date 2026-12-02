// FUN_0204f044 - readable. matched: src/arm9/FUN_0204f044.c
/* Map a battle event kind to its timer category and schedule the event callback. */
#include <psz_stage_v3.h>

void BattleEvent_ScheduleByKind(void *owner, u32 kind, void *context)
{
    s32 evt_cat = STAGE_V3_HANDLE_NONE;
    switch (kind) {
    case 11:
    case 12:
        evt_cat = BATTLE_EVT_CAT_GROUP_A;
        break;
    case 15:
    case 16:
    case 17:
    case 18:
        evt_cat = BATTLE_EVT_CAT_GROUP_B;
        break;
    case 19:
    case 20:
    case 21:
    case 22:
        evt_cat = BATTLE_EVT_CAT_GROUP_C;
        break;
    }
    if (evt_cat > 0)
        EventTimer_ScheduleV3(context, BattleEvent_OnTimerV3, owner, evt_cat);
}
