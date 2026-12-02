// FUN_0203c19c - readable. matched: src/arm9/FUN_0203c19c.c
/* Return 1 if action_code is one of the five even special-action IDs (20..28). */
#include <psz_player.h>

#ifdef __cplusplus
extern "C" {
#endif

int PlayerActor_IsEvenActionCode(int action_code)
{
    return (action_code == 20 || action_code == 22 || action_code == 24 ||
            action_code == 26 || action_code == 28);
}

#ifdef __cplusplus
}
#endif
