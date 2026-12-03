// FUN_020622ac - readable. matched: src/arm9/FUN_020622ac.c
/* Clear the five Multiboot beacon status and sequence-number bytes in global game-info work. */
#include "psz_nitro_arm_v3.h"

void MBi_ClearBeaconFlags(void)
{
    MBGameInfoWork *work = &g_MbGameInfoWork;
    work->beacon_flag_0 = 0;
    work->beacon_seq_no = 0;
    work->beacon_flag_2 = 0;
    work->beacon_flag_3 = 0;
    work->beacon_flag_4 = 0;
}
