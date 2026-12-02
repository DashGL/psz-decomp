// FUN_020780b4 - readable. matched: src/arm9/FUN_020780b4.c
/* Allocate and construct the global QuestRngHolder and store it in the global pointer. */
#include <psz_gameplay_v3.h>

void QuestRng_CreateGlobal(void)
{
    QuestRngHolder *holder = psz_new(sizeof(QuestRngHolder));
    if (holder)
        holder = QuestRng_Ctor(holder);
    g_QuestRngHolder = holder;
}
