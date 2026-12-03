// FUN_0200d44c - readable. matched: src/arm9/FUN_0200d44c.c
/* Forward the context pointer directly to the subsystem handler. */
#include "psz_arm9_final_a.h"

void FaApp_ForwardToSubsystem(void *context)
{
    FaSubSys_ForwardTarget(context);
}
