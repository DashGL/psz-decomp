// FUN_020a6804 - readable. matched: src/arm9/FUN_020a6804.c
/* Destroy the global HUD chat panel object via its virtual deleting destructor if bound. */
#include <psz_hud_sys.h>

void HudChatPanel_DestroyObj(void)
{
    HudVirtualObj *panel_obj = g_ChatPanelRaw.panel_obj;

    HudVirtualObj_SafeDelete(panel_obj);
}
