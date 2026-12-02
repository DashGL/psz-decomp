// FUN_0203efe0 - readable. matched: src/arm9/FUN_0203efe0.c
// Starts an async load of a Photon Blast archive (pb_centaur/bird/dragon/rabbit.narc) for a player slot.

#include <psz_player.h>

extern const char *g_PlayerPBMountNames[];
extern const char *g_PlayerPBNarcPaths[];
extern void *g_PlayerAnimWorkBufs[];

void PlayerManager_LoadPhotonBlast(PlayerManager *mgr, int slot, int pb_kind) {
    NARCArchive *arc;
    int kind_idx;
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT && pb_kind >= PLAYER_PB_KIND_MIN && pb_kind < PLAYER_PB_KIND_LIMIT) {
        kind_idx = pb_kind - PLAYER_PB_KIND_MIN;
        PlayerManager_UnloadPhotonBlast(mgr, slot);
        arc = psz_new(sizeof(*arc));
        if (arc)
            arc = NARC_Ctor(arc, g_PlayerPBMountNames[slot], 0);
        mgr->pb_narc_slots[slot] = arc;
        if (NARC_GetFileSizeByName(mgr->pb_narc_slots[slot], g_PlayerPBNarcPaths[kind_idx]) <= PLAYER_PB_MAX_BYTES)
            NARC_LoadAsync(mgr->pb_narc_slots[slot], g_PlayerPBNarcPaths[kind_idx], g_PlayerAnimWorkBufs[slot]);
        mgr->pb_kinds[slot] = pb_kind;
        mgr->slot_pb_loaded[slot] = 0;
        mgr->anim_loading_flag = 1;
    }
}
