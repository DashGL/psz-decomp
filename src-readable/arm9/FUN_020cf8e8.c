// FUN_020cf8e8 - readable. matched: src/arm9/FUN_020cf8e8.c
/* Search a GPI connection's profile table for an entry matching nick and email. */
#include "psz_upper_v2.h"

s32 Gpi_FindProfileByNickEmail(GpiConnection **conn_ptr, const char *nick, const char *email, GpiProfile **out_profile)
{
    GpiProfileMatchQuery query;
    query.nick = nick;
    query.found = 0;
    query.email = email;
    query.out_profile = out_profile;
    Gpi_MapProfiles(conn_ptr, Gpi_MatchProfileByNickEmail, &query);
    if (!query.found)
        *out_profile = 0;
    return GP_ERR_OK;
}
