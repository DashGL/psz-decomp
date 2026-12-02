// FUN_0208e6c4 - readable. matched: src/arm9/FUN_0208e6c4.c
/* Advance a list cursor by single step (0/1) or page stride (2/3) with optional wrap-around. */
#include <psz_net.h>

s32 ListCursor_Move(ListCursor *cursor, s32 direction, s32 allow_wrap, s32 page_step)
{
    s32 item_count = cursor->count;
    s32 moved_flag;

    if (item_count <= 0)
        return 0;
    moved_flag = 0;
    switch (direction) {
    case 1:
        if (cursor->cur_idx < item_count - 1) {
            cursor->cur_idx++;
            moved_flag = 1;
        } else if (allow_wrap) {
            cursor->cur_idx = 0;
            moved_flag = 1;
        }
        break;
    case 0:
        if (cursor->cur_idx > 0) {
            cursor->cur_idx--;
            moved_flag = 1;
        } else if (allow_wrap) {
            cursor->cur_idx = item_count - 1;
            moved_flag = 1;
        }
        break;
    case 2:
        if (page_step > 0) {
            s32 next_idx = cursor->cur_idx - page_step;

            if (next_idx >= 0) {
                cursor->cur_idx = next_idx;
                moved_flag = 1;
            } else {
                next_idx += item_count;
                if (next_idx >= 0 && allow_wrap) {
                    cursor->cur_idx = next_idx;
                    moved_flag = 1;
                }
            }
        }
        break;
    case 3:
        if (page_step > 0) {
            s32 next_idx = cursor->cur_idx + page_step;

            if (next_idx < item_count) {
                cursor->cur_idx = next_idx;
                moved_flag = 1;
            } else if (next_idx < item_count * 2 && allow_wrap) {
                cursor->cur_idx = next_idx - item_count;
                moved_flag = 1;
            }
        }
        break;
    }
    return moved_flag;
}
