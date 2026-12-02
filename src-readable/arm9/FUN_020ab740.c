// FUN_020ab740 - readable. matched: src/arm9/FUN_020ab740.c
/* Copy a three-word position vector into holder->offset_pos. */
#include <psz_shop_ui.h>

void ActorTransform_SetOffsetPos(ActorTransformHolder *holder, const ShopTripleU32 *src_pos)
{
    holder->offset_pos = *src_pos;
}
