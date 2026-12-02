// FUN_020416dc - readable. matched: src/arm9/FUN_020416dc.c
// Loads the room's scene/%c%c/%c/%s.narc archive and matching .nsbtx texture file.

#include <psz_scene.h>

extern const char g_SceneNarcFmt[];
extern const char g_SceneTexFmt[];

void SceneLandManager_LoadLandFiles(SceneLandManager *mgr, const AreaKey *area_key) {
    char room_name[SCENE_NAME_BUF_SIZE];
    char dir_prefix[SCENE_PREFIX_BUF_SIZE];
    char path[SCENE_PATH_BUF_SIZE];

    if (mgr->land_narc && AreaKey_FormatRoomName(area_key, room_name)) {
        SceneLand_FormatSceneDir(dir_prefix, (const s8 *)room_name);
        crt_snprintf(path, SCENE_PATH_BUF_SIZE, g_SceneNarcFmt, dir_prefix, room_name);
        NARC_LoadSync(mgr->land_narc, path, 0);
        crt_snprintf(path, SCENE_PATH_BUF_SIZE, g_SceneTexFmt, dir_prefix, room_name);
        SceneLand_LoadTexture(path, &mgr->land_tex_buf, &mgr->land_tex_id);
    }
}
