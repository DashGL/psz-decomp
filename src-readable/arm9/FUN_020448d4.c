// FUN_020448d4 - readable. matched: src/arm9/FUN_020448d4.c
/* Enable or disable the live collision handle unless the box is locked disabled. */
#include <psz_model3d.h>

#ifdef __cplusplus
extern "C" {
#endif

void ColliderBox_SetActive(ColliderShape *box, s32 enable)
{
    s32 col_handle = box->handle;
    s32 locked = PSZ_M3D_BOOL_INT(box->flags & COLLIDER_SHAPE_FLAG_DISABLED);

    if (!locked && enable)
        ColliderMgr_EnableHandle(ColliderMgr_GetInstance(), col_handle);
    else
        ColliderMgr_DisableHandle(ColliderMgr_GetInstance(), col_handle);
}

#ifdef __cplusplus
}
#endif
