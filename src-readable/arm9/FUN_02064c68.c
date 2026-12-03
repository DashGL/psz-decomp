// FUN_02064c68 - readable. matched: src/arm9/FUN_02064c68.c
/* Reassemble a fragmented child request packet piece and return the full buffer once complete. */
#include "psz_nitro_arm_v5.h"

void *MBi_ReceiveRequestDataPiece(const u8 *packet, s32 aid)
{
    s32 child_idx;
    s32 piece_idx;
    if (!g_MbReqPieceWork.table)
        return 0;
    piece_idx = packet[2];
    if (piece_idx > g_MbReqPieceWork.max_piece_idx)
        return 0;
    child_idx = aid - 1;
    MI_CpuCopy8(packet + 3,
                MB_REQ_PIECE_DEST(g_MbReqPieceWork.table, child_idx, piece_idx, g_MbReqPieceWork.piece_size),
                g_MbReqPieceWork.piece_size);
    g_MbReqPieceWork.table->received_mask[child_idx] |= (1u << piece_idx);
    if (MBi_IsRequestDataComplete(aid))
        return MB_REQ_PIECE_BUF(g_MbReqPieceWork.table, child_idx);
    return 0;
}
