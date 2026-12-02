// FUN_020a4f28 - readable. matched: src/arm9/FUN_020a4f28.c
/* Render all enabled touch-menu markers plus the explicitly highlighted marker when the sheet archive is ready. */
#include <psz_ui_v6.h>

void TouchMenuCtrl_RenderMarkers(TouchMenuCtrlObj *ctrl)
{
    UiSpriteDesc normal_desc;
    UiSpriteDesc focus_desc;
    s32 marker_idx;

    if (UiV6_ArchiveIsHandleReady(UiV6_GetArchiveMgr(), ctrl->sheet_handle)) {
        for (marker_idx = 0; marker_idx < ctrl->marker_count; marker_idx++) {
            TouchMarkerDesc *marker = &ctrl->markers[marker_idx];
            if (!(marker->marker_flags & TOUCH_MENU_MARKER_HIDDEN_BIT)) {
                u32 flags = ctrl->marker_flags[marker_idx];
                if (!(flags & TOUCH_MENU_MARKER_HIDDEN_BIT) &&
                    (flags & TOUCH_MENU_MARKER_ENABLE_BIT) &&
                    marker->sprite_id >= 0) {
                    UiV6_ZeroVec16(&normal_desc);
                    normal_desc.sprite_id = marker->sprite_id;
                    normal_desc.pos_x = marker->pos_x;
                    normal_desc.pos_y = marker->pos_y;
                    UiV6_DrawSpriteToHandle(&normal_desc, ctrl->sheet_handle);
                }
            }
        }
        marker_idx = ctrl->highlight_idx;
        if (marker_idx >= 0) {
            TouchMarkerDesc *focus_marker = &ctrl->markers[marker_idx];
            UiV6_ZeroVec16(&focus_desc);
            focus_desc.sprite_id = focus_marker->sprite_id;
            focus_desc.pos_x = focus_marker->pos_x;
            focus_desc.pos_y = focus_marker->pos_y;
            UiV6_DrawSpriteToHandle(&focus_desc, ctrl->sheet_handle);
        }
    }
}
