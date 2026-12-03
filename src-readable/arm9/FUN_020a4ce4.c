// FUN_020a4ce4 - readable. matched: src/arm9/FUN_020a4ce4.c
/* Update touch-screen button press, release, and drag-and-drop hit-testing across registered UI button rectangles. */
#include "psz_game_v10.h"

void TouchButtonMgr_Update(G10TouchBtnMgr *mgr)
{
    G10TouchBtnEntry *entry, *hover;
    u16 *slot_flag;
    u16 cur_pos[2], start_pos[2];
    int idx, held, dx, dy;

    if (!mgr->enabled || G10_UiIsInputBlocked())
        return;
    if (mgr->active_idx >= 0) {
        idx = mgr->active_idx;
        entry = &mgr->entries[idx];
        slot_flag = &mgr->slot_flags[idx];
        held = G10_TouchIsHeld();
        if (*slot_flag & 32)
            held = G10_TouchIsPressedAlt();
        if (!held) {
            if (mgr->drag_src_idx < 0) {
                if (!(*slot_flag & 8) && entry->release_mode < 0)
                    G10_TouchBtnOnRelease(mgr, entry, slot_flag);
                mgr->active_idx = -1;
            } else if (mgr->drag_dst_idx >= 0)
                mgr->drop_ready = 1;
            else
                G10_TouchBtnCancelDrag(mgr);
        } else {
            cur_pos[1] = 0;
            cur_pos[0] = 0;
            if (G10_TouchGetScreenPos(&cur_pos[1], &cur_pos[0])) {
                if (mgr->drag_src_idx >= 0) {
                    mgr->drag_dst_idx = -1;
                    for (idx = 0; idx < mgr->entry_count; idx++) {
                        hover = &mgr->entries[idx];
                        if ((hover->flags & 128) && cur_pos[1] >= hover->x && cur_pos[1] <= hover->x + hover->w && cur_pos[0] >= hover->y && cur_pos[0] <= hover->y + hover->h) {
                            mgr->drag_dst_idx = idx;
                            break;
                        }
                    }
                } else if (mgr->drag_enabled) {
                    idx = mgr->active_idx;
                    hover = &mgr->entries[idx];
                    if (hover->flags & 64) {
                        dx = mgr->press_x - cur_pos[1];
                        dy = mgr->press_y - cur_pos[0];
                        if (dx < 0)
                            dx = -dx;
                        if (dy < 0)
                            dy = -dy;
                        if (dx > G10_TOUCH_DRAG_THRESHOLD || dy > G10_TOUCH_DRAG_THRESHOLD) {
                            mgr->drag_src_idx = idx;
                            G10_SfxPlayAtScreen(0, 12, 0, 0, -1);
                        }
                    }
                }
            }
        }
    } else if (G10_UiCanAcceptTouch()) {
        for (idx = 0; idx < mgr->entry_count; idx++) {
            entry = &mgr->entries[idx];
            if (entry->flags & 16)
                continue;
            if (mgr->slot_flags[idx] & 20)
                continue;
            start_pos[1] = 0;
            start_pos[0] = 0;
            if (entry->flags & 32) {
                if (!G10_TouchGetEdgePosAlt(&start_pos[1], &start_pos[0]))
                    continue;
            } else if (!G10_TouchGetEdgePos(&start_pos[1], &start_pos[0]))
                continue;
            if (start_pos[1] < entry->x || start_pos[1] > entry->x + entry->w || start_pos[0] < entry->y || start_pos[0] > entry->y + entry->h)
                continue;
            G10_TouchBtnSelect(mgr, idx);
            if (entry->press_sfx >= 0)
                G10_SfxPlayAtScreen(0, entry->press_sfx, 0, 0, -1);
            mgr->press_x = start_pos[1];
            mgr->press_y = start_pos[0];
            break;
        }
    }
}
