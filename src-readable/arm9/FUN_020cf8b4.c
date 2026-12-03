// FUN_020cf8b4 - readable. matched: src/arm9/FUN_020cf8b4.c
/* Profile visitor callback that matches a profile's auth nick and email against a search query. */
#include "psz_upper_v2.h"

s32 Gpi_MatchProfileByNickEmail(void *unused_conn, void *profile_ptr, void *query_ptr)
{
    GpiProfile *profile = profile_ptr;
    GpiProfileMatchQuery *query = query_ptr;
    GpiBuddyStatus *auth = profile->auth_info;
    if (auth && !Upper2_StrCmp(query->nick, auth->nick) && !Upper2_StrCmp(query->email, auth->status_str)) {
        *query->out_profile = profile;
        query->found = 1;
        return 0;
    }
    return 1;
}
