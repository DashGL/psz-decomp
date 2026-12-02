// FUN_020128c8 - readable. matched: src/arm9/FUN_020128c8.c
/* Unpack the animation bank payload immediately following an 8-byte G2D binary block header. */
#include <psz_sdk_arm.h>

void NNS_G2dUnpackAnimBankBlock(NnsG2dBinaryBlockHeader *anim_block)
{
    NNS_G2dUnpackAnimBankData(anim_block->payload);
}
