// FUN_020beb84 - readable. matched: src/arm9/FUN_020beb84.c
/* Allocate and attach reciprocal 2D collision hit nodes, releasing both on partial failure. */
#include <psz_engine_v5.h>

void Col2D_RecordReciprocalHit(s32 col_ctx, Col2dReciprocalPack *pack_a,
                               Col2dReciprocalPack *pack_b)
{
    Col2dHitNode *node_a = Col2D_AllocHitNode(Col2D_GetPool());
    Col2dHitNode *node_b = Col2D_AllocHitNode(Col2D_GetPool());

    if (node_a && node_b) {
        void *payload_a = pack_a->slot->payload;

        Col2D_FillHitNode(col_ctx, node_a, pack_a->contact_count, pack_a->hit_vec,
                          pack_b->contact_info, pack_b->contact_count, pack_b->slot->payload);
        Col2D_FillHitNode(col_ctx, node_b, pack_b->contact_count, pack_b->hit_vec,
                          pack_a->contact_info, pack_a->contact_count, payload_a);
        Col2D_AttachHitNode(col_ctx, pack_a->slot, node_a);
        Col2D_AttachHitNode(col_ctx, pack_b->slot, node_b);
    } else {
        Col2D_FreeHitNode(Col2D_GetPool(), node_a);
        Col2D_FreeHitNode(Col2D_GetPool(), node_b);
    }
}
