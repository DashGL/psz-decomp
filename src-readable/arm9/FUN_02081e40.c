// FUN_02081e40 - readable. matched: src/arm9/FUN_02081e40.c
/* Construct a procedural room generator context, initializing its queues, grid, and room bounds. */
#include <psz_gameplay_v4.h>

RoomGenCtx *RoomGenCtx_Ctor(RoomGenCtx *ctx)
{
    Gp4_RoomGenBaseInit(ctx);
    Gp4_RoomQueueInit(&ctx->open_queue);
    Gp4_RoomQueueInit(&ctx->placed_queue);
    Gp4_RoomGenGridInit(ctx->grid_data);
    ctx->placed_rooms = 0;
    ctx->target_rooms = 0;
    ctx->start_x = -1;
    ctx->start_y = -1;
    ctx->goal_x = -1;
    ctx->goal_y = -1;
    ctx->branch_a = 0;
    ctx->branch_b = 0;
    ctx->branch_c = 0;
    ctx->branch_d = 0;
    return ctx;
}
