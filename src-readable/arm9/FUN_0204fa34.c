// FUN_0204fa34 - readable. matched: src/arm9/FUN_0204fa34.c
/* Allocate, construct, and initialize a Mag render holder for an owner and item entry. */
#include <psz_stage_v3.h>

MagHolderV3 *MagHolder_Create(u32 owner_id, const void *item_entry)
{
    MagHolderV3 *holder = psz_new(MAG_HOLDER_SIZE);
    if (holder)
        holder = MagHolder_Ctor(holder);
    if (holder)
        MagHolder_Init(holder, owner_id, item_entry);
    return holder;
}
