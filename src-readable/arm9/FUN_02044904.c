// FUN_02044904 - readable. matched: src/arm9/FUN_02044904.c
/* Construct a ColliderTrigger by initializing its base shape and zeroing trigger fields. */
#include <psz_model3d.h>

ColliderShape *ColliderTrigger_Ctor(ColliderShape *trigger, const VecFx32 *pos, u32 rot_y)
{
    ColliderShape_Init(trigger, pos, rot_y);
    trigger->trigger_flags = 0;
    trigger->trigger_state = 0;
    trigger->mask_bits = 0;
    return trigger;
}
