// FUN_020728c4 - readable. matched: src/arm9/FUN_020728c4.c
/* Release the heap-allocated entry array owned by an ActionEntryPool. */
#include <psz_action_ui.h>

ActionEntryPool *ActionEntryPool_Dtor(ActionEntryPool *pool)
{
    psz_delete_array(pool->entries);
    return pool;
}
