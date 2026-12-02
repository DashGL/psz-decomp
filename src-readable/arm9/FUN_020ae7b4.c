// FUN_020ae7b4 - readable. matched: src/arm9/FUN_020ae7b4.c
/* Non-deleting destructor thunk for a shop actor object. */
#include <psz_shop_ui.h>

void *ShopActor_Dtor(void *actor)
{
    ShopActorBase_Dtor(actor);
    return actor;
}
