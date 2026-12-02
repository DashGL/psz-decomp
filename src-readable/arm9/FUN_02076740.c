// FUN_02076740 - readable. matched: src/arm9/FUN_02076740.c
/* Destruct a FieldSwitchObj: stop sound, tear down its four sub-models, trap base, and scene node. */
#include <psz_gameplay_v4.h>

FieldSwitchObj *FieldSwitchObj_Dtor(FieldSwitchObj *sw)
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
    return sw;
}
