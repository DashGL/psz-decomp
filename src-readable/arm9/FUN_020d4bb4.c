// FUN_020d4bb4 - readable. matched: src/arm9/FUN_020d4bb4.c
/* Free the GT2 connection pointer stored inside an array slot. */
#include "psz_upper_v1.h"

void Gti2_FreeConnectionSlot(void **conn_slot)
{
    Gti2_FreeConnection(*conn_slot);
}
