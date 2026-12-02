// FUN_020b44a0 - readable. matched: src/arm9/FUN_020b44a0.c
/* Copy a world pickup's item descriptor, resolve its model ID from the global table, and spawn its visual. */
#include <psz_ui_v6.h>

void WorldPickupObj_SpawnVisual(WorldPickupObj *pickup, void *item_desc, VecFx32 *spawn_pos, s32 category)
{
    StageFxSpawnDesc fx_desc;
    void *model_table;

    UiV6_PickupCopyItemDesc(pickup->item_desc, item_desc);
    pickup->category = category;
    UiV6_StageFxDescInit(&fx_desc);
    fx_desc.pos = *spawn_pos;
    model_table = g_WorldPickupModelTable;
    if (model_table)
        fx_desc.model_id = UiV6_PickupResolveModelId(model_table, item_desc);
    else
        fx_desc.model_id = STAGE_HANDLE_INVALID;
    pickup->visual = UiV6_StageFxSpawnFromDesc(&fx_desc, 0, 0);
}
