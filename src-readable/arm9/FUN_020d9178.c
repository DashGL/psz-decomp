// FUN_020d9178 - readable. matched: src/arm9/FUN_020d9178.c
/* Initialize a GameSpy ServerList object with game credentials, callback, key/ref tables, and socket startup. */
#include "psz_arm9_final_d.h"

void FdSb_ServerListInit(FdSbServerList *list, const char *query_for, const char *query_from, const char *secret_key,
                         int query_ver, int force_init, FdSbListCb list_cb, int cb_instance)
{
    if (!list)
        FdCrt_AssertFail(FdSb_AssertListNonNullDat, FdSb_AssertMsgDat, FdSb_AssertFileInitDat, 0x166);
    if (force_init || FdGs_AvailableCheckDat == 1) {
        list->state = 1;
        FdSb_RefTableInit(list);
        FdSb_ServerTableInit(list);
        FdCrt_StrCpy(list->query_for_game, query_for);
        FdCrt_StrCpy(list->query_from_game, query_from);
        FdCrt_StrCpy(list->query_from_key, secret_key);
        list->list_cb = list_cb;
        list->map_loop = 0;
        if (!list_cb)
            FdCrt_AssertFail(FdSb_AssertCbNonNullDat, FdSb_AssertMsgDat, FdSb_AssertFileInitDat, 0x17c);
        list->cb_instance = cb_instance;
        list->my_public_ip = 0;
        list->sock = -1;
        list->in_buf = 0;
        list->in_buf_len = 0;
        list->key_list = 0;
        list->expected_elements = -1;
        list->num_popular_values = 0;
        list->src_ip = 0;
        list->query_from_ver = query_ver;
        *FD_AS_PTR_AS(FdSbEmptyStrByte, list->sort_key) = FdSb_EmptyByteDat;
        *FD_AS_PTR_AS(FdSbEmptyStrByte, list->last_error) = FdSb_EmptyByteDat;
        FdSb_ServerListSetError(list, &FdSb_EmptyByteDat);
        list->max_updates = 0;
        list->backend_options = 0x80;
        FdCrt_SRand(FD_AS_INT(FdGs_CurrentTime()));
        FdGs_SocketStartup();
    }
}
