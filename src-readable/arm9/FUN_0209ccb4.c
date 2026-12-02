// FUN_0209ccb4 - readable. matched: src/arm9/FUN_0209ccb4.c
/* Attach an observer node to the global quest manager's observer list. */
#include <psz_ui_v5.h>

void QuestMgr_AttachObserver(void *observer_node, u32 unused_arg)
{
    QuestMgr_AddObserver(QuestMgr_GetInstance(), observer_node);
}
