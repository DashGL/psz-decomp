// FUN_0208f384 - readable. matched: src/arm9/FUN_0208f384.c
/* Invoke virtual slot 28 on a non-null UI action object and return 1, else 0. */
#include <psz_msg_ui.h>

int UiActionObj_TriggerSlot28(UiActionObj *action_obj)
{
    if (action_obj) {
        action_obj->vtable->on_trigger(action_obj);
        return 1;
    }
    return 0;
}
