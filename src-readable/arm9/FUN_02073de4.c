// FUN_02073de4 - readable. matched: src/arm9/FUN_02073de4.c
/* Construct the network event dispatch manager, initialize its 4 channels, and attach its packet transport callbacks. */
#include "psz_game_v8.h"

G8NetDispatchMgr *NetDispatchMgr_Ctor(G8NetDispatchMgr *mgr, void *parent)
{
    G8NetDispatchChannel *chan;
    G8NetTransport *xport;
    G8BaseObj_Init(mgr, parent);
    mgr->vtable = &g_G8NetDispatchVtable;
    mgr->active_flag = 0;
    mgr->state_24 = 0;
    mgr->state_28 = 0;
    mgr->transport = 0;
    mgr->state_30 = 0;
    mgr->state_34 = 0;
    mgr->state_38 = 0;
    mgr->state_3c = 0;
    mgr->state_40 = 0;
    mgr->state_44 = 0;
    G8NetDispatch_InitSub(mgr->sub_obj);
    chan = mgr->channels;
    do {
        G8NetDispatch_InitChannel(chan);
        chan++;
    } while (chan < &mgr->channels[G8_NET_DISPATCH_CHANNELS]);
    G8_ArmCpuFill8(mgr->tail_flags, 0, sizeof(mgr->tail_flags));
    mgr->config_id = g_G8NetDispatchConfig[0];
    xport = psz_new(G8_NET_TRANSPORT_SIZE);
    if (xport)
        xport = G8NetTransport_Init(xport, G8_NET_TRANSPORT_ARG_A,
                                    G8_NET_TRANSPORT_ARG_B, G8_NET_TRANSPORT_ARG_C);
    mgr->transport = xport;
    if (xport) {
        xport->on_packet = NetEventTable_Dispatch;
        mgr->transport->on_event = G8NetTransport_OnEvent;
    }
    G8NetDispatch_PostInit();
    return mgr;
}
