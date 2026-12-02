// FUN_020ae76c - readable. matched: src/arm9/FUN_020ae76c.c
/* Construct a shop camera object, zero its state fields, and initialize its target position to zero. */
#include <psz_ui_v3.h>

ShopCameraObj *ShopCameraObj_Ctor(ShopCameraObj *cam)
{
    ShopCameraBase_Ctor(cam);
    cam->vtable = g_ShopCameraVtable;
    cam->_unka8 = 0;
    cam->_unkac = 0;
    cam->_unkb0 = 0;
    cam->_unkb4 = 0;
    cam->target_pos = g_ZeroVecFx32;
    cam->yaw = 0;
    return cam;
}
