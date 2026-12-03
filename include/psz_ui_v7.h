/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 15D readable layer:
 *   Group 1 (0x02088174..0x02092744): Speech/Item UI, Field HUD, Warp/Action & Spline Path
 *   Group 2 (0x0209495c..0x0209b6bc): NPC Party/AI Combat, Ally Data & Stage Hazards/Gates
 *   Group 3 (0x0209c160..0x020a37c8): Loot/Item Text, Party Status, PlayRecord & Stage Objects
 *   Group 4 (0x020a4168..0x020accf8): Lobby Preview, PictoChat UI, OAM & Player Combat/Motion
 *   Group 5 (0x020aef80..0x020b46f4): Sub-BG Menus, Boids/Swarm, Bag/Inventory, Map BFS & Drops
 */
#ifndef PSZ_UI_V7_H
#define PSZ_UI_V7_H

/* Override nitro_sdk.h / psz_core.h prototypes that need true ABI or ARM/sret
 * signatures without modifying shared headers. */
#define FUN_0200c938 _uiv7_orig_FUN_0200c938
#define FUN_0205c540 _uiv7_orig_FUN_0205c540
#define FUN_0205c86c _uiv7_orig_FUN_0205c86c
#define FUN_020654b4 _uiv7_orig_FUN_020654b4
#define FUN_0206557c _uiv7_orig_FUN_0206557c
#define FUN_020656b8 _uiv7_orig_FUN_020656b8
#define FUN_020345f0 _uiv7_orig_FUN_020345f0
#define FUN_02035408 _uiv7_orig_FUN_02035408
#define FUN_020bc2dc _uiv7_orig_FUN_020bc2dc
#define FUN_020bc418 _uiv7_orig_FUN_020bc418
#include <psz_core.h>
#undef FUN_0200c938
#undef FUN_0205c540
#undef FUN_0205c86c
#undef FUN_020654b4
#undef FUN_0206557c
#undef FUN_020656b8
#undef FUN_020345f0
#undef FUN_02035408
#undef FUN_020bc2dc
#undef FUN_020bc418

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers (keep casts, volatile, and bool-selects in header) ---- */
typedef enum UiV7SelectBool {
    UIV7_SEL_FALSE = 0,
    UIV7_SEL_TRUE  = 1
} UiV7SelectBool;

#define UIV7_FLAG_BOOL(expr)            ((expr) ? 1 : 0)
#define UIV7_FLAG_ZERO(expr)            (((expr) ? 1 : 0) == 0)
#define UIV7_IS_NONZERO(val)            ((val) != 0)
#define UIV7_ENUM_BIT(val, mask)        (((val) & (mask)) ? UIV7_SEL_TRUE : UIV7_SEL_FALSE)
#define UIV7_ENUM_BOOL(expr)            ((expr) ? UIV7_SEL_TRUE : UIV7_SEL_FALSE)
#define UIV7_ENUM_NOT(expr)             ((expr) ? UIV7_SEL_FALSE : UIV7_SEL_TRUE)
#define UIV7_KEY4_IS_EMPTY(k) \
    ((((k).bytes[0] << 24) | ((k).bytes[1] << 16) | ((k).bytes[2] << 8) | (k).bytes[3]) == -1 ? 1 : 0)
#define UIV7_SCALE_ROT_300(val, div)    ((s16)((s32)((u32)((val) / (div) % 300) << 16) / 300))
#define UIV7_LCG_MOD3_ZERO(n)           ((u32)((((n) >> 32) * 3ULL) >> 32) == 0)
#define UIV7_BG3_SET_MODE_SCROLL(b, a) \
    (*(vu16 *)0x0400000e = (u16)(((b) << 2) | (((a) << 8) | (0x80 | (*(vu16 *)0x0400000e & 0x43)))))
#define UIV7_TO_U8(val)                 ((u8)(val))
#define UIV7_TO_S8(val)                 ((s8)(val))
#define UIV7_TO_U16(val)                ((u16)(val))
#define UIV7_TO_S16(val)                ((s16)(val))
#define UIV7_TO_U32(val)                ((u32)(val))
#define UIV7_TO_S32(val)                ((s32)(val))
#define UIV7_FX32_MUL_ROUND(a, b)       ((s32)(((s64)(a) * (b) + 2048) >> 12))
#define UIV7_VOLATILE_S8(expr)          (*(volatile s8 *)&(expr))
#define UIV7_VOLATILE_U8(expr)          (*(volatile u8 *)&(expr))
#define UIV7_VOLATILE_S32(expr)         (*(volatile s32 *)&(expr))
#define UIV7_VOLATILE_U32(expr)         (*(volatile u32 *)&(expr))
#define UIV7_VOLATILE_CSTR(arr)         ((char *)(volatile u32)(arr))
#define UIV7_SET_VTABLE_PTR(obj, tbl)   (*(u32 *)(obj) = (u32)(tbl))
#define UIV7_EXTRACT_U5_AT13(word)      (((word) & 0x3e000) >> 13)
#define UIV7_EXTRACT_U7_AT25(word)      ((((word) & (s32)0xfe000000) >> 25) & 0x7f)
#define UIV7_EXTRACT_S7_AT25(word)      (((s32)((word) & 0xfe000000u) >> 25) & 0x7f)
#define UIV7_EXTRACT_U8_AT14(word)      (((word) & 0x3fc000) >> 14)

static inline s32 UiV7_FxMulRound(s32 lhs, s32 rhs)
{
    return (s32)(((s64)lhs * rhs + 2048) >> 12);
}
#define UIV7_MMIO_U32_PTR(addr)         ((vu32 *)(addr))
#define UIV7_PTR_SHIFT15(ptr)           ((u32)(ptr) >> 15)
#define UIV7_PICTO_IN_BOUNDS(nx, ny)    (((nx) < 8 || (nx) >= 120) ? UIV7_SEL_FALSE : (((ny) < 0 || (ny) >= 48) ? UIV7_SEL_FALSE : UIV7_SEL_TRUE))
typedef void (*UiV7DestroyFn)(void *);
#define UIV7_VTBL_DELETE(obj)           ((*(UiV7DestroyFn **)(obj))[1]((obj)))
#define LOBBY_ANIM_SLOT(mgr, idx)       (&((LobbyAnimSlot *)(void *)(mgr)->anims)[idx])

static inline vu16 *G2_SetBg3Control(s32 sz, s32 cm, s32 sb, s32 cb, s32 ep)
{
    s32 cbs = cb << 2;
    vu16 *reg = (vu16 *)0x0400000e;
    *reg = (*reg & 0x43) | (sz << 14) | (cm << 7) | (sb << 8) | cbs | (ep << 13);
    return reg;
}
#define UIV7_VOLATILE_PTR(T, expr)      (*(T * volatile *)&(expr))
#define UIV7_VOLATILE_S32_DECL(name)    volatile s32 name
#define UIV7_VOLATILE_S32_PTR(name, v)  volatile s32 *name = &(v)
#define UIV7_VOLATILE_PAIR_DECL(T, n)   volatile T n
#define UIV7_REG32(addr)                (*(volatile s32 *)(addr))
#define UIV7_AS_PTR(T, expr)            ((T *)(expr))
#define UIV7_SUBOBJ_OPT(base, fld)      ((base) ? &(base)->fld : (void *)0)
#define UIV7_SUBOBJ_OPT_INIT(name, base, fld) void *name = (base); if (base) name = &(base)->fld
#define UIV7_STRIDE_PTR(T, base, idx, stride) ((T *)((u8 *)(base) + (u32)(idx) * (stride)))
#define UIV7_U8_RANGE(val, lo, span)    ((u8)(s8)((val) - (lo)) <= (span))
#define UIV7_SUM_ITEM_MODS(w1, w2) \
    ((((w1) & 0x1fc0000) >> 18) + (((w1) & 0x3f800) >> 11) + \
     (((w1) & 0x7f0) >> 4) + (((w2) & 0x7f000000) >> 24))

/* DS 3D Geometry Engine registers */
#define GX_REG_MTX_MODE                 UIV7_REG32(0x04000440)
#define GX_REG_MTX_PUSH                 UIV7_REG32(0x04000444)
#define GX_REG_MTX_POP                  UIV7_REG32(0x04000448)
#define GX_REG_MTX_TRANS                UIV7_REG32(0x04000470)
#define GX_REG_BEGIN_VTXS               UIV7_REG32(0x04000500)
#define GX_REG_END_VTXS                 UIV7_REG32(0x04000504)
#define GX_MTXMODE_POSITION_VECTOR      2

/* ---- Overridden SDK / core externs ---- */
extern void FUN_0200c938(void *dst, u32 byte_len);
extern void FUN_020345f0(VecFx32 *dst, const VecFx32 *src);
#ifdef __cplusplus
extern VecFx32 FUN_02035408(s32 x, s32 y, s32 z);
#else
extern void FUN_02035408(VecFx32 *dst, fx32 x, fx32 y, fx32 z);
#endif
extern void *FUN_020bc2dc(void *arc, const char *mount_name, s32 heap);
extern void FUN_020bc418(void *arc, void *path, s32 user_buf);

#pragma thumb off
extern fx32 FUN_0205c540(fx32 x);
extern fx32 FUN_0205c86c(const VecFx32 *v);
#ifdef __cplusplus
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
#else
extern void *FUN_0205e260();
extern void *FUN_0205e464();
#endif
extern void FUN_020654b4(s32 fill_val, void *dst, s32 byte_len);
extern void FUN_0206557c(s32 fill_val, void *dst, u32 byte_len);
#pragma thumb on
extern void FUN_020656b8(void *dst, s32 fill_val, s32 byte_len);

#define UiV7_Vec3Copy                   FUN_020345f0
#define UiV7_Vec3Set                    FUN_02035408
#define UiV7_ZeroVec16(ptr)             vec16_zero((VecFx16 *)(ptr))
#define UiV7_FxSqrt                     FUN_0205c540
#define UiV7_VecMag                     FUN_0205c86c
#define UiV7_VramGetBgCharPtr           FUN_0205e260
#define UiV7_VramGetObjCharPtr          FUN_0205e464
#define UiV7_CpuClear16(dst, len)       FUN_020654b4(0, (dst), (len))
#define UiV7_CpuClearFast(dst, len)     FUN_0206557c(0, (dst), (len))
#define UiV7_NarcCtor                   FUN_020bc2dc
#define UiV7_NarcLoadAsync              FUN_020bc418

/* ============================================================================
 * GROUP 1: Speech/Item UI, Field HUD, Warp/Action & Spline Path (0x02088174..0x02092744)
 * ============================================================================ */

/* ---- Group 1 constants ---- */
#define FIELD_OBJ_KIND_SWITCH           11
#define FIELD_OBJ_KIND_WARP_PORTAL      0
#define FIELD_OBJ_KIND_TRAP             16
#define FIELD_TRAP_INIT_TIMER           60
#define FIELD_TRAP_PARAM_KIND           9
#define FIELD_TRAP_PARAM_SUB            4
#define FIELD_TRAP_PARAM_EXTRA          10
#define WARP_PORTAL_YAW_OFFSET          0x4000
#define WARP_PORTAL_FWD_DIST            0x3000
#define WARP_PORTAL_SUB_KIND            3
#define WARP_PORTAL_INTERACT_RADIUS     6

#define ITEM_NAV_BTN_L_MASK             512
#define ITEM_NAV_BTN_R_MASK             256
#define ITEM_NAV_ICON_L                 83
#define ITEM_NAV_ICON_R                 82
#define ITEM_NAV_ICON_PREV              43
#define ITEM_NAV_ICON_SLASH             10
#define ITEM_NAV_ICON_NEXT              44
#define ITEM_NAV_BASE_Y                 962560
#define ITEM_NAV_TEXT_Y                 966656
#define ITEM_NAV_PREV_X                 761856
#define ITEM_NAV_CUR_PAGE_X             823296
#define ITEM_NAV_SLASH_X                856064
#define ITEM_NAV_MAX_PAGE_X             888832
#define ITEM_NAV_NEXT_X                 925696

#define MAG_PB_ICON_FRAME               0x49
#define MAG_PB_ICON_FRAME_X             0x0b0000
#define MAG_PB_ICON_FRAME_Y             0x0fb000
#define MAG_PB_ICON_BADGE_X             0x0ba000
#define MAG_PB_ICON_LV_X                0x0d8000
#define MAG_PB_ICON_LV_Y                0x107000
#define MAG_PB_ICON_MARK_X              0x0f0000
#define MAG_PB_CODE_FLOIR               0x15
#define MAG_PB_CODE_MIDGUL              0x16
#define MAG_PB_CODE_PACIFAL             0x17
#define MAG_PB_CODE_GRANIR              0x18
#define MAG_PB_CODE_FLOIR_ALT           0x19
#define MAG_PB_CODE_SPECIAL             0x1a
#define MAG_PB_SPR_BASE                 0x40
#define MAG_PB_SPR_SPECIAL              0x60

#define HUD_PARTY_BADGE_ICON            0x6a
#define HUD_PARTY_BADGE_X               0x11000
#define HUD_PARTY_BADGE_Y               0xc5000

#define EMOTE_MODE_START                0
#define EMOTE_MODE_UPDATE               1
#define EMOTE_MODE_STOP                 2
#define ACTOR_FLAG_EMOTE_FALLBACK       0x4000000u
#define ACTOR_FLAG_ACTION_ALT           0x400000u
#define ACTION_PALETTE_MAX              0x2c
#define ACTION_PALETTE_TECH_SLOT        1
#define PLAYER_CLASS_FORCE_ALT          10
#define PAD_MASK_L_HOLD                 0x400
#define PAD_MASK_R_HOLD                 0x200
#define TARGET_RES_KIND_SPECIAL         10

#define TELEPIPE_ITEM_GROUP             11
#define TELEPIPE_ITEM_ID                1
#define TELEPIPE_PKT_KIND               5
#define TELEPIPE_PKT_SUB                3

#define STAGE_HUD_ARCHIVE_SLOTS         4
#define STAGE_HUD_ARC_EMPTY             (-1)
#define MINIMAP_CAM_MODE_FREE           6
#define MINIMAP_CAM_Y_OFFSET            0x5000
#define SPLINE_DEFAULT_SCALE            0x1000
#define FLOAT_HALF_BITS                 0x3f000000

/* ---- Group 1 structs ---- */
typedef struct UiV7PairFx {
    s32 x;                      /* +0x00 */
    s32 y;                      /* +0x04 */
} UiV7PairFx;

typedef struct UiV7Coord16 {
    s16 x;                      /* +0x00 */
    s16 y;                      /* +0x02 */
} UiV7Coord16;

typedef struct UiV7SpriteDesc {
    u16 icon_id;                /* +0x00 */
    u16 attr_a;                 /* +0x02 */
    u16 attr_b;                 /* +0x04 */
    u16 _pad06;                 /* +0x06 */
    s32 x;                      /* +0x08 */
    s32 y;                      /* +0x0c */
} UiV7SpriteDesc;

typedef struct SpeechBubbleActor {
    u8 _pad00[0x5c];            /* +0x00 */
    VecFx32 world_pos;          /* +0x5c */
    u8 _pad68[0x08];            /* +0x68 */
    MtxFx33 rot_mtx;            /* +0x70 */
    u8 _pad94[0x54];            /* +0x94 */
    s32 color_index;            /* +0xe8 */
    u8 _padec[0x74];            /* +0xec */
    s32 trans_x;                /* +0x160 */
} SpeechBubbleActor;

typedef struct FieldSwitchConfig {
    u8 pred_a_data[8];          /* +0x00 */
    u8 pred_b_data[8];          /* +0x08 */
    u8 pred_c_data[8];          /* +0x10 */
    u8 pred_d_data[8];          /* +0x18 */
    s8 initial_mode;            /* +0x20 */
} FieldSwitchConfig;

typedef struct FieldSwitchComponent {
    u8 _pad00[0x0c];            /* +0x00 */
    u8 spatial_desc[4];         /* +0x0c */
} FieldSwitchComponent;

typedef struct FieldSwitchObj {
    void *vtable;               /* +0x00 */
    FieldSwitchConfig **cfg_ref;/* +0x04 */
    u8 _pad08[0x14];            /* +0x08 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u16 _pad2e;                 /* +0x2e */
    FieldSwitchConfig *config;  /* +0x30 */
    u8 pred_c[8];               /* +0x34 */
    u8 pred_d[8];               /* +0x3c */
    u8 pred_a[8];               /* +0x44 */
    u8 pred_b[8];               /* +0x4c */
    s8 mode;                    /* +0x54 */
    u8 _pad55[3];               /* +0x55 */
    s32 spatial_handle;         /* +0x58 */
} FieldSwitchObj;

typedef struct ItemDescNavPanel {
    u8 _pad00[0x20];            /* +0x00 */
    s32 archive_handle;         /* +0x20 */
    s32 page_index;             /* +0x24 */
} ItemDescNavPanel;

typedef struct MagItemRaw {
    u8 header[2];               /* +0x00 */
    u8 pb_codes[3];             /* +0x02 */
    s8 pb_levels[1];            /* +0x05 */
} MagItemRaw;

typedef struct FieldHudOverlay {
    u8 _pad00[0x24];            /* +0x00 */
    u8 hud_anchor[0x18];        /* +0x24 */
    void *radar_obj;            /* +0x3c */
    u8 minimap_ctx[4];          /* +0x40 */
} FieldHudOverlay;

typedef struct LocalPlayerStatus {
    u8 _pad00[0xfc];            /* +0x00 */
    s32 actor_id;               /* +0xfc */
} LocalPlayerStatus;

typedef struct EmoteActionPacket {
    s32 header;                 /* +0x00 */
    s32 x;                      /* +0x04 */
    s32 y;                      /* +0x08 */
    s32 z;                      /* +0x0c */
    u16 angle;                  /* +0x10 */
    u8 mode;                    /* +0x12 */
    u8 style;                   /* +0x13 */
    s32 actor_id;               /* +0x14 */
} EmoteActionPacket;

typedef struct EmoteTargetActor {
    u8 _pad00[0xf8];            /* +0x00 */
    u32 action_flags;           /* +0xf8 */
} EmoteTargetActor;

typedef struct WarpPortalConfig {
    s8 link_id;                 /* +0x00 */
    s8 has_linked_flag;         /* +0x01 */
    s8 group_id;                /* +0x02 */
} WarpPortalConfig;

typedef struct WarpPortalObj {
    void *vtable;               /* +0x00 */
    WarpPortalConfig **cfg_ref; /* +0x04 */
    u8 _pad08[0x24];            /* +0x08 */
    u16 yaw;                    /* +0x2c */
    u16 _pad2e;                 /* +0x2e */
    void *interact_vtable;      /* +0x30 */
    u8 _pad34[0x0c];            /* +0x34 */
    s16 trigger_offset;         /* +0x40 */
    s16 trigger_radius;         /* +0x42 */
    void *callback_vtable;      /* +0x44 */
    WarpPortalConfig *config;   /* +0x48 */
    u8 *state_flags;            /* +0x4c */
    s32 handle_a;               /* +0x50 */
    s32 handle_b;               /* +0x54 */
} WarpPortalObj;

typedef struct WarpSyncPacket {
    u8 _pad00[4];               /* +0x00 */
    s8 key_bytes[4];            /* +0x04 */
    u8 _pad08;                  /* +0x08 */
    s8 group_id;                /* +0x09 */
    u8 update_mask;             /* +0x0a */
    u8 linked_sub_id;           /* +0x0b */
    s8 sender_id;               /* +0x0c */
} WarpSyncPacket;

typedef struct StageSyncMgr {
    u8 _pad00[0x2c];            /* +0x00 */
    u8 flag_registry[4];        /* +0x2c */
} StageSyncMgr;

typedef struct RoomStateCtx {
    u8 _pad00[0x14];            /* +0x00 */
    s8 room_key[4];             /* +0x14 */
} RoomStateCtx;

typedef struct ActionLockEntry {
    u8 _pad00[0x30];            /* +0x00 */
    s32 target_kind;            /* +0x30 */
    u8 _pad34[0x0c];            /* +0x34 */
    s32 target_id;              /* +0x40 */
} ActionLockEntry;

typedef struct ActionLockList {
    u8 _pad00[0x110];           /* +0x00 */
    u8 active_count;            /* +0x110 */
} ActionLockList;

typedef struct ActionPlayerActor {
    u8 _pad00[0x9c];            /* +0x00 */
    VecFx32 position;           /* +0x9c */
    u8 _pada8[0x18];            /* +0xa8 */
    u16 facing_yaw;             /* +0xc0 */
    u16 _padc2;                 /* +0xc2 */
    u8 _padc4[0x34];            /* +0xc4 */
    u32 action_flags;           /* +0xf8 */
    s32 actor_id;               /* +0xfc */
    u8 _pad100[0x81];           /* +0x100 */
    u8 class_id;                /* +0x181 */
} ActionPlayerActor;

typedef struct TelepipeItemKey {
    s32 words[4];               /* +0x00 */
} TelepipeItemKey;

typedef struct TelepipeSpawnPacket {
    s8 packet_kind;             /* +0x00 */
    s8 flags_a;                 /* +0x01 */
    s8 sub_kind_a;              /* +0x02 */
    s8 sub_kind_b;              /* +0x03 */
    s8 owner_slot;              /* +0x04 */
    s8 _pad05;                  /* +0x05 */
    s16 yaw;                    /* +0x06 */
    s32 pos_x;                  /* +0x08 */
    s32 pos_z;                  /* +0x0c */
    s8 room_key[4];             /* +0x10 */
} TelepipeSpawnPacket;

typedef struct MinimapCameraSlot {
    u8 _pad00[0x18];            /* +0x00 */
    VecFx32 focus_pos;          /* +0x18 */
    u8 _pad24[0x58];            /* +0x24 */
    s32 cam_height;             /* +0x7c */
    u16 _pad80;                 /* +0x80 */
    u16 cam_yaw;                /* +0x82 */
} MinimapCameraSlot;

typedef struct MinimapCameraMgr {
    u8 _pad00[0x40];            /* +0x00 */
    MinimapCameraSlot *slots[9];/* +0x40 */
    s32 active_mode;            /* +0x64 */
} MinimapCameraMgr;

typedef struct MinimapPlayerTarget {
    u8 _pad00[0xb4];            /* +0x00 */
    VecFx32 position;           /* +0xb4 */
} MinimapPlayerTarget;

typedef struct SplinePathObj {
    void *vtable;               /* +0x00 */
    void *owner;                /* +0x04 */
    void *ctrl_pts_a;           /* +0x08 */
    void *ctrl_pts_b;           /* +0x0c */
    s32 count_a;                /* +0x10 */
    s32 count_b;                /* +0x14 */
    s32 state_flags;            /* +0x18 */
    void *ext_pts_a;            /* +0x1c */
    void *ext_pts_b;            /* +0x20 */
    s32 step_scale;             /* +0x24 */
    s32 elapsed;                /* +0x28 */
    void *node_table;           /* +0x2c */
    void **weight_table;        /* +0x30 */
    s32 total_len;              /* +0x34 */
} SplinePathObj;

typedef struct FieldTrapParams {
    s32 words[12];              /* +0x00 */
} FieldTrapParams;

typedef struct FieldTrapObj {
    void *vtable;               /* +0x00 */
    s8 **cfg_ref;               /* +0x04 */
    u8 _pad08[0x14];            /* +0x08 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u16 _pad2e;                 /* +0x2e */
    void *sub_vtable;           /* +0x30 */
    u8 _pad34[0x14];            /* +0x34 */
    u8 collider_ctx[0x8c];      /* +0x48 */
    s32 timer;                  /* +0xd4 */
    u8 _padd8[0x48];            /* +0xd8 */
    s8 *config;                 /* +0x120 */
    VecFx32 velocity;           /* +0x124 */
    s32 state_a;                /* +0x130 */
    s32 state_b;                /* +0x134 */
    VecFx32 home_pos;           /* +0x138 */
} FieldTrapObj;

/* ---- Group 1 extern globals (exact twin relocation symbols) ---- */
extern s32 UNK_0211a534[];
extern char UNK_020fa9c4[];
extern s32 DAT_020f3e84[];
extern s32 DAT_020f3e04[];
extern LocalPlayerStatus *DAT_02108d04;
extern s32 DAT_0211a51c;
extern void *DAT_020faad0;
extern void *DAT_020faae4;
extern void *DAT_020fab0c;
extern void *DAT_020fab24;
extern void *DAT_020fc988;
extern void *DAT_02108c54;
extern void *UNK_02108c54;
extern RoomStateCtx *UNK_02108c64;
extern char UNK_0211a51c[];
extern s32 (*DAT_020f4340[])(void *, s8, s32, s32);
extern MinimapCameraMgr *DAT_02108c84;
extern void *DAT_020faf24;
extern VecFx32 DAT_020fc958;
extern VecFx32 DAT_020faf54;
extern char DAT_020faf68[];
extern char DAT_020faf98[];

#define g_SpeechPolyAttrId              UNK_0211a534
#define g_FieldSwitchVtable             UNK_020fa9c4
#define g_ItemNavButtonXTable           DAT_020f3e84
#define g_ItemAttrUiPosTable            DAT_020f3e04
#define g_LocalPlayerStatus             DAT_02108d04
#define g_PartyNetSession               DAT_0211a51c
#define g_WarpPortalBaseCbVtable        DAT_020faad0
#define g_WarpPortalMainVtable          DAT_020faae4
#define g_WarpPortalInteractVtable      DAT_020fab0c
#define g_WarpPortalCbVtable            DAT_020fab24
#define g_FxZeroConst                   DAT_020fc988
#define g_StageFlagStore                DAT_02108c54
#define g_StageFlagStoreUnk             UNK_02108c54
#define g_ActiveRoomState               UNK_02108c64
#define g_PartyNetSessionUnk            UNK_0211a51c
#define g_PlayerActionHandlers          DAT_020f4340
#define g_MinimapCameraMgr              DAT_02108c84
#define g_SplinePathVtable              DAT_020faf24
#define g_Vec3ZeroConst                 DAT_020fc958
#define g_FieldTrapBoundsConst          DAT_020faf54
#define g_FieldTrapMainVtable           DAT_020faf68
#define g_FieldTrapSubVtable            DAT_020faf98

#define UIV7_LOAD_PAIR(arr, idx)        (*(const UiV7PairFx *)&(arr)[idx])
#define UIV7_LOAD_PAIR_OFF(arr, off)    (*(const UiV7PairFx *)((const u8 *)(arr) + (off)))

/* ---- Group 1 extern callees ---- */
extern s32 FUN_02088264(void *, void *, void *, void *);
extern s32 FUN_02087f48(void *, s32);
extern void FUN_0205e6b0(void);
extern void FUN_0205aaa4(void *, void *);
extern void FUN_0205e550(void *);
extern void FUN_020880f4(s32, s32, s32);
extern void FUN_02088114(s32, s32, s32);
extern void FUN_02088134(s32, s32, s32, s32, s32, s32);
extern void FUN_02088158(s32, s32, s32);
extern void *FUN_0203020c(void *, void *, s32);
extern void *FUN_020306e4(void *, void *, s32, u32);
extern void FUN_020308b0(void *, s32);
extern void FUN_02035128(void *, s32);
extern FieldSwitchComponent *FUN_02030540(void *);
extern void *FUN_02034b78(void);
extern s32 FUN_02044c84(void *, void *, void *, s32);
extern s32 FUN_020350d0(void *, void *);
extern void FUN_020c38f0(void *, s32);
extern void *FUN_020c1fc8(void);
extern void FUN_020c2624(void *, void *);
extern s32 FUN_020c2608(void *, s32);
extern s32 FUN_02088d74(void *, void *);
extern s32 FUN_0203a1fc(void *);
extern void FUN_0208b14c(void *);
extern void FUN_02088f00(ItemDescNavPanel *);
extern void FUN_0208902c(void *);
extern void FUN_0208a0bc(void *);
extern void FUN_0208aadc(void *);
extern void FUN_0208a830(void *);
extern void FUN_020c32b4(void *, s32);
extern void FUN_02079160(void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void *FUN_02079114(void);
extern void *FUN_02077f3c(void);
extern s32 FUN_02077fec(void *);
extern s32 FUN_020bbfa8(s32);
extern s32 FUN_0208b514(void *);
extern s32 FUN_0208b09c(void *, void *);
extern void FUN_020c331c(s32, s32, s32, s32);
extern s32 FUN_02078038(void *);
extern s32 FUN_020848e0(u8, s8);
extern void FUN_020144f0(void);
extern void *FUN_02077930(void);
extern void FUN_02077b30(void *, void *);
extern void FUN_0208bfa8(void *);
extern void FUN_0208bddc(void *);
extern void FUN_0208bf7c(void *);
extern void *FUN_0208bda0(void);
extern void FUN_021299fc(void *, s32, void *);
extern void FUN_02129998(void *, s32, void *);
extern s32 FUN_02084be8(void *);
extern s32 FUN_02084cc8(void *);
extern void FUN_0208c00c(void *);
extern void FUN_02014714(void);
extern void FUN_0208d98c(void *);
extern void FUN_02034680(void *, void *);
extern void FUN_020bce3c(void *);
extern void FUN_0206fe30(void *, void *, u16, u8);
extern void FUN_0206ffbc(void *);
extern void *FUN_0208555c(s32);
extern s32 FUN_0206fdc0(void *, void *, u16, u8);
extern u32 FUN_0203068c(void *);
extern void FUN_02076574(void *, u32, s32);
extern u8 *FUN_02030dd0(void *);
extern void FUN_0208e78c(void *, void *, void *, s32 *);
extern void FUN_020bbfbc(void *, u16);
extern void FUN_020302e8(void *, void *);
extern void FUN_0203647c(void *, void *, void *);
extern void FUN_020304c8(void *, void *, u16);
extern void FUN_020b80ac(s32, void *);
extern StageSyncMgr *FUN_02031a74(void);
extern s32 FUN_020323fc(void *);
extern void FUN_02030da8(void *, void *);
extern s32 FUN_0208ee0c(s32);
extern void FUN_02030d5c(void *, void *);
extern u8 *FUN_02030a98(void *, void *);
extern s32 FUN_02084c70(void *);
extern void FUN_0208eb54(void *, void *, s32, s32, s32, s32, s32);
extern void FUN_020c193c(s32, s32, s32, s32, s32);
extern void FUN_0209cfa8(void *, s32, s32, s32);
extern s32 FUN_0207f47c(void *, void *);
extern s32 FUN_02077cb0(void *, s32);
extern ActionLockList *FUN_020ac3b4(void *, s32);
extern ActionLockEntry *FUN_02052630(void *, s32);
extern void FUN_0208f398(void *, s8, s32, s32);
#ifndef __cplusplus
extern s32 FUN_0208f2f8(void *);
#endif
extern void *FUN_020335fc(s32);
extern s32 FUN_0205256c(void *, s32, void *);
extern s32 FUN_020525b8(void *, s32, void *);
extern void FUN_02070870(void *, void *);
extern void FUN_02094a3c(void *, VecFx32);
extern s32 FUN_02032d40(void *);
extern s32 FUN_0204ea84(void *, s32);
extern void FUN_0204e994(void *, s32, s32);
extern void FUN_0207f3fc(void *);
extern void FUN_0207f418(void *);
extern void FUN_020b3074(void *);
extern void FUN_020c212c(void *, s32);
extern void FUN_020c2b68(void *);
extern void FUN_020c1bd4(void *, VecFx32 *, u16, s32, s32, s32);
extern void *FUN_0200c2dc(s32, s32, s32, void *, void *);
extern void FUN_02091970(void *);
extern s32 FUN_02009c84(s32);
extern s32 FUN_0200923c(s32, s32);
extern s32 FUN_02009f00(s32, s32);
extern s32 FUN_02009c50(s32);
extern void FUN_020bc610(s32 *, s32 *, s32 *);
extern void *FUN_0209a3d4(void *, u32);
extern void *FUN_02099ec8(void *, void *, u16);
extern void FUN_020926d0(void *, void *, u16, u32, s32, s32);
extern void FUN_02092700(void *, FieldTrapParams);
extern void FUN_0209a478(void *, s32);
extern void FUN_02044c08(void *, void *, s32);
extern void FUN_0209a33c(void *, u32);

/* Group 1 callee bridges */
#define SpeechBubble_ComputeTailVerts   FUN_02088264
#define SpeechBubble_LookupColor        FUN_02087f48
#define Gx_BeginTailTransform           FUN_0205e6b0
#define Mtx33_CopyRaw                   FUN_0205aaa4
#define Gx_LoadMtx43                    FUN_0205e550
#define Gx_SetDiffuseAmbient            FUN_020880f4
#define Gx_SetSpecularEmission          FUN_02088114
#define Gx_SetPolygonAttr               FUN_02088134
#define Gx_SubmitVtx16                  FUN_02088158
#define FieldObj_InitBase               FUN_0203020c
#define FieldPred_Init                  FUN_020306e4
#define FieldPred_SetState              FUN_020308b0
#define SpatialMgr_Activate             FUN_02035128
#define FieldObj_GetComponent           FUN_02030540
#define SpatialMgr_GetInstance          FUN_02034b78
#define SpatialQuery_Build              FUN_02044c84
#define SpatialMgr_Register             FUN_020350d0
#define UiSprite_SetVisible             FUN_020c38f0
#define ArcMgr_GetInstance              FUN_020c1fc8
#define ArcMgr_ReleaseHandle            FUN_020c2624
#define ArcMgr_IsLoaded                 FUN_020c2608
#define ItemDescPanel_RefreshSelection  FUN_02088d74
#define ItemDescPanel_IsHidden          FUN_0203a1fc
#define ItemDescPanel_DrawHeader        FUN_0208b14c
#define ItemDescPanel_DrawPage0         FUN_0208902c
#define ItemDescPanel_DrawPage1         FUN_0208a0bc
#define ItemDescPanel_DrawPage2         FUN_0208aadc
#define ItemDescPanel_DrawPage3         FUN_0208a830
#define UiSprite_DrawDesc               FUN_020c32b4
#define UiNumber_Draw                   FUN_02079160
#define UiNumber_GetRenderer            FUN_02079114
#define CommonUi_GetInstance            FUN_02077f3c
#define CommonUi_GetPrimaryHandle       FUN_02077fec
#define CommonUi_GetSecondaryHandle     FUN_02078038
#define Pad_IsHeld                      FUN_020bbfa8
#define ItemDescPanel_GetPageCount      FUN_0208b514
#define ItemDescPanel_GetMagAttrOffset  FUN_0208b09c
#define UiSprite_DrawIconAt             FUN_020c331c
#define MagAttr_GetDisplayLevel         FUN_020848e0
#define HudDraw_BeginPass               FUN_020144f0
#define HudDraw_EndPass                 FUN_02014714
#define ActionPalette_GetMgr            FUN_02077930
#define ActionPalette_DrawAnchor        FUN_02077b30
#define FieldHud_DrawStatusBars         FUN_0208bfa8
#define FieldHud_DrawPartyList          FUN_0208bddc
#define FieldHud_DrawBuffIcons          FUN_0208bf7c
#define FieldHud_GetRadarMgr            FUN_0208bda0
#define RadarMgr_UpdateLayout           FUN_021299fc
#define RadarMgr_Draw                   FUN_02129998
#define PartyNet_IsHost                 FUN_02084be8
#define PartyNet_GetHostActorId         FUN_02084cc8
#define FieldHud_DrawPrompts            FUN_0208c00c
#define EmotePacket_Init                FUN_0208d98c
#define Vec3_CopyRaw                    FUN_02034680
#define NetTransport_Send               FUN_020bce3c
#define ActorEmote_Begin                FUN_0206fdc0
#define ActorEmote_Update               FUN_0206fe30
#define ActorEmote_End                  FUN_0206ffbc
#define FieldActor_FindById             FUN_0208555c
#define FieldObj_GetObjectId            FUN_0203068c
#define FieldInteract_Init              FUN_02076574
#define FieldObj_GetStateFlags          FUN_02030dd0
#define Vec3_MakeFromPtrs               FUN_0208e78c
#define Vec3_RotateYaw                  FUN_020bbfbc
#define FieldObj_GetWorldPos            FUN_020302e8
#define Vec3_AddRaw                     FUN_0203647c
#define FieldObj_SetTransform           FUN_020304c8
#define StageEvent_RegisterPortal       FUN_020b80ac
#define StageSync_GetInstance           FUN_02031a74
#define StageSync_CanActivate           FUN_020323fc
#define FieldObj_BuildKey               FUN_02030da8
#define WarpPortal_ResolveLinkedId      FUN_0208ee0c
#define FieldKey_Copy                   FUN_02030d5c
#define StageFlagStore_GetEntry         FUN_02030a98
#define PartyNet_GetLocalSlot           FUN_02084c70
#define WarpSyncPacket_Build            FUN_0208eb54
#define Sound_PlaySe                    FUN_020c193c
#define StageSync_NotifySwitch          FUN_0209cfa8
#define FieldKey_Equals                 FUN_0207f47c
#define ActionPalette_GetActionId       FUN_02077cb0
#define PlayerLock_GetList              FUN_020ac3b4
#define PlayerLock_GetEntry             FUN_02052630
#define PlayerAction_ExecTech           FUN_0208f398
#define PlayerLock_GetTargetPos         FUN_0205256c
#define PlayerLock_GetTargetDesc        FUN_020525b8
#define PlayerActor_FacePosition        FUN_02070870
#define TargetRes_FindById              FUN_020335fc
#define PlayerActor_TriggerTargetFx     FUN_02094a3c
#define RoomState_CanDropTelepipe       FUN_02032d40
#define ItemKey_Make                    FUN_0204e994
#define Inventory_ConsumeItem           FUN_0204ea84
#define RoomKey_Init                    FUN_0207f3fc
#define RoomKey_Reset                   FUN_0207f418
#define StageHudSub_Dtor                FUN_020b3074
#define ArcMgr_FlushGroup               FUN_020c212c
#define StageHudRes_ReleaseInner        FUN_020c2b68
#define Minimap_ProjectWorldTo2D        FUN_020c1bd4
#define PoolAlloc_Array(cnt, sz, al, ct, dt) FUN_0200c2dc((cnt), (sz), (al), (void *)(ct), (void *)(dt))
#define SplineNode_Init                 FUN_02091970
#define SoftFloat_FromInt               FUN_02009c84
#define SoftFloat_Mul                   FUN_0200923c
#define SoftFloat_Div                   FUN_02009f00
#define SoftFloat_ToInt                 FUN_02009c50
#define Fixed_DivByPtr                  FUN_020bc610
#define FieldHazard_InitBase            FUN_0209a3d4
#define FieldCollider_Init              FUN_02099ec8
#define FieldTrap_BuildParams           FUN_020926d0
#define FieldCollider_ApplyParams       FUN_02092700
#define FieldHazard_SetConfig           FUN_0209a478
#define FieldCollider_SetBounds         FUN_02044c08
#define FieldCollider_BindOwner         FUN_0209a33c

/* ---- Group 1 readable function bridges ---- */
#define SpeechBubble_RenderTailTriangle FUN_02088174
#define FieldSwitchObj_Ctor             FUN_020886a0
#define ItemDescPanel_Dtor              FUN_02088c34
#define ItemDescPanel_Render            FUN_02088cd0
#define ItemDescPanel_DrawPageNav       FUN_02088f00
#define ItemDescPanel_DrawMagAttr       FUN_0208ae24
#define FieldHud_RenderOverlay          FUN_0208bd14
#define NetAction_SendEmoteAction       FUN_0208dac8
#define WarpPortalObj_Ctor              FUN_0208e79c
#define WarpPortalObj_Activate          FUN_0208ea94
#define WarpPortal_OnSyncPacket         FUN_0208ec18
#define PlayerAction_DispatchSlot       FUN_0208f1c0
#define PlayerAction_DefaultAttack      FUN_0208f2f8
#define PlayerAction_DropTelepipe       FUN_02090470
#define StageHudRes_Dtor                FUN_0209098c
#define Minimap_ProjectCameraPos        FUN_02090f74
#define SplinePath_Ctor                 FUN_020918b4
#define SplinePath_ComputeStepScale     FUN_02091aec
#define FieldTrapObj_Ctor               FUN_02092744

/* ============================================================================
 * GROUP 2: NPC Party/AI Combat, Ally Data & Stage Hazards/Gates (0x0209495c..0x0209b6bc)
 * ============================================================================ */

/* ---- Group 2 constants ---- */
#define NPC_FLAG_LOCKED_A               1
#define NPC_FLAG_LOCKED_B               2
#define NPC_FLAG_SPAWNED                8
#define NPC_FLAG_ACTION_READY           32
#define NPC_FLAG_ATTACK_ACTIVE          0x400
#define NPC_STATE_CUTSCENE              1024
#define NPC_STATE_FIELD_IDLE            696
#define NPC_SPAWN_INVULN_FRAMES         24
#define NPC_SPAWN_FX_Y_OFFSET           205
#define NPC_SPAWN_FX_KIND               5
#define NPC_SENSOR_RADIUS               12288
#define NPC_TRIGGER_RADIUS              2048
#define NPC_ACTION_NONE                 (-1)

#define NPC_STORY_KEY_MAX               5
#define NPC_AI_SLOT_MAX                 5
#define NPC_AI_MODE_FOLLOW_BAND         2
#define NPC_AI_STATE_APPROACH           3
#define NPC_AI_STATE_RETREAT            4
#define NPC_AI_MIN_DIST_FX              (1 << 12)
#define NPC_AI_MAX_DIST_FX              (6 << 12)
#define NPC_AI_RANGE_KIND_MELEE         1
#define NPC_AI_RANGE_KIND_RANGED        2
#define NPC_AI_RANGE_KIND_TECH_A        3
#define NPC_AI_RANGE_KIND_TECH_B        4
#define NPC_AI_RANGE_KIND_FIXED         5
#define NPC_AI_FIXED_RANGE_SQ           102400
#define NPC_AI_FIXED_RANGE_PAD          4096
#define NPC_AI_CTRL_SIZE                8
#define NPC_AI_HANDLER_SIZE             84
#define NPC_AI_HISTORY_ALIGN            16

#define NPC_TARGET_MAX_COUNT            3
#define NPC_TARGET_INIT_DIST            0x0ffff000
#define NPC_TARGET_FAR_MIN_DIST         4096
#define NPC_TARGET_OTHER_PENALTY        3
#define NPC_EVADE_MIN_DIST_FX           0x4000
#define NPC_CMD_STATE_MOVE              1
#define NPC_CMD_STATE_USE_ACTION        8
#define NPC_CMD_STATE_STRAFE_RIGHT      10
#define NPC_CMD_STATE_STRAFE_LEFT       11
#define NPC_CMD_COMBO_MIN               5
#define NPC_CMD_COMBO_MAX               7
#define NPC_STRAFE_ANGLE_OFFSET         16384
#define NPC_STRAFE_MOVE_MODE            2
#define NPC_QUEUE_HEAVY_COOLDOWN        22
#define NPC_QUEUE_SHORT_COOLDOWN        5

#define NPC_NAME_RECORD_COUNT           5
#define NPC_NAME_RECORD_SIZE            16
#define NPC_NAME_BUF_SIZE               80
#define NPC_EQUIP_SLOT_MAX              5
#define NPC_EQUIP_ATTR_COUNT            6

#define STAGE_HAZARD_SCALE_LOW          410
#define STAGE_HAZARD_SCALE_HIGH         3072
#define STAGE_HAZARD_FIXED_DMG_A        164
#define STAGE_HAZARD_FIXED_DMG_B        82
#define STAGE_HAZARD_STATUS_DEFAULT     5
#define STAGE_HAZARD_STATUS_ALT         4
#define STAGE_HAZARD_HEAL_AMOUNT        50

#define STAGE_GIMMICK_PATH_LEN          0x18
#define STAGE_GIMMICK_NARC_SIZE         0x84
#define STAGE_GIMMICK_STATE_IDLE        0
#define STAGE_GIMMICK_STATE_LOADING     2
#define STAGE_GATE_OBJ_KIND             17
#define STAGE_GATE_INIT_FLAG            256
#define STAGE_GATE_STATE_OPENED         8
#define STAGE_GATE_STATE_SYNCED         2
#define STAGE_GATE_LIFT_NORMAL          4096
#define STAGE_GATE_LIFT_ALT             10240
#define STAGE_GATE_SE_GROUP             4
#define STAGE_GATE_SE_ALT               6
#define STAGE_GATE_SE_NORMAL            7

/* ---- Group 2 structs ---- */
typedef struct NpcSpawnEffectDesc {
    s32 words_pre[8];           /* +0x00 */
    VecFx32 position;           /* +0x20 */
    s32 words_mid[10];          /* +0x2c */
    s32 fx_kind;                /* +0x54 */
    s32 owner_id;               /* +0x58 */
    s32 words_tail[2];          /* +0x5c */
} NpcSpawnEffectDesc;

typedef struct NpcSpawnFxHandle {
    u8 _pad00[0xe4];            /* +0x00 */
    s32 flags;                  /* +0xe4 */
} NpcSpawnFxHandle;

typedef struct NpcTriggerCopyBlock {
    s32 words[8];               /* +0x00 */
} NpcTriggerCopyBlock;

typedef struct NpcActorState {
    u8 _pad00[0x9c];            /* +0x00 */
    VecFx32 position;           /* +0x9c */
    u8 _pada8[0x18];            /* +0xa8 */
    u16 yaw;                    /* +0xc0 */
    u16 _padc2;                 /* +0xc2 */
    u8 _padc4[0x08];            /* +0xc4 */
    s32 anim_slot;              /* +0xcc */
    u8 _padd0[0x04];            /* +0xd0 */
    s32 weapon_id;              /* +0xd4 */
    u8 _padd8[0x08];            /* +0xd8 */
    NpcSpawnFxHandle *spawn_fx; /* +0xe0 */
    u8 _pade4[0x14];            /* +0xe4 */
    s32 state_flags;            /* +0xf8 */
    s32 actor_id;               /* +0xfc */
    u8 _pad100[0x08];           /* +0x100 */
    s32 action_state;           /* +0x108 */
    u8 _pad10c[0x74];           /* +0x10c */
    u8 move_ctx[0x20];          /* +0x180 */
    u8 equip_ctx[0x5f];         /* +0x1a0 */
    s8 pending_slot;            /* +0x1ff */
    s8 ready_flag;              /* +0x200 */
    u8 _pad201[0x3f];           /* +0x201 */
    s32 invuln_timer;           /* +0x240 */
    u8 _pad244[0x0c];           /* +0x244 */
    void *sensor_obj;           /* +0x250 */
    s32 sphere_kind;            /* +0x254 */
    NpcTriggerCopyBlock sphere_data; /* +0x258 */
    s32 trigger_header;         /* +0x278 */
    s32 trigger_flags;          /* +0x27c */
    s32 trigger_radius;         /* +0x280 */
    s32 trigger_copy_kind;      /* +0x284 */
    NpcTriggerCopyBlock trigger_copy_data; /* +0x288 */
    u8 _pad2a8[0x04];           /* +0x2a8 */
    s32 trigger_handle;         /* +0x2ac */
} NpcActorState;

typedef struct NpcPartySlot {
    s32 npc_id;                 /* +0x00 */
    s32 slot_index;             /* +0x04 */
} NpcPartySlot;

typedef struct NpcPartyLiveObj {
    u8 _pad00[0x64];            /* +0x00 */
    s32 saved_a;                /* +0x64 */
    s32 saved_b;                /* +0x68 */
} NpcPartyLiveObj;

typedef struct NpcPartyMgr {
    s32 active_flag;            /* +0x00 */
    s32 count;                  /* +0x04 */
    NpcPartySlot slots[3];      /* +0x08 */
    NpcPartyLiveObj *live_obj;  /* +0x20 */
    u16 saved_mask;             /* +0x24 */
    u16 active_mask;            /* +0x26 */
    s16 saved_vals[3];          /* +0x28 */
    u8 saved_a;                 /* +0x2e */
    u8 saved_b;                 /* +0x2f */
} NpcPartyMgr;

typedef struct StoryAllyEntry {
    s32 min_progress;           /* +0x00 */
    s32 max_progress;           /* +0x04 */
    u16 _pad08;                 /* +0x08 */
    s8 ally_keys[3];            /* +0x0a */
    u8 _pad0d[3];               /* +0x0d */
} StoryAllyEntry;

typedef struct StorySceneDesc {
    u8 _pad00[0x3b];            /* +0x00 */
    u8 ally_entry_count;        /* +0x3b */
    u8 _pad3c[0x04];            /* +0x3c */
    StoryAllyEntry *ally_entries;/* +0x40 */
} StorySceneDesc;

typedef struct SaveProgressBlock {
    u8 _pad00[0xd38];           /* +0x00 */
    s32 story_progress;         /* +0xd38 */
} SaveProgressBlock;

typedef struct NpcTargetRankEntry {
    s32 target_id;              /* +0x00 */
    s32 distance;               /* +0x04 */
    u16 category;               /* +0x08 */
    u16 rank;                   /* +0x0a */
} NpcTargetRankEntry;

typedef struct NpcAssignedTargetSlot {
    s32 target_id;              /* +0x00 */
    s32 _pad04;                 /* +0x04 */
} NpcAssignedTargetSlot;

typedef struct NpcTargetMgr {
    u8 _pad00[0x28];            /* +0x00 */
    NpcAssignedTargetSlot assigned[5]; /* +0x28 */
} NpcTargetMgr;

typedef struct NpcCmdHandle {
    s32 actor_id;               /* +0x00 */
    s32 cmd_state;              /* +0x04 */
} NpcCmdHandle;

typedef struct NpcActionPair {
    s8 kind;                    /* +0x00 */
    s8 sub_id;                  /* +0x01 */
} NpcActionPair;

typedef struct NpcAiParentCtx {
    s32 npc_index;              /* +0x00 */
    u8 _pad04[0x04];            /* +0x04 */
    void *cmd_handle;           /* +0x08 */
    u8 _pad0c[0x34];            /* +0x0c */
    VecFx32 target_pos;         /* +0x40 */
} NpcAiParentCtx;

typedef struct NpcActionQueue {
    u8 _pad00[0x04];            /* +0x00 */
    s8 action_kind;             /* +0x04 */
    s8 action_sub_id;           /* +0x05 */
    s16 _pad06;                 /* +0x06 */
    s32 cooldown_frames;        /* +0x08 */
    NpcAiParentCtx *parent_ctx; /* +0x0c */
} NpcActionQueue;

typedef struct NpcNameSlot {
    u8 bytes[16];               /* +0x00 */
} NpcNameSlot;

typedef struct NpcDataStoreRaw {
    u32 allocator;              /* +0x00 */
    u32 _pad04[16];             /* +0x04 */
    u32 name_table_ptr;         /* +0x44 */
} NpcDataStoreRaw;

typedef struct NpcEquipRecord {
    s32 _pad00;                 /* +0x00 */
    u32 base_attr : 4;          /* +0x04 */
    u32 native_pct : 7;
    u32 beast_pct : 7;
    u32 machine_pct : 7;
    u32 dark_pct : 7;
    s8 hit_pct;                 /* +0x08 */
} NpcEquipRecord;

typedef struct NpcEquipTableHolder {
    u32 _pad00[8];              /* +0x00 */
    u32 equip_table_base;       /* +0x20 */
} NpcEquipTableHolder;

typedef struct StageHazardSource {
    s32 _pad00[4];              /* +0x00 */
    s32 base_power;             /* +0x10 */
    s32 status_param;           /* +0x14 */
} StageHazardSource;

typedef struct StageHazardAttackDesc {
    s32 mode;                   /* +0x00 */
    s32 hit_group;              /* +0x04 */
    s32 _pad08[7];              /* +0x08 */
    s32 target_flags;           /* +0x24 */
    s32 damage_flags;           /* +0x28 */
    s32 _pad2c;                 /* +0x2c */
    s32 power;                  /* +0x30 */
    s32 _pad34[2];              /* +0x34 */
    s32 status_kind;            /* +0x3c */
    s32 status_level;           /* +0x40 */
    s32 _pad44[2];              /* +0x44 */
    s32 apply_status;           /* +0x4c */
    s32 _pad50[22];             /* +0x50 */
    s32 heal_amount;            /* +0xa8 */
    s32 _padac;                 /* +0xac */
    s32 heal_flags_a;           /* +0xb0 */
    s32 heal_flags_b;           /* +0xb4 */
} StageHazardAttackDesc;

typedef struct StageGimmickKeyPair {
    s32 area_id;                /* +0x00 */
    s32 sub_id;                 /* +0x04 */
} StageGimmickKeyPair;

typedef struct StageGimmickRoomCtx {
    u8 _pad00[0x38];            /* +0x00 */
    StageGimmickKeyPair area_key;/* +0x38 */
} StageGimmickRoomCtx;

typedef struct StageGateConfig {
    u8 pred_c_data[8];          /* +0x00 */
    u8 pred_a_data[8];          /* +0x08 */
    u8 pred_b_data[8];          /* +0x10 */
    s8 gate_style;              /* +0x18 */
} StageGateConfig;

typedef struct StageGateObj {
    void *vtable;               /* +0x00 */
    StageGateConfig **cfg_ref;  /* +0x04 */
    u8 _pad08[0x14];            /* +0x08 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u16 _pad2e;                 /* +0x2e */
    void *hazard_vtable;        /* +0x30 */
    s32 hazard_flags;           /* +0x34 */
    u8 _pad38[0x10];            /* +0x38 */
    StageGateConfig *config;    /* +0x48 */
    u8 *state_flags;            /* +0x4c */
    u8 collider_ctx[0xd8];      /* +0x50 */
    u8 pred_a[8];               /* +0x128 */
    u8 pred_b[8];               /* +0x130 */
    u8 pred_c[8];               /* +0x138 */
    s32 gate_flags;             /* +0x140 */
    s32 gate_active;            /* +0x144 */
    s32 timer;                  /* +0x148 */
    VecFx32 cur_pos;            /* +0x14c */
    s32 cur_height;             /* +0x158 */
    s32 base_height;            /* +0x15c */
    s32 anim_step;              /* +0x160 */
} StageGateObj;

typedef struct StageGateKey {
    u8 bytes[4];                /* +0x00 */
} StageGateKey;

typedef struct StageGatePacket {
    s32 words[7];               /* +0x00 */
} StageGatePacket;

static inline s32 UiV7_TestBitU16(u16 *mask, s32 bit)
{
    return (*mask & (1 << bit)) ? 1 : 0;
}

#define UIV7_SET_HAZARD_BASE(out) \
    do { (out)->mode = 0; (out)->hit_group = 2; (out)->target_flags |= 1; } while (0)
#define UIV7_SET_HAZARD_DAMAGE(out) \
    do { UIV7_SET_HAZARD_BASE(out); (out)->damage_flags |= 2; } while (0)

/* ---- Group 2 extern globals (exact twin relocation symbols) ---- */
extern char UNK_0211a5c4[];
extern s32 UNK_0210e234;
extern VecFx32 UNK_020f44c4;
extern s32 UNK_020f44a4[];
extern u32 DAT_0211a604[];
extern s8 DAT_0211a3c4[];
extern StageGimmickRoomCtx *DAT_02108c64;
extern const char * const DAT_020fb408[];
extern const char DAT_020fb414[];
extern const char DAT_020fb428[];
extern char DAT_020fb458[];
extern char DAT_020fb48c[];
extern char UNK_020fb444[];

#define g_NpcActionNetQueue             UNK_0211a5c4
#define g_NpcSpawnFxEnabled             UNK_0210e234
#define g_NpcTriggerParams              UNK_020f44c4
#define g_NpcTriggerInfoTable           UNK_020f44a4
#define g_NpcRangeInitFlags             DAT_0211a604
#define g_QuestDifficultyTable          DAT_0211a3c4
#define g_StageGimmickRoomCtx           DAT_02108c64
#define g_StageGimmickPrefixTable       DAT_020fb408
#define g_StageGimmickPathFmt           DAT_020fb414
#define g_StageGimmickMountName         DAT_020fb428
#define g_StageGateMainVtable           DAT_020fb458
#define g_StageGateHazardVtable         DAT_020fb48c
#define g_StageGateOpenAnim             UNK_020fb444

/* ---- Group 2 extern callees ---- */
extern void FUN_0208dc58(void *, s32, s32, s32);
extern s32 FUN_0203b6c4(void);
extern s32 FUN_0208546c(void);
extern NpcSpawnFxHandle *FUN_02046d94(NpcSpawnEffectDesc *, s32, s32);
extern void *FUN_02096488(void);
extern void FUN_0203bc28(void *);
extern void FUN_020380d4(void *);
extern void FUN_0203acc0(void *);
extern void FUN_02096b70(void *, VecFx32 *, s32, VecFx32 *, u16);
extern void FUN_02037ff0(void *, VecFx32 *);
extern void FUN_02038084(void *, u16);
extern void FUN_0203ae04(void *);
extern void FUN_0203a850(void *, void *, s32);
extern void FUN_0203a6f8(void *, void *);
extern void FUN_020391f8(void *, s32, s32);
extern void FUN_02094db8(NpcActorState *);
extern void FUN_02094ee0(void *);
extern void FUN_0203666c(NpcSpawnEffectDesc *);
extern void FUN_0203c824(void *);
extern void FUN_02094a64(void *);
extern void FUN_020bf680(void *, void *, s32);
extern void FUN_020c0484(void *, s32);
extern void FUN_020be4f8(void *, s32, s32);
extern void *FUN_020526c8(void *, s32, u16, s32, s32, s32);
extern void *FUN_020be450(void);
extern s32 FUN_020beccc(void *, void *, s32, void *, void *);
extern void FUN_0208652c(void *, s32);
extern void FUN_02084e9c(s32);
extern void FUN_02097b58(void *);
extern void FUN_0209941c(void);
extern StorySceneDesc *FUN_02031c74(void *);
extern void *FUN_02086e3c(void);
extern s32 FUN_02087138(void *);
extern SaveProgressBlock *FUN_020870c4(void *);
extern void FUN_020965cc(void *, s32);
extern s32 FUN_02098dcc(void *, s32);
extern void *FUN_02099444(void);
extern s32 FUN_02099d78(void *, s32);
extern s32 FUN_0203a9d4(void *);
extern void *FUN_0209854c(void *);
extern u8 *FUN_02084798(s32, s32);
extern void FUN_02098e00(void *);
extern void FUN_02096d84(void *);
extern void FUN_02097884(void *, s32, s32);
extern void *FUN_02098df8(void *, s32);
extern void *FUN_02096c94(void *, void *, void *, void *);
extern void *FUN_0209945c(s32, s32);
extern s32 FUN_02099de0(void *, s32);
extern s32 FUN_02078198(s32);
extern s32 FUN_020983f8(void *, s32);
extern s32 FUN_020866b4(s32, void *);
extern s32 FUN_020b7d2c(s32, void *, s32, s32 *, s32 *, s32);
extern void FUN_02036348(VecFx32 *, VecFx32 *, VecFx32 *);
extern s32 FUN_02098574(s32 *, VecFx32 *, s32);
extern void FUN_02083d30(VecFx32 *, s32 *, s32);
extern s32 FUN_0203ae60(void *);
extern s32 FUN_020390f4(void *);
extern void FUN_02094594(void *);
extern void FUN_020946a0(void *);
extern void FUN_02094928(void *, s8);
extern void FUN_0209495c(void *, s32);
extern void FUN_020949e4(void *, s32);
extern s32 FUN_0205c9e4(s32, s32);
extern void FUN_02094638(void *, s32, void *);
extern u8 *FUN_02084778(s32, s32);
extern void FUN_0209882c(void *);
extern void FUN_02098ed0(void *, void *);
extern void FUN_02098ae8(void *, void *);
extern void FUN_02099498(void *, u32);
extern void FUN_020c4470(void *, u32);
extern void FUN_020c44e4(u32, void *);
extern u32 FUN_020c13c8(u32, s32, s32);
extern u32 FUN_0208f068(void);
extern u32 FUN_02077da8(void *);
extern u32 FUN_0208efa8(u32, u32, s32, u32);
extern void FUN_0203955c(void *);
extern void FUN_02045990(void *, u32);
extern NpcEquipRecord *FUN_020845a8(void *);
extern s32 FUN_0209a4f4(void *, s32);
extern s32 FUN_0209a4d4(void *);
extern s32 FUN_02084b14(s32);
extern void FUN_0209b934(void *);
extern void FUN_0209baac(void *);
extern void FUN_0209b8c4(void *);
extern s32 FUN_02033704(void);
extern s32 FUN_02030700(void *);
extern void FUN_0209b680(StageGatePacket *, StageGateKey *, s32);
extern void FUN_020304d8(void *);
extern void FUN_020304b8(void *, void *);
extern void FUN_02030658(void *, VecFx32 *);
extern void FUN_02033658(s32, s32, VecFx32 *);
extern void FUN_02030808(void *, s32, s32);
extern void FUN_0209bb5c(void *);

/* Group 2 callee bridges */
#define NpcNet_SendModifierAction       FUN_0208dc58
#define FieldScene_IsCutsceneActive     FUN_0203b6c4
#define Party_GetLeaderActorId          FUN_0208546c
#define SpawnFx_Create                  FUN_02046d94
#define NpcFormation_GetMgr             FUN_02096488
#define NpcActor_EnterCutscene          FUN_0203bc28
#define NpcActor_ResetPhysics           FUN_020380d4
#define NpcActor_ResetCombatState       FUN_0203acc0
#define NpcFormation_ComputeSlotPos     FUN_02096b70
#define NpcActor_SetPosition            FUN_02037ff0
#define NpcActor_SetYaw                 FUN_02038084
#define NpcActor_ResetTimers            FUN_0203ae04
#define NpcActor_InitEquip              FUN_0203a850
#define NpcActor_InitMove               FUN_0203a6f8
#define NpcActor_ApplyWeaponModel       FUN_020391f8
#define NpcActor_ResetAiLinks           FUN_02094ee0
#define SpawnFxDesc_Init                FUN_0203666c
#define SensorObj_Destroy               FUN_0203c824
#define NpcTriggerSphere_Init           FUN_02094a64
#define CollisionSphere_Set             FUN_020bf680
#define CollisionVolume_SetKind         FUN_020c0484
#define CollisionMgr_SetActive          FUN_020be4f8
#define SensorObj_Create                FUN_020526c8
#define CollisionMgr_GetInstance        FUN_020be450
#define CollisionMgr_Register           FUN_020beccc
#define NpcStats_ReadSummary            FUN_0208652c
#define NpcParty_ReleaseMember          FUN_02084e9c
#define NpcParty_ReleaseLiveObj         FUN_02097b58
#define NpcAiMgr_ClearAll               FUN_0209941c
#define StageSync_GetSceneDesc          FUN_02031c74
#define SaveData_GetMgr                 FUN_02086e3c
#define SaveData_IsLoaded               FUN_02087138
#define SaveData_GetProgressBlock       FUN_020870c4
#define NpcPartyMgr_SpawnAllyByKey      FUN_020965cc
#define NpcCmd_IsBusy                   FUN_02098dcc
#define NpcDataStore_GetInstance        FUN_02099444
#define NpcDataStore_GetLevel           FUN_02099d78
#define Actor_GetWeaponSubId            FUN_0203a9d4
#define NpcCmd_ResolveActor             FUN_0209854c
#define WeaponParam_GetRecord           FUN_02084798
#define NpcCmdHandle_Dtor               FUN_02098e00
#define NpcAiHandler_Dtor               FUN_02096d84
#define NpcAiHandler_SetPolicy          FUN_02097884
#define NpcCmdHandle_Ctor               FUN_02098df8
#define NpcAiHandler_Ctor               FUN_02096c94
#define NpcDataStore_AllocAligned       FUN_0209945c
#define NpcDataStore_GetHistoryLen      FUN_02099de0
#define TargetKind_UsesVirtualEval      FUN_02078198
#define NpcTargetMgr_GetFilterMask      FUN_020983f8
#define TargetScore_EvalFallback        FUN_020866b4
#define SpatialTarget_QueryNearest      FUN_020b7d2c
#define Vec3_SubRaw                     FUN_02036348
#define NpcAi_FindClearStep             FUN_02098574
#define Vec3_ScaleByYaw                 FUN_02083d30
#define NpcActor_IsDisabled             FUN_0203ae60
#define NpcActor_IsMoving               FUN_020390f4
#define NpcActor_BeginMove              FUN_02094594
#define NpcActor_StopAction             FUN_020946a0
#define NpcActor_FinishAttack           FUN_02094928
#define NpcActor_QueueAction            FUN_020949e4
#define Math_Atan2Fx                    FUN_0205c9e4
#define NpcActor_BeginStrafe            FUN_02094638
#define TechParam_GetRecord             FUN_02084778
#define NpcActionQueue_SnapTarget       FUN_02098ed0
#define NpcCmd_FacePosition             FUN_02098ae8
#define NpcDataStore_FreeBuf            FUN_02099498
#define TaggedStr_InitFromPtr           FUN_020c4470
#define TaggedStr_CopyToPtr             FUN_020c44e4
#define HeapObj_AllocAligned            FUN_020c13c8
#define AllyNameMgr_GetInstance         FUN_0208f068
#define ActionPalette_GetLangId         FUN_02077da8
#define AllyNameMgr_LookupName          FUN_0208efa8
#define EquipItem_Init                  FUN_0203955c
#define EquipItem_CopyFromPtr           FUN_02045990
#define EquipItem_GetAttrRecord         FUN_020845a8
#define StageHazard_ResolveStatusKind   FUN_0209a4f4
#define StageHazard_ResolveStatusLevel  FUN_0209a4d4
#define StageGimmick_ResolveAreaIndex   FUN_02084b14
#define StageGate_InitVisual            FUN_0209b934
#define StageGate_InitCollision         FUN_0209baac
#define StageGate_InitAudio             FUN_0209b8c4
#define StageScene_IsAltMode            FUN_02033704
#define FieldPred_Evaluate              FUN_02030700
#define StageGatePacket_Build           FUN_0209b680
#define FieldObj_PlayDefaultAnim        FUN_020304d8
#define FieldObj_PlayNamedAnim          FUN_020304b8
#define FieldObj_SetPosition            FUN_02030658
#define Sound_PlaySe3D                  FUN_02033658
#define FieldPred_Configure             FUN_02030808
#define StageGate_TriggerCloseFx        FUN_0209bb5c

/* ---- Group 2 readable function bridges ---- */
#define NpcActor_SendModifierAction     FUN_0209495c
#define NpcActor_SpawnOrWarp            FUN_02094be0
#define NpcActor_InitProximityTrigger   FUN_02094db8
#define NpcPartyMgr_ClearActiveSlots    FUN_020964f4
#define NpcPartyMgr_SpawnStoryAllies    FUN_02096b98
#define NpcAi_UpdateFollowRange         FUN_02097200
#define NpcAi_ComputeActionRange        FUN_02097320
#define NpcAiMgr_SetupSlot              FUN_02097c78
#define NpcAi_EvalTargetScore           FUN_02098110
#define NpcAi_RankNearbyTargets         FUN_02098320
#define NpcAi_ComputeEvadeOffset        FUN_020985c4
#define NpcCmd_StartMove                FUN_020987e8
#define NpcCmd_StopAction               FUN_0209882c
#define NpcCmd_DispatchAttackCombo      FUN_02098a08
#define NpcCmd_CancelOrFinishAttack     FUN_02098a54
#define NpcCmd_UseAction                FUN_02098aa4
#define NpcCmd_StrafeAroundTarget       FUN_02098b48
#define NpcActionQueue_BeginAction      FUN_0209926c
#define NpcDataStore_Dtor               FUN_020995c8
#define NpcDataStore_RebuildNames       FUN_02099920
#define NpcDataStore_BuildEquipItem     FUN_02099b68
#define StageHazard_FillAttackDesc      FUN_0209a52c
#define StageGimmickRes_LoadAsync       FUN_0209b030
#define StageGateObj_Ctor               FUN_0209b100
#define StageGateObj_HandleEvent        FUN_0209b6bc

/* ============================================================================
 * GROUP 3: Loot/Item Text, Party Status, PlayRecord & Stage Objects (0x0209c160..0x020a37c8)
 * ============================================================================ */

/* ---- Group 3 constants ---- */
#define LOOT_BONUS_PERCENT_MAX          100
#define LOOT_BONUS_GROUP_COUNT          2
#define LOOT_BONUS_GROUP_STRIDE         10
#define STAGE_BEACON_SLOTS              4
#define STAGE_BEACON_KEY_BASE           0x25
#define PARTY_STATUS_PLAYERS            4
#define PARTY_STATUS_LEADER_IDX         6
#define PARTY_STATUS_SUB_LEADER         4
#define PARTY_STATUS_ALLY_SLOTS         5
#define ITEM_NAME_BASE_CAP              21
#define ITEM_NAME_FULL_CAP              27
#define ITEM_NAME_PREFIX_TABLE_ID       88
#define ITEM_NAME_MAX_GRIND             99
#define ITEM_CAT_WEAPON                 0
#define ITEM_CAT_ARMOR                  1
#define ITEM_CAT_SPECIAL_STACK          3
#define ITEM_SUB_NO_PREFIX              17
#define STAGE_BOMB_OFFSET_FX            2048
#define STAGE_BOMB_FX_FUSE              15
#define STAGE_BOMB_FX_EXPLODE           9
#define STAGE_BOMB_SE_FUSE              14
#define STAGE_BOMB_SE_EXPLODE           15
#define STAGE_PILLAR_LIFT_FX            0xc000
#define STAGE_PILLAR_SYNC_FRAMES        360
#define STAGE_CAM_CAT_MAX               5
#define STAGE_CAM_ZOOM_DEFAULT          4096
#define STAGE_ZONE_ANCHOR_SLOTS         4
#define STAGE_ZONE_NEAR_DIST_FX         (13 << 12)
#define STAGE_SWITCH_OBJ_KIND           21
#define STAGE_SWITCH_INTERACT_KIND      6
#define STAGE_SWITCH_FX_KIND            48
#define STAGE_SWITCH_RADIUS             12
#define STAGE_KEY_OBJ_KIND              24
#define STAGE_KEY_INTERACT_KIND         7
#define STAGE_KEY_RADIUS                13
#define STAGE_SPIN_CYCLE_FRAMES         30
#define STAGE_SPIN_ANGLE_STEP           2184
#define STAGE_SPIN_BOB_AMP              410
#define STAGE_SPIN_YAW_DECAY            91
#define PLAYREC_TOP_SCORE_COUNT         10
#define STAGE_DEBRIS_OBJ_KIND           0x1d
#define STAGE_DEBRIS_DEFAULT_COUNT      8
#define STAGE_DEBRIS_STRIDE             0x74
#define STAGE_TERMINAL_OBJ_KIND         0x1e
#define STAGE_TERMINAL_INTERACT_KIND    9
#define STAGE_TERMINAL_RADIUS_STD       0x1d
#define STAGE_TERMINAL_RADIUS_ALT       0x1e
#define STAGE_BOSSGATE_SYNC_FRAMES      240

/* ---- Group 3 structs ---- */
typedef struct LootBonusTable {
    u8 _pad00[0x6c];            /* +0x00 */
    u32 packed_weights[27][2];  /* +0x6c */
    u8 base_chance[27];         /* +0x144 */
    u8 alt_chance[27];          /* +0x15f */
} LootBonusTable;

typedef struct PartyMemberFlags {
    u8 _pad00[8];               /* +0x00 */
    u8 flags[20];               /* +0x08 */
} PartyMemberFlags;

typedef struct PartyStatusBoard {
    u8 header_flags[6];         /* +0x00 */
    u8 leader_active;           /* +0x06 */
    u8 _pad07;                  /* +0x07 */
    u8 member_data[112];        /* +0x08 */
} PartyStatusBoard;

typedef struct PartyCondRule {
    s8 _pad00;                  /* +0x00 */
    s8 rule_kind;               /* +0x01 */
    s16 cond_field;             /* +0x02 */
} PartyCondRule;

typedef struct ItemNameRaw {
    u8 category;                /* +0x00 */
    u8 sub_kind;                /* +0x01 */
    u8 _pad02;                  /* +0x02 */
    u8 rarity_flags;            /* +0x03 */
    s32 word1;                  /* +0x04 */
    s32 word2;                  /* +0x08 */
} ItemNameRaw;

typedef struct AreaTransitionReq {
    u8 _pad00[0x0c];            /* +0x00 */
    s32 target_area;            /* +0x0c */
} AreaTransitionReq;

typedef struct StageFxSpawnDesc {
    s32 words_pre[8];           /* +0x00 */
    VecFx32 position;           /* +0x20 */
    u8 _pad2c[0x0e];            /* +0x2c */
    u16 yaw;                    /* +0x3a */
    s32 words_mid[6];           /* +0x3c */
    s32 fx_kind;                /* +0x54 */
    s32 owner_id;               /* +0x58 */
    s32 words_tail[2];          /* +0x5c */
} StageFxSpawnDesc;

typedef struct StageBombObj {
    u8 _pad00[0x1c];            /* +0x00 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u8 phase;                   /* +0x2e */
    u8 _pad2f;                  /* +0x2f */
    u8 _pad30[0x1c];            /* +0x30 */
    u8 *state_flags;            /* +0x4c */
    u8 collider_ctx[0xec];      /* +0x50 */
    s32 fuse_flags;             /* +0x13c */
    s32 timer;                  /* +0x140 */
} StageBombObj;

typedef struct StageCameraZoneConfig {
    u8 _pad00[0x20];            /* +0x00 */
    s8 category;                /* +0x20 */
} StageCameraZoneConfig;

typedef struct StageCameraZoneObj {
    u8 _pad00[0x120];           /* +0x00 */
    StageCameraZoneConfig *config;/* +0x120 */
    u8 _pad124[0x20];           /* +0x124 */
    s32 active_param;           /* +0x144 */
    u8 _pad148[0x5c];           /* +0x148 */
    s32 zone_flags;             /* +0x1a4 */
} StageCameraZoneObj;

typedef struct StageSwitchConfig {
    u8 _pad00[8];               /* +0x00 */
    u8 pred_c_data[8];          /* +0x08 */
    u8 pred_a_data[8];          /* +0x10 */
    u8 pred_b_data[8];          /* +0x18 */
} StageSwitchConfig;

typedef struct StageSwitchFxObj {
    void *vtable;               /* +0x00 */
    StageSwitchConfig **cfg_ref;/* +0x04 */
    u8 _pad08[0x14];            /* +0x08 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u16 _pad2e;                 /* +0x2e */
    void *interact_vtable;      /* +0x30 */
    u8 _pad34[0x0c];            /* +0x34 */
    s16 trigger_offset;         /* +0x40 */
    s16 trigger_radius;         /* +0x42 */
    StageSwitchConfig *config;  /* +0x44 */
    u8 *state_flags;            /* +0x48 */
    u8 pred_a[8];               /* +0x4c */
    u8 pred_b[8];               /* +0x54 */
    u8 pred_c[8];               /* +0x5c */
    NpcSpawnFxHandle *idle_fx;  /* +0x64 */
    s32 active_state;           /* +0x68 */
    s32 extra_state;            /* +0x6c */
} StageSwitchFxObj;

typedef struct StageSwitchPacketBuf {
    s8 key_b0;                  /* +0x00 */
    s8 key_b1;                  /* +0x01 */
    s8 key_b2;                  /* +0x02 */
    u8 key_b3;                  /* +0x03 */
    u8 pkt_head[4];             /* +0x04 */
    s8 pkt_k0;                  /* +0x08 */
    s8 pkt_k1;                  /* +0x09 */
    s8 pkt_k2;                  /* +0x0a */
    u8 pkt_k3;                  /* +0x0b */
    u8 pkt_tail[4];             /* +0x0c */
} StageSwitchPacketBuf;

typedef struct StageKeyConfig {
    u8 pred_c_data[8];          /* +0x00 */
    u8 pred_a_data[8];          /* +0x08 */
    u8 pred_b_data[8];          /* +0x10 */
    u8 _pad18[4];               /* +0x18 */
    s32 entry_request;          /* +0x1c */
} StageKeyConfig;

typedef struct StageKeyObj {
    void *vtable;               /* +0x00 */
    StageKeyConfig **cfg_ref;   /* +0x04 */
    u8 _pad08[0x28];            /* +0x08 */
    void *interact_vtable;      /* +0x30 */
    u8 _pad34[0x0c];            /* +0x34 */
    s16 trigger_offset;         /* +0x40 */
    s16 trigger_radius;         /* +0x42 */
    StageKeyConfig *config;     /* +0x44 */
    u8 pred_a[8];               /* +0x48 */
    u8 pred_b[8];               /* +0x50 */
    u8 pred_c[8];               /* +0x58 */
    s32 state_val;              /* +0x60 */
    u8 *state_flags;            /* +0x64 */
    void *shared_entry;         /* +0x68 */
} StageKeyObj;

typedef struct StageSpinObj {
    u8 _pad00[0x1c];            /* +0x00 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x04];            /* +0x28 */
    u16 yaw;                    /* +0x2c */
    u8 mode;                    /* +0x2e */
    u8 _pad2f;                  /* +0x2f */
    u8 _pad30[0x20];            /* +0x30 */
    s32 cycle_frame;            /* +0x50 */
    VecFx32 anchor_pos;         /* +0x54 */
    u16 spin_speed;             /* +0x60 */
} StageSpinObj;

typedef struct PlayRecordScoreEntry {
    u32 score : 31;             /* +0x00 */
    u32 is_special : 1;
} PlayRecordScoreEntry;

typedef struct PlayRecordScoreTable {
    PlayRecordScoreEntry entries[PLAYREC_TOP_SCORE_COUNT]; /* +0x00 */
    u16 owner_ids[PLAYREC_TOP_SCORE_COUNT];                /* +0x28 */
} PlayRecordScoreTable;

typedef struct StageDebrisObj {
    void *vtable;               /* +0x00 */
    s32 **cfg_ref;              /* +0x04 */
    u8 _pad08[0x14];            /* +0x08 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x08];            /* +0x28 */
    s32 *config;                /* +0x30 */
    u8 *piece_pool;             /* +0x34 */
    s32 state_a;                /* +0x38 */
    s32 state_b;                /* +0x3c */
    s16 active_idx;             /* +0x40 */
    s16 piece_count;            /* +0x42 */
} StageDebrisObj;

typedef struct StageTerminalConfig {
    u8 pred_b_data[8];          /* +0x00 */
    u8 pred_a_data[8];          /* +0x08 */
} StageTerminalConfig;

typedef struct StageTerminalObj {
    void *vtable;               /* +0x00 */
    StageTerminalConfig **cfg_ref;/* +0x04 */
    u8 _pad08[0x28];            /* +0x08 */
    void *interact_vtable;      /* +0x30 */
    u8 _pad34[0x0c];            /* +0x34 */
    u16 trigger_offset;         /* +0x40 */
    u16 trigger_radius;         /* +0x42 */
    StageTerminalConfig *config;/* +0x44 */
    u8 pred_a[8];               /* +0x48 */
    u8 pred_b[8];               /* +0x50 */
    s32 state_a;                /* +0x58 */
    s32 alt_mode;               /* +0x5c */
} StageTerminalObj;

typedef struct StageBossGateObj {
    u8 _pad00[0x2e];            /* +0x00 */
    u8 phase;                   /* +0x2e */
    u8 _pad2f[0x1d];            /* +0x2f */
    u8 *state_flags;            /* +0x4c */
    u8 _pad50[0xe8];            /* +0x50 */
    s32 gate_flags;             /* +0x138 */
    u8 _pad13c[0x10];           /* +0x13c */
    s32 phase_timer;            /* +0x14c */
    u8 _pad150[0x34];           /* +0x150 */
    s32 phase_limit;            /* +0x184 */
} StageBossGateObj;

/* ---- Group 3 extern globals (exact twin relocation symbols) ---- */
extern void *D_02108c54;
extern void *DAT_0211a620;
extern char DAT_020fb4d4[];
extern char DAT_020fb4dc[];
extern s32 DAT_0210e24c;
extern s32 DAT_020fa288;
extern s32 DAT_020fa284;
extern const s16 UNK_020ed83c[];
extern s32 UNK_020fb624[];
extern s32 UNK_020fb604[];
extern void *UNK_02108c84;
extern void *DAT_02108cf4;
extern char UNK_020fb814[];
extern char UNK_020fb838[];
extern char UNK_020fb890[];
extern char UNK_020fb8b4[];
extern char UNK_0211a640[];
extern u8 DAT_020fbae8[];
extern s32 DAT_020fbd48[];
extern s32 DAT_020fbd68;
extern s32 DAT_020fbd90;
extern void *UNK_02108d04;

#define g_StageFlagStoreD               D_02108c54
#define g_ItemTextBank                  DAT_0211a620
#define g_ItemGrindFmt                  DAT_020fb4d4
#define g_ItemCountFmt                  DAT_020fb4dc
#define g_QuestAreaMgr                  DAT_0210e24c
#define g_PendingAreaLock               DAT_020fa288
#define g_PendingAreaId                 DAT_020fa284
#define g_SinCosFxTable                 UNK_020ed83c
#define g_StageCamCatMap                UNK_020fb624
#define g_StageCamSpecialIds            UNK_020fb604
#define g_StageCamCtrlUnk               UNK_02108c84
#define g_PlayerMgrInstance             DAT_02108cf4
#define g_StageSwitchMainVtable         UNK_020fb814
#define g_StageSwitchInteractVtable     UNK_020fb838
#define g_StageKeyMainVtable            UNK_020fb890
#define g_StageKeyInteractVtable        UNK_020fb8b4
#define g_StageKeySharedPool            UNK_0211a640
#define g_StageInteractVtable           DAT_020fbae8
#define g_StageDebrisVtable             DAT_020fbd48
#define g_StageTerminalMainVtable       DAT_020fbd68
#define g_StageTerminalInteractVtable   DAT_020fbd90
#define g_LocalPlayerUnk                UNK_02108d04

static inline void QuestArea_SetPendingIfUnlocked(s32 area_id)
{
    if (!g_PendingAreaLock)
        g_PendingAreaId = area_id;
}

/* ---- Group 3 extern callees ---- */
extern s32 FUN_0209c3b8(void *);
extern u32 FUN_0209beac(u32);
extern s32 FUN_0203b3e4(void *);
extern s32 FUN_020b7fdc(s32, s32);
extern s32 FUN_0209c774(void *, s32, s32);
extern s32 FUN_020967cc(void *, s32);
extern s32 FUN_0209685c(void *, s32);
extern s32 FUN_0209ca50(char *, void *);
extern s32 FUN_0209e238(void *, char *, s32, s32, s32);
extern s32 FUN_020c3f90(char *, s32, char *, ...);
extern void FUN_0209cb80(char *, s32);
extern void FUN_02031e28(void *);
extern void *FUN_020780f4(void);
extern void FUN_02078180(void *);
extern void FUN_02094258(void *, void *, s32);
extern void FUN_020328f4(void *, void *, s32);
extern s32 FUN_0206d124(void *);
extern void FUN_02050ed0(s32, s32);
extern void FUN_02050f8c(s32, s32);
extern void *FUN_020b77e4(void);
extern void FUN_020b7774(void *);
extern void FUN_02078184(void *);
extern void FUN_02099f1c(void *);
extern void *FUN_020306a4(void *);
extern s32 FUN_020424b4(void *, s32);
extern s32 FUN_020424d8(void *, s32);
extern void FUN_02099f50(void *);
extern void FUN_0209db7c(void *, void *, s32);
extern void FUN_0203041c(void *);
extern void *FUN_0209f170(void);
extern void FUN_0209f3d0(void *, s32);
extern void FUN_0209f404(void *, s32);
extern void FUN_02034534(void *, s32, s32);
extern void *FUN_020352a4(void *, s32);
extern void *FUN_02039200(void *);
extern s32 FUN_0203bf3c(void *);
extern void *FUN_020a0c28(void *, s32, s32 *);
extern void *FUN_020a0c00(void *, s32);
extern void FUN_0203067c(void *, u16);
extern void FUN_02040a34(void *);
extern void *FUN_020aea90(void *);
extern void *FUN_020aead0(void *);
extern s32 FUN_020304f8(void *);
extern void FUN_020aeb64(void *, s32);
extern void FUN_020af9d8(void *, VecFx32 *);
extern void FUN_020a18e8(void *, void *);
extern void FUN_02032dfc(void *, void *);
extern s32 FUN_0206d36c(void *, s32 *);
extern s32 FUN_0203d02c(void *);
extern void FUN_020a2978(void *, void *, s32, s32);
extern void FUN_020a3164(void *);
extern void FUN_020a3274(void *);
extern s32 FUN_02084cc0(void *);
extern void FUN_02033850(s32);

/* Group 3 callee bridges */
#define LootTable_GetCategory           FUN_0209c3b8
#define LootRng_NextMod                 FUN_0209beac
#define Actor_IsCombatReady             FUN_0203b3e4
#define PartyStatus_QueryFlag           FUN_020b7fdc
#define PartyStatusBoard_CheckMember    FUN_0209c774
#define NpcFormation_IsSlotActive       FUN_020967cc
#define NpcFormation_GetSlotActorId     FUN_0209685c
#define ItemName_LookupBase             FUN_0209ca50
#define TextBank_ReadEntry              FUN_0209e238
#define TextFmt_Printf                  FUN_020c3f90
#define TextFmt_FormatNumber            FUN_0209cb80
#define StageSync_FlushEvents           FUN_02031e28
#define TransitionUi_GetInstance        FUN_020780f4
#define TransitionUi_Begin              FUN_02078180
#define TransitionUi_End                FUN_02078184
#define AreaKey_BuildFromReq            FUN_02094258
#define RoomState_ApplyAreaKey          FUN_020328f4
#define AreaKey_IsValid                 FUN_0206d124
#define QuestAreaMgr_SetArea            FUN_02050ed0
#define QuestAreaMgr_ResetStage         FUN_02050f8c
#define FieldAudio_GetMgr               FUN_020b77e4
#define FieldAudio_OnAreaChange         FUN_020b7774
#define FieldCollider_Deactivate        FUN_02099f1c
#define FieldObj_GetAnimCtrl            FUN_020306a4
#define AnimCtrl_GetCurFrame            FUN_020424b4
#define AnimCtrl_GetEndFrame            FUN_020424d8
#define FieldCollider_SyncTransform     FUN_02099f50
#define StagePillarPacket_Build         FUN_0209db7c
#define FieldObj_UpdateBase             FUN_0203041c
#define StageCamUi_GetInstance          FUN_0209f170
#define StageCamUi_SetActive            FUN_0209f3d0
#define StageCamUi_SetMode              FUN_0209f404
#define StageCamCtrl_RequestZoom        FUN_02034534
#define PlayerMgr_GetSlot               FUN_020352a4
#define PlayerSlot_GetActor             FUN_02039200
#define PlayerActor_IsAlive             FUN_0203bf3c
#define StageKeyPool_Acquire            FUN_020a0c28
#define StageKeyPool_GetByIndex         FUN_020a0c00
#define FieldObj_SetYaw                 FUN_0203067c
#define StageInteractBase_Dtor          FUN_02040a34
#define DebrisPiece_Ctor                FUN_020aea90
#define DebrisPiece_Dtor                FUN_020aead0
#define FieldObj_GetModelId             FUN_020304f8
#define DebrisPiece_SetModel            FUN_020aeb64
#define DebrisPiece_SetOrigin           FUN_020af9d8
#define StageDebris_AttachPiece         FUN_020a18e8
#define RoomState_GetStageName          FUN_02032dfc
#define StageName_QueryMode             FUN_0206d36c
#define LocalPlayer_IsTriggered         FUN_0203d02c
#define BossGatePacket_Build            FUN_020a2978
#define StageBossGate_UpdateFx          FUN_020a3164
#define StageBossGate_UpdateCollision   FUN_020a3274
#define PartyNet_GetLocalIndex          FUN_02084cc0
#define FieldUi_SetControlLock          FUN_02033850

/* ---- Group 3 readable function bridges ---- */
#define LootTable_RollBonusDrop         FUN_0209c160
#define StageBeaconGroup_Dtor           FUN_0209c4a4
#define StageBeaconGroup_SpawnSlot      FUN_0209c52c
#define PartyStatusBoard_Refresh        FUN_0209c5cc
#define PartyStatusBoard_FindTarget     FUN_0209c7a4
#define ItemName_FormatFull             FUN_0209ca8c
#define QuestStage_OnAreaTransition     FUN_0209cc0c
#define StageBombObj_HandleEvent        FUN_0209d9f4
#define StagePillarObj_Update           FUN_0209dc00
#define StageCameraObj_HandleEvent      FUN_0209e9cc
#define StageZone_IsLeaderNearAnchor    FUN_0209eaf4
#define StageSwitchFxObj_Ctor           FUN_0209f60c
#define StageSwitchFxObj_HandleEvent    FUN_0209f834
#define StageKeyObj_Ctor                FUN_0209fd50
#define StageSpinObj_Update             FUN_020a01b8
#define StageInteractObj_Dtor           FUN_020a0728
#define StageInteractObj_Delete         FUN_020a0744
#define PlayRecord_InsertTopScore       FUN_020a15d0
#define StageDebrisObj_Ctor             FUN_020a16c0
#define StageTerminalObj_Ctor           FUN_020a1920
#define StageBossGateObj_Update         FUN_020a2f6c
#define StageBossGate_NoopA             FUN_020a30e8
#define StageBossGate_ReleasePlayers    FUN_020a3218
#define StageGimmick_NoopA              FUN_020a37c4
#define StageGimmick_NoopB              FUN_020a37c8

/* ============================================================================
 * GROUP 4: Lobby Preview, PictoChat UI, OAM & Player Combat/Motion (0x020a4168..0x020accf8)
 * ============================================================================ */

/* ---- Group 4 constants ---- */
#define PICTO_BG3_SCREEN_BASE           0x1f
#define PICTO_BG_CLEAR_CHAR_LEN         0x20
#define DISPCNT_PLANE_SHIFT             8
#define DISPCNT_PLANE_MASK              0x1f00u
#define DISPCNT_PLANE_CLEAR_MASK        0xffffe0ffu
#define LOBBY_PREVIEW_SLOTS             4
#define PICTO_DRAW_UI_SIZE              0x1c34u
#define PICTO_PRESET_UI_SIZE            0x164u
#define OAM_EFFECT_AFFINE               0x100
#define OAM_EFFECT_AFFINE_DOUBLE        0x300
#define OAM_MODE_BITMAP                 3
#define PICTO_STROKE_Y_OFFSET           37
#define PICTO_STROKE_FAST_DIST_SQ       25
#define PICTO_STROKE_SE_DIST_SQ         3
#define PICTO_PRESET_LIST_OBJ_SIZE      24
#define PICTO_PRESET_DATA_BUF_SIZE      0x3c50
#define PICTO_PRESET_ENTRY_STRIDE       772
#define PICTO_PRESET_NPC_COUNT          7
#define PICTO_PRESET_STD_COUNT          20
#define PICTO_PRESET_DEFAULT_COUNT      19
#define PICTO_PRESET_POS_X              0x80000
#define PICTO_PRESET_POS_Y              0xc0000
#define QUICK_MENU_MIN_COUNTER          10
#define FIELD_MENU_TASK_PRIO            0x18
#define PLAYER_ATTACK_ELEM_COUNT        5
#define PLAYER_HIT_RADIUS_FX            0x800
#define PLAYER_LOCK_SENSOR_SLOTS        4
#define PLAYER_ROOT_PROBE_STEP          256
#define PLAYER_ROOT_ALT_STATE           15
#define PLAYER_ROOT_ALT_FRAME_MAX       8192
#define PLAYER_SHORTCUT_MAX             80

/* ---- Group 4 structs ---- */
typedef struct LobbyIdentityHead {
    u16 words[9];               /* +0x00 */
} LobbyIdentityHead;

typedef struct LobbyIdentitySlot {
    LobbyIdentityHead head;     /* +0x00 */
    u16 tail;                   /* +0x12 */
} LobbyIdentitySlot;

typedef struct LobbyAnimSlot {
    s32 state_a;                /* +0x00 */
    s32 anim_ctrl;              /* +0x04 */
    s32 state_b;                /* +0x08 */
} LobbyAnimSlot;

typedef struct LobbyAppearanceRaw {
    u8 _pad00[36];              /* +0x00 */
    u8 anim_pair_id;            /* +0x24 */
    u8 _pad25[49];              /* +0x25 */
    u8 pose_kind;               /* +0x56 */
} LobbyAppearanceRaw;

typedef struct LobbyPreviewMgr {
    s32 _pad00;                 /* +0x00 */
    s32 active_flag;            /* +0x04 */
    s32 fade_timer;             /* +0x08 */
    u8 _pad0c[0x10];            /* +0x0c */
    void *models[LOBBY_PREVIEW_SLOTS];          /* +0x1c */
    LobbyIdentitySlot identities[LOBBY_PREVIEW_SLOTS]; /* +0x2c */
    LobbyAnimSlot anims[LOBBY_PREVIEW_SLOTS];   /* +0x7c */
} LobbyPreviewMgr;

typedef struct PictoModeGlobalState {
    s32 mode;                   /* +0x00 */
    s32 _pad04[5];              /* +0x04 */
    s32 pending_flag;           /* +0x18 */
} PictoModeGlobalState;

typedef struct GXOamAttrPacked {
    u32 attr01;                 /* +0x00 */
    u16 attr2;                  /* +0x04 */
    u16 _pad06;                 /* +0x06 */
} GXOamAttrPacked;

typedef struct PictoSavedCanvas {
    u8 pixels[768];             /* +0x000 */
    u8 brush_state;             /* +0x300 */
} PictoSavedCanvas;

typedef struct PictoDrawGlobals {
    u8 last_brush;              /* +0x00 */
    u8 _pad01[3];               /* +0x01 */
    s32 active_flag;            /* +0x04 */
    PictoSavedCanvas *shared_canvas; /* +0x08 */
} PictoDrawGlobals;

typedef struct PictoDrawUi {
    void *vtable;               /* +0x0000 */
    u8 _pad04[0x1c];            /* +0x0004 */
    void *sub_vtable;           /* +0x0020 */
    u8 _pad24[0x34];            /* +0x0024 */
    u16 draw_flags;             /* +0x0058 */
    u8 _pad5a[0x9a];            /* +0x005a */
    u8 canvas_obj[4];           /* +0x00f4 */
    u8 canvas_pixels[0x1808];   /* +0x00f8 */
    u16 prev_touch_x;           /* +0x1900 */
    u16 prev_touch_y;           /* +0x1902 */
    s32 stroke_active;          /* +0x1904 */
    u8 _pad1908[0x08];          /* +0x1908 */
    void *scratch_buf;          /* +0x1910 */
    u8 _pad1914[0x304];         /* +0x1914 */
    s32 ui_mode;                /* +0x1c18 */
    u8 _pad1c1c[0x10];          /* +0x1c1c */
    void *overlay_obj;          /* +0x1c2c */
    u8 stroke_dirty;            /* +0x1c30 */
} PictoDrawUi;

typedef void (*PictoStrokeFn)(void *, s32, s32);

typedef struct PictoPresetListObj {
    u8 _pad00[0x08];            /* +0x00 */
    s32 selected_idx;           /* +0x08 */
    u8 _pad0c[0x04];            /* +0x0c */
    s32 list_ready;             /* +0x10 */
} PictoPresetListObj;

typedef struct PictoPresetSelected {
    u8 _pad00[0x18];            /* +0x00 */
    s32 cursor_index;           /* +0x18 */
} PictoPresetSelected;

typedef struct PictoPresetGlobals {
    u8 saved_slot_a;            /* +0x00 */
    u8 saved_slot_b;            /* +0x01 */
    u8 saved_slot_c;            /* +0x02 */
    u8 _pad03;                  /* +0x03 */
    s32 active_flag;            /* +0x04 */
} PictoPresetGlobals;

typedef struct PictoPresetUi {
    void *vtable;               /* +0x000 */
    u8 _pad04[0x1c];            /* +0x004 */
    void *sub_vtable;           /* +0x020 */
    u8 _pad24[0xd0];            /* +0x024 */
    s32 ui_mode;                /* +0x0f4 */
    s32 archive_handle;         /* +0x0f8 */
    PictoPresetListObj *list_obj;/* +0x0fc */
    u8 _pad100[0x38];           /* +0x100 */
    s32 is_shortcut_mode;       /* +0x138 */
    u8 _pad13c[0x04];           /* +0x13c */
    void *sprite_obj;           /* +0x140 */
    s32 name_slot_idx;          /* +0x144 */
    u8 _pad148[0x04];           /* +0x148 */
    u16 list_kind;              /* +0x14c */
    u16 _pad14e;                /* +0x14e */
    u8 _pad150[0x04];           /* +0x150 */
    s32 anchor_x;               /* +0x154 */
    s32 anchor_y;               /* +0x158 */
} PictoPresetUi;

typedef struct PlayerHitTriggerActor {
    u8 _pad00[0xb4];            /* +0x000 */
    s32 pos_x;                  /* +0x0b4 */
    s32 pos_y;                  /* +0x0b8 */
    s32 pos_z;                  /* +0x0bc */
    u8 _padc0[0x3c];            /* +0x0c0 */
    s32 actor_id;               /* +0x0fc */
    u8 _pad100[0xa48];          /* +0x100 */
    s32 sphere_center_x;        /* +0xb48 */
    s32 sphere_center_z;        /* +0xb4c */
    s32 sphere_radius;          /* +0xb50 */
    u8 sphere_desc[0x24];       /* +0xb54 */
    s32 vol_header;             /* +0xb78 */
    u32 vol_flags;              /* +0xb7c */
    s32 vol_radius;             /* +0xb80 */
    u8 vol_copy[0x28];          /* +0xb84 */
    void *collision_handle;     /* +0xbac */
} PlayerHitTriggerActor;

typedef struct LockSensorPart {
    s32 _pad00;                 /* +0x00 */
    s32 flags;                  /* +0x04 */
} LockSensorPart;

typedef struct PlayerLockSensorActor {
    u8 _pad00[180];             /* +0x000 */
    u8 world_pos[12];           /* +0x0b4 */
    u16 yaw;                    /* +0x0c0 */
    u8 _padc2[572 - 194];       /* +0x0c2 */
    s32 mode_override;          /* +0x23c */
    s32 combat_state;           /* +0x240 */
    u8 _pad244[664 - 580];      /* +0x244 */
    LockSensorPart *sensors[PLAYER_LOCK_SENSOR_SLOTS]; /* +0x298 */
    u8 _pad2a8[1976 - 680];     /* +0x2a8 */
    s32 range_tbl[2][4];        /* +0x7b8 */
    u16 arc_tbl[2][4];          /* +0x7d8 */
    u8 kind_tbl[2][4];          /* +0x7e8 */
} PlayerLockSensorActor;

typedef struct RootAnimCtrl {
    u8 _pad00[0x18];            /* +0x00 */
    s32 flags;                  /* +0x18 */
} RootAnimCtrl;

typedef struct PlayerRootMotionActor {
    u8 _pad00[0x8c];            /* +0x000 */
    RootAnimCtrl *anim_ctrl;    /* +0x08c */
    u8 _pad90[0x0c];            /* +0x090 */
    VecFx32 position;           /* +0x09c */
    VecFx32 prev_position;      /* +0x0a8 */
    u8 _padb4[0x74];            /* +0x0b4 */
    VecFx32 safe_position;      /* +0x128 */
    u8 _pad134[0x10c];          /* +0x134 */
    s32 action_state;           /* +0x240 */
} PlayerRootMotionActor;

/* ---- Group 4 extern globals (exact twin relocation symbols) ---- */
extern char DAT_020fbfc4[];
extern char UNK_0211a9c4[];
extern void *DAT_020fbfe4;
extern char DAT_020fbff8[];
extern PictoModeGlobalState DAT_0211a664;
extern s32 DAT_02101dd4;
extern char DAT_020fc054[];
extern char DAT_020fc070[];
extern PictoDrawGlobals DAT_0211a984;
extern u8 DAT_020fc048;
extern char UNK_020fc1e8[];
extern char UNK_020fc204[];
extern PictoPresetGlobals UNK_0211a994;
extern char UNK_020fc350[];
extern char UNK_020fc370[];
extern void *D_02108c64;
extern const VecFx32 DAT_020f5158;
extern const s32 DAT_020f514c[3];

#define g_PictoBgResName                DAT_020fbfc4
#define g_LobbyAnimBank                 UNK_0211a9c4
#define g_PictoCanvasVtable             DAT_020fbfe4
#define g_PictoCanvasResName            DAT_020fbff8
#define g_PictoModeState                DAT_0211a664
#define g_PictoOwnerContext             DAT_02101dd4
#define g_PictoDrawMainVtable           DAT_020fc054
#define g_PictoDrawSubVtable            DAT_020fc070
#define g_PictoDrawGlobals              DAT_0211a984
#define g_PictoEraserActive             DAT_020fc048
#define g_PictoPresetMainVtable         UNK_020fc1e8
#define g_PictoPresetSubVtable          UNK_020fc204
#define g_PictoPresetGlobals            UNK_0211a994
#define g_PictoPresetArcPath            UNK_020fc350
#define g_PictoPresetArcMount           UNK_020fc370
#define g_RoomStateD                    D_02108c64
#define g_PlayerHitParams               DAT_020f5158
#define g_PlayerHitInfoTable            DAT_020f514c

/* ---- Group 4 extern callees ---- */
extern void FUN_020a45a4(u32);
extern void FUN_020c2b84(s32, void *, s32, s32, s32);
extern void FUN_020a45c8(s32, s32, s32, s32, s32);
extern void *FUN_0205e090(void);
extern void *FUN_0205e328(void);
extern void *FUN_02078dac(void *, s32, s32);
extern void *FUN_020afe98(void *, s32);
extern void FUN_020a4810(void *, VecFx32 *, u16 *, s32);
extern void FUN_020ae500(void *, s32, s32);
extern void FUN_020a4840(void *, s32, void *, void *);
extern void FUN_020a4888(void *, s32);
extern void FUN_02078f48(void *, s32, void *);
extern void FUN_02078f88(void *, s32);
extern void FUN_020c2aa8(void *);
extern void *FUN_020ba918(u32);
extern void *FUN_020a54fc(void *, s32, s32);
extern void *FUN_020a60f8(void *, s32, s32);
extern void FUN_020c2d94(s32, s32, s32);
extern void FUN_0208bdb8();
extern void FUN_02080d3c(void *, void *);
extern void FUN_020ba8b4(void *);
#ifndef __cplusplus
extern void FUN_020a75c0();
#endif
extern void FUN_020a4b18(void *);
extern void FUN_020ba940(void *);
extern s32 FUN_020a5f7c(void *);
extern PictoSavedCanvas *FUN_020a52d4(void *);
extern void FUN_020a7704(void *, s32, s32);
extern void FUN_020a7730(void *, s32, s32);
extern void FUN_020a75e0(void *, s32, s32, s32, s32, PictoStrokeFn);
extern void FUN_020a5cdc(void *);
extern void FUN_020c1d7c(s32, s32, s32, s32, s32);
extern s32 FUN_020bc26c(u16 *, u16 *);
extern void FUN_0208efd4(u32, s32);
extern PictoPresetSelected *FUN_020a5240(void);
extern void *FUN_020afec0(void *, s32);
extern u8 *FUN_020a6750(void *);
extern s32 FUN_020967a4(void *);
extern s32 FUN_020c49e8(s32, void *);
extern s32 FUN_020c2438(void *, void *, void *, s32);
extern void FUN_020aff74(void *, s32, void *);
extern void FUN_020a67bc(void *);
extern void FUN_020a6774(void *);
extern s32 FUN_020a9248(void *);
extern void FUN_020a95a4(void);
extern void FUN_020a95d4(void);
extern void FUN_020a9604(void);
extern void FUN_020a9644(void);
extern void FUN_020a9684(void);
extern void FUN_020a96a8(void);
extern void FUN_020a96d0(void);
extern void FUN_02050018(s32, void (*)(void), s32, s32);
extern s32 FUN_020b6d34(void *, void *, s32);
extern s32 FUN_020b721c(void *);
extern s32 FUN_020b7224(void *);
extern s32 FUN_020b72a0(void *);
extern s32 FUN_0207f770(void *);
extern void FUN_020c0488(void *);
extern void FUN_02047798(void *, void *);
extern s32 FUN_0203b41c(void *);
extern s32 FUN_02077d50(void *);
extern void FUN_02052668(void *, s32, s32, s32);
extern void FUN_02052878(void *, void *, s32);
extern void FUN_020aae80(void *, s32, s32);
extern s32 FUN_0204243c(void *, s32);
extern s32 FUN_0204260c(void *, s32, void *, void *);
extern s32 FUN_02034b8c(void *, s32);
extern s32 FUN_020ac104(void *);
extern void FUN_020b0714(void *, u32);
extern u16 FUN_0203d388(void *, s32);
extern void FUN_0203d2d8(void *, void *, s32);

/* Group 4 callee bridges */
#define BgLayout_LoadRes                FUN_020c2b84
#define PictoBg_SetupWindow             FUN_020a45c8
#define Gx_GetSubBgCharBase             FUN_0205e090
#define Gx_GetSubObjCharBase            FUN_0205e328
#define UiV7_CpuClear8(dst, len)        FUN_020656b8((dst), 0, (len))
#define LobbyChar_CreateModel           FUN_02078dac
#define LobbyAnimBank_GetClip           FUN_020afe98
#define LobbyPreview_GetSlotTransform   FUN_020a4810
#define LobbyAnim_StartPose             FUN_020ae500
#define LobbyPreview_SetupSlotUi        FUN_020a4840
#define LobbyPreview_RequestRefresh     FUN_020a4888
#define LobbyChar_BindAnimSlot          FUN_02078f48
#define LobbyChar_PlayAnim              FUN_02078f88
#define PictoCanvasBase_Ctor            FUN_020c2aa8
#define UiHeap_Alloc                    FUN_020ba918
#define PictoDrawUi_Ctor                FUN_020a54fc
#define PictoPresetUi_Ctor              FUN_020a60f8
#define ScreenFade_Request              FUN_020c2d94
#define PictoOverlay_Close              FUN_0208bdb8
#define PictoCanvas_CopyOut             FUN_02080d3c
#define UiHeap_FreeArray                FUN_020ba8b4
#define PictoUiBase_Dtor                FUN_020a4b18
#define UiHeap_Free                     FUN_020ba940
#define PictoDrawUi_GetBrushState       FUN_020a5f7c
#define PictoDrawUi_GetTargetCanvas     FUN_020a52d4
#define PictoStroke_Eraser              FUN_020a7704
#define PictoStroke_EraserFast          FUN_020a7730
#define PictoCanvas_DrawSegment         FUN_020a75e0
#define PictoDrawUi_CommitCanvas        FUN_020a5cdc
#define Sound_PlaySeLoop                FUN_020c1d7c
#define Touch_ReadStylusPos             FUN_020bc26c
#define AllyNameMgr_ReleaseSlot         FUN_0208efd4
#define PictoPresetUi_GetActiveList     FUN_020a5240
#define PictoList_Ctor                  FUN_020afec0
#define PictoPresetBuf_Init             FUN_020a6750
#define NpcFormation_GetCount           FUN_020967a4
#define SaveData_ReadPresetBlock        FUN_020c49e8
#define ArcMgr_LoadSync                 FUN_020c2438
#define PictoList_SetEntry              FUN_020aff74
#define PictoPresetUi_FillNpcOrders     FUN_020a67bc
#define PictoPresetUi_FillDefaultMsgs   FUN_020a6774
#define FieldMenu_GetIdleCounter        FUN_020a9248
#define AsyncMenuTask_Enqueue           FUN_02050018
#define FieldMenu_CmdHandlerA           FUN_020a95a4
#define FieldMenu_CmdHandlerB           FUN_020a95d4
#define FieldMenu_CmdHandlerC           FUN_020a9604
#define FieldMenu_CmdHandlerD           FUN_020a9644
#define FieldMenu_CmdHandlerE           FUN_020a9684
#define FieldMenu_CmdHandlerF           FUN_020a96a8
#define FieldMenu_CmdHandlerG           FUN_020a96d0
#define EquipStats_GetElementBonus      FUN_020b6d34
#define EquipStats_GetAtp               FUN_020b721c
#define EquipStats_GetAta               FUN_020b7224
#define EquipStats_GetMst               FUN_020b72a0
#define BuffTracker_GetModifier         FUN_0207f770
#define CollisionVolume_Reset           FUN_020c0488
#define CollisionShape_Copy             FUN_02047798
#define PlayerActor_IsIncapacitated     FUN_0203b41c
#define ActionPalette_GetAimMode        FUN_02077d50
#define LockSensor_Configure            FUN_02052668
#define LockSensor_SetTransform         FUN_02052878
#define PlayerActor_UpdateAimSlot       FUN_020aae80
#define AnimCtrl_HasRootTrack           FUN_0204243c
#define AnimCtrl_SampleRootMtx          FUN_0204260c
#define StageCol_TestGroundPoint        FUN_02034b8c
#define PlayerActor_IsAirborne          FUN_020ac104
#define SaveData_TriggerShortcut        FUN_020b0714
#define PlayerActor_ComputeInputYaw     FUN_0203d388
#define PlayerActor_BeginDash           FUN_0203d2d8

/* ---- Group 4 readable function bridges ---- */
#define StageGimmick_NoopC              FUN_020a4168
#define PictoBg_InitScreen              FUN_020a452c
#define G2_SetVisiblePlaneMask          FUN_020a45a4
#define LobbyPreview_SpawnMember        FUN_020a46c4
#define PictoCanvasRes_Ctor             FUN_020a4920
#define PictoCanvasRes_ClearVram        FUN_020a49a4
#define PictoWindow_ClearVram           FUN_020a4fc8
#define PictoMode_SpawnActiveUi         FUN_020a5034
#define PictoUi_NoopA                   FUN_020a52dc
#define G2_PackOamAttr                  FUN_020a5424
#define PictoDrawUi_Dtor                FUN_020a57d4
#define PictoDrawUi_Delete              FUN_020a58a4
#define PictoDrawUi_HandleTouchStroke   FUN_020a5dc8
#define PictoPresetUi_Dtor              FUN_020a642c
#define PictoPresetUi_Delete            FUN_020a64f8
#define PictoPresetUi_InitList          FUN_020a65d8
#define PictoCanvas_NoopDtor            FUN_020a75c0
#define FieldActor_NoopA                FUN_020a9000
#define FieldActor_NoopB                FUN_020a908c
#define FieldMenu_CanOpenQuickMenu      FUN_020a91f0
#define FieldMenu_DispatchAsyncCmd      FUN_020a94b0
#define PlayerCombat_FillAttackStats    FUN_020aac88
#define PlayerActor_InitHitTrigger      FUN_020ab5d8
#define PlayerActor_UpdateLockSensors   FUN_020abe84
#define PlayerActor_UpdateRootMotion    FUN_020ac2b4
#define PlayerActor_TriggerShortcut     FUN_020ac904
#define PlayerActor_UpdateMoveYaw       FUN_020acc34
#define PlayerActor_StartMoveOrDash     FUN_020accb8
#define PlayerActor_RestoreFacingYaw    FUN_020accf8

/* ============================================================================
 * GROUP 5: Sub-BG Menus, Boids/Swarm, Bag/Inventory, Map BFS & Drops (0x020aef80..0x020b46f4)
 * ============================================================================ */

/* ---- Group 5 constants ---- */
#define SCROLL_LIST_VISIBLE_ROWS        4
#define SCROLL_LIST_VRAM_CLEAR_LEN      0x800u
#define BOID_IDLE_ROLL_THRESH           3686
#define BOID_IDLE_COOLDOWN              10
#define BOID_MAX_ACCEL                  4
#define BOID_MAX_SPEED                  102
#define ZARC_TABLE_ENTRY_COUNT          28
#define ZARC_ARCHIVE_SIZE               88u
#define BAG_STACK_DEFAULT_MAX           99
#define BAG_STACK_UNLIMITED_MAX         999
#define BAG_RECORD_STRIDE               16
#define AREA_TRIGGER_TIER_COUNT         4
#define SPIRAL_FX_YAW_STEP              512
#define SPIRAL_FX_END_STATE             4
#define SPIRAL_FX_SE_BANK               59
#define BUFF_DURATION_FPS               30
#define BUFF_DURATION_PERCENT_DIV       100
#define SUBBG_MENU_INIT_STATE           7
#define MAP_BFS_MAX_DEPTH               2
#define MAP_BFS_DIR_COUNT               4
#define MAP_BFS_BLOCKED_MASK            0xc
#define SWARM_OBJ_KIND                  0x26
#define SWARM_DEFAULT_COUNT             4
#define SWARM_AGENT_STRIDE              0x58
#define SWARM_RADIUS_BASE               8192
#define SWARM_RADIUS_SPAN               3277
#define SWARM_RADIUS_MIN                6144
#define SWARM_NOISE_SCALE               410
#define SWARM_HEIGHT_MIN                2048
#define SWARM_HEIGHT_MAX                15360
#define DROP_POOL_CAPACITY              50
#define DROP_POOL_EVICT_SCAN_MAX        30
#define DROP_POOL_IDLE_FX_KIND          7

/* ---- Group 5 structs ---- */
typedef struct ScrollListUi {
    void *vtable;               /* +0x00 */
    s32 selected_idx;           /* +0x04 */
    s32 item_count;             /* +0x08 */
    s32 _pad0c;                 /* +0x0c */
    s32 list_mode;              /* +0x10 */
    s32 bg_res;                 /* +0x14 */
    u8 sprite_ctx[0x3c];        /* +0x18 */
    s32 cursor_row;             /* +0x54 */
    s32 archive_handle;         /* +0x58 */
    s32 secondary_handle;       /* +0x5c */
    s32 total_entries;          /* +0x60 */
    s32 scroll_flags;           /* +0x64 */
    u8 clear_block[0x10];       /* +0x68 */
} ScrollListUi;

typedef struct EffectOrbitComponent {
    u8 _pad00[0x78];            /* +0x00 */
    s32 scale_x;                /* +0x78 */
    s32 scale_y;                /* +0x7c */
    s32 scale_z;                /* +0x80 */
    s32 prev_scale_x;           /* +0x84 */
    s32 prev_scale_y;           /* +0x88 */
    s32 prev_scale_z;           /* +0x8c */
} EffectOrbitComponent;

typedef struct EffectOrbitObj {
    u8 _pad00[0x30];            /* +0x000 */
    EffectOrbitComponent *comp; /* +0x030 */
    u8 _pad34[0x18];            /* +0x034 */
    s32 frame_step;             /* +0x04c */
    VecFx32 scale_vec;          /* +0x050 */
    u8 _pad5c[0x0e];            /* +0x05c */
    s16 orbit_angle;            /* +0x06a */
    u8 _pad6c[0x28];            /* +0x06c */
    s32 elapsed_time;           /* +0x094 */
    u8 _pad98[0x18];            /* +0x098 */
    s32 start_frame;            /* +0x0b0 */
    s32 _padb4;                 /* +0x0b4 */
    s32 cur_frame;              /* +0x0b8 */
    u8 _padbc[0x48];            /* +0x0bc */
    s32 callback_bound;         /* +0x104 */
} EffectOrbitObj;

typedef struct BoidAgent {
    u8 _pad00[0x0c];            /* +0x00 */
    VecFx32 position;           /* +0x0c */
    VecFx32 velocity;           /* +0x18 */
    u8 _pad24[0x10];            /* +0x24 */
    s32 speed;                  /* +0x34 */
    s32 neighbor_count;         /* +0x38 */
    s32 idle_timer;             /* +0x3c */
    u8 _pad40[0x08];            /* +0x40 */
    VecFx32 prev_position;      /* +0x48 */
    VecFx32 prev_velocity;      /* +0x54 */
} BoidAgent;

typedef struct BagItemKey4 {
    u8 bytes[4];                /* +0x00 */
} BagItemKey4;

typedef struct BagItemInfo {
    u16 item_bits : 11;         /* +0x00 */
    u16 stack_limit : 5;
} BagItemInfo;

typedef struct BagInventory {
    u32 _pad00;                 /* +0x00 */
    u8 *records;                /* +0x04 */
    s16 slot_count;             /* +0x08 */
} BagInventory;

typedef struct BagInventoryRaw {
    u32 _pad00;                 /* +0x00 */
    u32 records_addr;           /* +0x04 */
} BagInventoryRaw;

typedef struct AreaTriggerCopy8 {
    s32 words[8];               /* +0x00 */
} AreaTriggerCopy8;

typedef struct AreaTriggerObj {
    u8 _pad00[0x34];            /* +0x00 */
    s32 origin_x;               /* +0x34 */
    s32 origin_z;               /* +0x38 */
    u8 _pad3c[0x4c];            /* +0x3c */
    s32 center_x;               /* +0x88 */
    s32 center_z;               /* +0x8c */
    s32 radius;                 /* +0x90 */
    s32 radius_sq_arg;          /* +0x94 */
    s32 sphere_kind;            /* +0x98 */
    AreaTriggerCopy8 sphere_data;/* +0x9c */
    u8 vol_header[0x0c];        /* +0xbc */
    s32 copy_kind;              /* +0xc8 */
    AreaTriggerCopy8 copy_data; /* +0xcc */
    u8 _padec[4];               /* +0xec */
    void *collision_handle;     /* +0xf0 */
} AreaTriggerObj;

typedef struct LcgRng64 {
    u64 state;                  /* +0x00 */
    u64 mul;                    /* +0x08 */
    u64 inc;                    /* +0x10 */
} LcgRng64;

typedef struct SpiralFxObj {
    u8 _pad00[0x20];            /* +0x00 */
    void *anim_obj;             /* +0x20 */
    u8 _pad24[0x08];            /* +0x24 */
    s32 se_channel;             /* +0x2c */
    u8 _pad30[0x04];            /* +0x030 */
    VecFx32 position;           /* +0x34 */
    u8 _pad40[0x0c];            /* +0x40 */
    u8 trail_anchor[0x0c];      /* +0x4c */
    u16 move_yaw;               /* +0x58 */
    u16 _pad5a;                 /* +0x5a */
    u8 _pad5c[0x04];            /* +0x5c */
    s32 move_speed;             /* +0x60 */
    u8 _pad64[0x0c];            /* +0x64 */
    s32 fx_state;               /* +0x70 */
    u16 frame_counter;          /* +0x74 */
    u16 _pad76;                 /* +0x76 */
    u16 _pad78;                 /* +0x78 */
    u16 max_frames;             /* +0x7a */
} SpiralFxObj;

typedef struct SubBgSpritePreset {
    s32 words[8];               /* +0x00 */
} SubBgSpritePreset;

typedef struct SubBgVramMeta {
    u8 _pad00[0x50];            /* +0x00 */
    s32 bg_clear_size;          /* +0x50 */
    s32 obj_clear_size;         /* +0x54 */
} SubBgVramMeta;

typedef struct SubBgMenuCtrl {
    void *vtable;               /* +0x00 */
    s32 cursor_idx;             /* +0x04 */
    s32 entry_count;            /* +0x08 */
    s32 menu_flags;             /* +0x0c */
    s32 init_count;             /* +0x10 */
    SubBgVramMeta *vram_ctx;    /* +0x14 */
    s32 archive_handle;         /* +0x18 */
    u8 sprite_obj[0x4c];        /* +0x1c */
    s32 menu_state;             /* +0x68 */
} SubBgMenuCtrl;

typedef struct MapRoomNode {
    u8 flags;                   /* +0x00 */
    s8 room_id;                 /* +0x01 */
    u8 _pad02[3];               /* +0x02 */
    u8 room_kind;               /* +0x05 */
    u8 _pad06[8];               /* +0x06 */
    s8 bfs_depth;               /* +0x0e */
    s8 entry_dir;               /* +0x0f */
    s8 neighbors[MAP_BFS_DIR_COUNT]; /* +0x10 */
} MapRoomNode;

typedef struct AmbientSwarmSpawnDesc {
    s32 *count_ptr;             /* +0x00 */
    u8 _pad04[0x0e];            /* +0x04 */
    s8 half_density;            /* +0x12 */
} AmbientSwarmSpawnDesc;

typedef struct AmbientSwarmCtrl {
    void *vtable;               /* +0x00 */
    AmbientSwarmSpawnDesc *spawn_desc; /* +0x04 */
    u8 _pad08[0x28];            /* +0x08 */
    s32 *config_count_ptr;      /* +0x30 */
    u8 *agent_pool;             /* +0x34 */
    s32 agent_count;            /* +0x38 */
    s32 state_a;                /* +0x3c */
    s32 _pad40;                 /* +0x40 */
    VecFx32 origin_a;           /* +0x44 */
    VecFx32 origin_b;           /* +0x50 */
    s32 state_b;                /* +0x5c */
    s32 state_c;                /* +0x60 */
} AmbientSwarmCtrl;

typedef struct SwarmAgentObj {
    u8 _pad00[0x1c];            /* +0x00 */
    VecFx32 position;           /* +0x1c */
    u8 _pad28[0x0c];            /* +0x28 */
    VecFx32 velocity;           /* +0x34 */
    s32 orbit_radius;           /* +0x40 */
    s32 orbit_angle;            /* +0x44 */
    s32 orbit_speed;            /* +0x48 */
} SwarmAgentObj;

typedef struct DropPoolOwner {
    s32 _pad00;                 /* +0x00 */
    void *idle_fx_obj;          /* +0x04 */
} DropPoolOwner;

typedef struct DropPoolEntry {
    void * volatile actor_ptr;  /* +0x00 */
    BagItemKey4 item_key;       /* +0x04 */
    u8 item_tail[12];           /* +0x08 */
    VecFx32 position;           /* +0x14 */
    u8 room_key[4];             /* +0x20 */
    u8 drop_id;                 /* +0x24 */
    vu8 drop_flag;              /* +0x25 */
    u8 _pad26[2];               /* +0x26 */
} DropPoolEntry;

typedef struct DropPoolEntryUnk {
    void *actor_ptr;            /* +0x00 */
    TelepipeItemKey item_words; /* +0x04 */
    VecFx32 position;           /* +0x14 */
    BagItemKey4 room_key;       /* +0x20 */
    u8 drop_id;                 /* +0x24 */
    u8 flag_a;                  /* +0x25 */
    u8 flag_b;                  /* +0x26 */
    u8 flag_c;                  /* +0x27 */
} DropPoolEntryUnk;

typedef struct DropPoolMgr {
    vu8 next_id;                /* +0x00 */
    u8 _pad01[15];              /* +0x01 */
    s32 count;                  /* +0x10 */
} DropPoolMgr;

typedef struct DropPoolMgrUnk {
    s32 _pad00[4];              /* +0x00 */
    s32 count;                  /* +0x10 */
} DropPoolMgrUnk;

static inline void EffectOrbit_SetScale(EffectOrbitComponent *comp, s32 sx, s32 sy, s32 sz)
{
    comp->scale_x = sx;
    comp->prev_scale_x = sx;
    comp->scale_y = sy;
    comp->prev_scale_y = sy;
    comp->scale_z = sz;
    comp->prev_scale_z = comp->scale_z;
}

/* ---- Group 5 extern globals (exact twin relocation symbols) ---- */
extern s32 DAT_020fc4e0;
extern const char DAT_020fc504[];
extern const char DAT_020fc520[];
extern s32 DAT_020fc4b8;
extern VecFx32 UNK_020fc958;
extern const char *UNK_020f56f4;
extern const s32 DAT_020f5734[4];
extern const VecFx32 DAT_020f5728;
extern const s32 DAT_020f56f8[12];
extern LcgRng64 UNK_0211c844;
extern char DAT_020fc68c[];
extern s32 DAT_020fc6a4;
extern SubBgSpritePreset DAT_020f5764;
extern s32 DAT_020f5744;
extern s32 DAT_020fc720;
extern DropPoolMgr DAT_0211aa74;
extern DropPoolEntry DAT_0211aaa4[];
extern u8 UNK_0211aac4[];
extern DropPoolMgrUnk UNK_0211aa74;
extern DropPoolEntryUnk UNK_0211aaa4[];

#define g_ScrollListVtable              DAT_020fc4e0
#define g_ScrollListBgResA              DAT_020fc504
#define g_ScrollListBgResB              DAT_020fc520
#define g_ScrollListArcPath             DAT_020fc4b8
#define g_Vec3ZeroUnk                   UNK_020fc958
#define g_ZarcTablePath                 UNK_020f56f4
#define g_AreaTriggerRadii              DAT_020f5734
#define g_AreaTriggerParams             DAT_020f5728
#define g_AreaTriggerInfoTable          DAT_020f56f8
#define g_GlobalLcgRng                  UNK_0211c844
#define g_SubBgMenuVtable               DAT_020fc68c
#define g_SubBgMenuResName              DAT_020fc6a4
#define g_SubBgSpriteInit               DAT_020f5764
#define g_SubBgMenuArcPath              DAT_020f5744
#define g_AmbientSwarmVtable            DAT_020fc720
#define g_DropPoolMgr                   DAT_0211aa74
#define g_DropPoolEntries               DAT_0211aaa4
#define g_DropPoolOldestSlot            UNK_0211aac4
#define g_DropPoolMgrUnk                UNK_0211aa74
#define g_DropPoolEntriesUnk            UNK_0211aaa4

/* ---- Group 5 extern callees ---- */
extern void FUN_020af01c(void *, s32, s32);
extern void FUN_020c2b50(void *);
extern void FUN_020c3564(void *);
extern s32 FUN_020c10ec(void);
extern void FUN_020af404(ScrollListUi *);
extern void FUN_020af4d0(void *);
extern void FUN_020af518(void *);
extern void FUN_020af4a4(s32, s32, s32, s32, s32);
extern s32 FUN_02047440(void *);
extern s32 FUN_0204771c(void *);
extern s32 FUN_0204770c(void *);
extern void FUN_0206e728(void *, void (*)(void *));
extern void FUN_0206e738(void *, void *);
extern void FUN_020af774(void *);
extern void FUN_0204bf88(void *);
extern s32 FUN_02071188(void);
extern void FUN_02036848(void *, void *);
extern void FUN_020afc64(void *, void *);
extern void FUN_020afbdc(void *, void *);
extern void FUN_020afc40(void *, void *);
extern void FUN_020afca0(void *, void *);
extern void FUN_020afbac(void *, void *);
extern void FUN_02036368(void *);
extern void FUN_02083a70(void *, s32);
extern void FUN_020afdc8(void *);
extern void FUN_020afd38(void *);
extern BagItemInfo *FUN_02084638(BagItemKey4 *);
extern s32 FUN_020b0244(BagItemKey4 *);
extern s32 FUN_020458f8(BagItemKey4 *, BagItemKey4 *);
extern s32 FUN_02084944(BagItemKey4 *);
extern s32 FUN_020849d4(void *);
extern s32 FUN_020b02d8(void *, void *, u32);
extern void FUN_02039534(void *, void *);
extern void FUN_02084a1c(void *, s32);
extern void FUN_020bc628(void *, s32 *);
extern void FUN_020b0d90(void *, VecFx32 *);
extern void FUN_020426b8(void *);
extern void FUN_020b0ee0(void *, s32, void *, s32);
extern void *FUN_02090c20(void);
#ifndef __cplusplus
extern void FUN_02090f74();
#endif
extern s32 FUN_020855bc(s32);
extern s32 FUN_0203b820(void *);
extern s32 FUN_0203b844(void *);
extern void FUN_0208dd7c(void *, s32, s32, s32);
extern void FUN_020b2090(s32, s32, s32, s32);
extern void *FUN_0205e0c4(void);
extern void FUN_020c35d4(void *, SubBgSpritePreset *);
extern void FUN_020c3588(void *);
extern void FUN_020c3578(void *);
extern void FUN_020834f0(void *);
extern void FUN_02083504(void *, void *);
extern void FUN_020b2430(void *);
extern void FUN_020b2444(void *, s32, s32);
extern MapRoomNode *FUN_02083518(void *);
extern MapRoomNode *FUN_020b23d4(void *, s32);
extern s32 FUN_020825f8(void *, s32, s32);
extern s32 FUN_020834c0(s32);
extern void FUN_020b800c(s32, s32, s32, void *, u32);
extern void *FUN_020b3448(void *);
extern void *FUN_020b354c(void *);
extern void FUN_020b3b4c(void *, s32, s32);
extern s32 FUN_020b3410(void *, s32);
extern void FUN_020b3b30(VecFx32 *, VecFx32 *);
extern void FUN_020316e8(s32 *, void *);
extern s32 FUN_0207f45c(void *, s32 *);
extern void *FUN_020b4414(void *, void *, s32);
extern void *FUN_02046ca4(void *, s32, s32);
extern void FUN_02048578(void *, s32);
extern s32 FUN_0203a820(void *, s32);
extern void FUN_020b41a0(void *, s32);
extern void FUN_02032838(void *, void *);
extern void FUN_020b4580(void *);
extern void FUN_020b4440(void *);

/* Group 5 callee bridges */
#define ScrollListBase_Ctor             FUN_020af01c
#define BgResHandle_Init                FUN_020c2b50
#define UiSpriteObj_Init                FUN_020c3564
#define ScrollList_QueryTotalCount      FUN_020c10ec
#define ScrollListUi_SetupEntries       FUN_020af4d0
#define ScrollListUi_RefreshView        FUN_020af518
#define ScrollListUi_SetupBgWindow      FUN_020af4a4
#define UiV7_MemZero(dst, len)          FUN_0200c938((dst), (len))
#define EffectBase_Update               FUN_02047440
#define EffectBase_IsReadyForCb         FUN_0204771c
#define EffectBase_IsOrbitActive        FUN_0204770c
#define EffectComp_SetCallback          FUN_0206e728
#define EffectComp_SetUserData          FUN_0206e738
#define EffectOrbit_OnComplete          FUN_020af774
#define EffectBase_SyncTransform        FUN_0204bf88
#define BoidRng_NextFx                  FUN_02071188
#define Vec3_AddAssign                  FUN_02036848
#define BoidAgent_GatherNeighbors       FUN_020afc64
#define BoidAgent_ComputeSeparation     FUN_020afbdc
#define BoidAgent_ComputeAlignment      FUN_020afc40
#define BoidAgent_ComputeCohesion       FUN_020afca0
#define BoidAgent_ComputeBounds         FUN_020afbac
#define Vec3_NormalizeInPlace           FUN_02036368
#define Vec3_ScaleInPlace               FUN_02083a70
#define BoidAgent_UpdateHeading         FUN_020afdc8
#define BoidAgent_ApplyTransform        FUN_020afd38
#define BagItem_LookupInfo              FUN_02084638
#define BagItem_IsSlotEmpty             FUN_020b0244
#define BagItem_SameStackKey            FUN_020458f8
#define BagItem_GetMaxStack             FUN_02084944
#define BagItem_GetCount                FUN_020849d4
#define BagInventory_FindSlot           FUN_020b02d8
#define BagItem_Copy                    FUN_02039534
#define BagItem_SetCount                FUN_02084a1c
#define Fixed_ComputeInv                FUN_020bc628
#define SpiralFx_SetVelocity            FUN_020b0d90
#define SpiralFx_StopAnim               FUN_020426b8
#define SpiralFx_EmitParticle           FUN_020b0ee0
#define Audio3D_GetContext              FUN_02090c20
#define BuffSource_IsLocalPlayer        FUN_020855bc
#define PlayerActor_GetActiveBuffKind   FUN_0203b820
#define PlayerActor_GetBuffTargetId     FUN_0203b844
#define BuffMgr_ApplyTimedBuff          FUN_0208dd7c
#define SubBg_ConfigureScreen           FUN_020b2090
#define Gx_GetSubBgScreenBase           FUN_0205e0c4
#define UiSpriteObj_Configure           FUN_020c35d4
#define UiSpriteObj_Release             FUN_020c3588
#define UiSpriteObj_Dtor                FUN_020c3578
#define MapBfsQueue_Init                FUN_020834f0
#define MapBfsQueue_Push                FUN_02083504
#define MapNearbyList_Reset             FUN_020b2430
#define MapNearbyList_Add               FUN_020b2444
#define MapBfsQueue_Pop                 FUN_02083518
#define MapRoomGraph_GetNode            FUN_020b23d4
#define MapRoomNode_IsDoorBlocked       FUN_020825f8
#define MapDir_GetOpposite              FUN_020834c0
#define Radar_UpdateMarker              FUN_020b800c
#define SwarmAgent_Ctor                 FUN_020b3448
#define SwarmAgent_Dtor                 FUN_020b354c
#define SwarmAgent_BindModel            FUN_020b3b4c
#define LcgRng_NextMod                  FUN_020b3410
#define SwarmAgent_BounceHeight         FUN_020b3b30
#define RoomKey_BuildCurrent            FUN_020316e8
#define RoomKey_Matches                 FUN_0207f45c
#define DropActor_Spawn                 FUN_020b4414
#define DropIdleFx_Create               FUN_02046ca4
#define DropIdleFx_SetActive            FUN_02048578
#define DropItem_IsLowPriority          FUN_0203a820
#define RoomKey_Copy                    FUN_02032838
#define DropActor_Despawn               FUN_020b4580
#define DropActor_Destroy               FUN_020b4440

/* ---- Group 5 readable function bridges ---- */
#define ScrollListUi_Ctor               FUN_020aef80
#define ScrollListUi_InitBg             FUN_020af404
#define EffectOrbit_Update              FUN_020af680
#define BoidAgent_UpdateSteering        FUN_020afa4c
#define ZarcTable_ExtractAll            FUN_020afe0c
#define BagInventory_CalcAddRoom        FUN_020b00e8
#define BagInventory_InsertItem         FUN_020b028c
#define FieldObj_InitAreaTrigger        FUN_020b0cc8
#define SpiralFx_Update                 FUN_020b179c
#define PlayerBuff_ApplyScaledDuration  FUN_020b1df0
#define SubBgMenu_Ctor                  FUN_020b1fd8
#define SubBgMenu_DtorA                 FUN_020b20b4
#define SubBgMenu_Delete                FUN_020b2120
#define SubBgMenu_DtorB                 FUN_020b2194
#define MapRoomGraph_CollectNearby      FUN_020b2868
#define FieldEmitter_UpdateRadarIcon    FUN_020b2e04
#define AmbientSwarm_Ctor               FUN_020b314c
#define SwarmAgent_UpdateOrbit          FUN_020b3988
#define DropPool_RespawnRoomItems       FUN_020b3d54
#define DropPool_AddItem                FUN_020b3f50
#define DropPool_RemoveById             FUN_020b41a0
#define DropPool_NoopA                  FUN_020b46f4

#ifdef __cplusplus
}
#endif

/* ============================================================================
 * C++ Class Definitions (used only by //cpp twin units)
 * ============================================================================ */
#ifdef __cplusplus

/* ---- Group 1 C++ classes ---- */
struct UiPanelSpriteObj {
    virtual ~UiPanelSpriteObj();
};

struct ItemDescPanelCtrl {
    u8 page_mode;               /* +0x00 */
    u8 _pad01[0x0f];            /* +0x01 */
    u8 item_key[0x10];          /* +0x10 */
    s32 archive_handle;         /* +0x20 */
    u8 _pad24[0x0c];            /* +0x24 */
    UiPanelSpriteObj *sprite_a; /* +0x30 */
    UiPanelSpriteObj *sprite_b; /* +0x34 */
    s32 refresh_state;          /* +0x38 */
    u8 _pad3c[0x20];            /* +0x3c */
    struct PlayerViewBase *owner_view; /* +0x5c */
};

struct PlayerActorHeadBase {
    s32 words[8];               /* +0x00 */
};

struct PlayerViewBase {
    s32 view_id;                /* +0x00 */
};

struct PlayerActorComposite : PlayerActorHeadBase, PlayerViewBase {};

struct DefaultAttackActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 exec_default_attack();
    u8 _pad04[0xbc];            /* +0x04 */
    u16 facing_yaw;             /* +0xc0 */
    u8 _padc2[0x7a];            /* +0xc2 */
    s16 locked_yaw;             /* +0x13c */
};

struct TargetResourceDesc {
    u8 _pad00[0x0c];            /* +0x00 */
    s32 kind;                   /* +0x0c */
};

struct TargetLockDesc {
    s32 words[16];              /* +0x00 */
    s32 resource_id;            /* +0x40 */
};

struct StageHudSubPanel {
    inline ~StageHudSubPanel() { StageHudSub_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct StageHudVramMeta {
    u32 _pad00[20];             /* +0x00 */
    u32 bg_clear_size;          /* +0x50 */
    u32 obj_clear_size;         /* +0x54 */
};

struct StageHudVramRes {
    StageHudVramMeta *meta;     /* +0x00 */
    inline ~StageHudVramRes() { StageHudRes_ReleaseInner(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct StageHudResCtrl {
    s32 archive_handles[STAGE_HUD_ARCHIVE_SLOTS]; /* +0x00 */
    StageHudVramRes *vram_res;  /* +0x10 */
    s32 _pad14;                 /* +0x14 */
    StageHudSubPanel *sub_panel;/* +0x18 */
};

struct SplinePathInterp {
    virtual void v0();
    virtual void v1();
    virtual s32 rebuild_segments();
    s32 owner_id;               /* +0x04 */
    VecFx32 *points;            /* +0x08 */
    s32 segment_buf;            /* +0x0c */
    s32 point_count;            /* +0x10 */
    s32 duration;               /* +0x14 */
    s32 ready_flag;             /* +0x18 */
    s32 _pad1c;                 /* +0x1c */
    s32 _pad20;                 /* +0x20 */
    s32 step_scale;             /* +0x24 */
};

/* ---- Group 2 C++ classes ---- */
struct NpcEquipProvider {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 read_item_words(s32 *out_words);
};

struct NpcActionActor {
    u8 _pad00[0x20];            /* +0x00 */
    NpcEquipProvider equip_iface;/* +0x20 */
    u8 _pad24[0xd4];            /* +0x24 */
    s32 state_flags;            /* +0xf8 */
    s32 actor_id;               /* +0xfc */
    u8 _pad100[0x100];          /* +0x100 */
    s8 ready_flag;              /* +0x200 */
};

struct NpcFxVal {
    s32 raw;                    /* +0x00 */
    NpcFxVal() {}
    NpcFxVal(s32 init_raw) : raw(init_raw) {}
    inline s32 operator<=(const NpcFxVal &other) const { return raw <= other.raw; }
    inline s32 operator>(const NpcFxVal &other) const { return raw > other.raw; }
};

struct NpcFollowCtrl {
    u8 _pad00[0x08];            /* +0x00 */
    void *cmd_handle;           /* +0x08 */
    u8 _pad0c[0x04];            /* +0x0c */
    s16 follow_mode;            /* +0x10 */
    u16 _pad12;                 /* +0x12 */
    u8 _pad14[0x20];            /* +0x14 */
    s32 move_state;             /* +0x34 */
    s32 move_param;             /* +0x38 */
};

struct NpcTechInfo {
    u8 attr_a;                  /* +0x00 */
    u8 attr_b;                  /* +0x01 */
    u8 range_units;             /* +0x02 */
    u8 attr_d;                  /* +0x03 */
    u8 attr_e;                  /* +0x04 */
    u8 attr_f;                  /* +0x05 */
    s32 range_fx() const { return range_units << 12; }
};

struct NpcRangeActor {
    u8 _pad00[0x181];           /* +0x00 */
    u8 weapon_class;            /* +0x181 */
};

struct NpcAiRangeCtx {
    s32 npc_index;              /* +0x00 */
    u8 _pad04[0x04];            /* +0x04 */
    void *cmd_handle;           /* +0x08 */
    u8 _pad0c[0x10];            /* +0x0c */
    s32 default_range;          /* +0x1c */
};

struct NpcCmdObj {
    inline ~NpcCmdObj() { NpcCmdHandle_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct NpcAiHandlerObj {
    inline ~NpcAiHandlerObj() { NpcAiHandler_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct NpcAiSlotInitReq {
    s32 actor_id;               /* +0x00 */
    s32 slot_index;             /* +0x04 */
};

struct NpcAiSlotMgr {
    NpcCmdObj *cmd_slots[NPC_AI_SLOT_MAX];         /* +0x00 */
    NpcAiHandlerObj *handler_slots[NPC_AI_SLOT_MAX];/* +0x14 */
    u8 _pad28[0x28];                                /* +0x28 */
    void *history_bufs[NPC_AI_SLOT_MAX];            /* +0x50 */
    s32 policy_primary;                             /* +0x64 */
    s32 policy_secondary;                           /* +0x68 */
};

struct TargetScoreEvaluator {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual s32 eval_score(void *query, s32 *out_aux, s32 filter_mask);
};

struct NpcCombatActor {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98();
    virtual s32 is_action_ready();
    u8 _pad04[0x98];            /* +0x04 */
    VecFx32 position;           /* +0x9c */
    u8 _pada8[0x18];            /* +0xa8 */
    s16 facing_yaw;             /* +0xc0 */
    s16 move_yaw;               /* +0xc2 */
    u8 _padc4[0x34];            /* +0xc4 */
    s32 state_flags;            /* +0xf8 */
    u8 _padfc[0x47];            /* +0xfc */
    s8 weapon_slot;             /* +0x143 */
};

struct NpcDataAllocObj {
    virtual ~NpcDataAllocObj();
};

struct NpcDataStore {
    NpcDataAllocObj *allocator; /* +0x00 */
    u32 buf_a;                  /* +0x04 */
    u32 _pad08;                 /* +0x08 */
    u32 buf_b;                  /* +0x0c */
    u32 _pad10;                 /* +0x10 */
    u32 buf_c;                  /* +0x14 */
    u32 _pad18;                 /* +0x18 */
    u32 buf_d;                  /* +0x1c */
    u32 buf_e;                  /* +0x20 */
    u32 _pad24[6];              /* +0x24 */
    u32 buf_f;                  /* +0x3c */
    u32 buf_g;                  /* +0x40 */
    u32 buf_h;                  /* +0x44 */
};

struct StageGimmickResCtrl {
    s32 load_state;             /* +0x00 */
    s32 _pad04[5];              /* +0x04 */
    s32 area_index;             /* +0x18 */
    s32 _pad1c[33];             /* +0x1c */
    void *narc_obj;             /* +0xa0 */
};

extern "C" {
extern PlayerActorComposite *DAT_02108d04_cpp_alias; /* unused */
extern NpcFxVal DAT_020fb1d4[];
extern s32 FUN_020975d0(void *, NpcFxVal *, s32 *);
extern NpcTechInfo FUN_0207a3f4(s32, s32, s32);
extern TargetScoreEvaluator *FUN_020b7c38(s32);
extern void (*D_020f45a4[])(NpcCombatActor *, s32);
}

#define g_NpcRangeBounds                DAT_020fb1d4
#define NpcAi_EvalBandDistance          FUN_020975d0
#define NpcTech_GetInfo                 FUN_0207a3f4
#define TargetScore_GetEvaluator        FUN_020b7c38
#define g_NpcAttackComboTable           D_020f45a4

/* ---- Group 3 C++ classes ---- */
struct LootBonusChoice {
    s16 entry_idx;              /* +0x00 */
    s16 max_bonus;              /* +0x02 */
};

struct LootBonusChoiceList {
    LootBonusChoice items[20];
    LootBonusChoice &operator[](s32 idx) { return items[idx]; }
};

struct StageBeaconObj {
    virtual void v0();
    virtual void activate();
    virtual ~StageBeaconObj();
};

struct StageBeaconDesc {
    s32 header;                 /* +0x00 */
    s32 pos_x;                  /* +0x04 */
    s32 pos_y;                  /* +0x08 */
    s32 pos_z;                  /* +0x0c */
    s16 angle;                  /* +0x10 */
    s8 beacon_kind;             /* +0x12 */
    s8 _pad13[3];               /* +0x13 */
    s8 slot_key;                /* +0x16 */
    s8 _pad17;                  /* +0x17 */
};

struct StageBeaconGroup {
    StageBeaconObj *beacons[STAGE_BEACON_SLOTS]; /* +0x00 */
    StageBeaconDesc descs[STAGE_BEACON_SLOTS];   /* +0x10 */
};

struct StageZoneAnchorList {
    u8 _pad00[0x174];           /* +0x00 */
    VecFx32 anchors[STAGE_ZONE_ANCHOR_SLOTS]; /* +0x174 */
};

struct StageInteractBaseObj {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void on_release();
};

struct BossGatePlayerActor {
    virtual void m0();  virtual void m1();  virtual void m2();  virtual void m3();
    virtual void m4();  virtual void m5();  virtual void m6();  virtual void m7();
    virtual void m8();  virtual void m9();  virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
    virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
    virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
    virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27();
    virtual void m28(); virtual void m29(); virtual void m30(); virtual void m31();
    virtual void m32(); virtual void m33(); virtual void m34(); virtual void m35();
    virtual void m36(); virtual void m37(); virtual void m38(); virtual void m39();
    virtual void m40(); virtual void m41(); virtual void m42(); virtual void m43();
    virtual void m44(); virtual void m45(); virtual void release_lock();
};

struct BossGateLockHolder {
    u8 _pad00[0x13c];           /* +0x00 */
    s32 locked_players[4];      /* +0x13c */
};

extern "C" {
extern StageBeaconObj *FUN_0209b0e8(StageBeaconDesc *);
}
#define StageBeacon_Create              FUN_0209b0e8

/* ---- Group 4 C++ classes ---- */
struct PictoCanvasResObj {
    virtual void v0();
    virtual void v1();
    virtual void init_canvas(void *res_name, s32 a, s32 b, s32 c);
    virtual s32 get_bg_vram_size();
    virtual s32 get_obj_vram_size();
};

struct PictoWindowResObj {
    u8 _pad00[0x20];            /* +0x00 */
    PictoCanvasResObj canvas;   /* +0x20 */
};

struct QuickMenuPlayerObj {
    virtual void m0();  virtual void m1();  virtual void m2();  virtual void m3();
    virtual void m4();  virtual void m5();  virtual void m6();  virtual void m7();
    virtual void m8();  virtual void m9();  virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
    virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
    virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
    virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27();
    virtual void m28(); virtual void m29(); virtual void m30(); virtual void m31();
    virtual void m32(); virtual void m33(); virtual void m34(); virtual void m35();
    virtual void m36(); virtual void m37(); virtual void m38(); virtual s32 is_ready_for_menu();
};

struct PlayerEquipStatProvider {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual s32 read_equip_words(s32 *out_words);
};

struct PlayerCombatSource {
    u8 _pad00[0x20];            /* +0x000 */
    PlayerEquipStatProvider equip_stats; /* +0x020 */
    u8 _pad24[0x22];            /* +0x024 */
    s8 race_type;               /* +0x046 */
    u8 _pad47[0x15];            /* +0x047 */
    u16 weapon_power;           /* +0x05c */
    u8 _pad5e[0xfa];            /* +0x05e */
    u8 buff_tracker[4];         /* +0x158 */
};

struct PlayerAttackStatsOut {
    u8 _pad00[0x18];            /* +0x00 */
    s32 elem_bonus[PLAYER_ATTACK_ELEM_COUNT]; /* +0x18 */
    u8 _pad2c[0x20];            /* +0x2c */
    s32 atp;                    /* +0x4c */
    s32 ata;                    /* +0x50 */
    s32 mst;                    /* +0x54 */
    u8 _pad58[0x08];            /* +0x58 */
    s32 bonus_flags;            /* +0x60 */
    s32 weapon_power;           /* +0x64 */
    s32 _pad68;                 /* +0x68 */
    s32 buff_a;                 /* +0x6c */
    s32 buff_b;                 /* +0x70 */
};

struct PlayerShortcutActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void on_shortcut_triggered();
};

struct PlayerMoveActor {
    virtual void m0();  virtual void m1();  virtual void m2();  virtual void m3();
    virtual void m4();  virtual void m5();  virtual void m6();  virtual void m7();
    virtual void m8();  virtual void m9();  virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15();
    virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
    virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23();
    virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27();
    virtual void m28(); virtual void m29(); virtual void m30(); virtual void m31();
    virtual void m32(); virtual void m33(); virtual void m34(); virtual void m35();
    virtual void m36(); virtual void m37(); virtual void m38(); virtual void m39();
    virtual void m40(); virtual void m41(); virtual void m42(); virtual void m43();
    virtual void m44(); virtual void m45(); virtual void m46(); virtual void m47();
    virtual void m48(); virtual s32 get_move_mode();
    u8 _pad04[0xbc];            /* +0x004 */
    u16 facing_yaw;             /* +0x0c0 */
    u16 move_yaw;               /* +0x0c2 */
    u8 _padc4[0x74];            /* +0x0c4 */
    u16 aux_yaw_a;              /* +0x138 */
    u16 aux_yaw_b;              /* +0x13a */
    u16 target_yaw;             /* +0x13c */
    u16 saved_facing_yaw;       /* +0x13e */
    u8 _pad140[0xbc];           /* +0x140 */
    u8 sub_move_state;          /* +0x1fc */
};

extern "C" {
extern QuickMenuPlayerObj *D_02108d04;
}
#define g_QuickMenuPlayerD              D_02108d04

/* ---- Group 5 C++ classes ---- */
struct ZarcArchiveDeletable {
    virtual ~ZarcArchiveDeletable();
};

struct PlayerBuffStatBlock {
    s32 words[0x1f];            /* +0x00 */
    u8 _pad7c[2];               /* +0x7c */
    u8 base_secs;               /* +0x7e */
    u8 grind_bonus_secs;        /* +0x7f */
    s32 _pad80;                 /* +0x80 */
};

struct PlayerBuffEquipIface {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual s32 read_weapon_words(u32 *out_words);
};

struct PlayerBuffActorObj {
    u8 _pad00[0x20];            /* +0x000 */
    PlayerBuffEquipIface equip_iface; /* +0x020 */
    u8 _pad24[0x228];           /* +0x024 */
    u8 buff_mgr[0xb48];         /* +0x24c */
    PlayerBuffStatBlock buff_stats; /* +0xd94 */
};

struct BuffCastTriggerReq {
    u8 _pad00[0x2c];            /* +0x00 */
    s32 caster_id;              /* +0x2c */
};

struct FieldEmitterSpawnMeta {
    u8 _pad00[0x10];            /* +0x00 */
    u16 radar_param;            /* +0x10 */
};

struct FieldEmitterConfig {
    s8 _pad00[3];               /* +0x00 */
    s8 icon_type;               /* +0x03 */
};

struct FieldEmitterObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual u32 is_active();
    FieldEmitterSpawnMeta *spawn_meta; /* +0x04 */
    u8 _pad08[0x2c];            /* +0x08 */
    FieldEmitterConfig *config; /* +0x34 */
};

extern "C" {
extern PlayerBuffActorObj *FUN_02085640(void);
}
#define LocalPlayer_GetBuffActor        FUN_02085640

/* Note: in C++ units, DAT_02108d04 / DAT_020fc988 can be cast cleanly via macros */
#define UIV7_LOCAL_PLAYER_COMPOSITE()   ((PlayerActorComposite *)DAT_02108d04)
#define UIV7_FX_ZERO_REF()              ((NpcFxVal *)&DAT_020fc988)
#define UIV7_FX_ZERO_VAL()              (*(NpcFxVal *)&DAT_020fc988)

#endif /* __cplusplus */

#endif /* PSZ_UI_V7_H */
