// FUN_020cf544 - readable. matched: src/arm9/FUN_020cf544.c
/* Compute the hash bucket index for a GPI profile record from its profile ID. */
#include "psz_upper_v2.h"

s32 Gpi_HashProfileId(const GpiProfile *profile, s32 num_buckets)
{
    return profile->profile_id % num_buckets;
}
