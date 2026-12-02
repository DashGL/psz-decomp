// FUN_02073d0c - readable. matched: src/arm9/FUN_02073d0c.c
/* Construct a base network client, bind its vtable/config word, and allocate its event helper. */
#include <psz_gameplay_v4.h>

NetClientBase *NetClientBase_Ctor(NetClientBase *client, void *parent)
{
    NetClientHelper *helper;

    Gp4_NetTaskBaseCtor(client, parent);
    client->vtable = g_NetClientBaseVtbl;
    client->config_word = *g_NetClientConfigWord;
    helper = psz_new(sizeof(NetClientHelper));
    if (helper)
        helper = Gp4_NetHelperCtor(helper);
    client->helper = helper;
    helper->callback = Gp4_NetClientEventHook;
    return client;
}
