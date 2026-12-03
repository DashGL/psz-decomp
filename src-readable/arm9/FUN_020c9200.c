// FUN_020c9200 - readable. matched: src/arm9/FUN_020c9200.c
/* Allocate and initialize a GpiConnection instance, its profile table, callbacks, and RNG seed. */
#include "psz_upper_v7.h"

s32 Gpi_InitConnection(GpiConnection **out_conn, s32 product_id, s32 namespace_id, s32 partner_id)
{
    GpiConnection *new_conn;
    s32 slot_idx;
    *out_conn = 0;
    new_conn = GsMem_Alloc(GP_CONN_STRUCT_SIZE);
    if (!new_conn)
        return GP_ERR_MEMORY;
    Upper7_MemSet(new_conn, 0, GP_CONN_STRUCT_SIZE);
    new_conn->error_string[0] = 0;
    new_conn->error_code = 0;
    new_conn->info_caching = 1;
    new_conn->info_caching_buddy_only = 0;
    new_conn->simulation = 0;
    new_conn->firewall = 0;
    new_conn->product_id = product_id;
    new_conn->namespace_id = namespace_id;
    new_conn->partner_id = partner_id;
    if (!Gpi_InitProfiles(&new_conn)) {
        GsMem_Free(new_conn);
        new_conn = 0;
        return GP_ERR_MEMORY;
    }
    new_conn->disk_cache = 0;
    for (slot_idx = 0; slot_idx < GP_CALLBACK_COUNT; slot_idx++) {
        new_conn->callbacks[slot_idx].callback = 0;
        new_conn->callbacks[slot_idx].user_data = 0;
    }
    slot_idx = Gpi_ResetConnection(&new_conn);
    if (slot_idx) {
        Gpi_DestroyConnection(&new_conn);
        return slot_idx;
    }
    GsSocket_Startup();
    Upper7_SRand(UPPER7_TO_S32(GsTime_GetCurrentMs()));
    *out_conn = new_conn;
    return GP_ERR_OK;
}
