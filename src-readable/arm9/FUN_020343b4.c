// FUN_020343b4 - readable. matched: src/arm9/FUN_020343b4.c
/* Apply fog registers and draw all 13 render node buckets of a layer and its linked sibling layers. */
#include <psz_stage_v4.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageRenderLayer_DrawRecursive(StageRenderLayerV4 *layer)
{
    s32 bucket_idx;
    StageRenderNodeV4 *node;
    GxRender_BeginLayerV4();
    GxRender_SetupProjectionV4();
    StageFog_ApplyHardwareRegsV4(layer, 1);
    if (layer->flags & STAGE_RENDER_FLAG_VISIBLE) {
        for (bucket_idx = 0; bucket_idx < STAGE_RENDER_LAYER_BUCKETS; bucket_idx++) {
            node = layer->buckets[bucket_idx];
            while (node) {
                node->OnDraw();
                node = node->next;
            }
        }
    }
    if (layer->next_layer)
        StageRenderLayer_DrawRecursive(layer->next_layer);
}

#ifdef __cplusplus
}
#endif
