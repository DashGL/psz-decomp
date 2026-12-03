// FUN_020644c8 - readable. matched: src/arm9/FUN_020644c8.c
/* Return the wireless channel currently assigned to Multiboot communication. */
#include "psz_nitro_arm_v3.h"

u32 MBi_GetCommChannel(void)
{
    MBCommCommon *comm = g_MbCommCommon;
    return comm->channel;
}
