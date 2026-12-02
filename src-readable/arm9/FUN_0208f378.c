// FUN_0208f378 - readable. matched: src/arm9/FUN_0208f378.c
/* Return 1 when the UI action receiver pointer is non-null, otherwise 0. */
#include <psz_msg_ui.h>

int UiActionObj_IsValid(void *action_obj)
{
    if (action_obj)
        return 1;
    return 0;
}
