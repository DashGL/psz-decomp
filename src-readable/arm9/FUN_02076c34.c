// FUN_02076c34 - readable. matched: src/arm9/FUN_02076c34.c
/* Allocate and construct a 76-byte stage portal object. */
#include <psz_action_ui.h>

void *StagePortalObj_Create(void *init_arg)
{
    void *portal = psz_new(STAGE_PORTAL_SUB_OBJ_SIZE);

    if (portal)
        portal = StagePortal_Ctor(portal, init_arg);
    return portal;
}
