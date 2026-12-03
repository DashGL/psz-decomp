// FUN_0201cb44 - readable. matched: src/arm9/FUN_0201cb44.c
/* Restore a node's matrix stack slot from the model node dictionary and read out clip/vector matrices. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dGetResultMtx(NnsV4G3dRenderObj *render_obj, void *out_clip_mtx, void *out_vec_mtx, u32 node_idx)
{
    u16 *node_info = SDK_V4_U16_PTR(
        NNSi_V4G3dGetDictTargetByIdx(SDK_V4_ADD_BYTES(render_obj->res_mdl, 0x40), node_idx));
    u32 mtx_id = (*node_info & NNS_V4_G3D_NODE_MTX_MASK) >> NNS_V4_G3D_NODE_MTX_SHIFT;

    if (mtx_id != NNS_V4_G3D_NODE_MTX_NONE) {
        u32 restore_idx = mtx_id;
        NNS_V4_G3dGeBufferOP_N(NNS_V4_G3D_GLB_OP_MTX_RESTORE, &restore_idx, 1);
        if (out_clip_mtx || out_vec_mtx)
            NNS_G3dGeGetCurrentMtx(out_clip_mtx, out_vec_mtx);
        return 1;
    }
    return 0;
}
