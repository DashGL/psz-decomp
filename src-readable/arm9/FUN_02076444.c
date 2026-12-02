// FUN_02076444 - readable. matched: src/arm9/FUN_02076444.c
/* Resolve a prop instance from a spawn descriptor and copy its computed position and rotation. */
#include <psz_gameplay_v4.h>

void FieldProp_ApplySpawnTransform(void *mgr, FieldPropSpawnSource *src, FieldPropTargetRef *target)
{
    s8 *kind_desc = src->kind_desc;
    FieldPropInstance *prop;
    VecFx32 spawn_pos;
    MtxFx33 spawn_rot;

    if (kind_desc[0] == 0)
        prop = target->direct_obj;
    else
        prop = Gp4_FieldHandleResolveObj(mgr, target->handle);
    if (prop) {
        Gp4_FieldPropCalcSpawnXform(mgr, kind_desc, &spawn_pos, &spawn_rot);
        prop->pos = spawn_pos;
        prop->rot = spawn_rot;
    }
}
