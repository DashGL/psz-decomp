// FUN_020cf714 - readable. matched: src/arm9/FUN_020cf714.c
/* Look up a profile by ID in the GP profile table, inserting a new zeroed entry if absent. */
#include "psz_upper_v7.h"

GpiProfile *Gpi_ProfileListAdd(GpiConnection **conn_ptr, s32 profile_id)
{
    GpiProfile *found_profile;
    GpiProfileTableState *prof_state = &(*conn_ptr)->profiles;
    if (profile_id <= 0)
        Upper7_AssertFailed(g_GpiProfileIdPosExpr, g_GpiProfileFileName, g_GpiProfileListAddFuncName, GPI_ASSERT_ADD_PROFILE_LINE);
    if (profile_id <= 0)
        return 0;
    if (Gpi_GetProfile(conn_ptr, profile_id, &found_profile))
        return found_profile;
    {
        GpiProfile new_entry = {0};
        new_entry.profile_id = profile_id;
        new_entry.user_id = 0;
        new_entry.cache = 0;
        new_entry.auth_sig = 0;
        new_entry.peer_sig = 0;
        new_entry.request_count = 0;
        GsTable_Enter(prof_state->table, &new_entry);
    }
    prof_state->num_profiles++;
    if (Gpi_GetProfile(conn_ptr, profile_id, &found_profile))
        return found_profile;
    return 0;
}
