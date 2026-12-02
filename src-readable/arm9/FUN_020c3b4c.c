// FUN_020c3b4c - readable. matched: src/arm9/FUN_020c3b4c.c
/* Allocate a 32-byte aligned VRAM node from one of three bank pools and append it to the bank list. */
#include <psz_engine_v5.h>

VramPoolNode *VramBankPool_AllocNode(VramBankPool *pool, s32 bank_idx,
                                     u32 byte_size, u32 reserved_bytes)
{
    VramPoolNode *alloc_node;
    s32 slot_idx;

    if (bank_idx < 0 || bank_idx >= VRAM_BANK_COUNT)
        return 0;
    alloc_node = 0;
    for (slot_idx = 0; slot_idx < VRAM_NODES_PER_BANK; slot_idx++) {
        if (!pool->nodes[bank_idx][slot_idx].active) {
            alloc_node = &pool->nodes[bank_idx][slot_idx];
            alloc_node->active = 1;
            alloc_node->bank = bank_idx;
            break;
        }
    }
    if (!alloc_node)
        return 0;
    if (bank_idx < 0 || bank_idx >= VRAM_BANK_COUNT)
        bank_idx = VRAM_BANK_COUNT - 1;
    if (!pool->tail[bank_idx])
        pool->tail[bank_idx] = alloc_node;
    byte_size = ENG5_ALIGN_UP_32(byte_size);
    reserved_bytes = ENG5_ALIGN_UP_32(reserved_bytes);
    alloc_node->base = pool->tail[bank_idx]->base + pool->tail[bank_idx]->size;
    alloc_node->used = 0;
    alloc_node->size = byte_size;
    alloc_node->reserved = reserved_bytes;
    pool->tail[bank_idx]->next = alloc_node;
    alloc_node->prev = pool->tail[bank_idx];
    alloc_node->next = 0;
    pool->tail[bank_idx] = alloc_node;
    return alloc_node;
}
