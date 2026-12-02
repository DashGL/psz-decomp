// FUN_02088e68 - readable. matched: src/arm9/FUN_02088e68.c
/* Allocate and configure the primary and secondary text labels owned by an item info window. */
#include <psz_ui_v4.h>

void ItemInfoWin_InitLabels(ItemInfoWin *win)
{
    void *label_mem;
    ItemLabelConfig label_cfg;

    label_mem = psz_new(ITEM_INFO_LABEL_BYTES);
    if (label_mem)
        label_mem = UiLabel_Ctor(label_mem);
    win->primary_label = label_mem;
    label_mem = psz_new(ITEM_INFO_LABEL_BYTES);
    if (label_mem)
        label_mem = UiLabel_Ctor(label_mem);
    win->secondary_label = label_mem;
    if (win->primary_label && win->secondary_label) {
        UiLabel_SetLayer(win->primary_label, 1);
        label_cfg = g_ItemLabelDefaultDesc;
        UiLabel_ApplyConfig(win->primary_label, &label_cfg);
        UiLabel_SetVisible(win->primary_label, 0);
        UiLabel_SetLayer(win->secondary_label, 1);
        label_cfg.fields[5] = ITEM_INFO_LABEL_ALT_PARAM;
        UiLabel_ApplyConfig(win->secondary_label, &label_cfg);
        UiLabel_SetVisible(win->secondary_label, 0);
    }
}
