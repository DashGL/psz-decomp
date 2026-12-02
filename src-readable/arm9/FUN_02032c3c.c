// FUN_02032c3c - readable. matched: src/arm9/FUN_02032c3c.c
/* Return 1 if spawn_idx matches active_spawn_idx (or equals 0 when none is stored). */
#include <psz_scene.h>

int AreaManager_MatchesSpawnIdx(AreaManagerState *mgr, int spawn_idx)
{
    int curr_spawn = mgr->active_spawn_idx;

    if (curr_spawn >= 0)
        return curr_spawn == spawn_idx;
    return spawn_idx == 0;
}
