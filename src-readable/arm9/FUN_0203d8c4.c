// FUN_0203d8c4 - readable. matched: src/arm9/FUN_0203d8c4.c
/* Clear combo pending flag, attach weapon-part trail hooks for eligible weapon categories, and restore facing yaw. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_SetupComboAHitboxes(G9PlayerComboActorU32 *actor)
{
    s32 weapon_cat;
    u32 part_idx;
    G9WeaponPartTable *parts;
    if (actor) {
        weapon_cat = actor->weapon_category;
        parts = G9_AS_PART_TABLE(G9Player_GetWeaponPartData(actor, actor->weapon_slot));
        actor->combo_pending = 0;
        if (parts) {
            u32 in_ranged_band = (weapon_cat >= G9_WEAPON_CAT_RANGE_MIN && weapon_cat <= G9_WEAPON_CAT_RANGE_MAX);
            if (!in_ranged_band || weapon_cat == G9_WEAPON_CAT_SPECIAL) {
                for (part_idx = 0; part_idx < G9_WEAPON_PART_SLOTS; part_idx++)
                    if (parts->part_ids[part_idx] != G9_WEAPON_PART_NONE)
                        G9Player_AttachPartHook(actor, part_idx, G9_AS_VOID_PTR(G9WeaponTrail_DefaultHook));
            }
        }
        if (!actor->IsAutoAimDisabled())
            actor->facing_yaw = actor->prev_facing_yaw;
    }
}

#ifdef __cplusplus
}
#endif
