// FUN_020a06c4 - readable. matched: src/arm9/FUN_020a06c4.c
/* Construct a HUD stage banner object, reset its state fields, and zero its offset vector. */
#include <psz_ui_v3.h>

HudStageBanner *HudStageBanner_Ctor(HudStageBanner *banner)
{
    HudBannerBase_Ctor(banner);
    banner->vtable = g_HudStageBannerVtable;
    banner->_unk88 = 0;
    banner->_unk8c = 0;
    banner->_unk90 = 0;
    banner->_unk94 = 0;
    banner->primary_id = HUD_BANNER_INVALID_ID;
    banner->secondary_id = HUD_BANNER_INVALID_ID;
    banner->_unk9c = 0;
    vec3_set(&banner->offset_vec, 0, 0, 0);
    banner->flags = 0;
    banner->display_state = HUD_BANNER_DEFAULT_STATE;
    return banner;
}
