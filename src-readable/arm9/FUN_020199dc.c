// FUN_020199dc - readable. matched: src/arm9/FUN_020199dc.c
/* Evaluate every active material animation object for a material ID along a linked animation list. */
#include <psz_sdk_arm_v2.h>

s32 NNS_G3dBlendMat(void *mat_result, NnsV2G3dMatAnmObj *anm_cur, u32 mat_id)
{
    s32 applied = 0;

    if (!anm_cur)
        return 0;
    do {
        if (mat_id < anm_cur->num_map_data) {
            u16 map_entry = anm_cur->map_data[mat_id];
            if ((map_entry & NNS_G3D_ANM_MAP_MASK) == NNS_G3D_ANM_MAP_EXIST_BIT && anm_cur->func_anm) {
                anm_cur->func_anm(mat_result, NNS_V2_PTR(anm_cur), map_entry & NNS_G3D_ANM_MAP_INDEX_MASK);
                applied = 1;
            }
        }
        anm_cur = anm_cur->next;
    } while (anm_cur);
    return applied;
}
