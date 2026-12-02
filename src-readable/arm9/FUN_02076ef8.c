// FUN_02076ef8 - readable. matched: src/arm9/FUN_02076ef8.c
/* Run the base stage-object destructor, delete the stage sub-object, and return self. */
#include <psz_gameplay_v2.h>

void *StageSubObj_Delete(void *sub_obj)
{
    Gp2_StageObjBaseDtor(sub_obj);
    psz_delete(sub_obj);
    return sub_obj;
}
