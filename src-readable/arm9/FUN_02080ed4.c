// FUN_02080ed4 - readable. matched: src/arm9/FUN_02080ed4.c
/* Return 1 when the current top-level GameStateManager state is 4 or 5. */
#include <psz_status.h>

int StageData_IsActiveGameState(void)
{
    if (StageData_IsGameStateInActiveRange(GameStateManager_GetInstance()))
        return 1;
    return 0;
}
