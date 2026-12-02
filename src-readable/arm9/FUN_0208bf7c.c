// FUN_0208bf7c - readable. matched: src/arm9/FUN_0208bf7c.c
/* Render a sub-HUD text box through its bound label object, or log a warning if unbound. */
#include <psz_ui_v4.h>

void SubHudTextBox_Draw(SubHudTextBox *text_box)
{
    void *label = text_box->label_obj;

    if (label)
        UiLabel_DrawText(label, text_box->text_buf, 0, 0, SUB_HUD_TEXT_ALIGN_MODE);
    else
        Debug_LogWarn(SUB_HUD_WARN_GROUP, SUB_HUD_WARN_LEVEL, g_SubHudMissingLabelFmt);
}
