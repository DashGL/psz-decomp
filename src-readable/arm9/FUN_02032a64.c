// FUN_02032a64 - readable. matched: src/arm9/FUN_02032a64.c
/* Leave the current block: clear area flags, reset QuestManager block ID, save prev coord. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

void AreaManager_LeaveBlock(AreaManagerState *mgr)
{
    int in_field;

    mgr->area_flags = 0;
    QuestManager_GetInstance()->current_block_id = -1;
    in_field = AreaMgr_IsFieldBool(mgr);
    if (in_field)
        AreaMgr_CopyCurrToPrev(mgr);
    mgr->transition_state = 0;
}

#ifdef __cplusplus
}
#endif
