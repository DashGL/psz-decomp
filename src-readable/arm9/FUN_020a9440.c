// FUN_020a9440 - readable. matched: src/arm9/FUN_020a9440.c
/* Snapshot the active player's 36-byte equipment state and return 1 if a match is found. */
#include <psz_hud_sys.h>

int PlayerCond_CheckEquipMatch(void *cond_ctx)
{
    ActivePlayerActor *actor = g_ActivePlayer;
    int matched = 0;

    if (actor) {
        ActorEquipSnapshot *src_snap = &actor->equip_snap;
        ActorEquipSnapshot local_snap;
        local_snap.header_id = src_snap->header_id;
        local_snap.slot_a = src_snap->slot_a;
        local_snap.slot_b = src_snap->slot_b;
        if (EquipSnap_FindMatch(&local_snap) != -1)
            matched = 1;
    }
    return matched;
}
