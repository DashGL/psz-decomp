// FUN_020ae7c0 - readable. matched: src/arm9/FUN_020ae7c0.c
/* Deleting destructor thunk for a shop actor object. */
#include <psz_shop_ui.h>

void *ShopActor_Delete(void *actor)
{
    ShopActorBase_Dtor(actor);
    psz_delete(actor);
    return actor;
}
