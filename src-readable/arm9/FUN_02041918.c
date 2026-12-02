// FUN_02041918 - readable. matched: src/arm9/FUN_02041918.c
// Resolves the room's spawn-set suffix (cm/c/d/r/s/f1..f9) and loads set/%c%c/%c/%c%c%c/%s_%s.rel.

#include <psz_scene.h>

extern char g_GameConfig[];
extern const char g_SetSuffixCityMulti[];
extern const char g_SetSuffixCitySolo[];
extern const char g_SetSuffixDemo[];
extern const char g_SetRelFmt[];

void SceneLandManager_LoadSpawnSet(SceneLandManager *mgr, const AreaKey *area_key) {
    AreaKey norm_key;
    char room_name[SCENE_NAME_BUF_SIZE];
    char dir_prefix[SCENE_PREFIX_BUF_SIZE];
    char path[SCENE_PATH_BUF_SIZE];
    s32 demo_mode;
    char suffix[SCENE_SUFFIX_BUF_SIZE];
    u32 city_variant;
    int replaced;

    AreaKey_Copy(&norm_key, area_key);
    replaced = 0;
    demo_mode = -1;
    if (AreaKey_GetDemoCutscene(&norm_key, &demo_mode)) {
        switch (demo_mode) {
        case 0:
            AreaKey_Init(&norm_key, 0, 0, 4, 4, 1);
            replaced = 1;
            break;
        case 4:
            AreaKey_Init(&norm_key, 0, 0, 4, 4, 6);
            replaced = 1;
            break;
        }
    }
    if (AreaKey_FormatRoomName(&norm_key, room_name)) {
        city_variant = ~0u;
        if (AreaKey_GetCityVariant(&norm_key, &city_variant)) {
            if (GameConfig_IsMultiplayer(g_GameConfig) && city_variant <= 1)
                crt_strncpy(suffix, g_SetSuffixCityMulti, SCENE_SUFFIX_BUF_SIZE);
            else
                crt_strncpy(suffix, g_SetSuffixCitySolo, SCENE_SUFFIX_BUF_SIZE);
        } else if (replaced)
            crt_strncpy(suffix, g_SetSuffixDemo, SCENE_SUFFIX_BUF_SIZE);
        else
            SceneLandManager_SelectSetSuffix(mgr, suffix);
        SceneLand_FormatSetDir(dir_prefix, (const s8 *)room_name);
        crt_snprintf(path, SCENE_PATH_BUF_SIZE, g_SetRelFmt, dir_prefix, room_name, suffix);
        SceneLandManager_LoadSetRel(mgr, path);
    }
}
