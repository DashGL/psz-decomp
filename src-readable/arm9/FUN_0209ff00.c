// FUN_0209ff00 - readable. matched: src/arm9/FUN_0209ff00.c
/* Trigger a QuestEventObj once, arm its child trigger, and set its 256-bit save flag. */
#include <psz_world_fx.h>

void QuestEventObj_Activate(QuestEventObj *event_obj)
{
    if (!(event_obj->flags & QUEST_EVENT_FLAG_TRIGGERED)) {
        QuestSaveData *save_data;
        s32 flag_idx;

        event_obj->flags |= QUEST_EVENT_FLAG_TRIGGERED;
        StageObjChild_Arm(&event_obj->trigger, 1, 0);
        save_data = SaveMgr_GetActiveSave(SaveMgr_GetInstance());
        flag_idx = event_obj->desc->save_flag_idx;
        if (flag_idx >= 0) {
            u32 is_valid;

            if (flag_idx < 0)
                is_valid = 0;
            else if (flag_idx >= QUEST_SAVE_FLAG_COUNT)
                is_valid = 0;
            else
                is_valid = 1;
            if (is_valid)
                save_data->quest_event_bits[flag_idx / QUEST_SAVE_BITS_PER_WORD] |=
                    1u << (flag_idx % QUEST_SAVE_BITS_PER_WORD);
        }
    }
}
