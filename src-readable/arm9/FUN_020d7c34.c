// FUN_020d7c34 - readable. matched: src/arm9/FUN_020d7c34.c
/* Store an application user-data pointer on a ServerBrowsing query engine. */
#include "psz_upper_v1.h"

void SbQueryEngine_SetUserData(SbQueryEngine *engine, s32 user_data)
{
    engine->user_data = user_data;
}
