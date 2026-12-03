// FUN_020cae6c - readable. matched: src/arm9/FUN_020cae6c.c
/* Remove a buddy profile's status and info records, optionally send a server delete command, and reindex buddies. */
#include "psz_game_v10.h"

int GpBuddy_RemoveProfile(void *conn, int profile_id, int send_del)
{
    G10GpProfileNode *profile;
    G10GpConnInner *inner = ((G10GpConn *)conn)->inner;
    int buddy_idx;

    if (!G10_GpLookupProfile(conn, profile_id, &profile)) {
        G10_GpSetErrorString(conn, G10_GpErrBuddyNotFound);
        return G10_GP_ERR_BAD_PARAM;
    }
    if (send_del == 1) {
        G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagDelBuddy);
        G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagDelSessKey);
        G10_GpBufAppendInt(conn, &inner->send_buf, inner->sess_key);
        G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagDelProfileId);
        G10_GpBufAppendInt(conn, &inner->send_buf, profile->profile_id);
        G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagDelFinal);
    }
    if (profile->status) {
        buddy_idx = G10_PEER_WORD_AT(profile->status, 0);
        if (buddy_idx < 0)
            G10_AssertFail(G10_GpAssertBuddyIdx, G10_GpAssertBuddyMsg, G10_GpAssertBuddyFile, 0x399);
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->status, 8)));
        G10_PEER_WORD_AT(profile->status, 8) = 0;
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->status, 12)));
        G10_PEER_WORD_AT(profile->status, 12) = 0;
        G10_GsFree(profile->status);
        profile->status = 0;
        if (G10_GpProfileIsEmpty(profile))
            G10_GpProfileRemove(conn, profile);
        --inner->buddy_count;
        if (inner->buddy_count < 0)
            G10_AssertFail(G10_GpAssertBuddyCount, G10_GpAssertBuddyMsg, G10_GpAssertBuddyFile, 0x3a0);
        G10_GpTableClearStep(conn, G10_FN_PTR(G10_GpBuddyReindexCb), buddy_idx);
    }
    if (profile->info) {
        buddy_idx = G10_PEER_WORD_AT(profile->info, 0);
        if (buddy_idx < 0)
            G10_AssertFail(G10_GpAssertBuddyIdx, G10_GpAssertBuddyMsg, G10_GpAssertBuddyFile, 0x3aa);
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->info, 8)));
        G10_PEER_WORD_AT(profile->info, 8) = 0;
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->info, 12)));
        G10_PEER_WORD_AT(profile->info, 12) = 0;
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->info, 16)));
        G10_PEER_WORD_AT(profile->info, 16) = 0;
        G10_GsFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->info, 20)));
        G10_PEER_WORD_AT(profile->info, 20) = 0;
        G10_GsFree(profile->info);
        profile->info = 0;
        /* ROM reloads profile->info (0) and reads +0x38 immediately after clearing it. */
        if (G10_PEER_WORD_AT(profile->info, 0x38)) {
            G10_DArrayFree(G10_AS_VOID_PTR(G10_PEER_WORD_AT(profile->info, 0x38)));
            G10_PEER_WORD_AT(profile->info, 0x38) = 0;
        }
        if (G10_GpProfileIsEmpty(profile))
            G10_GpProfileRemove(conn, profile);
        --inner->buddy_count;
        if (inner->buddy_count < 0)
            G10_AssertFail(G10_GpAssertBuddyCount, G10_GpAssertBuddyMsg, G10_GpAssertBuddyFile, 0x3b9);
        G10_GpTableClearStep(conn, G10_FN_PTR(G10_GpBuddyReindexCb), buddy_idx);
    }
    return G10_GP_RESULT_OK;
}
