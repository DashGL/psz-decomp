// FUN_020c2a30 - readable. matched: src/arm9/FUN_020c2a30.c
/* Reset state words and reinitialize both embedded handle groups of a SpriteResHeader. */
#include <psz_engine_ext.h>

void SpriteRes_ResetState(SpriteResHeader *res)
{
    res->state_b = 0;
    res->state_a = 0;
    res->state_c = 0;
    res->state_d = 0;
    res->state_e = 0;
    res->extra_c = 0;
    res->extra_b = 0;
    res->extra_a = 0;
    SpriteRes_InitGroupA(res->handle_group_a);
    SpriteRes_InitGroupB(res->handle_group_b);
}
