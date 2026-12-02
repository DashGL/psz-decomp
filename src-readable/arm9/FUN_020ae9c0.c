// FUN_020ae9c0 - readable. matched: src/arm9/FUN_020ae9c0.c
/* Store the 16-bit orientation angle on a ShopActorObj. */
#include <psz_shop_ui.h>

void ShopActor_SetAngle(ShopActorObj *actor, u32 angle_val)
{
    actor->angle = angle_val;
}
