// FUN_0206e6c0 - readable. matched: src/arm9/FUN_0206e6c0.c
/* Recursively walk the secondary render chain and append entry at its tail. */
#include <psz_field_ai.h>

void SceneRenderObj_AppendSecondary(SceneRenderObj *head, SceneRenderObj *entry)
{
    if (!head->secondary_next) {
        head->secondary_next = entry;
        entry->secondary_prev = head;
    } else
        SceneRenderObj_AppendSecondary(head->secondary_next, entry);
}
