// FUN_020821d0 - readable. matched: src/arm9/FUN_020821d0.c
/* Repeatedly shuffle and pop open rooms to expand procedural branches until target count is met. */
#include <psz_gameplay_v4.h>

void RoomGenCtx_ExpandQueue(RoomGenCtx *ctx)
{
    RoomGenQueue *open_q = &ctx->open_queue;

    while (ctx->open_queue.count) {
        void *next_room;
        u32 branch_cnt;

        Gp4_RoomQueueShuffle(open_q);
        next_room = Gp4_RoomQueuePop(open_q);
        if (!next_room)
            break;
        if (ctx->placed_rooms >= ctx->target_rooms)
            break;
        branch_cnt = RoomGenCtx_PlaceBranches(ctx, next_room,
                                              Gp4_RoomGenRollBranchCount(ctx, ctx->target_rooms - ctx->placed_rooms) + 1);
        if (branch_cnt)
            Gp4_RoomGenConsumeBranch(ctx, branch_cnt - 1);
    }
}
