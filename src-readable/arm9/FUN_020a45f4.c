// FUN_020a45f4 - readable. matched: src/arm9/FUN_020a45f4.c
/* Configure BG1 control, zero BG1 char/screen VRAM regions, and reset display layers. */
#include <psz_hud_sys.h>

void HudBg1_ResetAndClearVram(HudBg1VramDesc **desc_handle)
{
    s32 byte_len;
    void *vram_ptr;

    MainBg1_ConfigureControl(0, 1, 0, 1, 0);
    byte_len = (*desc_handle)->char_size;
    vram_ptr = GxBg1_GetCharVramPtr();
    Hud_ZeroMemoryFast(vram_ptr, byte_len);
    byte_len = (*desc_handle)->screen_size;
    vram_ptr = GxBg1_GetScreenVramPtr();
    Hud_ZeroMemoryFast(vram_ptr, byte_len);
    DisplayCtrl_SetLayerMode(DisplayCtrl_GetInstance(), 1);
    DisplayCtrl_SetLayerMode(DisplayCtrl_GetInstance(), 0);
}
