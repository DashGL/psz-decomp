// FUN_020116a8 - readable. matched: src/arm9/FUN_020116a8.c
/* Bind either FS-backed or memory-backed stream I/O callbacks depending on whether file_id is cached. */
#include <psz_sdk_arm_v3.h>

void NNSi_SndArcStrmSetupCallbacks(NnsV3SndArcStrmPlayer *player, u32 file_id)
{
    if (!NNS_SndArcGetFileAddress(file_id)) {
        player->open_cb = SDK_V3_U32(g_NnsSndStrmFsOpenCb);
        player->close_cb = SDK_V3_U32(g_NnsSndStrmFsCloseCb);
        player->read_cb = SDK_V3_U32(g_NnsSndStrmFsReadCb);
        player->cancel_cb = NNS_V3_STRM_CANCEL_FN(g_NnsSndStrmFsCancelCb);
    } else {
        player->open_cb = SDK_V3_U32(g_NnsSndStrmMemOpenCb);
        player->close_cb = SDK_V3_U32(g_NnsSndStrmMemCloseCb);
        player->read_cb = SDK_V3_U32(g_NnsSndStrmMemReadCb);
        player->cancel_cb = NNS_V3_STRM_CANCEL_FN(g_NnsSndStrmMemCancelCb);
    }
}
