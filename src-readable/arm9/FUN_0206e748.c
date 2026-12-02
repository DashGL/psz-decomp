// FUN_0206e748 - readable. matched: src/arm9/FUN_0206e748.c
/* Return task when non-null and its active flag (bit 0) is set, else null. */
#include <psz_field_ai.h>

FieldTask *FieldTask_ValidateActive(FieldTask *task)
{
    int is_active;

    if (task) {
        is_active = FIELD_BOOL_INT(task->flags & FIELD_TASK_FLAG_ACTIVE);
        if (FIELD_IS_NONZERO(is_active))
            return task;
    }
    return 0;
}
