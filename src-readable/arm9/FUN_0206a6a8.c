// FUN_0206a6a8 - readable. matched: src/arm9/FUN_0206a6a8.c
/* Assign a wave archive slot inside a sound bank table and clean its 4-byte D-cache line. */
#include "psz_nitro_arm_v4.h"

void SND_AssignWaveArc(SNDWaveArcTable *bank_data, u32 index, u32 wave_arc_addr)
{
    SND_LockMutex();
    bank_data->wave_arcs[index] = wave_arc_addr;
    DC_StoreRange(&bank_data->wave_arcs[index], SND_WAVEARC_SLOT_BYTES);
    SND_UnlockMutex();
}
