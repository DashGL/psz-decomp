// FUN_020d8084 - readable. matched: src/arm9/FUN_020d8084.c
/* Free the string pointer stored inside a ServerBrowsing key table entry. */
#include "psz_upper_v1.h"

void SbKey_FreeIndirect(void **entry_ptr)
{
    GsMem_Free(*entry_ptr);
}
