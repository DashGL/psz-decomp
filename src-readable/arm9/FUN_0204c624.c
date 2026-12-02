// FUN_0204c624 - readable. matched: src/arm9/FUN_0204c624.c
/* Copy the active slicer combo trail tip position, or a zeroed vector if no slicer trail is active. */
#include <psz_stage_v4.h>

void WeaponActor_GetSlicerTrailPos(VecFx32 *out_pos, WeaponActorNodeV4 *actor)
{
    VecFx32 result_pos;
    BattleItemKey4V4 key;
    STAGE_V4_ZERO_BYTES(&result_pos, sizeof(VecFx32));
    key = actor->item_key;
    if (CombatItem_IsSubCategory(key.bytes, PLAYER_ITEM_SUB_SLICER)) {
        ComboTrailPosV4 *trail = actor->combo_trail;
        if (trail) {
            VecFx32 tip = trail->tip_pos;
            VecFx32_AssignV4(&result_pos, &tip);
        }
    }
    *out_pos = result_pos;
}
