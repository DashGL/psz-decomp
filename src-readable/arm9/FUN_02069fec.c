// FUN_02069fec - readable. matched: src/arm9/FUN_02069fec.c
/* Send a zero flush signal to ARM7 over the sound PXI FIFO, retrying while full. */
#include <psz_nns_g3d.h>

void SND_SendCommandPxi(void)
{
    while (PXI_SendWordByFifo(SND_PXI_FIFO_TAG, 0, 0) < 0) {}
}
