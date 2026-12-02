// FUN_0208902c - readable. matched: src/arm9/FUN_0208902c.c
/* Dispatch the network state object either to its special tag-0x11 handler or its member-function table. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern const NetStateHandlerTableCpp g_NetStateHandlers;

extern "C" {
void NetStateObj_Dispatch(NetStateObjCpp *state_obj)
{
    if (state_obj->state_tag == 0x11)
        NetStateObj_HandleSpecial(state_obj);
    else {
        NetStateHandlerTableCpp handler_tbl = g_NetStateHandlers;

        (state_obj->*handler_tbl.handlers[state_obj->handler_idx])();
    }
}
}
#endif
