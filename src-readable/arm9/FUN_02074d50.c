// FUN_02074d50 - readable. matched: src/arm9/FUN_02074d50.c
/* Read and clear the pending event byte on a ChildActiveOwner. */
#include <psz_action_ui.h>

int ChildActiveOwner_ConsumeEvent(ChildActiveOwner *owner)
{
    int consumed = 0;
    int pending = owner->pending_event;

    if (pending) {
        consumed = pending;
        owner->pending_event = 0;
    }
    return consumed;
}
