// FUN_02033ff4 - readable. matched: src/arm9/FUN_02033ff4.c
/* Recursively unlink a target Camera3DNode from the intrusive singly-linked list. */
#include <psz_resmgr.h>

void Camera3D_UnlinkNode(Camera3DNode *cur, Camera3DNode *victim)
{
    Camera3DNode *next_cam = cur->next;

    if (next_cam) {
        if (next_cam == victim) {
            cur->next = victim->next;
            return;
        }
        Camera3D_UnlinkNode(next_cam, victim);
    }
}
