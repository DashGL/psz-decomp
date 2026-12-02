// FUN_02045e90 - readable. matched: src/arm9/FUN_02045e90.c
// Registers model, texture (bound to model), and up to 5 animation buffers into an EffectResHandles set.

#include <psz_effect.h>

extern void *g_ResMgr;

void EffectRes_RegisterSet(EffectResHandles *dst, void *src_ptrs, int mode) {
    void **entries = src_ptrs;
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        if (dst->mdl_id == EFFECT_HANDLE_NONE && entries[0])
            dst->mdl_id = ResMgr_RegisterModel(res_mgr, entries[0], 0);
        if (dst->tex_id == EFFECT_HANDLE_NONE && entries[1]) {
            dst->tex_id = ResMgr_RegisterTex(res_mgr, entries[1]);
            ResMgr_BindModelTex(res_mgr, dst->mdl_id, dst->tex_id);
        }
        if (dst->anims.ids[0] == EFFECT_HANDLE_NONE && entries[2])
            dst->anims.ids[0] = ResMgr_RegisterAnim(res_mgr, entries[2], 0, 0);
        if (dst->anims.ids[1] == EFFECT_HANDLE_NONE && entries[3] && !mode)
            dst->anims.ids[1] = ResMgr_RegisterAnim(res_mgr, entries[3], 1, 0);
        if (dst->anims.ids[2] == EFFECT_HANDLE_NONE && entries[4]) {
            if (mode)
                dst->anims.ids[2] = ResMgr_RegisterAnim(res_mgr, entries[4], 0, 0);
            else
                dst->anims.ids[2] = ResMgr_RegisterAnim(res_mgr, entries[4], 2, 0);
        }
        if (dst->anims.ids[3] == EFFECT_HANDLE_NONE && entries[5] && !mode)
            dst->anims.ids[3] = ResMgr_RegisterAnim(res_mgr, entries[5], 3, 0);
        if (dst->anims.ids[4] == EFFECT_HANDLE_NONE && entries[6] && !mode)
            dst->anims.ids[4] = ResMgr_RegisterAnim(res_mgr, entries[6], 4, 0);
    }
}
