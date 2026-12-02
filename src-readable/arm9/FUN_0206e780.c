// FUN_0206e780 - readable. matched: src/arm9/FUN_0206e780.c
/* Free a FieldTask instance (variant A) and return the original pointer. */
#include <psz_field_ai.h>

FieldTask *FieldTask_DeleteA(FieldTask *task)
{
    psz_delete(task);
    return task;
}
