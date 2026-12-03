// FUN_020d6374 - readable. matched: src/arm9/FUN_020d6374.c
/* Allocate or select a QR2 record, initialize callbacks/instance key/buffers, and resolve the master server address. */
#include "psz_arm9_final_d.h"

int FdQr2_InitInternal(FdQr2Rec **qrec_out, int sock, int qport, const char *gamename, const char *secret_key,
                       int is_public, int nat_neg, FdQr2ServerKeyCb server_cb, FdQr2RowKeyCb player_cb,
                       FdQr2RowKeyCb team_cb, FdQr2KeyListCb keylist_cb, FdQr2CountCb count_cb,
                       FdQr2AddErrorCb err_cb, void *udata)
{
    char master_host[0x40];
    int idx, resolved;
    FdQr2Rec *qrec;

    if (!qrec_out)
        qrec = &FdQr2_StaticRecDat;
    else {
        *qrec_out = FdGs_Malloc(sizeof(FdQr2Rec));
        qrec = *qrec_out;
    }
    FdCrt_SRand(FD_AS_INT(FdGs_CurrentTime()));
    FdCrt_StrCpy(qrec->gamename, gamename);
    FdCrt_StrCpy(qrec->secret_key, secret_key);
    qrec->qport = qport;
    qrec->last_hb_time = 0;
    qrec->last_ka_time = 0;
    qrec->hb_sock = sock;
    qrec->listed_state = 1;
    qrec->udata = udata;
    qrec->server_key_cb = server_cb;
    qrec->player_key_cb = player_cb;
    qrec->team_key_cb = team_cb;
    qrec->key_list_cb = keylist_cb;
    qrec->count_cb = count_cb;
    qrec->add_error_cb = err_cb;
    qrec->natneg_cb_reg = 0;
    qrec->client_msg_cb = 0;
    qrec->nn_internal_cb = 0;
    qrec->is_public = is_public;
    qrec->read_socket = 0;
    qrec->nat_negotiate = nat_neg;
    qrec->public_ip = 0;
    qrec->public_port = 0;
    qrec->public_addr_cb = 0;
    qrec->user_state_changed = 0;
    qrec->backend_options = 0;
    for (idx = 0; idx < 4; idx++)
        qrec->instance_key[idx] = FdCrt_Rand() % 0xff;
    for (idx = 0; idx < 10; idx++)
        qrec->client_msg_keys[idx] = -1;
    qrec->cur_msg_key = 0;
    FdCrt_MemSet(qrec->client_msgs, 0, sizeof(qrec->client_msgs));
    FdQr2_RegisterStdKeys();
    if (is_public) {
        char custom_ch = FdQr2_CustomMasterHostDat[0];
        if (!custom_ch)
            FdCrt_Sprintf(master_host, FdQr2_MasterHostFmtDat, gamename);
        resolved = FdQr2_ResolveMasterAddr(custom_ch ? FdQr2_CustomMasterHostDat : master_host, 0x6cfc, &qrec->hb_addr, 0);
    } else
        resolved = 1;
    if (!resolved)
        return 3;
    return 0;
}
