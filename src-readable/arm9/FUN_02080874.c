// FUN_02080874 - readable. matched: src/arm9/FUN_02080874.c
/* Forward destruction of the actor effect table to its cleanup implementation. */
#include <psz_gameplay_v2.h>

void ActorFxTable_ForwardDestroy(void *fx_table)
{
    Gp2_ActorFxTableDestroy(fx_table);
}
