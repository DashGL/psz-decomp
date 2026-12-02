// FUN_020504d4 - readable. matched: src/arm9/FUN_020504d4.c
/* Fetch an entry from a StageObjectBank's texture archive (object/%s_tex.narc). */
#include <psz_object.h>

void *StageObjectBank_GetTextureFile(StageObjectBank *bank, u32 index)
{
    if (bank->tex_narc && index != STAGE_OBJ_INDEX_NONE)
        return NARC_GetFileByIndex(bank->tex_narc, index);
    return 0;
}
