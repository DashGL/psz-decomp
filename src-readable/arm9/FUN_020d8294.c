// FUN_020d8294 - readable. matched: src/arm9/FUN_020d8294.c
/* Attach an application user-data word to a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

void SbServer_SetUserData(SbServer *server, s32 user_data)
{
    server->user_data = user_data;
}
