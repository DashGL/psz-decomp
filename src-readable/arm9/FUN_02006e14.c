// FUN_02006e14 - readable. matched: src/arm9/FUN_02006e14.c
/* Tail-call wrapper forwarding pow(base, exp) to the IEEE-754 power implementation. */
#include <psz_sdk_arm_v3.h>

double MSL_Pow(double base, double exp)
{
    return MSL_PowCore(base, exp);
}
