// FUN_0204fd14 - readable. matched: src/arm9/FUN_0204fd14.c
/* Reset a ground-zone effect, copy its 13-word descriptor, and build its XZ circular collision shape. */
#include <psz_game_v6.h>

void EffectZone_InitShape(G6AuraEffect *zone, u32 delay_val, u32 *zone_desc,
                          VecFx32 *origin_pos, u32 radius_scale)
{
    u32 xz_pair[2];
    G6ColCircleShape shape_buf;

    EffectZone_BaseReset(zone);
    zone->delay_val = delay_val;
    zone->variant_id = 0;
    zone->sub_counter = 0;
    zone->pos = *origin_pos;
    zone->zone_words[0] = zone_desc[0];
    zone->zone_words[1] = zone_desc[1];
    zone->zone_words[2] = zone_desc[2];
    zone->zone_words[3] = zone_desc[3];
    zone->zone_words[4] = zone_desc[4];
    zone->zone_words[5] = zone_desc[5];
    zone->zone_words[6] = zone_desc[6];
    zone->zone_words[7] = zone_desc[7];
    zone->zone_words[8] = zone_desc[8];
    zone->zone_words[9] = zone_desc[9];
    zone->zone_words[10] = zone_desc[10];
    zone->zone_words[11] = zone_desc[11];
    zone->zone_words[12] = zone_desc[12];
    xz_pair[0] = G6_AS_U32(origin_pos->x);
    xz_pair[1] = G6_AS_U32(origin_pos->z);
    ColShape_BuildCircle(&shape_buf, xz_pair, radius_scale);
    ColShape_Reset(zone->shape_hdr);
    zone->shape_head = shape_buf.head;
    zone->shape_body = shape_buf.body;
    zone->shape_scale = G6_FX32_ONE;
    zone->shape_sentinel = ~0u;
    zone->zone_words[1] = zone->shape_sentinel;
    zone->zone_words[2] = G6_AS_U32(zone->pos.y);
}
