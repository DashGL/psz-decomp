// FUN_02045f84 - readable. matched: src/arm9/FUN_02045f84.c
// Unregisters all 5 animations, texture, and model in an EffectResHandles set and resets them to 0xffff.

#include <psz_effect.h>

extern void *g_ResMgr;

void EffectRes_UnregisterSet(EffectResHandles *handles) {
    void *res_mgr = g_ResMgr;
    if (res_mgr) {
        int i;
        for (i = 0; i < 5; i++) {
            if (handles->anims.ids[i] != EFFECT_HANDLE_NONE)
                ResMgr_UnregisterAnim(res_mgr, handles->anims.ids[i]);
            handles->anims.ids[i] = EFFECT_HANDLE_NONE;
        }
        if (handles->tex_id != EFFECT_HANDLE_NONE)
            ResMgr_UnregisterTex(res_mgr, handles->tex_id);
        handles->tex_id = EFFECT_HANDLE_NONE;
        if (handles->mdl_id != EFFECT_HANDLE_NONE)
            ResMgr_UnregisterModel(res_mgr, handles->mdl_id);
        handles->mdl_id = EFFECT_HANDLE_NONE;
    }
}
