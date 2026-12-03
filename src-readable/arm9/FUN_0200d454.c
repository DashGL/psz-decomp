// FUN_0200d454 - readable. matched: src/arm9/FUN_0200d454.c
/* Update the singleton camera manager instance. */
#include "psz_arm9_final_a.h"

void FaApp_UpdateCameraRig(void)
{
    FaCameraMgr_Update(FaCameraMgr_GetInstance());
}
