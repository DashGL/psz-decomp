// FUN_020aad1c - readable. matched: src/arm9/FUN_020aad1c.c
/* Return actor->power_override when overridden, otherwise query fallback base_block. */
#include <psz_shop_ui.h>

#ifdef __cplusplus
extern "C" {
#endif

int ActorStat_GetPowerOrFallback(ActorStatObj *actor)
{
    if (ShopUi_HasBitInt(actor->flags, ACTOR_FLAG_POWER_OVERRIDE))
        return actor->power_override;
    return ActorStat_QueryFallback(actor->base_block);
}

#ifdef __cplusplus
}
#endif
