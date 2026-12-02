// FUN_02096d84 - readable. matched: src/arm9/FUN_02096d84.c
/* Destroy and clear the sub-state pointer owned by an NPC AI owner object. */
#include <psz_ui_v4.h>

NpcAiOwner *NpcAiOwner_Dtor(NpcAiOwner *owner)
{
    void *sub = owner->sub_state;

    if (sub) {
        NpcAiSub_DeletePtr(sub);
        owner->sub_state = 0;
    }
    return owner;
}
