// FUN_02056410 - readable. matched: src/arm9/FUN_02056410.c
/* Copy any cached bytes matching the current CARD ROM transfer offset and report if bytes remain. */
#include "psz_nitro_arm_v5.h"

s32 CARDi_ReadFromCache(CardRomCacheReq *cache_req)
{
    CardCommonState *card_work = &g_CardCommon;
    u32 page_base = card_work->src_offset & CARD_ROM_PAGE_MASK;
    if (page_base == cache_req->page_offset) {
        u32 page_off = card_work->src_offset - page_base;
        u32 copy_len = CARD_ROM_PAGE_SIZE - page_off;
        if (copy_len > card_work->remaining_len)
            copy_len = card_work->remaining_len;
        MI_CpuCopy8(cache_req->page_buf + page_off, N5_PTR(card_work->dst_addr), copy_len);
        card_work->src_offset += copy_len;
        card_work->dst_addr += copy_len;
        card_work->remaining_len -= copy_len;
    }
    return card_work->remaining_len ? 1 : 0;
}
