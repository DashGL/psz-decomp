// FUN_020a52e0 - readable. matched: src/arm9/FUN_020a52e0.c
/* Return non-zero when the overlay is active, input-enabled, repeat key is pressed, and ready. */
#include <psz_ui_v2.h>

s32 HudOverlay_CanCloseInput(HudOverlayState *overlay)
{
    if (!overlay->active_flag)
        return 0;
    if (!overlay->input_enabled)
        return 0;
    if (Pad_IsRepeatPressed(HUD_INPUT_REPEAT_MASK))
        return HudOverlay_IsReadyForInput(overlay);
    return 0;
}
