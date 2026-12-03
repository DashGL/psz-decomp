// FUN_02061f90 - readable. matched: src/arm9/FUN_02061f90.c
/* Flush the cache-aligned Multiboot payload buffer and transmit it via MP FIFO. */
#include "psz_nitro_arm_v4.h"

u32 MBi_SendMPData(u32 length, u32 dest_bitmap, u32 src_addr)
{
    DC_FlushRange(N4_PTR(src_addr), N4_ALIGN32(length));
    DC_WaitWriteBufferEmpty();
    return MBi_SendMPFifo(src_addr, length, dest_bitmap);
}
