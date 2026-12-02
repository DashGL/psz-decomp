// FUN_0207f4e4 - readable. matched: src/arm9/FUN_0207f4e4.c
/* Zero both duration and level of a StatusBuff slot. */
#include <psz_status.h>

void StatusBuff_Reset(StatusBuff *buff)
{
    buff->duration = 0;
    buff->level = 0;
}
