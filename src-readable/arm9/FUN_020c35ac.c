// FUN_020c35ac - readable. matched: src/arm9/FUN_020c35ac.c
/* Upload the 32-byte fade palette table into main or sub BG palette RAM. */
#include <psz_engine_v3.h>

void PaletteFade_UploadBlackPltt(void *ctrl, s32 screen_mode)
{
    switch (screen_mode) {
    case FADE_MODE_MAIN:
        GX_LoadBGPltt(g_FadePaletteTable, 0, FADE_PALETTE_BYTES);
        break;
    case FADE_MODE_SUB:
        GXS_LoadBGPltt(g_FadePaletteTable, 0, FADE_PALETTE_BYTES);
        break;
    }
}
