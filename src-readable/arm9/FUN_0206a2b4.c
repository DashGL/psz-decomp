// FUN_0206a2b4 - readable. matched: src/arm9/FUN_0206a2b4.c
/* Convert a signed decibel attenuation into hardware sound volume register data and shift level. */
#include <psz_nns_g3d.h>

u16 SND_CalcDecibelSquare(s32 decibel)
{
    u32 shift_level;
    u32 gain_byte;

    if (decibel < SND_DB_MIN)
        decibel = SND_DB_MIN;
    else if (decibel > SND_DB_MAX)
        decibel = SND_DB_MAX;
    gain_byte = g_SndDecibelSquareTable[decibel - SND_DB_MIN];
    if (decibel < SND_DB_SHIFT_3_THRESH)
        shift_level = 3;
    else if (decibel < SND_DB_SHIFT_2_THRESH)
        shift_level = 2;
    else if (decibel < SND_DB_SHIFT_1_THRESH)
        shift_level = 1;
    else
        shift_level = 0;
    return NNS3D_U16_VAL(gain_byte | (shift_level << 8));
}
