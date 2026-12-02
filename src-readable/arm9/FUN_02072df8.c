// FUN_02072df8 - readable. matched: src/arm9/FUN_02072df8.c
/* Zero all four bytes of a primary UI flag tuple. */
#include <psz_action_ui.h>

void UiFlagTuple_ClearPrimary(UiFlagTuple4 *tuple)
{
    tuple->flag_a = 0;
    tuple->flag_b = 0;
    tuple->flag_c = 0;
    tuple->flag_d = 0;
}
