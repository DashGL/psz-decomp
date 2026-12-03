// FUN_0201a110 - readable. matched: src/arm9/FUN_0201a110.c
/* Populate SBC animation existence hint bits across a linked list of G3D animation objects. */
#include <psz_sdk_arm_v2.h>
#pragma opt_strength_reduction off

void NNSi_G3dSbcUpdateHintVec(u32 *hint_bits, NnsV2G3dAnmObj *anm_cur)
{
    s32 map_idx;

    while (anm_cur) {
        for (map_idx = 0; map_idx < anm_cur->num_map_data; map_idx++) {
            if (anm_cur->map_data[map_idx] & NNS_G3D_ANM_MAP_EXIST_BIT)
                hint_bits[map_idx >> 5] |= 1u << (map_idx & 31);
        }
        anm_cur = anm_cur->next;
    }
}
