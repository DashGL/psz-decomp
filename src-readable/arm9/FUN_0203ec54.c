// FUN_0203ec54 - readable. matched: src/arm9/FUN_0203ec54.c
// Starts an async load of a weapon/PA animation NARC (or sync city anim NARC) for a player slot.

#include <psz_player.h>

extern void *g_AreaManager;
extern const char *g_PlayerAnimMountNames[];
extern void *g_PlayerAnimWorkBufs[];
extern const char *g_PlayerShortCityPaths[];
extern const char *g_PlayerCityAnimPaths[];

void PlayerManager_LoadAnimAsync(PlayerManager *mgr, PlayerAppearance *app, int slot, int anim_set) {
    u32 area_desc[5];
    NARCArchive *arc;
    const char *path;

    if (slot < 0 || slot >= PLAYER_SLOT_COUNT || anim_set < 0 || anim_set >= PLAYER_ANIM_SET_LIMIT)
        return;
    AreaState_GetCurrent(area_desc, g_AreaManager);
    if (AreaState_IsCity(area_desc, 0) && GameStateManager_GetInstance()->curr_state == 1 && anim_set < PLAYER_WEAPON_PA_COUNT)
        anim_set = app->gender == 0 ? PLAYER_WEAPON_PA_COUNT : PLAYER_WEAPON_PA_COUNT + 1;
    PlayerManager_UnloadAnimSlot(mgr, slot);
    arc = psz_new(sizeof(*arc));
    if (arc)
        arc = NARC_Ctor(arc, g_PlayerAnimMountNames[slot], 0);
    mgr->anim_narc_slots[slot] = arc;
    if (anim_set < PLAYER_WEAPON_PA_COUNT) {
        path = PlayerManager_FormatWeaponPAPath(mgr, app, anim_set);
        if (NARC_GetFileSizeByName(mgr->anim_narc_slots[slot], path) <= PLAYER_ANIM_MAX_BYTES)
            NARC_LoadAsync(mgr->anim_narc_slots[slot], path, g_PlayerAnimWorkBufs[slot]);
    } else {
        int city_idx = anim_set - PLAYER_WEAPON_PA_COUNT;
        if (app->body_type == 2 && app->race_body_flag == 0)
            NARC_LoadSync(mgr->anim_narc_slots[slot], g_PlayerShortCityPaths[city_idx], g_PlayerAnimWorkBufs[slot]);
        else
            NARC_LoadSync(mgr->anim_narc_slots[slot], g_PlayerCityAnimPaths[city_idx], g_PlayerAnimWorkBufs[slot]);
    }
    mgr->slot_anim_loaded[slot] = 0;
    mgr->anim_loading_flag = 1;
}
