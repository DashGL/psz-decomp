// FUN_02041b80 - readable. matched: src/arm9/FUN_02041b80.c
// Formats the NitroFS directory path "set/%c%c/%c/%c%c%c" from a room code string.

#include <psz_scene.h>

extern const char g_SetDirFmt[];

int SceneLand_FormatSetDir(char *out_dir, const s8 *room_name) {
    return crt_snprintf(out_dir, SCENE_PREFIX_BUF_SIZE, g_SetDirFmt, room_name[1], room_name[2], room_name[3], room_name[5], room_name[6], room_name[7]);
}
