// FUN_020be550 - readable. matched: src/arm9/FUN_020be550.c
/* Return a pointer to the bounds block (+0x18) of an active collision payload, or NULL. */
#include <psz_engine_ext.h>

u32 *ColTable_GetPayloadBounds(ColSlot *col_table, u32 handle)
{
    ColPayload *rec = ColTable_GetActivePayload(col_table, handle);

    if (rec)
        return rec->bounds_data;
    return 0;
}
