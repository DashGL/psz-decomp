// FUN_020a9604 - readable. matched: src/arm9/FUN_020a9604.c
/* Build and deliver a primary item grant (mode 0 if enabled, mode 1 otherwise) to the active player. */
#include <psz_hud_sys.h>

void ActivePlayer_GrantPrimaryItem(int use_primary)
{
    ActivePlayerActor *actor = g_ActivePlayer;

    if (actor) {
        void *owner = actor->item_owner;
        ActorItemDesc delivered;
        ActorItemDesc built;
        int grant_mode = PLAYER_GRANT_PRIMARY_ON;
        if (!use_primary)
            grant_mode = PLAYER_GRANT_PRIMARY_OFF;
        ItemDesc_BuildGrant(&built, grant_mode, 1);
        delivered = built;
        ItemOwner_DeliverGrant(owner, &delivered);
    }
}
