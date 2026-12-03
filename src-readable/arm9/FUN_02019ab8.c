// FUN_02019ab8 - readable. matched: src/arm9/FUN_02019ab8.c
/* Blend active NNS_G3d joint animations for a node index using normalized weights and orthonormalized rotation. */
#include "psz_arm9_final_a.h"

int FaG3d_BlendJntAnm(FaG3dJntAnmResult *out_res, FaG3dAnmObj *anm_list, u32 node_idx)
{
    FaG3dJntAnmResult sample;
    int saved_row0[3];
    int saved_row2[3];

    if (!anm_list)
        return 0;
    if (!anm_list->next) {
        if (node_idx < anm_list->num_map_data) {
            u16 map_entry = anm_list->map_data[node_idx];
            if ((map_entry & 0x300) == 0x100) {
                if (!anm_list->calc_jnt)
                    return 0;
                anm_list->calc_jnt(out_res, anm_list, map_entry & 0xff);
                return 1;
            }
            return 0;
        }
        return 0;
    }

    FaG3dAnmObj *cur, *last_hit;
    int total_weight = 0;
    int hit_count = 0;
    int iter_idx = 0;
    cur = anm_list;

    do {
        if (node_idx < cur->num_map_data && (cur->map_data[node_idx] & 0x300) == 0x100) {
            int ratio = cur->ratio;
            if (ratio > 0x1000)
                total_weight += 0x1000;
            else if (ratio > 0)
                total_weight += ratio;
            last_hit = cur;
            hit_count += 1;
        }
        cur = cur->next;
    } while (cur);

    if (!total_weight)
        return 0;
    if (hit_count == 1) {
        void (*calc_fn)(void *, FaG3dAnmObj *, u32) = last_hit->calc_jnt;
        u16 map_entry = last_hit->map_data[node_idx];
        if (!calc_fn)
            return 0;
        calc_fn(out_res, last_hit, map_entry & 0xff);
        return 1;
    }

    FaMi_CpuFillFast(0, out_res, sizeof(FaG3dJntAnmResult));
    out_res->flag = ~0u;
    do {
        if (node_idx < anm_list->num_map_data) {
            u16 map_entry = anm_list->map_data[node_idx];
            if ((map_entry & 0x300) == 0x100 && anm_list->ratio > 0 && anm_list->calc_jnt) {
                anm_list->calc_jnt(&sample, anm_list, map_entry & 0xff);
                if (!iter_idx) {
                    MI_CpuCopy32(&sample.rot[0], saved_row0, 12);
                    MI_CpuCopy32(&sample.rot[6], saved_row2, 12);
                }
                int weight = (total_weight == 0x1000) ? anm_list->ratio : FX_Div(anm_list->ratio, total_weight);
                FaG3d_AccumJntScale(out_res->scale, sample.scale, weight, sample.flag & 1);
                FaG3d_AccumJntScale(out_res->scale_ex0, sample.scale_ex0, weight, sample.flag & 8);
                FaG3d_AccumJntScale(out_res->scale_ex1, sample.scale_ex1, weight, sample.flag & 0x10);
                if (!(sample.flag & 4)) {
                    out_res->trans[0] += FA_INT((FA_S64(weight) * sample.trans[0]) >> 12);
                    out_res->trans[1] += FA_INT((FA_S64(weight) * sample.trans[1]) >> 12);
                    out_res->trans[2] += FA_INT((FA_S64(weight) * sample.trans[2]) >> 12);
                }
                if (!(sample.flag & 2)) {
                    out_res->rot[0] += (weight * sample.rot[0]) >> 12;
                    out_res->rot[1] += (weight * sample.rot[1]) >> 12;
                    out_res->rot[2] += (weight * sample.rot[2]) >> 12;
                    out_res->rot[3] += (weight * sample.rot[3]) >> 12;
                    out_res->rot[4] += (weight * sample.rot[4]) >> 12;
                    out_res->rot[5] += (weight * sample.rot[5]) >> 12;
                } else {
                    out_res->rot[0] += weight;
                    out_res->rot[4] += weight;
                }
                out_res->flag &= sample.flag;
            }
        }
        anm_list = anm_list->next;
        iter_idx += 1;
    } while (anm_list);

    VEC_CrossProduct(FA_CVEC3_PTR(&out_res->rot[0]), FA_CVEC3_PTR(&out_res->rot[3]), FA_VEC3_PTR(&out_res->rot[6]));
    if (!out_res->rot[0] && !out_res->rot[1] && !out_res->rot[2])
        MI_CpuCopy32(saved_row0, &out_res->rot[0], 12);
    else
        VEC_Normalize(FA_CVEC3_PTR(&out_res->rot[0]), FA_VEC3_PTR(&out_res->rot[0]));
    if (!out_res->rot[6] && !out_res->rot[7] && !out_res->rot[8])
        MI_CpuCopy32(saved_row2, &out_res->rot[6], 12);
    else
        VEC_Normalize(FA_CVEC3_PTR(&out_res->rot[6]), FA_VEC3_PTR(&out_res->rot[6]));
    VEC_CrossProduct(FA_CVEC3_PTR(&out_res->rot[6]), FA_CVEC3_PTR(&out_res->rot[0]), FA_VEC3_PTR(&out_res->rot[3]));
    return 1;
}
