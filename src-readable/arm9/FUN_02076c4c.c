// FUN_02076c4c - readable. matched: src/arm9/FUN_02076c4c.c
/* Initialize a 3-word stage position tuple to (0, y_value, 0). */
#include <psz_action_ui.h>

StagePosTuple *StagePosTuple_InitY(StagePosTuple *tuple, u32 y_value)
{
    tuple->x = 0;
    tuple->y = y_value;
    tuple->z = 0;
    return tuple;
}
