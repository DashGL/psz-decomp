// FUN_02033e98 - readable. matched: src/arm9/FUN_02033e98.c
/* Walk the global Camera3D linked list and invoke the per-camera update routine. */
#include <psz_resmgr.h>

extern Camera3DRegistry g_Camera3DStateAlias;

void Camera3D_UpdateAll(void)
{
    Camera3DNode *cur = g_Camera3DStateAlias.head;

    while (cur) {
        Camera3D_UpdateNode(cur);
        cur = cur->next;
    }
}
