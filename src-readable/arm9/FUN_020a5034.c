// FUN_020a5034 - readable. matched: src/arm9/FUN_020a5034.c
/* Allocate and construct the active PictoChat draw or preset UI panel for the current mode (0..7). */
#include <psz_ui_v7.h>

void PictoMode_SpawnActiveUi(void)
{
    void *ui_obj;

    switch (g_PictoModeState.mode) {
    case 0:
        ui_obj = UiHeap_Alloc(PICTO_DRAW_UI_SIZE);
        if (ui_obj)
            PictoDrawUi_Ctor(ui_obj, 0, g_PictoOwnerContext);
        break;
    case 2:
        ui_obj = UiHeap_Alloc(PICTO_PRESET_UI_SIZE);
        if (ui_obj)
            PictoPresetUi_Ctor(ui_obj, g_PictoOwnerContext, 2);
        break;
    case 1:
        ui_obj = UiHeap_Alloc(PICTO_PRESET_UI_SIZE);
        if (ui_obj)
            PictoPresetUi_Ctor(ui_obj, g_PictoOwnerContext, 0);
        break;
    case 3:
        ui_obj = UiHeap_Alloc(PICTO_PRESET_UI_SIZE);
        if (ui_obj)
            PictoPresetUi_Ctor(ui_obj, g_PictoOwnerContext, 1);
        break;
    case 4:
        ui_obj = UiHeap_Alloc(PICTO_DRAW_UI_SIZE);
        if (ui_obj)
            PictoDrawUi_Ctor(ui_obj, 1, g_PictoOwnerContext);
        break;
    case 5:
        ui_obj = UiHeap_Alloc(PICTO_DRAW_UI_SIZE);
        if (ui_obj)
            PictoDrawUi_Ctor(ui_obj, 2, g_PictoOwnerContext);
        break;
    case 6:
        ui_obj = UiHeap_Alloc(PICTO_PRESET_UI_SIZE);
        if (ui_obj)
            PictoPresetUi_Ctor(ui_obj, g_PictoOwnerContext, 3);
        break;
    case 7:
        ui_obj = UiHeap_Alloc(PICTO_DRAW_UI_SIZE);
        if (ui_obj)
            PictoDrawUi_Ctor(ui_obj, 3, g_PictoOwnerContext);
        break;
    }
    ScreenFade_Request(2, 1, 0);
    g_PictoModeState.pending_flag = 0;
}
