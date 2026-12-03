// FUN_02099498 - readable. matched: src/arm9/FUN_02099498.c
/* Forward the holder's target pointer and payload to G8Target_Forward when both are non-null. */
#include "psz_game_v8.h"

void PairTarget_ForwardIfValid(G8TargetHolder *holder, void *payload)
{
    void *target = holder->target;
    if (target && payload)
        G8Target_Forward(target, payload);
}
