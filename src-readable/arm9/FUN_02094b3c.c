// FUN_02094b3c - readable. matched: src/arm9/FUN_02094b3c.c
/* Tear down a network player actor in place, restoring its vtables and releasing sub-objects. */
#include <psz_ui_v4.h>

NetPlayerActor *NetPlayerActor_Dtor(NetPlayerActor *actor)
{
    actor->vtable_main = g_NetPlayerVtableMain;
    actor->vtable_iface = g_NetPlayerVtableIface;
    actor->vtable_net = g_NetPlayerVtableNet;
    actor->vtable_sound = g_NetPlayerVtableSound;
    NetPlayerActor_ReleaseSubs(actor);
    NetPlayerSound_Release(&actor->sound_ctrl);
    NetPlayerSub_Dtor(&actor->vtable_sound);
    PlayerBase_Dtor(actor);
    return actor;
}
