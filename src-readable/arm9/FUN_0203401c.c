// FUN_0203401c - readable. matched: src/arm9/FUN_0203401c.c
/* Walk the global Camera3D list and synchronize any camera whose mode has changed. */
#include <psz_resmgr.h>

extern Camera3DRegistry g_Camera3DStateAlias;

void Camera3D_SyncAllModes(void)
{
    Camera3DNode *cur = g_Camera3DStateAlias.head;

    while (cur) {
        if (cur->curr_mode != cur->prev_mode)
            Camera3D_SyncNodeMode(cur);
        cur = cur->next;
    }
}
