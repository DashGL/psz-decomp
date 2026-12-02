// FUN_02041a50 - readable. matched: src/arm9/FUN_02041a50.c
// Formats the spawn-set suffix for story ("s"), event demo ("d"), or field floor ("f1".."f9").

#include <psz_scene.h>

extern QuestModeState g_QuestModeState;
extern const char g_SetSuffixStory[];
extern const char g_SetSuffixEventDemo[];
extern const char g_SetSuffixFloorLow[];
extern const char g_SetSuffixFloorHigh[];
extern const char g_SetSuffixFloorFmt[];
extern const char g_SetSuffixFloorDefault[];

void SceneLandManager_FormatFloorTag(char *out_suffix) {
    int mode = g_QuestModeState.mode;
    QuestProgressRecord *progress;
    int floor;

    if (mode == 1) {
        crt_strncpy(out_suffix, g_SetSuffixStory, SCENE_SUFFIX_BUF_SIZE);
        return;
    }
    if (mode == 0) {
        crt_strncpy(out_suffix, g_SetSuffixEventDemo, SCENE_SUFFIX_BUF_SIZE);
        return;
    }
    progress = QuestManager_GetProgress(QuestManager_GetInstance());
    if (progress) {
        floor = progress->floor_number;
        if (floor < SCENE_FLOOR_MIN) {
            crt_strncpy(out_suffix, g_SetSuffixFloorLow, SCENE_SUFFIX_BUF_SIZE);
            return;
        }
        if (floor > SCENE_FLOOR_MAX) {
            crt_strncpy(out_suffix, g_SetSuffixFloorHigh, SCENE_SUFFIX_BUF_SIZE);
            return;
        }
        crt_snprintf(out_suffix, SCENE_SUFFIX_BUF_SIZE, g_SetSuffixFloorFmt, floor);
        return;
    }
    crt_strncpy(out_suffix, g_SetSuffixFloorDefault, SCENE_SUFFIX_BUF_SIZE);
}
