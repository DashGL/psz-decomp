// FUN_02073d6c - readable. matched: src/arm9/FUN_02073d6c.c
/* Deleting destructor for a base network client: release helper, base task, and task memory. */
#include <psz_gameplay_v4.h>

NetClientBase *NetClientBase_Delete(NetClientBase *client)
{
    client->vtable = g_NetClientBaseVtbl;
    if (client->helper) {
        NetClientHelper *helper = client->helper;
        if (helper)
            helper->vtable[1](helper);
        client->helper = 0;
    }
    Gp4_NetTaskBaseDtor(client);
    Gp4_FreeTaskMem(client);
    return client;
}
