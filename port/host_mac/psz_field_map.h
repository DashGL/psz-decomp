/* Shared live Field Grid Map snapshot for Phantasy Star Zero (v0.6.1+).
 *
 * Populated inside the game module (port/shim/gamestate_entries.c) directly from
 * live ARM9 Dungeon MapManager (FUN_020b77e4) & StageManager (DAT_02108c64) RAM,
 * toggled on/off with SELECT without pausing gameplay so players can reference
 * the room grid while backtracking.
 *
 * Fixed 32-bit little-endian layout (328 bytes, no pointers) shared across
 * Desktop (Windows/Linux/macOS SDL2), Web (HTML5 Canvas), Android, and PS Vita.
 */
#ifndef PSZ_FIELD_MAP_H
#define PSZ_FIELD_MAP_H

#ifdef PSZ_PORT_HOST_API_H
typedef s8  psz_m_s8_t;
typedef u8  psz_m_u8_t;
typedef s32 psz_m_i32_t;
#else
#include <stdint.h>
typedef int8_t  psz_m_s8_t;
typedef uint8_t psz_m_u8_t;
typedef int32_t psz_m_i32_t;
#endif

#define PSZ_MAP_MAX_ROOMS 36

/* Room flags */
#define PSZ_MAP_FLAG_CURRENT     0x01u
#define PSZ_MAP_FLAG_WARP_NEXT   0x02u
#define PSZ_MAP_FLAG_WARP_BACK   0x04u
#define PSZ_MAP_FLAG_ARROW_BOSS  0x08u
#define PSZ_MAP_FLAG_ARROW_EXIT  0x10u
#define PSZ_MAP_FLAG_STATE_HEAL  0x20u
#define PSZ_MAP_FLAG_STATE_EVENT 0x40u

/* 2-bit door states packed in PszMapRoom.doors:
 * bits 0..1 = North (0x0000), 2..3 = East (0x4000), 4..5 = South (0x8000), 6..7 = West (0xc000) */
#define PSZ_MAP_DOOR_NONE   0u
#define PSZ_MAP_DOOR_OPEN   1u
#define PSZ_MAP_DOOR_LOCKED 2u
#define PSZ_MAP_DOOR_KEY    3u

typedef struct {
    psz_m_s8_t  col;
    psz_m_s8_t  row;
    psz_m_u8_t  flags;
    psz_m_u8_t  doors;
    psz_m_u8_t  arrow_dir;
    psz_m_u8_t  party_mask;
    psz_m_u8_t  pad[2];
} PszMapRoom; /* 8 bytes */

typedef struct {
    psz_m_i32_t visible;     /* 1 = SELECT grid overlay active in GS==1 HUD==0 */
    psz_m_i32_t is_grid;     /* 1 = dungeon grid, 0 = single-room/City/Boss */
    psz_m_i32_t room_count;  /* 0..PSZ_MAP_MAX_ROOMS */
    psz_m_i32_t cur_col;     /* Current room col (-1 if none) */
    psz_m_i32_t cur_row;     /* Current room row (-1 if none) */
    psz_m_i32_t min_col;     /* Discovered bounding box for auto-centering */
    psz_m_i32_t max_col;
    psz_m_i32_t min_row;
    psz_m_i32_t max_row;
    psz_m_i32_t player_yaw;  /* Grid-aligned local player heading (0..65535) */
    PszMapRoom  rooms[PSZ_MAP_MAX_ROOMS]; /* 288 bytes */
} PszFieldMapState; /* 328 bytes total */

#endif /* PSZ_FIELD_MAP_H */
