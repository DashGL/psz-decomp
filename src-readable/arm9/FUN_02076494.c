// FUN_02076494 - readable. matched: src/arm9/FUN_02076494.c
/* Mark a resolved field prop as despawned/detached, or release its handle if already missing. */
#include <psz_gameplay_v4.h>

void FieldProp_DespawnOrDetach(void *mgr, FieldPropSpawnSource *src, FieldPropTargetRef *target)
{
    FieldPropInstance *prop;

    if (src->kind_desc[0] == 0) {
        prop = Gp4_FieldHandleResolveObj(mgr, target->handle);
        if (!prop) {
            Gp4_ReleasePropInstance(prop);
            return;
        }
        prop->flags |= FIELD_PROP_FLAG_DESPAWN;
        prop->state = FIELD_PROP_STATE_DETACHED;
        Gp4_DetachPropInstance(prop);
    } else {
        prop = Gp4_FieldHandleResolveObj(mgr, target->handle);
        if (!prop) {
            FieldHandleTable_ReleaseEntry(mgr, target->handle);
            return;
        }
        prop->flags |= FIELD_PROP_FLAG_DESPAWN;
        prop->state = FIELD_PROP_STATE_DETACHED;
        Gp4_DetachPropInstance(prop);
    }
}
