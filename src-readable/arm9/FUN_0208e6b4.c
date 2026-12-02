// FUN_0208e6b4 - readable. matched: src/arm9/FUN_0208e6b4.c
/* Step a list cursor in the selected direction using its configured wrap flag and zero page stride. */
#include <psz_net.h>

u32 ListCursor_StepDefault(ListCursor *cursor, u32 unused_arg, u32 direction)
{
    return ListCursor_Move(cursor, direction, cursor->wrap_enabled, 0);
}
