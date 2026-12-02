// FUN_020aa4b4 - readable. matched: src/arm9/FUN_020aa4b4.c
/* Return pointer to actor->bonus_block when the bonus block flag is active, else NULL. */
#include <psz_shop_ui.h>

void *ActorStat_GetBonusBlock(ActorStatObj *actor)
{
    if (ShopUi_HasFlagEnum(actor->flags, ACTOR_FLAG_BONUS_BLOCK))
        return &actor->bonus_block;
    return 0;
}
