// FUN_02082050 - readable. matched: src/arm9/FUN_02082050.c
/* Attempt to place up to max_branches adjacent rooms from a shuffled direction deck. */
#include <psz_gameplay_v4.h>

u32 RoomGenCtx_PlaceBranches(RoomGenCtx *ctx, void *room_entry, u32 max_branches)
{
    RoomDirDeck dir_deck;
    u32 placed_cnt = 0;

    Gp4_RoomDirDeckInit(&dir_deck);
    while (dir_deck.remaining > 0) {
        if (ctx->placed_rooms >= ctx->target_rooms)
            break;
        if (Gp4_RoomGenTryPlaceDir(ctx, room_entry, Gp4_RoomDirDeckPop(&dir_deck))) {
            placed_cnt++;
            if (placed_cnt >= max_branches)
                break;
        }
    }
    return placed_cnt;
}
