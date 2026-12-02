// FUN_0206e790 - readable. matched: src/arm9/FUN_0206e790.c
/* Free a FieldTask instance (variant B) and return the original pointer. */
#include <psz_field_ai.h>

FieldTask *FieldTask_DeleteB(FieldTask *task)
{
    psz_delete(task);
    return task;
}
