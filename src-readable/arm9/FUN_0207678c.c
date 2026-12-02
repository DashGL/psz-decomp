// FUN_0207678c - readable. matched: src/arm9/FUN_0207678c.c
/* Deleting destructor for a FieldSwitchObj: tear down sound, sub-models, bases, and free self. */
#include <psz_gameplay_v4.h>

FieldSwitchObj *FieldSwitchObj_Delete(FieldSwitchObj *sw)
{
    sw->vtable = g_FieldSwitchVtbl;
    sw->trap_base.vtable = g_FieldSwitchSubVtbl;
    FieldSwitchObj_ReleaseSound(sw);
    Gp4_SubModelNodeDtor(sw->node_d);
    Gp4_SubModelNodeDtor(sw->node_c);
    Gp4_SubModelNodeDtor(sw->node_b);
    Gp4_SubModelNodeDtor(sw->node_a);
    FieldTrapBase_Unregister(&sw->trap_base);
    Gp4_SceneNodeBaseDtor(sw);
    psz_delete(sw);
    return sw;
}
