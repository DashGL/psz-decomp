// FUN_020be520 - readable. matched: src/arm9/FUN_020be520.c
/* Return a pointer to the position block (+0x0c) of an active collision payload, or NULL. */
#include <psz_engine_ext.h>

u32 *ColTable_GetPayloadPos(ColSlot *col_table, u32 handle)
{
    ColPayload *rec = ColTable_GetActivePayload(col_table, handle);

    if (rec)
        return rec->pos_data;
    return 0;
}
