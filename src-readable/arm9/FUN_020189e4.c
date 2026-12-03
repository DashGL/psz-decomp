// FUN_020189e4 - readable. matched: src/arm9/FUN_020189e4.c
/* Initialize an NNS_G3d animation object and dispatch to the registered initializer for its animation type. */
#include "psz_sdk_arm_v4.h"

void NNS_G3dAnmObjInit(NnsV4G3dAnmObj *anm_obj, const u8 *res_anm, s32 res_mdl, void *res_tex)
{
    u32 entry_idx;

    anm_obj->frame = 0;
    anm_obj->res_anm = res_anm;
    anm_obj->next = 0;
    anm_obj->priority = 0x7f;
    anm_obj->ratio = NNS_V4_G3D_FX32_ONE;
    anm_obj->res_tex = res_tex;
    anm_obj->num_map_data = 0;
    anm_obj->func_anm = 0;
    for (entry_idx = 0; entry_idx < g_NnsV4G3dAnmInitTableCount; entry_idx++) {
        if (res_anm[0] == g_NnsV4G3dAnmInitTable[entry_idx].category0 &&
            *SDK_V4_U16_PTR(res_anm + 2) == g_NnsV4G3dAnmInitTable[entry_idx].category1) {
            if (g_NnsV4G3dAnmInitTable[entry_idx].init_func)
                g_NnsV4G3dAnmInitTable[entry_idx].init_func(anm_obj, res_anm, res_mdl);
            return;
        }
    }
}
