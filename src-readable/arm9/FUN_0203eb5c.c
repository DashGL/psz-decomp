// FUN_0203eb5c - readable. matched: src/arm9/FUN_0203eb5c.c
// Synchronously loads and mounts a weapon/PA or city animation NARC for a player slot (0..3).

#include <psz_player.h>

extern void *g_AreaManager;
extern const char *g_PlayerAnimMountNames[];
extern void *g_PlayerAnimWorkBufs[];
extern const char *g_PlayerShortCityPaths[];
extern const char *g_PlayerCityAnimPaths[];

void PlayerManager_LoadAnimSync(PlayerManager *mgr, PlayerAppearance *app, int slot, int anim_set) {
    u32 area_desc[5];
    NARCArchive *arc;
    const char *path;

    if (slot < 0 || slot >= PLAYER_SLOT_COUNT || anim_set < 0 || anim_set >= PLAYER_ANIM_SET_LIMIT)
        return;
    AreaState_GetCurrent(area_desc, g_AreaManager);
    if (AreaState_IsCity(area_desc, 0) && anim_set < PLAYER_WEAPON_PA_COUNT)
        anim_set = app->gender == 0 ? PLAYER_WEAPON_PA_COUNT : PLAYER_WEAPON_PA_COUNT + 1;
    PlayerManager_UnloadAnimSlot(mgr, slot);
    arc = psz_new(sizeof(*arc));
    if (arc)
        arc = NARC_Ctor(arc, g_PlayerAnimMountNames[slot], 0);
    mgr->anim_narc_slots[slot] = arc;
    if (anim_set < PLAYER_WEAPON_PA_COUNT) {
        path = PlayerManager_FormatWeaponPAPath(mgr, app, anim_set);
        if (NARC_GetFileSizeByName(mgr->anim_narc_slots[slot], path) <= PLAYER_ANIM_MAX_BYTES)
            NARC_LoadSync(mgr->anim_narc_slots[slot], path, g_PlayerAnimWorkBufs[slot]);
    } else {
        int city_idx = anim_set - PLAYER_WEAPON_PA_COUNT;
        if (app->body_type == 2 && app->race_body_flag == 0)
            NARC_LoadSync(mgr->anim_narc_slots[slot], g_PlayerShortCityPaths[city_idx], g_PlayerAnimWorkBufs[slot]);
        else
            NARC_LoadSync(mgr->anim_narc_slots[slot], g_PlayerCityAnimPaths[city_idx], g_PlayerAnimWorkBufs[slot]);
    }
    PlayerManager_MountAnimAssets(mgr, slot);
}
