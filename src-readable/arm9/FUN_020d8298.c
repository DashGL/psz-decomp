// FUN_020d8298 - readable. matched: src/arm9/FUN_020d8298.c
/* Return the application user-data word attached to a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

s32 SbServer_GetUserData(SbServer *server)
{
    return server->user_data;
}
