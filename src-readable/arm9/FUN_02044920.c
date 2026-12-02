// FUN_02044920 - readable. matched: src/arm9/FUN_02044920.c
/* Destroy a ColliderTrigger by releasing its collision handle and returning trigger. */
#include <psz_model3d.h>

ColliderShape *ColliderTrigger_Dtor(ColliderShape *trigger)
{
    ColliderShape_Release(trigger);
    return trigger;
}
