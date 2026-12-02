// FUN_020306cc - readable. matched: src/arm9/FUN_020306cc.c
/* Apply a transform argument to the stage object's collision pair if present. */
#include <psz_stage_ext.h>

void StageObj_ApplyColPairXform(StageObjExt *stage_obj, void *xform_arg)
{
    void *pair_node = stage_obj->col_pair;
    if (pair_node)
        StageExt_ColPairApplyXform(pair_node, xform_arg);
}
