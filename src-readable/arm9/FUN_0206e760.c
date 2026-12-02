// FUN_0206e760 - readable. matched: src/arm9/FUN_0206e760.c
/* Construct a FieldTask via base-then-derived vtable setup and set its active bit. */
#include <psz_field_ai.h>

extern u8 g_FieldTaskBaseVtable[];
extern u8 g_FieldTaskVtable[];

FieldTask *FieldTask_Ctor(FieldTask *task)
{
    task->vtable = g_FieldTaskBaseVtable;
    task->flags = 0;
    task->vtable = g_FieldTaskVtable;
    task->flags |= FIELD_TASK_FLAG_ACTIVE;
    return task;
}
