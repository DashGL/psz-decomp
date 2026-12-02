// FUN_020b2380 - readable. matched: src/arm9/FUN_020b2380.c
/* Initialize room generation budget target, limit, and initial counts with used reset to 0. */
#include <psz_shop_ui.h>

void RoomBudget_Init(RoomBudget *budget, u32 target_val, u32 limit_val)
{
    budget->initial = target_val;
    budget->target = target_val;
    budget->limit = limit_val;
    budget->used = 0;
}
