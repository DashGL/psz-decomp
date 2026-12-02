// FUN_02078dac - readable. matched: src/arm9/FUN_02078dac.c
/* Prepare and allocate a 256-byte quest actor effect object in enabled or default mode. */
#include <psz_gameplay_v4.h>

void *QuestActorFx_Spawn(void *desc, s32 entry_idx, s32 enabled)
{
    void *fx_mgr = g_QuestActorFxMgr;
    void *fx_obj;

    if (fx_mgr) {
        Gp4_QuestFxPrepare(fx_mgr, desc, entry_idx);
        if (enabled) {
            fx_obj = Gp4_AllocZeroed(QUEST_ACTOR_FX_SIZE);
            if (fx_obj)
                fx_obj = Gp4_QuestActorFxCtor(fx_obj, desc, entry_idx, QUEST_ACTOR_FX_MODE_ON);
            return fx_obj;
        }
        fx_obj = Gp4_AllocZeroed(QUEST_ACTOR_FX_SIZE);
        if (fx_obj)
            fx_obj = Gp4_QuestActorFxCtor(fx_obj, desc, entry_idx, QUEST_ACTOR_FX_MODE_OFF);
        return fx_obj;
    }
    return 0;
}
