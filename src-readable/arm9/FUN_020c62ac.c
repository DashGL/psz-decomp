// FUN_020c62ac - readable. matched: src/arm9/FUN_020c62ac.c
/* Populate a 256-byte DS Protect substitution table with index XOR 1 and return 0. */
#include "psz_arm9_final_d.h"

u32 FdDsProtect_BuildXor1Table(u8 *table_out)
{
    int idx;

    for (idx = 0; idx < FD_RC4_SBOX_LEN; idx++)
        table_out[idx] = FD_AS_U8(idx) ^ 1;
    return 0;
}
