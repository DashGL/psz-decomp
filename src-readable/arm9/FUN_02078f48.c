// FUN_02078f48 - readable. matched: src/arm9/FUN_02078f48.c
/* Replace one of the two quest actor effect model slots, releasing any prior handle first. */
#include <psz_gameplay_v4.h>

void QuestActorFx_SetSlotModel(QuestActorFxObj *fx_obj, s32 slot_idx, void *model_arg)
{
    if (slot_idx < QUEST_ACTOR_FX_SLOTS) {
        void *model_mgr = g_QuestModelMgr;
        if (model_mgr) {
            u16 *slot_ptr = &fx_obj->model_slots[slot_idx];
            if (*slot_ptr != QUEST_MODEL_SLOT_EMPTY)
                Gp4_QuestModelRelease(model_mgr, *slot_ptr);
            if (model_arg)
                *slot_ptr = Gp4_QuestModelAcquire(model_mgr, model_arg, 0, 0);
        }
    }
}
