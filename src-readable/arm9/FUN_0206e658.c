// FUN_0206e658 - readable. matched: src/arm9/FUN_0206e658.c
/* Recursively walk the primary render chain and append entry at its tail. */
#include <psz_field_ai.h>

void SceneRenderObj_AppendPrimary(SceneRenderObj *head, SceneRenderObj *entry)
{
    if (!head->primary_next) {
        head->primary_next = entry;
        entry->primary_prev = head;
    } else
        SceneRenderObj_AppendPrimary(head->primary_next, entry);
}
