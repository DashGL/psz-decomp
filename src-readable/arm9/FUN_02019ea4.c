// FUN_02019ea4 - readable. matched: src/arm9/FUN_02019ea4.c
/* Evaluate and OR all active visibility animation objects for a node ID along an animation list. */
#include <psz_sdk_arm_v2.h>

s32 NNS_G3dBlendVis(u32 *vis_result, NnsV2G3dVisAnmObj *anm_cur, u32 node_id)
{
    u32 sample_vis;
    s32 applied = 0;

    *vis_result = 0;
    do {
        if (node_id < anm_cur->num_map_data) {
            u16 map_entry = anm_cur->map_data[node_id];
            if ((map_entry & NNS_G3D_ANM_MAP_MASK) == NNS_G3D_ANM_MAP_EXIST_BIT && anm_cur->func_anm) {
                anm_cur->func_anm(&sample_vis, NNS_V2_PTR(anm_cur), map_entry & NNS_G3D_ANM_MAP_INDEX_MASK);
                *vis_result |= sample_vis;
                applied = 1;
            }
        }
        anm_cur = anm_cur->next;
    } while (anm_cur);
    return applied;
}
