// FUN_02033be0 - readable. matched: src/arm9/FUN_02033be0.c
/* Unlink a Camera3DNode from the global registry and destroy it via vtable slot 1. */
#include <psz_resmgr.h>

#ifdef __cplusplus
extern "C" {
#endif

extern Camera3DRegistryCpp g_Camera3DState;

void Camera3D_Destroy(Camera3DCpp *cam)
{
    if (cam) {
        Camera3DRegistryCpp *reg = &g_Camera3DState;
        Camera3DCpp *first = reg->head;

        if (first == cam)
            reg->head = first->next;
        else
            Camera3D_UnlinkNode((Camera3DNode *)first, (Camera3DNode *)cam);
        if (cam)
            if (cam)
                cam->destroy();
    }
}

#ifdef __cplusplus
}
#endif
