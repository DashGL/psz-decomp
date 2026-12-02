/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * extended core engine subsystems (Batch 9C): AsyncTask & Local Wireless / WM
 * Transport, 2D Spatial & Quadtree Geometry, DWC Wi-Fi Session & Friend Roster,
 * 2D Collision Handle Table / Pool / Shapes, NetTransport / Sprite / BG /
 * DrawCtx / TextCanvas / VramNodePool, and Task / SaveTask / PRS-ZPR
 * Decompressor (0x020ba26c..0x020c5294).
 */
#ifndef PSZ_ENGINE_EXT_H
#define PSZ_ENGINE_EXT_H

#include <psz_core.h>

/* ---- Codegen-neutral inline/macro helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
enum {
    EXT_ENUM_FALSE = 0,
    EXT_ENUM_TRUE = 1
};

#define EXT_FLAG_BIT(expr)            ((expr) ? 1 : 0)
#define EXT_IS_ZERO(expr)             ((expr) == 0 ? 1 : 0)
#define EXT_IS_NONZERO(expr)          ((expr) != 0 ? 1 : 0)
#define EXT_ENUM_BOOL(expr)           ((expr) ? EXT_ENUM_TRUE : EXT_ENUM_FALSE)
#define EXT_ENUM_NONZERO(expr)        (((expr) != 0 ? EXT_ENUM_TRUE : EXT_ENUM_FALSE) != EXT_ENUM_FALSE)
#define EXT_ENUM_IS_FALSE(expr)       ((!(expr) ? EXT_ENUM_TRUE : EXT_ENUM_FALSE) != EXT_ENUM_FALSE)
#define EXT_TO_U8(val)                ((u8)(val))
#define EXT_TO_S8(val)                ((s8)(val))
#define EXT_TO_U32(val)               ((u32)(val))
#define EXT_TO_PTR(sym)               ((void *)(sym))
#define EXT_ZERO_MEM(ptr, len)        crt_clear((u8 *)(ptr), (int)(len))
#define EXT_U64_LO(val)               ((u32)(val))
#define EXT_U64_HI(val)               ((u32)((val) >> 32))
#define EXT_ABS_NEG_U32(val)          (0u - (u32)(val))
#define EXT_FX_SQ_ROUND(val)          ((u32)(((s64)(val) * (s64)(val) + FX32_HALF) >> FX32_SHIFT))
#define EXT_VOLATILE_LOAD_PTR(slot)   (*(void *volatile *)&(slot)->payload)
#define EXT_VOLATILE_LOAD_S8(slot)    (*(volatile s8 *)&(slot)->pending_free)
#define EXT_POOL_RECORD_IDX(pool, rec) \
    (((u32)(rec) - (u32)&(pool)->payloads[0]) / sizeof(ColPayload))
#define EXT_COL_HANDLE_IDX(handle)    ((handle) & COL_HANDLE_INDEX_MASK)
#define EXT_COL_HANDLE_GEN(handle)    (((handle) & COL_HANDLE_GEN_MASK) >> COL_HANDLE_GEN_SHIFT)
#define EXT_SLOT_TABLE_AT(tbl, idx)   ((void *)((char *)(tbl) + 4 * (idx)))
#define EXT_VRAM_POOL_END(pool)       ((VramNodeExt *)((u8 *)(pool) + sizeof(VramNodePoolExt)))

/* ---- Domain constants ---- */
#define ASYNC_TASK_STATE_ACTIVE       1

#define WM_TRANSPORT_IDLE             0
#define WM_TRANSPORT_PARENT           1
#define WM_TRANSPORT_CHILD            2
#define WM_TRANSPORT_ERROR            3
#define WM_MODE_PARENT                3
#define WM_MODE_CHILD                 4
#define WM_AID_INVALID                (-1)
#define WM_ERRCODE_OPERATING          2
#define WM_STATE_IDLE                 0
#define WM_STATE_ERROR                1
#define WM_STATE_NONE_SELECTED        (-1)
#define WM_NOTIFY_PARAM_RESET         0xc

#define TOUCH_FIFO_CHANNEL_MASK       4u

#define WIFI_PEER_SLOT_COUNT          4
#define WIFI_MATCH_STATE_READY        6
#define WIFI_MATCH_FILTER_SIZE        20
#define WIFI_ERROR_FLAG_FATAL         512u
#define WIFI_SIGNAL_HISTORY_LEN       32
#define WIFI_SIGNAL_BATCH_MIN         1
#define WIFI_SIGNAL_BATCH_MAX         3
#define WIFI_SIGNAL_WEAK_THRESHOLD    (-10)
#define WIFI_ROSTER_CAPACITY          64
#define WIFI_ROSTER_SLOT_VALID        1
#define WIFI_SAVE_SYNC_IDLE           (-1)
#define WIFI_SAVE_SYNC_BUSY           107

#define COL_SLOT_COUNT                100
#define COL_HANDLE_INVALID            0xffffffffu
#define COL_HANDLE_INDEX_MASK         0xffffu
#define COL_HANDLE_GEN_MASK           0xffff0000u
#define COL_HANDLE_GEN_SHIFT          16
#define COL_POOL_SHAPE_CAP            96
#define COL_POOL_PAYLOAD_CAP          96
#define COL_SHAPE_FLAG_DISABLED       1
#define COL_SHAPE_TYPE_CIRCLE         0
#define COL_SHAPE_TYPE_BOX            1
#define COL_SHAPE_TYPE_CAPSULE        2

#define SPRITE_BANK_SLOT_COUNT        8
#define SPRITE_BANK_SLOT_FREE         3
#define SPRITE_BANK_KEY_NONE          (-1)
#define SPRITE_VRAM_CLEAR_SIZE        0x1000u
#define DRAW_CTX_ENABLED              1u

#define VRAM_EXT_BANK_COUNT           3
#define VRAM_EXT_SLOTS_PER_BANK       8

#define SAVETASK_BACKUP_READY_A       1
#define SAVETASK_BACKUP_READY_B       2
#define SAVETASK_ERR_NOT_READY        104u

#define ZPR_MAGIC_0                   0x5a
#define ZPR_MAGIC_1                   0x50
#define ZPR_MAGIC_2                   0x52
#define ZPR_MAGIC_3                   0x00
#define PRS_XOR_KEY                   0x95
#define PRS_CTRL_BITS                 8

#ifdef __cplusplus
/* ---- C++ helper layouts for //cpp twins ---- */
struct AsyncTaskNodeVtblCpp {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetState();
};

struct SpatialVec2Cpp {
    s32 x;
    s32 y;
};

struct SpatialPolyDataCpp {
    s32 header[5];                    /* +0x00..+0x13 */
    u16 *poly_indices;                /* +0x14 */
};

struct SpatialMeshRefCpp {
    s32 header;                       /* +0x00 */
    SpatialPolyDataCpp *poly_data;    /* +0x04 */
};

struct ColSlotCpp {
    s8 active;                        /* +0x00 */
    s8 list_id;                       /* +0x01 */
    s8 pending_free;                  /* +0x02 */
    s8 _pad03;                        /* +0x03 */
    u16 generation;                   /* +0x04 */
    u16 _pad06;                       /* +0x06 */
    u32 tag;                          /* +0x08 */
    void *payload;                    /* +0x0c */
    void *prev;                       /* +0x10 */
    void *next;                       /* +0x14 */
};                                    /* 0x18 bytes */

struct ColPayloadBlockCpp {
    u8 data[0x2c];
};

struct ColPoolCpp {
    u8 shape_area[0x13e0];            /* +0x0000..+0x13df */
    s8 payload_used[COL_POOL_PAYLOAD_CAP]; /* +0x13e0..+0x143f */
    ColPayloadBlockCpp payloads[COL_POOL_PAYLOAD_CAP]; /* +0x1440.. */
};

extern "C" {
#endif

/* ---- AsyncTask & Local Wireless / WM Transport structs ---- */
typedef void (*WirelessPortCallback)(void *desc);
typedef void (*WirelessCompletionCb)(void);

typedef struct WirelessParentDesc {
    u8 _pad00[52];                    /* +0x00..+0x33 */
    u16 max_parent_send_size;         /* +0x34 */
    u16 max_child_send_size;          /* +0x36 */
} WirelessParentDesc;

typedef struct WirelessParentSelect {
    volatile s32 selected_idx;        /* +0x00 */
    WirelessParentDesc *parent_desc;  /* +0x04 */
} WirelessParentSelect;

typedef struct WirelessPortDesc {
    u16 err_code;                     /* +0x00 */
    u16 port_status;                  /* +0x02 */
} WirelessPortDesc;

typedef struct WirelessTransport {
    u8 _pad00[0x0c];                  /* +0x00..+0x0b */
    s8 peer_flags[52];                /* +0x0c..+0x3f */
    void *peer_queues[3];             /* +0x40..+0x4b */
    s32 state;                        /* +0x4c */
} WirelessTransport;

typedef struct WirelessMgrExt {
    void *buf_00;                     /* +0x00 */
    void *buf_04;                     /* +0x04 */
    void *buf_08;                     /* +0x08 */
    void *parent_buf_a;               /* +0x0c */
    void *buf_10;                     /* +0x10 */
    void *work_buf;                   /* +0x14 */
    void *buf_18;                     /* +0x18 */
    void *recv_buf;                   /* +0x1c */
    void *volatile scan_buf;          /* +0x20 */
    WirelessParentDesc *parent_desc;  /* +0x24 */
    s32 _unk28;                       /* +0x28 */
    s32 _unk2c;                       /* +0x2c */
    s32 status_flag;                  /* +0x30 (word 12) */
    s32 send_ready;                   /* +0x34 (word 13) */
    s32 _unk38;                       /* +0x38 */
    s32 _unk3c;                       /* +0x3c */
    s32 has_parent_bufs;              /* +0x40 */
    void *cmd_buf;                    /* +0x44 */
    WirelessPortCallback port_cb;     /* +0x48 */
    void *buf_4c;                     /* +0x4c */
    s32 state;                        /* +0x50 (word 20) */
    void *bss_desc_buf;               /* +0x54 */
    void *parent_buf_b;               /* +0x58 */
    s32 scan_count;                   /* +0x5c */
} WirelessMgrExt;

/* ---- 2D Spatial / Quadtree Geometry structs ---- */
typedef struct Vec2Ext {
    s32 x;                            /* +0x00 */
    s32 y;                            /* +0x04 */
} Vec2Ext;

typedef struct UVec2Ext {
    u32 x;                            /* +0x00 */
    u32 y;                            /* +0x04 */
} UVec2Ext;

typedef struct Bounds2DExt {
    u32 min_x;                        /* +0x00 */
    u32 min_y;                        /* +0x04 */
    u32 max_x;                        /* +0x08 */
    u32 max_y;                        /* +0x0c */
} Bounds2DExt;

typedef struct Bounds2DPairs {
    UVec2Ext inner_min;               /* +0x00..+0x07 */
    UVec2Ext inner_max;               /* +0x08..+0x0f */
    UVec2Ext outer_min;               /* +0x10..+0x17 */
    UVec2Ext outer_max;               /* +0x18..+0x1f */
} Bounds2DPairs;

typedef struct SpatialQueryState {
    u32 flags;                        /* +0x00 */
    u32 active;                       /* +0x04 */
    u32 upper_bound;                  /* +0x08 */
    u32 lower_bound;                  /* +0x0c */
} SpatialQueryState;

typedef struct SpatialQueryInfo {
    s32 _pad00[3];                    /* +0x00..+0x0b */
    s32 tag;                          /* +0x0c */
} SpatialQueryInfo;

typedef struct SpatialNode {
    u32 header;                       /* +0x00 */
    u32 value;                        /* +0x04 */
} SpatialNode;

typedef struct IndexPair16 {
    u16 first;                        /* +0x00 */
    u16 second;                       /* +0x02 */
} IndexPair16;

typedef s32 (*SpatialHitCallback)(void *ctx, s32 *poly_idx, void *user_data);
typedef s32 (*SpatialNodeQueryFn)(void *node, void *tree, void *bounds,
                                  SpatialHitCallback cb, void *user_data);

typedef struct SpatialNodeVtable {
    void *_slot0;                     /* +0x00 */
    void *_slot1;                     /* +0x04 */
    void *_slot2;                     /* +0x08 */
    SpatialNodeQueryFn query;         /* +0x0c */
} SpatialNodeVtable;

typedef struct SpatialNodeObj {
    SpatialNodeVtable *vtable;        /* +0x00 */
} SpatialNodeObj;

typedef struct SpatialTree {
    u8 _pad00[0x28];                  /* +0x00..+0x27 */
    u8 poly_table[0x10];              /* +0x28..+0x37 */
    SpatialNodeObj *root_node;        /* +0x38 */
    u16 poly_count;                   /* +0x3c (halfword 30) */
} SpatialTree;

/* ---- DWC Wi-Fi Session & Friend Roster structs ---- */
typedef struct WifiPeerNameBlock {
    u16 chars[8];                     /* +0x00..+0x0f */
} WifiPeerNameBlock;

typedef struct WifiPeerProfile {
    WifiPeerNameBlock name;           /* +0x00..+0x0f */
    s8 class_id;                      /* +0x10 */
    s8 race_id;                       /* +0x11 */
    s16 level;                        /* +0x12 */
} WifiPeerProfile;                    /* 0x14 bytes */

typedef struct WifiPeerEventDesc {
    u8 _pad00[4];                     /* +0x00..+0x03 */
    u8 peer_slot;                     /* +0x04 */
} WifiPeerEventDesc;

typedef struct WifiSessionExt {
    u32 _pad00[3];                    /* +0x00..+0x0b */
    s8 peer_active[WIFI_PEER_SLOT_COUNT]; /* +0x0c..+0x0f */
    u32 _pad10[3];                    /* +0x10..+0x1b */
    s8 match_state;                   /* +0x1c */
    u8 _pad1d[0x13];                  /* +0x1d..+0x2f */
    u32 error_flag;                   /* +0x30 (word 12) */
    u8 _pad34[0xecc];                 /* +0x34..+0xeff */
    u8 match_filter[16];              /* +0xf00..+0xf0f */
    s8 match_filter_enabled;          /* +0xf10 */
    u8 _padf11[9];                    /* +0xf11..+0xf19 */
    s8 host_slot;                     /* +0xf1a (3866) */
    u8 _padf1b[5];                    /* +0xf1b..+0xf1f */
    s32 peer_state[WIFI_PEER_SLOT_COUNT]; /* +0xf20..+0xf2f (3872) */
    u32 _padf30[2];                   /* +0xf30..+0xf37 */
    void *peer_heap;                  /* +0xf38 (3896) */
} WifiSessionExt;

typedef struct WifiSessionGlobals {
    void *_slot0;                     /* +0x00 */
    void *_slot1;                     /* +0x04 */
    WifiSessionExt *session;          /* +0x08 */
} WifiSessionGlobals;

typedef struct WifiKey64Entry {
    u32 lo;                           /* +0x00 */
    u32 hi;                           /* +0x04 */
} WifiKey64Entry;

typedef struct WifiFriendKeySlot {
    u8 raw[12];                       /* 0x0c bytes */
} WifiFriendKeySlot;

typedef struct WifiFriendRecord {
    u8 header[16];                    /* +0x00..+0x0f */
    u16 name_first;                   /* +0x10 (16) */
    u8 _pad12[16];                    /* +0x12..+0x21 */
    u16 comment_first;                /* +0x22 (34) */
    u8 sub_record[16];                /* +0x24..+0x33 (36..51) */
} WifiFriendRecord;                   /* 0x34 (52) bytes */

typedef struct WifiFriendTable {
    WifiFriendKeySlot slots[WIFI_ROSTER_CAPACITY]; /* +0x000..+0x2ff */
    WifiFriendRecord recs[WIFI_ROSTER_CAPACITY];   /* +0x300..+0xfff */
} WifiFriendTable;

typedef struct WifiRosterObj {
    u32 _pad00;                       /* +0x00 */
    u16 self_name_first;              /* +0x04 */
    u8 _pad06[16];                    /* +0x06..+0x15 */
    u16 self_comment_first;           /* +0x16 (22) */
    u8 _pad18[0x340];                 /* +0x18..+0x357 */
    WifiFriendRecord records[WIFI_ROSTER_CAPACITY]; /* +0x358..+0x1057 */
} WifiRosterObj;

typedef struct WifiSaveSyncState {
    s32 primary_status;               /* +0x00 */
    s32 secondary_status;             /* +0x04 */
} WifiSaveSyncState;

/* ---- 2D Hitbox / Collision Handle Table, Pool & Shapes structs ---- */
typedef struct ColShapeBody {
    u32 words[8];                     /* 0x20 bytes */
} ColShapeBody;

typedef struct ColShapeGeom {
    u32 shape_type;                   /* +0x00 */
    ColShapeBody body;                /* +0x04..+0x23 */
} ColShapeGeom;                       /* 0x24 (36) bytes */

typedef struct ColShape {
    u32 header_a;                     /* +0x00 */
    u32 header_b;                     /* +0x04 */
    u32 header_c;                     /* +0x08 */
    ColShapeGeom geom;                /* +0x0c..+0x2f */
    u32 flags;                        /* +0x30 */
} ColShape;                           /* 0x34 (52) bytes */

typedef struct ColShapeFull {
    u32 header_a;                     /* +0x00 */
    u32 header_b;                     /* +0x04 */
    u32 header_c;                     /* +0x08 */
    u32 geom_words[9];                /* +0x0c..+0x2f */
    u32 flags;                        /* +0x30 */
} ColShapeFull;                       /* 0x34 (52) bytes */

typedef struct ColStoragePair {
    ColShape *shapes;                 /* +0x00 */
    u32 shape_count;                  /* +0x04 */
} ColStoragePair;

typedef struct ColPayload {
    u32 handle;                       /* +0x00 */
    ColStoragePair storage;           /* +0x04..+0x0b */
    u32 pos_data[3];                  /* +0x0c..+0x17 */
    u32 bounds_data[2];               /* +0x18..+0x1f */
    s32 aabb[3];                      /* +0x20..+0x2b */
} ColPayload;                         /* 0x2c (44) bytes */

typedef struct ColSlot {
    s8 active;                        /* +0x00 */
    s8 list_id;                       /* +0x01 */
    s8 pending_free;                  /* +0x02 */
    s8 _pad03;                        /* +0x03 */
    u16 generation;                   /* +0x04 */
    u16 _pad06;                       /* +0x06 */
    u32 tag;                          /* +0x08 */
    ColPayload *payload;              /* +0x0c */
    void *prev;                       /* +0x10 */
    void *next;                       /* +0x14 */
} ColSlot;                            /* 0x18 (24) bytes */

typedef struct ColPool {
    s8 shape_runs[COL_POOL_SHAPE_CAP];         /* +0x0000..+0x005f */
    ColShape shapes[COL_POOL_SHAPE_CAP];       /* +0x0060..+0x13df */
    s8 payload_used[COL_POOL_PAYLOAD_CAP];     /* +0x13e0..+0x143f */
    ColPayload payloads[COL_POOL_PAYLOAD_CAP]; /* +0x1440..+0x24bf */
} ColPool;

typedef struct ColCircleShape {
    u32 shape_type;                   /* +0x00 */
    Vec2Ext center;                   /* +0x04..+0x0b */
    u32 radius;                       /* +0x0c */
} ColCircleShape;

typedef struct ColBoxShape {
    u32 shape_type;                   /* +0x00 */
    Vec2Ext min_pt;                   /* +0x04..+0x0b */
    Vec2Ext max_pt;                   /* +0x0c..+0x13 */
} ColBoxShape;

typedef struct ColShapeUnion {
    s32 shape_type;                   /* +0x00 */
    Vec2Ext pt_a;                     /* +0x04..+0x0b */
    Vec2Ext pt_b;                     /* +0x0c..+0x13 */
} ColShapeUnion;

/* ---- NetTransport, Sprite/BG Resource, DrawCtx, TextCanvas & VramNodePool ---- */
typedef void (*NetTransportRecvFn)(void *transport, void *packet);

typedef struct NetTransportExtVtable {
    void *_slot0;                     /* +0x00 */
    void *_slot1;                     /* +0x04 */
    void *_slot2;                     /* +0x08 */
    void *_slot3;                     /* +0x0c */
    NetTransportRecvFn on_recv;       /* +0x10 */
} NetTransportExtVtable;

typedef struct NetTransportExt {
    NetTransportExtVtable *vtable;    /* +0x00 */
} NetTransportExt;

typedef struct SpriteResHeader {
    void *vram_buf;                   /* +0x00 */
    u32 state_a;                      /* +0x04 */
    u32 state_b;                      /* +0x08 */
    u32 state_c;                      /* +0x0c */
    u32 state_d;                      /* +0x10 */
    u32 state_e;                      /* +0x14 */
    s32 handle_group_a[9];            /* +0x18..+0x3b */
    s32 handle_group_b[5];            /* +0x3c..+0x4f */
    u32 extra_a;                      /* +0x50 */
    u32 extra_b;                      /* +0x54 */
    u32 extra_c;                      /* +0x58 */
} SpriteResHeader;

typedef struct SpriteBankSlot {
    SpriteResHeader *res;             /* +0x00 */
    s32 key;                          /* +0x04 */
    s32 slot_id;                      /* +0x08 */
    void *vram_handle;                /* +0x0c */
    u32 flags_a;                      /* +0x10 */
    u32 flags_b;                      /* +0x14 */
    u32 flags_c;                      /* +0x18 */
    u32 flags_d;                      /* +0x1c */
    u32 flags_e;                      /* +0x20 */
} SpriteBankSlot;                     /* 0x24 bytes */

typedef struct SpriteBankOwner {
    SpriteBankSlot **slots;           /* +0x00 */
} SpriteBankOwner;

typedef struct SpriteSlotTable {
    u32 header;                       /* +0x00 */
    u32 entries[1];                   /* +0x04.. (flexible table) */
} SpriteSlotTable;

typedef struct ScreenFadeBlock {
    u32 words[14];                    /* +0x00..+0x37 */
} ScreenFadeBlock;

typedef struct BgLayerData {
    u32 header_a;                     /* +0x00 */
    u32 header_b;                     /* +0x04 */
    u32 header_c;                     /* +0x08 */
} BgLayerData;

typedef struct BgLayer {
    BgLayerData *data;                /* +0x00 */
} BgLayer;

typedef struct DrawCtxFlags {
    u32 sub_enabled;                  /* +0x00 */
    u32 _pad04;                       /* +0x04 */
    u32 main_enabled;                 /* +0x08 */
} DrawCtxFlags;

typedef struct SpriteBoxRect {
    u32 _pad00[2];                    /* +0x00..+0x07 */
    s16 min_x;                        /* +0x08 */
    s16 min_y;                        /* +0x0a */
    s16 max_x;                        /* +0x0c */
    s16 max_y;                        /* +0x0e */
} SpriteBoxRect;

typedef struct SpritePosFx32 {
    s32 _pad00[4];                    /* +0x00..+0x0f */
    fx32 x;                           /* +0x10 */
    fx32 y;                           /* +0x14 */
} SpritePosFx32;

typedef struct ViewportBoundsFx32 {
    fx32 cam_x;                       /* +0x00 */
    fx32 cam_y;                       /* +0x04 */
    fx32 width;                       /* +0x08 */
    fx32 height;                      /* +0x0c */
} ViewportBoundsFx32;

typedef struct TextCanvasHandle {
    u32 header;                       /* +0x00 */
    u32 buf_ptr;                      /* +0x04 */
} TextCanvasHandle;

typedef struct VramNodeExt {
    u32 words[8];                     /* 0x20 bytes */
} VramNodeExt;

typedef struct VramNodePoolExt {
    u32 bank_heads[VRAM_EXT_BANK_COUNT]; /* +0x00..+0x0b */
    VramNodeExt nodes[VRAM_EXT_BANK_COUNT][VRAM_EXT_SLOTS_PER_BANK]; /* +0x0c..+0x30b */
} VramNodePoolExt;

/* ---- SaveTask & PRS/ZPR Decompressor structs ---- */
typedef struct SaveTaskExt {
    u32 _pad00[9];                    /* +0x00..+0x23 */
    u32 error_code;                   /* +0x24 */
} SaveTaskExt;

typedef struct PrsDecompCtx {
    s32 ctrl_left;                    /* +0x00 */
    u32 ctrl;                         /* +0x04 */
    u8 *src;                          /* +0x08 */
    u8 *staging_trigger;              /* +0x0c */
    u8 *staging_buf;                  /* +0x10 */
} PrsDecompCtx;

/* ---- Global symbol bridges (exact twin relocation symbol names preserved) ---- */
#define g_WirelessMgrExt_DAT          DAT_0211b2c0
#define g_WirelessMgrExt_D            D_0211b2c0
#define g_WirelessMgrExt_G            G_0211B2C0
#define g_WirelessMgrExt_Data         data_0211b2c0
#define g_WirelessParentSel           DAT_020fc950

#define g_WifiSessionExt_G            G_0211B3BC
#define g_WifiSessionExt_D            D_0211b3bc
#define g_WifiSessionExt_Data         data_0211b3bc

#define g_ColTableInstance            DAT_0211b3d0
#define g_ColPoolInstance             DAT_0211b3d4
#define g_ColZeroBounds               DAT_020f5c04
#define g_ColDefaultCenter            DAT_020f5be4

#define g_WifiRosterInstance          DAT_0211b3d8
#define g_WifiStatusBlock             DAT_0211b3f0
#define g_WifiUserDataBlock           DAT_0211b404
#define g_WifiFriendTable             DAT_0211b444
#define g_WifiFriendRecords           G_0211B744
#define g_WifiSignalHistory           DAT_0211c644
#define g_WifiSaveSyncState           DAT_020fca28
#define g_WifiSaveSyncTarget          DAT_0211b3ec

#define g_SpriteMgrInstance           DAT_0211c860
#define g_DrawCtxFlags                DAT_020fcb20
#define g_DrawCtxMain                 DAT_0211c8f0
#define g_DrawCtxSub                  DAT_0211c90c
#define g_DrawCtxShared               DAT_0211c9b8

/* ---- Global extern declarations ---- */
extern WirelessMgrExt DAT_0211b2c0;
extern WirelessMgrExt D_0211b2c0;
extern WirelessMgrExt G_0211B2C0;
extern WirelessMgrExt data_0211b2c0;
extern WirelessParentSelect DAT_020fc950;

extern WifiSessionGlobals G_0211B3BC;
extern WifiSessionGlobals D_0211b3bc;
extern WifiSessionGlobals data_0211b3bc;

extern void *DAT_0211b3d0;
extern void *DAT_0211b3d4;
extern s32 DAT_020f5c04[];
extern const s32 DAT_020f5be4[];

extern void *DAT_0211b3d8;
extern u8 DAT_0211b3f0[];
extern u8 DAT_0211b404[];
extern WifiFriendTable DAT_0211b444;
extern WifiFriendRecord G_0211B744[WIFI_ROSTER_CAPACITY];
extern s8 DAT_0211c644[WIFI_SIGNAL_HISTORY_LEN];
extern WifiSaveSyncState DAT_020fca28;
extern u8 DAT_0211b3ec[];

extern void *DAT_0211c860;
extern DrawCtxFlags DAT_020fcb20;
extern u8 DAT_0211c8f0[];
extern u8 DAT_0211c90c[];
extern u8 DAT_0211c9b8[];

/* ---- Batch 9C function symbol bridges (120 functions) ---- */

/* AsyncTask & Local Wireless / WM Transport (14) */
#define AsyncTaskMgr_GetActiveTask         FUN_020ba26c
#define WirelessTransport_DispatchPeerData FUN_020bad70
#define WirelessTransport_GetActiveAid     FUN_020bafb4
#define Wireless_SendParentData            FUN_020bb324
#define Wireless_SendChildData             FUN_020bb34c
#define Wireless_SetStatusFlag             FUN_020bb37c
#define Wireless_OnPortSendComplete        FUN_020bb9a4
#define Wireless_StartEnable               FUN_020bba64
#define Wireless_StartScan                 FUN_020bbb94
#define Wireless_SetChildDataPort          FUN_020bbc80
#define Wireless_IsSendReady               FUN_020bbca8
#define Wireless_FreeBuffers               FUN_020bbcb4
#define Wireless_Shutdown                  FUN_020bbd10
#define Wireless_RequestShutdown           FUN_020bbd78

/* Input & 2D Spatial / Collision Geometry (14) */
#define Touch_FlushFifo                    FUN_020bc120
#define Bounds2D_InitFromCorners           FUN_020bc750
#define Bounds2D_CopyExtents               FUN_020bc7a0
#define SpatialQuery_InitState             FUN_020bc7b4
#define SpatialQuery_GetTag                FUN_020bc7dc
#define SpatialTree_GetPolyCount           FUN_020bc88c
#define SpatialTree_GetPolyOffset          FUN_020bc890
#define Vec2Fx32_Copy                      FUN_020bc8c8
#define SpatialTree_Query                  FUN_020bc8d4
#define SpatialTree_DefaultAccept          FUN_020bcaec
#define SpatialTree_VisitIndices           FUN_020bcb60
#define Bounds2D_ContainsPoint             FUN_020bcd54
#define IndexPair_Copy                     FUN_020bcda0
#define SpatialNode_SetValue               FUN_020bcdac

/* DWC Wi-Fi Session, Callbacks & Friend Roster (29) */
#define Wifi_ResetSystemA                  FUN_020bce84
#define Wifi_ResetSystemB                  FUN_020bce98
#define WifiSession_FreePeerAlloc          FUN_020bd2fc
#define WifiPeerProfile_Copy               FUN_020bd57c
#define WifiSession_RegisterDwcCallbacks   FUN_020bd648
#define WifiSession_OnMatchedCb            FUN_020bd714
#define WifiSession_OnPeerClosedCb         FUN_020bd734
#define WifiSession_OnMatchOptionCb        FUN_020bd74c
#define WifiSession_OnConnectionCb         FUN_020bd7e0
#define WifiSession_StartMatching          FUN_020bd884
#define WifiSession_ClearPeerSlot          FUN_020bdd0c
#define WifiSession_UpdateMatchFilter      FUN_020bddd8
#define WifiSession_SetErrorFlag           FUN_020be3a8
#define WifiSession_DisconnectPeer         FUN_020be3bc
#define WifiRoster_Dtor                    FUN_020c0700
#define WifiRoster_GetUserDataPtr          FUN_020c0724
#define WifiRoster_GetFriendTablePtr       FUN_020c072c
#define WifiRoster_GetStatusBlockPtr       FUN_020c0788
#define WifiSignalHistory_Push             FUN_020c0904
#define WifiSignalHistory_SetPrefix        FUN_020c0948
#define WifiSignalHistory_IsWeak           FUN_020c09a4
#define WifiKeyList_Remove                 FUN_020c0a7c
#define WifiKeyList_Prepend                FUN_020c0abc
#define WifiRoster_GetInstance             FUN_020c0c0c
#define WifiRoster_GetRecordByIndex        FUN_020c1138
#define WifiRoster_GetActiveRecordByOrdinal FUN_020c1154
#define WifiSaveSync_PollError             FUN_020c1298
#define WifiRoster_InitRecords             FUN_020c12fc
#define Math_AbsU32                        FUN_020c1334

/* 2D Hitbox / Collision Handle Table, Pool & Shapes (38) */
#define ColTable_GetInstance               FUN_020be450
#define ColTable_ResetAll                  FUN_020be480
#define ColTable_IsHandleActive            FUN_020be4d8
#define ColTable_GetPayloadPos             FUN_020be520
#define ColTable_GetPayloadBounds          FUN_020be550
#define ColVec2_Copy                       FUN_020be564
#define ColTable_GetShapeCount             FUN_020be570
#define ColTable_GetShapePtr               FUN_020be584
#define ColTable_SetShape                  FUN_020be58c
#define ColTable_GetShapeGeom              FUN_020be5c0
#define ColTable_SetShapeGeom              FUN_020be5d4
#define ColTable_GetSlotTag                FUN_020be5ec
#define ColTable_PurgePending              FUN_020bee0c
#define ColTable_LookupSlot                FUN_020bee50
#define ColTable_GetLivePayload            FUN_020bee7c
#define ColTable_GetActivePayload          FUN_020beeb0
#define ColTable_GetLiveShape              FUN_020beee4
#define ColTable_GetActiveShape            FUN_020bef14
#define ColTable_BindPayload               FUN_020bef44
#define ColTable_ReleaseSlot               FUN_020bef74
#define ColTable_ActivateSlot              FUN_020befd0
#define ColTable_DeactivateSlot            FUN_020beff8
#define ColSlot_Clear                      FUN_020bf060
#define ColPool_GetInstance                FUN_020bf12c
#define ColPool_AllocShapes                FUN_020bf1e0
#define ColPool_AllocPayload               FUN_020bf244
#define ColPool_FreePayload                FUN_020bf278
#define ColPayload_ResetStorage            FUN_020bf2fc
#define ColPayload_Invalidate              FUN_020bf30c
#define ColPayload_ComputeBounds           FUN_020bf320
#define ColStorage_Release                 FUN_020bf390
#define ColPayload_CopyShapeBlock          FUN_020bf44c
#define ColVec2_Sub                        FUN_020bf618
#define ColVec2_Add                        FUN_020bf66c
#define ColCircle_Init                     FUN_020bf680
#define ColBox_Init                        FUN_020bf6b0
#define ColVec2_MagSqFx32                  FUN_020bf7d8
#define ColShape_GetCenter                 FUN_020bf818

/* NetTransport, Sprite/BG, DrawCtx, TextCanvas & VramNodePool (19) */
#define NetTransport_Dtor                  FUN_020c1f50
#define NetTransport_Delete                FUN_020c1f5c
#define NetTransport_OnRecvPacket          FUN_020c1f84
#define NetTransport_IsReadyFalse          FUN_020c1f90
#define SpriteMgr_FlushGlobal              FUN_020c2080
#define SpriteBank_PurgeKey                FUN_020c212c
#define SpriteSlot_ClearEntry              FUN_020c242c
#define SpriteRes_ZeroHeader               FUN_020c29a4
#define SpriteRes_ResetState               FUN_020c2a30
#define SpriteBankSlot_Release             FUN_020c2a58
#define ScreenFade_ClearBlock              FUN_020c2b30
#define BgLayer_IsLoaded                   FUN_020c2c80
#define BgLayer_ZeroHeader                 FUN_020c2cd0
#define BgLayerData_IsReady                FUN_020c2d1c
#define DrawCtx_FinalizeAll                FUN_020c31b4
#define SpriteBounds_IsInsideViewport      FUN_020c3440
#define TextCanvas_GetBufferIfReady        FUN_020c39b4
#define TextCanvas_HasBuffer               FUN_020c39e4
#define VramNodePool_Init                  FUN_020c3a9c

/* TaskSystem, SaveTask & PRS/ZPR Decompressor (6) */
#define TaskSystem_Reset                   FUN_020c45a8
#define SaveTask_CheckBackupReady          FUN_020c4f34
#define Zpr_HasMagicHeader                 FUN_020c5138
#define Prs_InitCtx                        FUN_020c5158
#define Prs_ReadByteXor                    FUN_020c5278
#define Prs_ReadBit                        FUN_020c5294

/* ---- External engine / SDK callee bridges ---- */
#define Mem_FillZeroBytes                  FUN_02001540
#define DrawCtx_End2D                      FUN_020132ec
#define SpriteRes_InitGroupA               FUN_02013438
#define SpriteRes_InitGroupB               FUN_0201347c
#define DrawCtx_EndShared                  FUN_02014374
#define Vec2Ext_CopyTo                     FUN_02034e8c
#define ColBounds_Copy                     FUN_020525a8
#define WM_End                             FUN_02052d74
#define WM_SetIndCallback                  FUN_02053508
#define WM_Enable                          FUN_02053be0
#define WM_Disable                         FUN_02053d84
#define WM_PowerOff                        FUN_02053dbc
#define WM_StartScanEx                     FUN_020540c0
#define WM_SetPortCallback                 FUN_02055870
#define CARD_GetBackupType                 FUN_02056298
#define TP_RequestSampling                 FUN_0206accc
#define TP_WaitBusy                        FUN_0206b280
#define TP_CheckBusy                       FUN_0206b298
#define RingBuf_PushPacket                 FUN_020ba9d8
#define Wireless_NotifySendDone            FUN_020bb03c
#define Wireless_SendMemberList            FUN_020bb054
#define Wireless_GetMode                   FUN_020bb30c
#define Wireless_GetLocalAid               FUN_020bb318
#define Wireless_OnEnableCb                FUN_020bb40c
#define Wireless_OnScanCb                  FUN_020bb690
#define Wireless_PortSendRaw               FUN_020bbc44
#define Wireless_OnChildPortCb             FUN_020bbca4
#define Wireless_OnPowerOffCb              FUN_020bbd08
#define Wireless_OnDisableCb               FUN_020bbd50
#define SpatialMesh_GetTriangle            FUN_020bc894
#define SpatialBounds_IntersectsTri        FUN_020bc910
#define NetSession_Dtor                    FUN_020bce18
#define WifiSession_ReleasePeerSlot        FUN_020bd1b0
#define WifiSession_OnPeerRecvCb           FUN_020bd6cc
#define WifiSession_OnPeerStatusCb         FUN_020bd6ec
#define WifiSession_HandleMatchOption      FUN_020bd76c
#define WifiSession_OnMatchDoneCb          FUN_020bd834
#define WifiSession_HandleConnection       FUN_020bdb00
#define WifiSession_HandleMatched          FUN_020be1c4
#define ColTable_ClearLists                FUN_020be76c
#define ColTable_AllocHandle               FUN_020bed4c
#define ColTable_LinkSlot                  FUN_020bef98
#define ColTable_UnlinkSlot                FUN_020bf048
#define ColSlot_FreePayload                FUN_020bf078
#define ColSlot_UnlinkLinks                FUN_020bf0b4
#define ColPool_FreeShapes                 FUN_020bf230
#define ColBounds_Merge                    FUN_020bf470
#define ColShape_ComputeAabb               FUN_020bf73c
#define WifiFriendRecord_Reset             FUN_020c062c
#define WifiSignalHistory_Sum              FUN_020c0978
#define WifiKeyList_FindIndex              FUN_020c0af8
#define WifiPeerHeap_Free                  FUN_020c1430
#define SpriteMgr_Flush                    FUN_020c2090
#define SpriteBankSlot_Init                FUN_020c29bc
#define VramNode_Zero                      FUN_020c3a70
#define VramNode_Reset                     FUN_020c3a84
#define VramNodePool_GetInstance           FUN_020c3aec
#define VramNodePool_FreeByKey             FUN_020c3c20
#define VramNodePool_FreeHandle            FUN_020c3c48
#define WifiFriendSubRecord_Reset          FUN_020c4434
#define SaveSync_QueryStatus               FUN_020c4870
#define Engine_ArmResetA                   FUN_020c5c04
#define Engine_ArmResetB                   FUN_020c5dd4
#define DWC_IsValidFriendKey               FUN_020dd6c4
#define DWC_SetConnectionCallbacks         FUN_020e1140
#define DWC_CloseConnectionHard            FUN_020e143c
#define DWC_SetMatchData                   FUN_020e25d0
#define DWC_StartMatchAsync                FUN_020e354c

/* ---- ARM-mode callee prototypes (Thumb -> ARM interworking) ---- */
#pragma thumb off
extern s32 FUN_02053d84(void (*cb)(void *));
extern u32 FUN_02056298(void);
extern void FUN_0206accc(void);
extern void FUN_0206b280(u32 mask);
extern s32 FUN_0206b298(u32 mask);
extern void FUN_020c5c04(s32 arg);
extern void FUN_020c5dd4(s32 arg);
#pragma thumb on

/* ---- Thumb-mode function prototypes ---- */
extern void FUN_02001540(void *dst, u32 val, u32 size);
extern void FUN_020132ec(void *ctx);
extern void FUN_02013438(s32 *group);
extern void FUN_0201347c(s32 *group);
extern void FUN_02014374(void *ctx);
extern void FUN_02034e8c(Vec2Ext *dst, const Vec2Ext *src);
extern void FUN_020525a8(s32 *dst, const s32 *src);
extern s32 FUN_02052d74(void);
extern void FUN_02053508(s32 param, s32 a, s32 b);
extern s32 FUN_02053be0(void *cb);
extern s32 FUN_02053dbc(void *cb);
extern s32 FUN_020540c0(void (*cb)(void *), void *scan_buf);
extern s32 FUN_02055870(void *cb, void *arg);
extern s32 FUN_020ba9d8(void *queue, void *data, s32 size);
extern void FUN_020bb03c(s32 ok);
extern void FUN_020bb054(void *transport);
extern s32 FUN_020bb30c(void);
extern s32 FUN_020bb318(void);
extern void FUN_020bb40c(void);
extern void FUN_020bb690(void *arg);
extern s32 FUN_020bbc44(void *data, u32 size);
extern void FUN_020bbca4(void);
extern void FUN_020bbcb4(void);
extern void FUN_020bbd08(void);
extern void FUN_020bbd10(s32 immediate);
extern void FUN_020bbd50(void *arg);
#ifdef __cplusplus
extern void FUN_020bc894(void *mesh_ctx, int idx, SpatialVec2Cpp *v0,
                         SpatialVec2Cpp *v1, SpatialVec2Cpp *v2);
extern int FUN_020bc910(void *bounds, const SpatialVec2Cpp *v0,
                        const SpatialVec2Cpp *v1, const SpatialVec2Cpp *v2);
#endif
extern void FUN_020bce18(void *session);
extern void FUN_020bd1b0(WifiSessionExt *session, s32 slot);
extern void FUN_020bd6cc(s32 arg);
extern void FUN_020bd6ec(s32 a, s32 b, s32 c, s32 d);
extern void FUN_020bd714(u32 a, u32 b, u32 c);
extern void FUN_020bd76c(WifiSessionExt *session, u32 a, u32 b, u32 c);
extern void FUN_020bd834(void);
extern void FUN_020bdb00(WifiSessionExt *session, u32 a, u32 b, u32 c);
extern void FUN_020bdd0c(WifiSessionExt *session, s32 slot);
extern s32 FUN_020bddd8(WifiSessionExt *session, s32 enabled);
extern void FUN_020be1c4(WifiSessionExt *session, u32 a, u32 b, u32 c);
extern s32 FUN_020be570(ColSlot *slot_array, u32 handle);
extern void FUN_020be76c(ColSlot *slot_array);
extern u32 FUN_020bed4c(ColSlot *slot_array);
extern void FUN_020bee0c(ColSlot *slot_array);
#ifdef __cplusplus
extern ColSlotCpp *FUN_020bee50(void *table, u32 handle);
extern void *FUN_020beeb0(void *table, u32 handle);
extern void FUN_020bef74(void *table, ColSlotCpp *slot);
extern void FUN_020beff8(void *table, ColSlotCpp *slot);
extern void FUN_020bf078(ColSlotCpp *slot);
#else
extern ColSlot *FUN_020bee50(ColSlot *slot_array, u32 handle);
extern ColPayload *FUN_020beeb0(ColSlot *slot_array, u32 handle);
extern void FUN_020bef74(ColSlot *slot_array, ColSlot *slot);
extern void FUN_020beff8(ColSlot *slot_array, ColSlot *slot);
extern void FUN_020bf078(ColSlot *slot);
#endif
extern ColPayload *FUN_020bee7c(ColSlot *slot_array, u32 handle);
extern ColShape *FUN_020beee4(ColSlot *slot_array, u32 handle, s32 index);
extern ColShape *FUN_020bef14(ColSlot *slot_array, u32 handle, s32 index);
extern void FUN_020bef98(ColSlot *slot_array, s32 list_id, ColSlot *slot);
extern void FUN_020befd0(ColSlot *slot_array, ColSlot *slot);
extern void FUN_020bf048(ColSlot *slot_array, ColSlot *slot);
extern void FUN_020bf0b4(ColSlot *slot);
extern void *FUN_020bf12c(void);
extern void FUN_020bf230(void *pool, void *storage);
extern void FUN_020bf390(ColStoragePair *storage);
extern void FUN_020bf44c(ColPayload *payload, s32 index, const ColShapeGeom *src);
extern void FUN_020bf470(s32 *dst, s32 *a, s32 *b);
extern void FUN_020bf73c(ColShapeGeom *geom, s32 *out_aabb);
extern void FUN_020c062c(void *record);
extern s32 FUN_020c0978(void);
extern s32 FUN_020c0af8(u64 key, WifiKey64Entry *table, s32 count);
extern void FUN_020c1430(void *heap, void *alloc);
extern void FUN_020c2090(void *mgr);
extern SpriteBankSlot *FUN_020c29bc(void *mem);
extern void FUN_020c2a30(SpriteResHeader *res);
extern void FUN_020c2a58(SpriteBankSlot *slot);
extern s32 FUN_020c2d1c(BgLayerData *data);
extern u32 FUN_020c39e4(TextCanvasHandle *canvas);
extern void FUN_020c3a70(VramNodeExt *node);
extern void FUN_020c3a84(VramNodeExt *node);
extern void *FUN_020c3aec(void);
extern void FUN_020c3c20(void *pool, s32 key);
extern void FUN_020c3c48(void *pool, void *handle);
extern void FUN_020c4434(void *sub_record);
extern s32 FUN_020c4870(s32 mode, void *target, s32 *out_status);
extern s32 FUN_020c5278(PrsDecompCtx *ctx);
extern s32 FUN_020dd6c4(void *key_slot);
extern void FUN_020e1140(s32 a0, void (*recv_cb)(s32), s32 a2,
                         void (*status_cb)(s32, s32, s32, s32), s32 a4,
                         void (*matched_cb)(u32, u32, u32), s32 a6);
extern void FUN_020e143c(u32 peer_slot);
extern s32 FUN_020e25d0(void *buf, u32 size);
extern s32 FUN_020e354c(void (*cb)(void), s32 arg);

/* ---- Inline helpers for VramNodePool_Init ---- */
static inline void VramNodePool_InitHeads(VramNodePoolExt *pool)
{
    EXT_ZERO_MEM(pool, sizeof(pool->bank_heads));
}

static inline void VramNodePool_InitNodes(VramNodeExt *cur, VramNodeExt *end)
{
    do {
        VramNode_Zero(cur);
        cur++;
    } while (cur < end);
}

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ENGINE_EXT_H */
