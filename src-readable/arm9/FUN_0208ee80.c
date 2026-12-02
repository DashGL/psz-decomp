// FUN_0208ee80 - readable. matched: src/arm9/FUN_0208ee80.c
/* Destroy a StageSwitch base object without freeing its storage. */
#include <psz_net.h>

StageSwitch *StageSwitch_Dtor(StageSwitch *sw)
{
    StageObjBase_Dtor(sw);
    return sw;
}
