// FUN_0203ae04 - readable. matched: src/arm9/FUN_0203ae04.c
// Queries the active ground-zone ID and applies it to the player actor.

#include <psz_player.h>

extern void *g_GroundZoneMgr;

void PlayerActor_InitGroundZone(PlayerActor *actor) {
    void *ground_mgr = g_GroundZoneMgr;
    if (ground_mgr) {
        actor->ground_zone_id = GroundZone_QueryCurrent(ground_mgr);
        PlayerActor_SetGroundZone(actor, actor->ground_zone_id);
    }
}
