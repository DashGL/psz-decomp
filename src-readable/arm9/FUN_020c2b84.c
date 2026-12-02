// FUN_020c2b84 - readable. matched: src/arm9/FUN_020c2b84.c
/* Synchronously load a 2D BG bundle, upload its elements to VRAM, record sizes, and mark ready. */
#include <psz_engine_v5.h>

void G2dBgLayer_LoadSync(G2dBgLayerOwner *owner, const void *base_path,
                         u32 target_bg, u32 char_base, u32 scrn_base)
{
    G2dResBundle bundle;

    G2dResBundle_Init(&bundle);
    G2dResMgr_LoadBundleSync(G2dResMgr_GetInstance(), &bundle, base_path);
    owner->data->char_base = char_base;
    owner->data->scrn_base = scrn_base;
    NNS_G2dBGLoadElements(target_bg, bundle.pal_data, bundle.scrn_data, bundle.char_data,
                          bundle.scrn_extra, bundle.char_extra,
                          owner->data->char_base, owner->data->scrn_base);
    owner->data->vram_char_size = bundle.pal_data->byte_size;
    owner->data->vram_scrn_size = bundle.scrn_data->byte_size;
    G2dResMgr_ReleaseBundle(G2dResMgr_GetInstance(), &bundle);
    owner->data->chan1_ready = 1;
    owner->data->chan2_ready = owner->data->chan1_ready;
    owner->data->chan0_ready = owner->data->chan2_ready;
}
