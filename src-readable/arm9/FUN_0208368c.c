// FUN_0208368c - readable. matched: src/arm9/FUN_0208368c.c
/* Destroy the embedded shop-camera child sub-object and base shop camera, returning self. */
#include <psz_gameplay_v2.h>

ShopCamSubObj *ShopCamSubObj_Dtor(ShopCamSubObj *cam_obj)
{
    Gp2_ShopCamChildDtor(cam_obj->child_obj);
    Gp2_ShopCamBaseDtor(cam_obj);
    return cam_obj;
}
