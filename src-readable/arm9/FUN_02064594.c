// FUN_02064594 - readable. matched: src/arm9/FUN_02064594.c
/* Zero-initialize a 112-byte Multiboot work buffer via MI_CpuFill8. */
#include "psz_nitro_arm_v3.h"

void MBi_ClearWork112(void *work_buf)
{
    MI_CpuFill8(work_buf, 0, MB_WORK_CLEAR_SIZE);
}
