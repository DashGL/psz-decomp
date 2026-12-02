// FUN_020780d0 - readable. matched: src/arm9/FUN_020780d0.c
/* Destroy and free the global QuestRngHolder and clear its global pointer. */
#include <psz_gameplay_v3.h>

void QuestRng_DestroyGlobal(void)
{
    QuestRngHolder *holder = g_QuestRngHolder;
    GP3_SAFE_DELETE(holder,
                    QuestRng_Dtor(holder); psz_delete(holder),
                    g_QuestRngHolder = 0);
}
