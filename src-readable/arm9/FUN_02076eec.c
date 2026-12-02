// FUN_02076eec - readable. matched: src/arm9/FUN_02076eec.c
/* Run the base stage-object destructor on a stage sub-object and return self. */
#include <psz_gameplay_v2.h>

void *StageSubObj_Dtor(void *sub_obj)
{
    Gp2_StageObjBaseDtor(sub_obj);
    return sub_obj;
}
