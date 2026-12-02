// FUN_02041b58 - readable. matched: src/arm9/FUN_02041b58.c
// Formats the NitroFS directory path "scene/%c%c/%c" from a room code string (e.g. "s01a_ib1").

#include <psz_scene.h>

extern const char g_SceneDirFmt[];

int SceneLand_FormatSceneDir(char *out_dir, const s8 *room_name) {
    return crt_snprintf(out_dir, SCENE_PREFIX_BUF_SIZE, g_SceneDirFmt, room_name[1], room_name[2], room_name[3]);
}
