// FUN_020995c8 - readable. matched: src/arm9/FUN_020995c8.c
/* Free all eight cached NPC data buffers and delete the NPC data store's backing allocator object. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

NpcDataStore *NpcDataStore_Dtor(NpcDataStore *store)
{
    NpcDataStore_FreeBuf(store, store->buf_a);
    NpcDataStore_FreeBuf(store, store->buf_b);
    NpcDataStore_FreeBuf(store, store->buf_c);
    NpcDataStore_FreeBuf(store, store->buf_d);
    NpcDataStore_FreeBuf(store, store->buf_e);
    NpcDataStore_FreeBuf(store, store->buf_f);
    NpcDataStore_FreeBuf(store, store->buf_g);
    NpcDataStore_FreeBuf(store, store->buf_h);
    if (store->allocator) {
        delete store->allocator;
        store->allocator = 0;
    }
    return store;
}

#ifdef __cplusplus
}
#endif
