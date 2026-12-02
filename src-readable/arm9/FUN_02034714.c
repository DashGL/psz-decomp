// FUN_02034714 - readable. matched: src/arm9/FUN_02034714.c
/* Run the stage banner destructor and return the banner object pointer. */
#include <psz_stage_col.h>

void *StageBanner_DtorWrapper(void *banner)
{
    StageBanner_Dtor(banner);
    return banner;
}
