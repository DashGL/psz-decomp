// FUN_0209b030 - readable. matched: src/arm9/FUN_0209b030.c
/* Resolve the current stage gimmick area archive path and start an asynchronous NARC load. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageGimmickRes_LoadAsync(StageGimmickResCtrl *ctrl)
{
    char path_buf[STAGE_GIMMICK_PATH_LEN];
    s32 diff_idx;
    s32 area_idx;

    ctrl->load_state = STAGE_GIMMICK_STATE_IDLE;
    diff_idx = g_QuestDifficultyTable[0xd];
    StageGimmickKeyPair *key_ptr = &g_StageGimmickRoomCtx->area_key;
    UIV7_VOLATILE_PAIR_DECL(StageGimmickKeyPair, key_copy);
    s32 area_val = key_ptr->area_id;
    key_copy.area_id = area_val;
    key_copy.sub_id = key_ptr->sub_id;
    area_idx = StageGimmick_ResolveAreaIndex(area_val);
    if (area_idx != NPC_ACTION_NONE) {
        void *narc_ptr;
        ctrl->area_index = area_idx;
        OS_SNPrintf(path_buf, STAGE_GIMMICK_PATH_LEN, g_StageGimmickPathFmt,
                    g_StageGimmickPrefixTable[diff_idx], area_idx + 1);
        narc_ptr = psz_new(STAGE_GIMMICK_NARC_SIZE);
        if (narc_ptr)
            narc_ptr = UiV7_NarcCtor(narc_ptr, g_StageGimmickMountName, 0);
        ctrl->narc_obj = narc_ptr;
        if (ctrl->narc_obj) {
            UiV7_NarcLoadAsync(ctrl->narc_obj, path_buf, 0);
            ctrl->load_state = STAGE_GIMMICK_STATE_LOADING;
        }
    }
}

#ifdef __cplusplus
}
#endif
