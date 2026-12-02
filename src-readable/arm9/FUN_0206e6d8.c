// FUN_0206e6d8 - readable. matched: src/arm9/FUN_0206e6d8.c
/* Splice entry immediately after parent in the secondary render chain and copy layer_id. */
#include <psz_field_ai.h>

void SceneRenderObj_InsertSecondary(SceneRenderObj *parent, SceneRenderObj *entry)
{
    SceneRenderObj *old_next = parent->secondary_next;

    parent->secondary_next = entry;
    entry->secondary_prev = parent;
    entry->secondary_next = old_next;
    entry->layer_id = parent->layer_id;
    if (old_next)
        old_next->secondary_prev = entry;
}
