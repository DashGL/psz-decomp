// FUN_02034b28 - readable. matched: src/arm9/FUN_02034b28.c
/* Forward global scene collision reset to SceneCol_ResetGlobal. */
#include <psz_stage_col.h>

void SceneCol_ResetGlobalWrapper(void *col_mgr)
{
    SceneCol_ResetGlobal(col_mgr);
}
