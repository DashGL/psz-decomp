// FUN_0201b664 - readable. matched: src/arm9/FUN_0201b664.c
/* Execute the NNS_G3d SBC NODEMIX (weighted skinning envelope) command, caching and blending bone matrices. */
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdEvpMtx(FaG3dEvpRS *rs)
{
    struct {
        FaMtxFx43 m;
        FaMtxFx33 n;
    } blend_sum;
    FaG3dEvpMtx *evp_tbl = FA_EVP_MTX_PTR(rs->render_obj->res_mdl);
    u32 num_mtx = rs->cmd[2];
    u32 idx;
    s64 prev_weight = 0;
    u8 *entry_ptr = rs->cmd + 3;
    FaMtxFx44 *cached_m;
    FaMtxFx33 *cached_n;

    FaMi_CpuFillFast(0, &blend_sum, sizeof(blend_sum));
    FaG3d_GeFlushBuffer();

    FA_REG_MTX_MODE = 0;
    FA_REG_MTX_STORE = 1;
    FA_REG_MTX_IDENTITY = 0;
    FA_REG_MTX_MODE = 2;

    for (idx = 0; idx < num_mtx; idx++) {
        u32 node_idx = entry_ptr[1];
        s32 cache_off = FA_S16(node_idx) * FA_S16(sizeof(FaG3dEvpCache));
        u32 is_cached = rs->is_evp_mtx_cached[node_idx >> 5] & (1 << (node_idx & 31));
        cached_m = FA_EVP_CACHE_M_AT(cache_off);

        if (!is_cached) {
            rs->is_evp_mtx_cached[node_idx >> 5] |= (1 << (node_idx & 31));
            FA_REG_MTX_RESTORE = entry_ptr[0];
            FA_REG_MTX_MODE = 1;
            FaG3_MultMtx43(&evp_tbl[node_idx].inv_m);
        }

        if (idx) {
            blend_sum.n._00 += (prev_weight * cached_n->_00) >> 12;
            blend_sum.n._01 += (prev_weight * cached_n->_01) >> 12;
            blend_sum.n._02 += (prev_weight * cached_n->_02) >> 12;
            blend_sum.n._10 += (prev_weight * cached_n->_10) >> 12;
            blend_sum.n._11 += (prev_weight * cached_n->_11) >> 12;
            blend_sum.n._12 += (prev_weight * cached_n->_12) >> 12;
            blend_sum.n._20 += (prev_weight * cached_n->_20) >> 12;
            blend_sum.n._21 += (prev_weight * cached_n->_21) >> 12;
            blend_sum.n._22 += (prev_weight * cached_n->_22) >> 12;
        }

        if (!is_cached) {
            while (FaG3x_GetClipMtx(cached_m)) {}
            FA_REG_MTX_MODE = 2;
            FaG3_MultMtx33(&evp_tbl[node_idx].inv_n);
        }

        {
            s32 weight_fx = entry_ptr[2] << 4;
            blend_sum.m._00 += (FA_S64(weight_fx) * cached_m->_00) >> 12;
            blend_sum.m._01 += (FA_S64(weight_fx) * cached_m->_01) >> 12;
            blend_sum.m._02 += (FA_S64(weight_fx) * cached_m->_02) >> 12;
            blend_sum.m._10 += (FA_S64(weight_fx) * cached_m->_10) >> 12;
            blend_sum.m._11 += (FA_S64(weight_fx) * cached_m->_11) >> 12;
            blend_sum.m._12 += (FA_S64(weight_fx) * cached_m->_12) >> 12;
            blend_sum.m._20 += (FA_S64(weight_fx) * cached_m->_20) >> 12;
            blend_sum.m._21 += (FA_S64(weight_fx) * cached_m->_21) >> 12;
            blend_sum.m._22 += (FA_S64(weight_fx) * cached_m->_22) >> 12;
            blend_sum.m._30 += (FA_S64(weight_fx) * cached_m->_30) >> 12;
            blend_sum.m._31 += (FA_S64(weight_fx) * cached_m->_31) >> 12;
            blend_sum.m._32 += (FA_S64(weight_fx) * cached_m->_32) >> 12;
            prev_weight = weight_fx;
        }

        entry_ptr += 3;
        cached_n = FA_EVP_CACHE_N_AT(cache_off);
        if (!is_cached) {
            while (FaG3x_GetVectorMtx(cached_n)) {}
        }
    }

    blend_sum.n._00 += (prev_weight * cached_n->_00) >> 12;
    blend_sum.n._01 += (prev_weight * cached_n->_01) >> 12;
    blend_sum.n._02 += (prev_weight * cached_n->_02) >> 12;
    blend_sum.n._10 += (prev_weight * cached_n->_10) >> 12;
    blend_sum.n._11 += (prev_weight * cached_n->_11) >> 12;
    blend_sum.n._12 += (prev_weight * cached_n->_12) >> 12;
    blend_sum.n._20 += (prev_weight * cached_n->_20) >> 12;
    blend_sum.n._21 += (prev_weight * cached_n->_21) >> 12;
    blend_sum.n._22 += (prev_weight * cached_n->_22) >> 12;

    FaG3_LoadMtx43Or33(&blend_sum.n);
    FA_REG_MTX_MODE = 1;
    FaG3_LoadMtx43Or33(&blend_sum.m);
    FA_REG_MTX_MODE = 0;
    FA_REG_MTX_RESTORE = 1;
    FA_REG_MTX_MODE = 2;
    FA_REG_MTX_STORE = rs->cmd[1];

    rs->cmd += (rs->cmd[2] + 1) * 3;
}
