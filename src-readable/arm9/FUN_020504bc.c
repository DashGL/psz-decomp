// FUN_020504bc - readable. matched: src/arm9/FUN_020504bc.c
/* Fetch an entry from a StageObjectBank's model/animation archive (object/%s_mdl.narc). */
#include <psz_object.h>

void *StageObjectBank_GetModelFile(StageObjectBank *bank, u32 index)
{
    if (bank->mdl_narc && index != STAGE_OBJ_INDEX_NONE)
        return NARC_GetFileByIndex(bank->mdl_narc, index);
    return 0;
}
