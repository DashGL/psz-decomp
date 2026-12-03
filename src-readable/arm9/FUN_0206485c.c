// FUN_0206485c - readable. matched: src/arm9/FUN_0206485c.c
/* Zero-initialize a 32-byte MBTaskInfo descriptor via MI_CpuFill8. */
#include "psz_nitro_arm_v3.h"

void MBi_InitTaskInfo(void *task_info)
{
    MI_CpuFill8(task_info, 0, MB_TASK_INFO_SIZE);
}
