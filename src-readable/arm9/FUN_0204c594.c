// FUN_0204c594 - readable. matched: src/arm9/FUN_0204c594.c
/* Release the combo trail and clear model pre-draw callbacks when a weapon actor holds a slicer. */
#include <psz_stage_v4.h>

void WeaponActor_ClearSlicerTrail(WeaponActorNodeV4 *actor)
{
    BattleItemKey4V4 key = actor->item_key;
    if (CombatItem_IsSubCategory(key.bytes, PLAYER_ITEM_SUB_SLICER)) {
        if (actor->combo_trail) {
            ComboTrail_VirtualDelete(actor->combo_trail);
            actor->combo_trail = 0;
        }
        if (actor->model_obj) {
            SceneRenderObj_SetPreDrawCbV4(actor->model_obj, 0);
            SceneRenderObj_SetPreDrawArgV4(actor->model_obj, 0);
        }
    }
}
