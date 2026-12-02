// FUN_02080eec - readable. matched: src/arm9/FUN_02080eec.c
/* Allocate and construct a 192-byte StagePortalObj from source_arg. */
#include <psz_status.h>

StagePortalObj *StagePortal_Create(void *source_arg)
{
    StagePortalObj *portal = psz_new(STAGE_PORTAL_OBJ_BYTES);

    if (portal)
        portal = StagePortal_Ctor(portal, source_arg);
    return portal;
}
