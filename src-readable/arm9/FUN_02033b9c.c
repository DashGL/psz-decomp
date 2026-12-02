// FUN_02033b9c - readable. matched: src/arm9/FUN_02033b9c.c
/* Allocate and construct a 476-byte Camera3DNode, assign its ID, and link it. */
#include <psz_resmgr.h>

extern Camera3DRegistry g_Camera3DState;

Camera3DNode *Camera3D_Create(void *init_arg)
{
    Camera3DNode *cam = psz_new(CAMERA3D_OBJ_BYTES);

    if (cam)
        cam = Camera3D_Ctor(cam, init_arg);
    if (!cam)
        return 0;
    ++g_Camera3DState.next_id;
    cam->camera_id = g_Camera3DState.next_id;
    if (!g_Camera3DState.head)
        g_Camera3DState.head = cam;
    else
        Camera3D_AppendNode(g_Camera3DState.head, cam);
    return cam;
}
