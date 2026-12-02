// FUN_0209eaf0 - readable. matched: src/arm9/FUN_0209eaf0.c
/* Return the halfword state identifier of a WorldFxEntity. */
#include <psz_world_fx.h>

s32 WorldFxObj_GetStateId(WorldFxEntity *fx_obj)
{
    return fx_obj->state_id;
}
