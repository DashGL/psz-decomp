// FUN_02049468 - readable. matched: src/arm9/FUN_02049468.c
/* Map the active slot's photon element to aura kinds 0..5 and create, update, or destroy primary and offhand aura effects. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void WeaponAura_UpdateElements(G9AuraHostEffect *host, u32 slot_idx)
{
    s32 elem_kind = G9_AURA_ELEM_NONE;
    G9AuraChildFx *aura;
    G9AuraOwnerActor *owner;
    void *weapon;
    switch (G9PhotonMgr_GetSlotElement(G9_AS_U32(G9PhotonMgr_GetInstance()), slot_idx)) {
    case 5: case 6: case 19: case 20: case 23: case 24: elem_kind = 0; break;
    case 7: case 8: case 21: case 22: case 25: case 26: elem_kind = 1; break;
    case 9: case 10: elem_kind = 2; break;
    case 11: case 12: elem_kind = 3; break;
    case 13: case 14: elem_kind = 4; break;
    case 15: case 16: case 17: case 18: elem_kind = 5; break;
    }
    aura = host->primary_aura;
    if (aura) {
        if (elem_kind == G9_AURA_ELEM_NONE) {
            if (aura) {
                G9FxNode_Destroy(aura);
                host->primary_aura = 0;
            }
        } else {
            aura->reset_flag = 0;
            aura->elem_kind = elem_kind;
        }
    } else if (!host->disabled && elem_kind != G9_AURA_ELEM_NONE && G9_ENUM_BOOL(!(host->flags & G9_AURA_FLAG_SUPPRESS))) {
        VecFx32 spawn_pos = g_G9ZeroVec3;
        host->primary_aura = G9_AS_AURA_CHILD(G9AuraFx_CreateOnBone(host->owner_id, &spawn_pos, elem_kind, G9_AURA_BONE_PRIMARY));
    }
    aura = host->offhand_aura;
    if (aura) {
        if (elem_kind == G9_AURA_ELEM_NONE) {
            if (aura) {
                G9FxNode_Destroy(aura);
                host->offhand_aura = 0;
            }
        } else {
            aura->reset_flag = 0;
            aura->elem_kind = elem_kind;
        }
    } else if (!host->disabled && elem_kind != G9_AURA_ELEM_NONE && G9_ENUM_BOOL(!(host->flags & G9_AURA_FLAG_SUPPRESS))) {
        owner = G9_AS_AURA_OWNER(G9Actor_GetEntityById(G9_AS_U32(host->owner_id)));
        if (owner && host->allow_offhand) {
            weapon = owner->weapon_obj;
            if (weapon && G9WeaponObj_HasOffhand(weapon)) {
                VecFx32 spawn_pos = g_G9ZeroVec3;
                host->offhand_aura = G9_AS_AURA_CHILD(G9AuraFx_CreateOnBone(host->owner_id, &spawn_pos, elem_kind, G9_AURA_BONE_OFFHAND));
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
