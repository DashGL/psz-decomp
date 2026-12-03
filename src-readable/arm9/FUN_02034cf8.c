// FUN_02034cf8 - readable. matched: src/arm9/FUN_02034cf8.c
/* Initialize an unused 2D collision zone from a circle (type 0), AABB (type 1), or OBB (type 2) parameter descriptor. */
#include "psz_game_v9.h"

static inline s32 g9_zone_is_used(G9AreaZone2DInit *zone)
{
    return G9_ENUM_BOOL(zone->flags & G9_ZONE_FLAG_ENABLED);
}

s32 AreaZone2D_InitShape(G9AreaZone2DInit *zone, G9ZoneInitParam *cfg)
{
    G9Vec2U32 axis_a, axis_b;
    s32 min_left, min_right;
    if (g9_zone_is_used(zone))
        return 0;
    switch (cfg->shape_type) {
    case G9_ZONE_SHAPE_CIRCLE:
        zone->corners[0].x = cfg->shape.circle.x;
        zone->corners[0].y = cfg->shape.circle.y;
        zone->corners[1].x = cfg->shape.circle.radius;
        zone->shape_type = G9_ZONE_SHAPE_CIRCLE;
        zone->min_x = cfg->shape.circle.x - cfg->shape.circle.radius;
        zone->min_y = cfg->shape.circle.y - cfg->shape.circle.radius;
        zone->max_x = cfg->shape.circle.x + cfg->shape.circle.radius;
        zone->max_y = cfg->shape.circle.y + cfg->shape.circle.radius;
        break;
    case G9_ZONE_SHAPE_AABB: {
        G9Box2DU32 *box = &cfg->shape.box;
        G9Vec2_Copy(&zone->min_x, &box->min_pt);
        G9Vec2_Copy(&zone->max_x, &box->max_pt);
        zone->shape_type = G9_ZONE_SHAPE_AABB;
        break;
    }
    case G9_ZONE_SHAPE_QUAD:
        axis_a = cfg->shape.obb.axis_a;
        axis_b = cfg->shape.obb.axis_b;
        G9Vec2_ScaleFx(&axis_a, G9_AS_S32(cfg->shape.obb.scale_a));
        G9Vec2_ScaleFx(&axis_b, G9_AS_S32(cfg->shape.obb.scale_b));
        zone->corners[0].x = cfg->shape.obb.x - axis_a.x - axis_b.x;
        zone->corners[0].y = cfg->shape.obb.y - axis_a.y - axis_b.y;
        zone->corners[1].x = cfg->shape.obb.x - axis_a.x + axis_b.x;
        zone->corners[1].y = cfg->shape.obb.y - axis_a.y + axis_b.y;
        zone->corners[2].x = cfg->shape.obb.x + axis_a.x + axis_b.x;
        zone->corners[2].y = cfg->shape.obb.y + axis_a.y + axis_b.y;
        zone->corners[3].x = cfg->shape.obb.x + axis_a.x - axis_b.x;
        zone->corners[3].y = cfg->shape.obb.y + axis_a.y - axis_b.y;
        min_right = G9_MIN2(G9_AS_S32(zone->corners[2].x), G9_AS_S32(zone->corners[3].x));
        min_left = G9_MIN2(G9_AS_S32(zone->corners[0].x), G9_AS_S32(zone->corners[1].x));
        zone->min_x = G9_AS_U32(G9_MIN2(min_left, min_right));
        min_right = G9_MIN2(G9_AS_S32(zone->corners[2].y), G9_AS_S32(zone->corners[3].y));
        min_left = G9_MIN2(G9_AS_S32(zone->corners[0].y), G9_AS_S32(zone->corners[1].y));
        zone->min_y = G9_AS_U32(G9_MIN2(min_left, min_right));
        min_right = G9_MAX2(G9_AS_S32(zone->corners[2].x), G9_AS_S32(zone->corners[3].x));
        min_left = G9_MAX2(G9_AS_S32(zone->corners[0].x), G9_AS_S32(zone->corners[1].x));
        zone->max_x = G9_AS_U32(G9_MAX2(min_left, min_right));
        min_right = G9_MAX2(G9_AS_S32(zone->corners[2].y), G9_AS_S32(zone->corners[3].y));
        min_left = G9_MAX2(G9_AS_S32(zone->corners[0].y), G9_AS_S32(zone->corners[1].y));
        zone->max_y = G9_AS_U32(G9_MAX2(min_left, min_right));
        zone->shape_type = G9_ZONE_SHAPE_QUAD;
        break;
    default:
        return 0;
    }
    zone->flags |= G9_ZONE_FLAG_ENABLED;
    return 1;
}
