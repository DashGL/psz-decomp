// FUN_020cf128 - readable. matched: src/arm9/FUN_020cf128.c
/* Free the heap pointer stored in a GPI peer message slot and clear it to NULL. */
#include "psz_upper_v2.h"

void Gpi_FreePeerMsgPtr(void **slot_ptr)
{
    GsMem_Free(*slot_ptr);
    *slot_ptr = 0;
}
