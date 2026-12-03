// FUN_02034ee0 - readable. matched: src/arm9/FUN_02034ee0.c
/* Test whether a 2D point falls inside an active circle, AABB, or quad zone, returning 0 (miss), 1, or 2 (alt flag). */
#include "psz_game_v9.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

s32 AreaZone2D_TestPoint(const G9AreaZone2D *zone, const G9Vec2Fx *point)
{
    s32 zone_result = 0;
    if (zone->IsEnabled()) {
        s32 inside = 0;
        if (zone->InBounds(point->x, point->y)) {
            switch (zone->shape) {
            case G9_ZONE_SHAPE_CIRCLE: {
                G9FixedVal radius(zone->pts[1].x);
                s32 px = point->x;
                s32 cx = zone->pts[0].x;
                s32 cy = G9_VOL_LOAD_S32(zone->pts[0].y);
                s32 py = point->y;
                s32 dx = cx - px;
                s32 dy = cy - py;
                G9FixedVal rad_sq = G9Fixed_Mul(radius, radius);
                s32 dist_sq = g9_fx_mul(dx, dx) + g9_fx_mul(dy, dy);
                if (g9_fx_lt(dist_sq, rad_sq.raw))
                    inside = 1;
                break;
            }
            case G9_ZONE_SHAPE_AABB:
                inside = 1;
                break;
            case G9_ZONE_SHAPE_QUAD:
                if (G9Geom_PointInQuad2D(point,
                                         G9Vec2Fx(zone->pts[0].x, zone->pts[0].y),
                                         G9Vec2Fx(zone->pts[1].x, zone->pts[1].y),
                                         G9Vec2Fx(zone->pts[2].x, zone->pts[2].y),
                                         G9Vec2Fx(zone->pts[3].x, zone->pts[3].y)))
                    inside = 1;
                break;
            }
        }
        if (inside) {
            if (zone->IsAltResult())
                zone_result = 2;
            else
                zone_result = 1;
        }
    }
    return zone_result;
}

#ifdef __cplusplus
}
#endif
