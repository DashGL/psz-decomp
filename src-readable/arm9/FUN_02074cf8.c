// FUN_02074cf8 - readable. matched: src/arm9/FUN_02074cf8.c
/* Return 1 if the owner's bound child handle has its active word set. */
#include <psz_action_ui.h>

int ChildActiveOwner_IsChildActive(ChildActiveOwner *owner)
{
    ChildActiveHandle *handle = owner->child;

    if (handle->is_active)
        return 1;
    return 0;
}
