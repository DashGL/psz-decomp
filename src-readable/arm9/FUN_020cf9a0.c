// FUN_020cf9a0 - readable. matched: src/arm9/FUN_020cf9a0.c
/* Free a GPI buddy status record's location string, status string, and the struct itself. */
#include "psz_upper_v2.h"

void Gpi_FreeBuddyStatus(GpiBuddyStatus *status_rec)
{
    GsMem_Free(status_rec->location_str);
    status_rec->location_str = 0;
    GsMem_Free(status_rec->status_str);
    status_rec->status_str = 0;
    GsMem_Free(status_rec);
}
