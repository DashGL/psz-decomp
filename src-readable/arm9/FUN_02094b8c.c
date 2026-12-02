// FUN_02094b8c - readable. matched: src/arm9/FUN_02094b8c.c
/* Destroy a network player actor, tearing down sub-objects and returning its block to the actor pool. */
#include <psz_ui_v4.h>

NetPlayerActor *NetPlayerActor_Delete(NetPlayerActor *actor)
{
    actor->vtable_main = g_NetPlayerVtableMain;
    actor->vtable_iface = g_NetPlayerVtableIface;
    actor->vtable_net = g_NetPlayerVtableNet;
    actor->vtable_sound = g_NetPlayerVtableSound;
    NetPlayerActor_ReleaseSubs(actor);
    NetPlayerSound_Release(&actor->sound_ctrl);
    NetPlayerSub_Dtor(&actor->vtable_sound);
    PlayerBase_Dtor(actor);
    psz_delete_pool(actor);
    return actor;
}
