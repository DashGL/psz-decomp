// FUN_020af1ec - readable. matched: src/arm9/FUN_020af1ec.c
// Synchronizes and renders a scrollable 4-row UI list widget, including entry
// count digits, scrollbar thumb, row items, selection cursor, and mode tabs.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int FUN_020af1ec(FcListWidget *widget) {
    FcUiSpriteDesc digits, scroll, selected, left_tab, right_tab;
    int row_state[2], count, start;

    count = widget->get_count();
    if (widget->prior_count != count || (widget->flags & 1)) {
        widget->prior_count = count;
        widget->total = count;
        widget->selected = 0;
        widget->top = 0;
        widget->flags = (widget->flags & ~1U) | 2;
    }
    start = widget->selected - widget->top;
    if (start < 0)
        start += count;
    if (widget->prior_top != start || (widget->flags & 2)) {
        widget->prior_top = start;
        for (int idx = 0; idx < 4; idx++) {
            if (widget->rows[idx]) {
                int entry_idx = start + idx;
                if (count >= 4 && entry_idx >= count)
                    entry_idx -= count;
                FC_ListRowBindEntry(widget->rows[idx], widget->get_entry(entry_idx));
            }
        }
        widget->flags &= ~2U;
    }

    FC_UiRenderBegin();
    FC_UiDrawZero(&digits);
    FC_UiDrawResetTransform(&digits);
    digits.xy[0] = 0xd0000;
    digits.xy[1] = 0x33000;
    digits.attrs[0] = count / 10 + 7;
    FC_UiDrawSpriteSubmit(&digits, widget->renderer);
    digits.xy[0] = 0xd8000;
    digits.attrs[0] = count % 10 + 7;
    FC_UiDrawSpriteSubmit(&digits, widget->renderer);
    digits.xy[0] = 0xe0000;
    digits.attrs[0] = 17;
    FC_UiDrawSpriteSubmit(&digits, widget->renderer);

    if (count > 4) {
        FC_UiDrawZero(&scroll);
        FC_UiDrawResetTransform(&scroll);
        scroll.attrs[0] = 18;
        scroll.xy[0] = 0xf9000;
        scroll.xy[1] = (93 * start / (count - 4) + 61) << 12;
        FC_UiDrawSpriteSubmit(&scroll, widget->renderer);
    }

    for (int idx = 0; idx < 4; idx++) {
        if (widget->rows[idx]) {
            int entry_idx = start + idx;
            if (count >= 4 && entry_idx >= count)
                entry_idx -= count;
            widget->get_status(row_state, entry_idx);
            int renderer = widget->renderer;
            FC_ListRowRender(widget->rows[idx], renderer, widget->get_entry(entry_idx), row_state);
        }
    }

    if (count > 0) {
        FC_UiDrawZero(&selected);
        FC_UiDrawResetTransform(&selected);
        selected.attrs[0] = 19;
        selected.xy[0] = 0x80000;
        selected.xy[1] = (31 * widget->top + 62) << 12;
        FC_UiDrawSpriteSubmit(&selected, widget->renderer);
    }

    if (!widget->mode) {
        FC_UiDrawZero(&left_tab);
        FC_UiDrawResetTransform(&left_tab);
        left_tab.attrs[0] = 21;
        left_tab.xy[0] = 0x8000;
        left_tab.xy[1] = 0x30000;
        FC_UiDrawSpriteSubmit(&left_tab, widget->renderer);
    } else {
        FC_UiDrawZero(&right_tab);
        FC_UiDrawResetTransform(&right_tab);
        right_tab.attrs[0] = 21;
        right_tab.xy[0] = 0x3a000;
        right_tab.xy[1] = 0x30000;
        FC_UiDrawSpriteSubmit(&right_tab, widget->renderer);
        FC_UiDrawResetTransform(&right_tab);
        right_tab.attrs[0] = 22;
        right_tab.xy[0] = 0x8000;
        right_tab.xy[1] = 0x30000;
        FC_UiDrawSpriteSubmit(&right_tab, widget->renderer);
    }
    FC_UiRenderEnd();
    return 0;
}

#ifdef __cplusplus
}
#endif
