// FUN_020836a0 - readable. matched: src/arm9/FUN_020836a0.c
/* Destroy the embedded shop-camera child sub-object and base shop camera, delete self, and return. */
#include <psz_gameplay_v2.h>

ShopCamSubObj *ShopCamSubObj_Delete(ShopCamSubObj *cam_obj)
{
    Gp2_ShopCamChildDtor(cam_obj->child_obj);
    Gp2_ShopCamBaseDtor(cam_obj);
    psz_delete(cam_obj);
    return cam_obj;
}
