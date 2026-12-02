// FUN_020c2aa8 - readable. matched: src/arm9/FUN_020c2aa8.c
/* Construct a 2D display object base with its vtable and default priority 25. */
#include <psz_engine_v4.h>

G2dObjBase *G2dObjBase_Ctor(G2dObjBase *obj)
{
    obj->vtbl = ENG4_VTBL_PTR(g_G2dObjBaseVtbl);
    obj->_unk04 = 0;
    obj->priority = G2D_OBJ_DEFAULT_PRIORITY;
    obj->_unk0c = 0;
    obj->_unk10 = 0;
    obj->_unk14 = 0;
    return obj;
}
