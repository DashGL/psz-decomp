// FUN_02073d44 - readable. matched: src/arm9/FUN_02073d44.c
/* Destruct a base network client by deleting its helper object and calling the task base dtor. */
#include <psz_gameplay_v4.h>

NetClientBase *NetClientBase_Dtor(NetClientBase *client)
{
    client->vtable = g_NetClientBaseVtbl;
    if (client->helper) {
        NetClientHelper *helper = client->helper;
        if (helper)
            helper->vtable[1](helper);
        client->helper = 0;
    }
    Gp4_NetTaskBaseDtor(client);
    return client;
}
