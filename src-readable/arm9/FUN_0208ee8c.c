// FUN_0208ee8c - readable. matched: src/arm9/FUN_0208ee8c.c
/* Destroy a StageSwitch base object and free its storage. */
#include <psz_net.h>

StageSwitch *StageSwitch_Delete(StageSwitch *sw)
{
    StageObjBase_Dtor(sw);
    psz_delete(sw);
    return sw;
}
