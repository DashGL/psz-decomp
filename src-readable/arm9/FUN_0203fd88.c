// FUN_0203fd88 - readable. matched: src/arm9/FUN_0203fd88.c
/* Initialize all 7 3D resource handle slots in a set to RES_HANDLE_INVALID (0xffff). */
#include <psz_enemy.h>

u16 *ResourceHandleSet_Init(u16 *handles)
{
    int i;

    handles[0] = RES_HANDLE_INVALID;
    handles[1] = RES_HANDLE_INVALID;
    for (i = 0; i < 5; i++)
        handles[i + 2] = RES_HANDLE_INVALID;
    return handles;
}
