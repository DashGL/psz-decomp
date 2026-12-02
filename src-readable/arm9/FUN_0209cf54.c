// FUN_0209cf54 - readable. matched: src/arm9/FUN_0209cf54.c
/* Destroy and free both owned KillTracker BitSets in reverse allocation order. */
#include <psz_world_fx.h>

KillTracker *KillTracker_Dtor(KillTracker *tracker)
{
    KILL_TRACKER_SAFE_DELETE_BITSET(tracker->block_bits);
    KILL_TRACKER_SAFE_DELETE_BITSET(tracker->slot_bits);
    return tracker;
}
