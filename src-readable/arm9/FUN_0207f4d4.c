// FUN_0207f4d4 - readable. matched: src/arm9/FUN_0207f4d4.c
/* Reset a StatusAilment record to inactive (type = -1, timers and level zeroed). */
#include <psz_status.h>

StatusAilment *StatusAilment_Reset(StatusAilment *ailment)
{
    ailment->type = STATUS_AILMENT_NONE;
    ailment->tick_timer = 0;
    ailment->duration = 0;
    ailment->level = 0;
    return ailment;
}
