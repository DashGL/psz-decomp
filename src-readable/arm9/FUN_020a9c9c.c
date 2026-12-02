// FUN_020a9c9c - readable. matched: src/arm9/FUN_020a9c9c.c
/* Send cleanup notification, reset player state, release active effects, and tear down the actor. */
#include <psz_hud_sys.h>

void ActivePlayer_Teardown(ActivePlayerActor *actor, const s16 *notify_code)
{
    int slot_idx;

    ActivePlayer_SendCleanupNotify(actor->notify_buf, actor->item_owner, *notify_code, 0, 4);
    ActivePlayer_ResetSubBlock(&actor->equip_snap);
    PlayRecord_OnPlayerTeardown();
    for (slot_idx = 0; slot_idx < PLAYER_EFFECT_SLOT_COUNT; slot_idx++) {
        if (actor->effects[slot_idx]) {
            ActivePlayer_ReleaseEffect(actor->effects[slot_idx]);
            actor->effects[slot_idx] = 0;
        }
    }
    ActivePlayer_FinishTeardown(actor);
}
