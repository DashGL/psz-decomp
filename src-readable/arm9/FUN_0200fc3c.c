// FUN_0200fc3c - readable. matched: src/arm9/FUN_0200fc3c.c
/* Wave archive dispose callback that detaches the wave archive from its bank slot and invalidates wave data. */
#include <psz_sdk_arm.h>

void NNSi_SndArcWaveArcDisposeCallback(void *wave_addr, u32 wave_size, void *bank_data, s32 wave_slot)
{
    if (wave_addr == SND_GetWaveArc(bank_data, wave_slot))
        SND_AssignWaveArc(bank_data, wave_slot, 0);
    SND_InvalidateWaveData(SDK_ARM_U32(wave_addr), SDK_ARM_U32(wave_addr) + wave_size);
}
