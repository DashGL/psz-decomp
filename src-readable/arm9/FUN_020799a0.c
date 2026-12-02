// FUN_020799a0 - readable. matched: src/arm9/FUN_020799a0.c
/* Async completion callback that finishes loading a quest resource when the context is non-null. */
#include <psz_gameplay_v4.h>

void QuestResLoader_OnAsyncReady(QuestResLoader *loader)
{
    if (loader)
        QuestResLoader_FinishLoad(loader);
}
