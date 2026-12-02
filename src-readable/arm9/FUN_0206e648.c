// FUN_0206e648 - readable. matched: src/arm9/FUN_0206e648.c
/* Continue the primary SceneRenderObj update chain through vtable slot 3. */
#include <psz_field_ai.h>

void SceneRenderObj_DispatchNext(SceneRenderObj *obj)
{
    SceneRenderObj *next_obj = obj->primary_next;

    if (next_obj)
        next_obj->vtable->dispatch(next_obj);
}
