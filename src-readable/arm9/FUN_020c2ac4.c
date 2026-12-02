// FUN_020c2ac4 - readable. matched: src/arm9/FUN_020c2ac4.c
/* Deleting destructor for a 2D display object base: free the object and return it. */
#include <psz_engine_v4.h>

G2dObjBase *G2dObjBase_Delete(G2dObjBase *obj)
{
    psz_delete(obj);
    return obj;
}
