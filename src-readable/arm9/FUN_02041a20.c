// FUN_02041a20 - readable. matched: src/arm9/FUN_02041a20.c
// Selects the rare-block spawn-set suffix ("r") or delegates to quest/floor suffix selection.

#include <psz_scene.h>

extern AreaManagerState *g_AreaManager;
extern const char g_SetSuffixRare[];

void SceneLandManager_SelectSetSuffix(SceneLandManager *mgr, char *out_suffix) {
    AreaManagerState *area_mgr = g_AreaManager;
    if (AreaState_IsRareRoom(area_mgr, area_mgr->curr_block_idx))
        crt_strncpy(out_suffix, g_SetSuffixRare, SCENE_SUFFIX_BUF_SIZE);
    else
        SceneLandManager_FormatFloorTag(out_suffix);
}
