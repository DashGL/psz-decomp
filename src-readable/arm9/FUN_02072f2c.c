// FUN_02072f2c - readable. matched: src/arm9/FUN_02072f2c.c
/* Reset a UI panel's inner state and clear its two counter words. */
#include <psz_action_ui.h>

void UiPanelCounter_Reset(UiPanelCounter *panel)
{
    UiPanel_ResetInner(panel);
    panel->count_a = 0;
    panel->count_b = 0;
}
