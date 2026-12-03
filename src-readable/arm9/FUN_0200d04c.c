// FUN_0200d04c - readable. matched: src/arm9/FUN_0200d04c.c
/* Return whether the lid-sleep handler has turned off the screen backlights. */
#include "psz_arm9_final_a.h"

int FaApp_IsBacklightOff(void)
{
    return g_FaAppCtxBacklightWords[4];
}
