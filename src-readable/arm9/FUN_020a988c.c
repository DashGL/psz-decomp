// FUN_020a988c - readable. matched: src/arm9/FUN_020a988c.c
/* Forward an incoming packet to the active overlay-12 singleton when present. */
#include <psz_ui_v3.h>

void Overlay12_ForwardPacket(void *packet)
{
    void *inst = g_Overlay12Instance;

    if (inst)
        Overlay12_DispatchPacket(inst, packet);
}
