// FUN_020776b8 - readable. matched: src/arm9/FUN_020776b8.c
/* Tick a field chest's drop countdown and spawn its configured loot when the timer reaches 1. */
#include <psz_gameplay_v4.h>

void FieldChestObj_TickDropTimer(FieldChestObj *chest)
{
    s32 remain;

    Gp4_SceneNodeBaseTick(chest);
    remain = --chest->drop_timer;
    if (remain < 0) {
        chest->drop_timer = 0;
        return;
    }
    if (remain == 1 && chest->drop_param != FIELD_DROP_PARAM_NONE
        && chest->drop_kind != FIELD_DROP_PARAM_NONE)
        Gp4_SpawnChestDrop(chest->drop_kind, chest->drop_param, chest->drop_pos);
}
