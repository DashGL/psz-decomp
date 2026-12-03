// FUN_020526fc - readable. matched: src/arm9/FUN_020526fc.c
/* Construct a cone/sector collision sensor, precompute cosine/reciprocal bounds, clear target lists, and register handle. */
#include "psz_game_v9.h"

G9ConeSensorObj *ConeSensor_Ctor(G9ConeSensorObj *sensor, const u32 *origin_xz, u32 radius,
                                 u16 center_yaw, u16 half_arc, u8 max_hits, u8 sensor_mode)
{
    u32 scaled_radius;
    u32 col_opts[2];
    u32 recip_out;
    VecFx32 vol_desc;
    s32 slot_idx;
    sensor->vtable = g_G9SensorVtable;
    sensor->active_flag = 0;
    sensor->hit_count = 0;
    sensor->state_flag = 0;
    sensor->sensor_mode = sensor_mode;
    scaled_radius = radius;
    sensor->origin_x = origin_xz[0];
    sensor->origin_z = origin_xz[1];
    sensor->radius = radius;
    sensor->center_yaw = center_yaw;
    sensor->half_arc = half_arc;
    if (half_arc == G9_SENSOR_ANGLE_FULL)
        sensor->cos_threshold = -FX32_ONE;
    else
        sensor->cos_threshold = g_G9TrigTable[(G9_AS_S32(half_arc) >> 4) * 2 + 1];
    G9Math_ReciprocalRadius(&recip_out, &scaled_radius);
    sensor->inv_radius = scaled_radius;
    if (max_hits <= G9_SENSOR_MAX_TARGETS)
        sensor->max_hits = max_hits;
    else
        sensor->max_hits = G9_SENSOR_MAX_TARGETS;
    for (slot_idx = 0; slot_idx < G9_SENSOR_MAX_TARGETS; slot_idx++) {
        sensor->hit_ids[slot_idx] = 0;
        sensor->hit_dists[slot_idx] = 0;
        sensor->hit_flags[slot_idx] = 0;
    }
    G9ColCyl_Init(sensor->cyl_shape, &sensor->origin_x, G9_AS_S32(sensor->radius));
    G9ColVol_Init(sensor->col_vol);
    G9ColShape_Copy(sensor->col_copy, sensor->cyl_shape);
    vol_desc = g_G9SensorVolTemplate;
    crt_clear(G9_AS_U8_PTR(col_opts), sizeof(col_opts));
    switch (sensor_mode) {
    case 0: col_opts[0] = 1; break;
    case 1: col_opts[0] = 2; break;
    case 2: col_opts[0] = 3; break;
    case 3: vol_desc.y = 4; vol_desc.z = 4; col_opts[0] = 4; break;
    }
    sensor->col_handle = G9ColMgr_RegisterSensor(G9ColMgr_GetInstance(), sensor->col_vol, 1, &vol_desc, col_opts);
    G9ColMgr_SetSensorLayer(G9ColMgr_GetInstance(), sensor->col_handle, G9_SENSOR_COL_LAYER);
    return sensor;
}
