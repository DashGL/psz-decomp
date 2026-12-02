// FUN_020ae9c8 - readable. matched: src/arm9/FUN_020ae9c8.c
/* Copy a three-word position vector into a ShopActorObj. */
#include <psz_shop_ui.h>

void ShopActor_SetPosition(ShopActorObj *actor, const ShopTripleU32 *src_pos)
{
    actor->position = *src_pos;
}
