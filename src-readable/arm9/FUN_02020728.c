// FUN_02020728 - readable. matched: src/arm9/FUN_02020728.c
/* Initialize a linked-list VRAM manager by clearing its free-block head pointer. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdInitLnkVramMan(NnsGfdLnkVramBlock **free_list)
{
    *free_list = 0;
}
