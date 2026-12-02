// FUN_020a9644 - readable. matched: src/arm9/FUN_020a9644.c
/* Build and deliver a secondary item grant (mode 3 if enabled, mode 4 otherwise) to the active player. */
#include <psz_hud_sys.h>

void ActivePlayer_GrantSecondaryItem(int use_primary)
{
    ActivePlayerActor *actor = g_ActivePlayer;

    if (actor) {
        void *owner = actor->item_owner;
        ActorItemDesc delivered;
        ActorItemDesc built;
        int grant_mode = PLAYER_GRANT_SECONDARY_ON;
        if (!use_primary)
            grant_mode = PLAYER_GRANT_SECONDARY_OFF;
        ItemDesc_BuildGrant(&built, grant_mode, 1);
        delivered = built;
        ItemOwner_DeliverGrant(owner, &delivered);
    }
}
