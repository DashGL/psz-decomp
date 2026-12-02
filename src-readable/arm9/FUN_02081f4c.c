// FUN_02081f4c - readable. matched: src/arm9/FUN_02081f4c.c
/* Build and finalize a seeded procedural room layout from an area descriptor and generation mode. */
#include <psz_gameplay_v4.h>

void RoomGenCtx_BuildLayout(RoomGenCtx *ctx, void *area_desc, s32 gen_mode)
{
    s32 builder[5];

    Gp4_RoomLayoutBuilderInit(builder, area_desc, &ctx->placed_queue);
    Gp4_RoomLayoutBuilderReset(builder);
    Gp4_RoomLayoutApplySeed(builder, &ctx->placed_queue, Gp4_RoomLayoutSelectSeed(builder, gen_mode));
    Gp4_RoomLayoutLinkRooms(builder, &ctx->placed_queue);
    Gp4_RoomLayoutFinalize(builder, &ctx->placed_queue);
    Gp4_RoomLayoutBuilderDtor(builder);
}
