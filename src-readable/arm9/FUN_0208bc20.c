// FUN_0208bc20 - readable. matched: src/arm9/FUN_0208bc20.c
/* Construct a character-name text widget, allocate its renderer, and copy the active character's name. */
#include <psz_ui_v6.h>

CharNameWidget *CharNameWidget_Ctor(CharNameWidget *widget)
{
    CharNameTextCfg text_cfg;
    void *text_obj;

    widget->text_obj = 0;
    UiV6_MemZero(widget->name_buf, CHAR_NAME_MAX_LEN);
    UiV6_TextSubAInit(widget->sub_a);
    UiV6_TextSubBInit(widget->sub_b);
    widget->cursor_idx = CHAR_NAME_WIDGET_NO_INDEX;
    widget->state_mode = CHAR_NAME_WIDGET_DEFAULT_STATE;
    widget->flags_a = 0;
    widget->flags_b = 0;
    widget->state_mode = CHAR_NAME_WIDGET_DEFAULT_STATE;
    widget->cursor_idx = CHAR_NAME_WIDGET_NO_INDEX;
    if (!widget->text_obj) {
        text_obj = psz_new(CHAR_NAME_WIDGET_TEXT_BYTES);
        if (text_obj)
            text_obj = UiV6_TextObjCtor(text_obj);
        widget->text_obj = text_obj;
        UiV6_TextObjSetMode(text_obj, 1);
        text_cfg = g_CharNameTextDefaultCfg;
        UiV6_TextObjApplyCfg(widget->text_obj, &text_cfg);
        UiV6_TextObjSetVisible(widget->text_obj, 0);
    }
    widget->name_buf[0] = 0;
    if (UiV6_IsPlayerSessionActive(UiV6_GetPlayerSession()) == 1) {
        FieldPlayerSettings *settings = UiV6_GetPlayerSettings(UiV6_GetPlayerSession());
        UiV6_StrCopyBounded(widget->name_buf, settings->char_name, CHAR_NAME_MAX_LEN);
    }
    return widget;
}
