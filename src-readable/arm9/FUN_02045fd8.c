// FUN_02045fd8 - readable. matched: src/arm9/FUN_02045fd8.c
// Binds a shared texture handle to a registered effect model when both handles are valid.

#include <psz_effect.h>

extern void *g_ResMgr;

void EffectRes_BindSharedTex(EffectResHandles *handles, u32 tex_id) {
    void *res_mgr = g_ResMgr;
    if (res_mgr && handles->mdl_id != EFFECT_HANDLE_NONE && tex_id != EFFECT_HANDLE_NONE)
        ResMgr_BindModelTex(res_mgr, handles->mdl_id, tex_id);
}
