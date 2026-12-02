// FUN_0209ccc4 - readable. matched: src/arm9/FUN_0209ccc4.c
/* Detach an observer node from the global quest manager's observer list. */
#include <psz_ui_v5.h>

void QuestMgr_DetachObserver(void *observer_node, u32 unused_arg)
{
    QuestMgr_RemoveObserver(QuestMgr_GetInstance(), observer_node);
}
