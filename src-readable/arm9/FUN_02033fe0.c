// FUN_02033fe0 - readable. matched: src/arm9/FUN_02033fe0.c
/* Recursively append a Camera3DNode to the tail of the intrusive singly-linked list. */
#include <psz_resmgr.h>

void Camera3D_AppendNode(Camera3DNode *cur, Camera3DNode *tail_node)
{
    Camera3DNode *next_cam = cur->next;

    if (!next_cam) {
        cur->next = tail_node;
        return;
    }
    Camera3D_AppendNode(next_cam, tail_node);
}
