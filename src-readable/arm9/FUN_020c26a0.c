// FUN_020c26a0 - readable. matched: src/arm9/FUN_020c26a0.c
/* Load screen, character, and palette resources synchronously into a 2D bundle from a base path. */
#include <psz_engine_v5.h>
#pragma opt_propagation off

void G2dResMgr_LoadBundleSync(void *mgr, G2dResBundle *bundle, const void *base_path)
{
    const void *ext_str;

    ext_str = g_G2dExtScrn;
    ENG5_STRNCPY(g_G2dPathScratch, base_path, G2D_PATH_MAX_LEN);
    ENG5_STRNCAT(g_G2dPathScratch, ext_str, G2D_PATH_MAX_LEN);
    bundle->scrn_buf = G2dResMgr_LoadScrnSync(mgr, &bundle->scrn_data,
                                              &bundle->scrn_extra, g_G2dPathScratch);

    ext_str = g_G2dExtChar;
    ENG5_STRNCPY(g_G2dPathScratch, base_path, G2D_PATH_MAX_LEN);
    ENG5_STRNCAT(g_G2dPathScratch, ext_str, G2D_PATH_MAX_LEN);
    bundle->char_buf = G2dResMgr_LoadCharSync(mgr, &bundle->char_data,
                                              &bundle->char_extra, g_G2dPathScratch);

    ext_str = g_G2dExtPal;
    ENG5_STRNCPY(g_G2dPathScratch, base_path, G2D_PATH_MAX_LEN);
    ENG5_STRNCAT(g_G2dPathScratch, ext_str, G2D_PATH_MAX_LEN);
    bundle->pal_buf = G2dResMgr_LoadPalSync(mgr, &bundle->pal_data, g_G2dPathScratch);
}
