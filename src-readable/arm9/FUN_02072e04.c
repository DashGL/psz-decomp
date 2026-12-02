// FUN_02072e04 - readable. matched: src/arm9/FUN_02072e04.c
/* Zero all four bytes of a secondary UI flag tuple. */
#include <psz_action_ui.h>

void UiFlagTuple_ClearSecondary(UiFlagTuple4 *tuple)
{
    tuple->flag_a = 0;
    tuple->flag_b = 0;
    tuple->flag_c = 0;
    tuple->flag_d = 0;
}
