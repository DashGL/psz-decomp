// FUN_02075080 - readable. matched: src/arm9/FUN_02075080.c
/* Clear a HandleSlot's object and flags while incrementing its generation counter. */
#include <psz_action_ui.h>

HandleSlot *HandleSlot_ClearAndBumpGen(HandleSlot *slot)
{
    slot->object = 0;
    slot->flags = 0;
    slot->generation++;
    return slot;
}
