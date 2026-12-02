/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 12B (ARM9 0x02050cd8..0x02087f8c):
 *   1. Combat Resource Triples & AnimGroup Lookup (0x02050cd8..0x02051b3c)
 *   2. Field Actor Stats, Model/ResObj, Camera & Popups (0x02070098..0x02072124)
 *   3. NetSession, NetClient, Wifi/Local Sessions & Field Handles (0x02073120..0x020750d0)
 *   4. Field Gimmicks, Switches, Traps, Gates & Chests (0x02076444..0x0207775c)
 *   5. Quest HUD, Camera, Async ResLoader & Party Ready (0x02077fa4..0x02079c48)
 *   6. RoomGen, AreaCam, PartyMgr, ActorQuery & SaveMgr (0x02081e40..0x02087f8c)
 */
#ifndef PSZ_GAMEPLAY_V4_H
#define PSZ_GAMEPLAY_V4_H

/* Override psz_core.h's void vec3_set prototype so callers that return
 * VecFx32 * directly (e.g. AreaCam_ScaleVecFx32) match tail-return codegen
 * without editing psz_core.h. */
#define FUN_02035408 _core_void_FUN_02035408
#include <psz_core.h>
#undef FUN_02035408

#ifdef __cplusplus
extern "C" {
#endif

extern VecFx32 *FUN_02035408(VecFx32 *dst, fx32 x, fx32 y, fx32 z);

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W9)
 * ========================================================================= */
#define GP4_BIT_BOOL(val, mask)          (((val) & (mask)) != 0)
#define GP4_SELECT_BOOL(cond)            ((cond) ? 1 : 0)
#define GP4_FILL_FAST_ZERO(dst, size)    MI_CpuFillFast(0, (u32)(dst), (size))
#define GP4_POPUP_REQ_INIT(req)          vec16_zero((VecFx16 *)(req))
#define GP4_FX32_FROM_INT(v)             ((u32)(v) << 12)
#define GP4_FX32_MUL64(a, b)             ((s64)(a) * (b))
#define GP4_FX32_MUL(a, b)               ((s32)(((s64)(a) * (b) + 2048) >> 12))
#define GP4_AS_S32(v)                    ((s32)(v))
#define GP4_AS_U32(v)                    ((u32)(v))
#define GP4_AS_VOID_PTR(v)               ((void *)(v))
#define GP4_PTR_DIFF_SHIFT3(cur, base)   (((u32)(cur) - (u32)(base)) >> 3)
#define GP4_PTR_ADD_SHIFT3(ptr, off)     ((u32)(ptr) + ((u32)(off) << 3))
#define GP4_IS_ACTIVE_PARTY_STATUS(st)   (((u32)(st) - 1u) <= 1u)
#define GP4_CAM_SPEED_FOR_MODE(mode)     (((u32)((mode) - 1) <= 1u) ? QUEST_CAM_SPEED_FAST : QUEST_CAM_SPEED_NORMAL)
#define GP4_VTBL_DELETE_PTR(local, field) \
    do { \
        if (local) { \
            if (local) { \
                (local)->vtable[1](local); \
            } \
            (field) = 0; \
        } \
    } while (0)

#define GP4_VTBL_DELETE(obj) \
    do { \
        if (obj) { \
            Gp4VtblObj *_gp4_v = (obj); \
            if (_gp4_v) { \
                _gp4_v->vtable[1](_gp4_v); \
            } \
            (obj) = 0; \
        } \
    } while (0)

#define GP4_VTBL_DELETE_TRIPLE(obj) \
    do { \
        if (obj) { \
            if (obj) { \
                if (obj) { \
                    (obj)->vtable[1](obj); \
                } \
                (obj) = 0; \
            } \
        } \
    } while (0)

#define GP4_DELETE_SUB_OBJ(ptr, dtor_fn, clear_expr) \
    do { \
        if (ptr) { \
            if (ptr) { \
                dtor_fn(ptr); \
                psz_delete(ptr); \
            } \
            clear_expr; \
        } \
    } while (0)

/* Field camera preset table element readers (preserves exact 5 reloc symbols) */
#define GP4_CAM_PRESET_PITCH(idx)        (*(u16 *)(D_020f25e0 + 16 * (idx)))
#define GP4_CAM_PRESET_YAW(idx)          (*(u16 *)(D_020f25e2 + 16 * (idx)))
#define GP4_CAM_PRESET_ROLL(idx)         (*(u16 *)(D_020f25e4 + 16 * (idx)))
#define GP4_CAM_PRESET_ZOOM(idx)         (*(s32 *)(D_020f25e8 + 16 * (idx)))
#define GP4_CAM_PRESET_FOV(idx)          (*(s32 *)(D_020f25ec + 16 * (idx)))

/* PartyMgr slot views matching ROM base-stride addressing */
#define GP4_PARTY_SLOT_VIEW(mgr, idx)    ((PartySlotView *)((u8 *)(mgr) + sizeof(PartyMemberEntry) * (idx)))
#define GP4_PARTY_STATS_VIEW(mgr, idx)   ((PartyStatsView *)((u8 *)(mgr) + 48 + sizeof(PartyMemberEntry) * (idx)))

/* =========================================================================
 * Domain Constants
 * ========================================================================= */
#define ANIM_ENTRY_INDEX_NONE            (~0u)
#define ANIM_ENTRY_FLAG_ACTIVE           2
#define ANIM_COLLECT_MAX_RESULTS         32

#define EQUIP_ITEM_CATEGORY_CHECK        3
#define EQUIP_ITEM_SUB_CHECK             0
#define FIELD_RES_ALIGN                  16
#define FIELD_RES_BIND_CHANNEL           5
#define FIELD_RES_INVALID_SIZE           (-1)
#define FIELD_CAM_FLAG_LOCKED            2
#define FIELD_CAM_KEY_MODIFIER           1024
#define FIELD_CAM_KEY_ROT_LEFT           512
#define FIELD_CAM_KEY_ROT_RIGHT          256
#define FIELD_CAM_YAW_STEP               768
#define FIELD_CAM_PRESET_COUNT           3
#define FIELD_POPUP_KIND_STATUS_A        11
#define FIELD_POPUP_KIND_STATUS_B        12
#define FIELD_POPUP_KIND_OFFSET_TAG      53
#define FIELD_POPUP_X_BIAS               10u
#define FIELD_POPUP_Y_MAX_FX             491520

#define NET_MODE_OFFLINE                 1
#define NET_MODE_LOCAL                   2
#define NET_MODE_WIFI                    3
#define NET_SLOT_NONE                    (-1)
#define NET_LOCAL_STATE_IDLE             0
#define NET_LOCAL_STATE_HOST             1
#define NET_LOCAL_STATE_GUEST            2
#define NET_LOCAL_STATE_READY            3
#define NET_POLL_CMD_START_HOST          1
#define NET_POLL_CMD_START_GUEST         2
#define NET_POLL_CMD_STOP                3
#define NET_POLL_CMD_SYNC                4
#define NET_WIFI_STATE_STANDALONE        6
#define NET_WIFI_ROLE_PEER               2
#define GAME_STATE_TITLE_MENU            1
#define GAME_STATE_LOBBY_MENU            8
#define FIELD_ENTITY_FLAG_VISIBLE        1
#define FIELD_ENTITY_SLOT_ACTIVE         1
#define FIELD_ENTITY_SLOT_BOUND          2
#define FIELD_ACTOR_STATE_DEAD           3
#define FIELD_ACTOR_STATE_LOCKED         15

#define FIELD_PROP_FLAG_DESPAWN          8
#define FIELD_PROP_STATE_DETACHED        5
#define FIELD_GIMMICK_TYPE_BIT           16u
#define FIELD_TRAP_TYPE_BIT              8u
#define FIELD_GIMMICK_PARAM_NONE         (-1)
#define FIELD_SWITCH_OBJ_SIZE            120u
#define FIELD_MARKER_OBJ_SIZE            52u
#define FIELD_WARP_OBJ_SIZE              52u
#define FIELD_GATE_OBJ_SIZE              96u
#define FIELD_CHEST_OBJ_SIZE             104u
#define FIELD_SWITCH_HAS_SOUND           1
#define FIELD_SOUND_HANDLE_NONE          (-1)
#define FIELD_TRIGGER_SIGNAL_KIND        3
#define FIELD_MARKER_QUERY_KIND          0
#define FIELD_GATE_FLAG_UNLOCKED         2u
#define FIELD_GATE_SIGNAL_KIND           2
#define FIELD_GATE_SE_GROUP              4
#define FIELD_CHEST_HEIGHT_OPEN          1024
#define FIELD_CHEST_HEIGHT_CLOSED        5120
#define FIELD_DROP_PARAM_NONE            (-1)
#define FIELD_OBJ_STATE_CLEAR_WORDS      2

#define QUEST_OVERLAY_HANDLE_NONE        (-1)
#define QUEST_OVERLAY_LOAD_MODE          2
#define QUEST_HUD_MSG_BANNER             38
#define QUEST_RESULT_FLAG_PENDING        1u
#define QUEST_ACTOR_FX_SIZE              256u
#define QUEST_ACTOR_FX_MODE_ON           2
#define QUEST_ACTOR_FX_MODE_OFF          0
#define QUEST_ACTOR_FX_SLOTS             2
#define QUEST_MODEL_SLOT_EMPTY           65535u
#define QUEST_CAM_MODE_COUNT             3
#define QUEST_CAM_SPEED_FAST             1024
#define QUEST_CAM_SPEED_NORMAL           4096
#define QUEST_CAM_FOV_UNIT               4096
#define QUEST_CAM_DIST_NEAR              11264
#define QUEST_CAM_DIST_FAR               4880
#define QUEST_CAM_FOV_FAR_NUM            5888
#define QUEST_RES_ID_NONE                (-1)
#define QUEST_RES_ALLOC_SIZE             32u
#define QUEST_RES_STATE_IDLE             0
#define QUEST_RES_STATE_QUEUED           1
#define QUEST_RES_STATE_LOADING          2
#define QUEST_RES_FLAG_ASYNC             1u
#define QUEST_ZONE_OBJ_SIZE              72u
#define QUEST_PARTY_SLOTS                4

#define AREA_CAM_DEFAULT_FOCUS_Y         6144u
#define AREA_CAM_UP_Y_UNIT               4096u
#define PARTY_SLOT_COUNT                 4
#define PARTY_SLOT_STATE_EMPTY           1
#define PARTY_NET_PKT_GROUP              8
#define PARTY_NET_PKT_SUBTYPE_ADDR       2
#define PARTY_NET_PKT_SIZE_ADDR          12
#define PARTY_NET_SLOT_NONE              (-1)
#define FIELD_RNG_PERCENT_MAX            100
#define SAVE_SLOT_COUNT                  3
#define SAVE_IO_STATE_IDLE               0
#define SAVE_IO_STATE_READ               1
#define SAVE_IO_STATE_WRITE              3
#define SAVE_IO_STATE_BUSY_MIN           1
#define SAVE_IO_STATE_BUSY_MAX           5
#define SAVE_IO_CMD_READ                 2
#define SAVE_IO_CMD_WRITE                4
#define SAVE_WORK_DATA_BYTES             3444u
#define SAVE_SLOT_INDEX_NONE             (-1)

/* =========================================================================
 * Common Virtual Object Helpers
 * ========================================================================= */
typedef void (*Gp4VtblMethod)(void *obj);
typedef s32 (*Gp4VtblQueryFn)(void *obj);

typedef struct Gp4VtblObj {
    Gp4VtblMethod *vtable;               /* +0x00 */
} Gp4VtblObj;

typedef struct Gp4QueryVtblObj {
    Gp4VtblQueryFn *vtable;              /* +0x00 */
} Gp4QueryVtblObj;

/* =========================================================================
 * Subsystem 1: Combat Resource Triples & AnimGroup Lookup
 * ========================================================================= */
typedef struct CombatResTriple {
    u32 words[3];                        /* +0x00..+0x0b (12 bytes) */
} CombatResTriple;

typedef struct CombatResTripleList {
    u32 _unk00;                          /* +0x00 */
    CombatResTriple entries[64];         /* +0x04..+0x303 */
    s32 count;                           /* +0x304 */
} CombatResTripleList;

typedef struct AnimSetHeader {
    s16 first_group;                     /* +0x00 */
    s8 group_count;                      /* +0x02 */
    u8 _pad03[5];                        /* +0x03..+0x07 */
} AnimSetHeader;                         /* 0x08 bytes */

typedef struct AnimGroupRec {
    s8 _unk00;                           /* +0x00 */
    s8 entry_count;                      /* +0x01 */
    s16 first_entry;                     /* +0x02 */
    u32 _unk04;                          /* +0x04 */
    s8 kind;                             /* +0x08 */
    u8 _pad09[3];                        /* +0x09..+0x0b */
} AnimGroupRec;                          /* 0x0c bytes */

typedef struct AnimEntryRec {
    s8 entry_id;                         /* +0x00 */
    s8 _unk01;                           /* +0x01 */
    s8 flags;                            /* +0x02 */
    s8 _unk03;                           /* +0x03 */
    s16 group_idx;                       /* +0x04 */
    s16 _unk06;                          /* +0x06 */
} AnimEntryRec;                          /* 0x08 bytes */

typedef struct AnimGroupTable {
    AnimSetHeader *headers;              /* +0x00 */
    s32 *header_count;                   /* +0x04 */
    AnimGroupRec *groups;                /* +0x08 */
    u32 _unk0c;                          /* +0x0c */
    AnimEntryRec *entries;               /* +0x10 */
} AnimGroupTable;

typedef struct AnimMatchedPair {
    s32 entry_id;                        /* +0x00 */
    s32 is_flagged;                      /* +0x04 */
} AnimMatchedPair;

/* =========================================================================
 * Subsystem 2: Field Actor Stats, Model/ResObj, Camera & Popups
 * ========================================================================= */
typedef struct FieldActorStats {
    u8 _pad00[0x5c];                     /* +0x00..+0x5b */
    u16 max_hp;                          /* +0x5c (92) */
    u16 max_pp;                          /* +0x5e (94) */
    u8 _pad60[0xee];                     /* +0x60..+0x14d */
    u16 cur_hp;                          /* +0x14e (334) */
    u16 cur_pp;                          /* +0x150 (336) */
} FieldActorStats;

typedef struct ActorEquipKey {
    u8 bytes[4];                         /* +0x00..+0x03 (byte[2] = sub-item id) */
} ActorEquipKey;

typedef struct ActorEquipOwner {
    u8 _pad00[0xfc];                     /* +0x00..+0xfb */
    s32 equip_handle;                    /* +0xfc (252) */
} ActorEquipOwner;

typedef struct FieldResObj {
    void *vtable;                        /* +0x00 (DAT_020f9998) */
    u32 _pad04[5];                       /* +0x04..+0x17 */
    Gp4VtblObj *allocator;               /* +0x18 (24) */
    void **parsed_res;                   /* +0x1c (28) */
    u32 _unk20;                          /* +0x20 (32) */
    void *raw_buf;                       /* +0x24 (36) */
} FieldResObj;

typedef struct FieldAnimTable {
    u8 _pad00[0x2c];                     /* +0x00..+0x2b */
    s32 *volatile durations;             /* +0x2c */
} FieldAnimTable;

typedef struct FieldAnimTrack {
    u8 _pad00[0x08];                     /* +0x00..+0x07 */
    s32 target_time;                     /* +0x08 */
    u8 _pad0c[0x10];                     /* +0x0c..+0x1b */
    FieldAnimTable *table;               /* +0x1c */
} FieldAnimTrack;

typedef struct FieldCamCtrl {
    u8 _pad00[0x24];                     /* +0x00..+0x23 */
    u32 eye_x;                           /* +0x24 */
    u32 eye_y;                           /* +0x28 */
    u32 eye_z;                           /* +0x2c */
    u8 _pad30[0x3c];                     /* +0x30..+0x6b */
    u32 target_x;                        /* +0x6c */
    u32 target_y;                        /* +0x70 */
    u32 target_z;                        /* +0x74 */
    s32 flags;                           /* +0x78 (120) */
    s32 zoom_dist;                       /* +0x7c (124) */
    u16 pitch;                           /* +0x80 (128) */
    u16 yaw;                             /* +0x82 (130) */
    u16 roll;                            /* +0x84 (132) */
    u16 default_yaw;                     /* +0x86 (134) */
    s32 preset_idx;                      /* +0x88 (136) */
    s32 fov_scale;                       /* +0x8c (140) */
    u16 _unk90;                          /* +0x90 (144) */
    u16 yaw_offset;                      /* +0x92 (146) */
} FieldCamCtrl;

typedef struct FieldPopupRequest {
    u16 kind;                            /* +0x00 */
    u16 field_a;                         /* +0x02 */
    u16 field_b;                         /* +0x04 */
    u16 _pad06;                          /* +0x06 */
    u32 x;                               /* +0x08 */
    u32 y;                               /* +0x0c */
} FieldPopupRequest;

typedef struct FieldPopupSlot {
    u32 _unk00;                          /* +0x00 */
    VecFx32 world_pos;                   /* +0x04..+0x0f */
    u8 _pad10[8];                        /* +0x10..+0x17 */
    s16 x_offset;                        /* +0x18 */
} FieldPopupSlot;

typedef struct FieldPopupMgr {
    u8 _pad00[0x280];                    /* +0x000..+0x27f */
    u32 queue_handle;                    /* +0x280 */
} FieldPopupMgr;

/* =========================================================================
 * Subsystem 3: NetSession, NetClient, Wifi/Local Sessions & Field Handles
 * ========================================================================= */
typedef struct NetLocalSession {
    void *vtable;                        /* +0x00 (DAT_020f9b3c) */
    u32 _pad04[7];                       /* +0x04..+0x1f */
    s32 state;                           /* +0x20 (32) */
    Gp4VtblObj *transport;               /* +0x24 (36) */
    u8 _unk28;                           /* +0x28 (40) */
    s8 is_synced;                        /* +0x29 (41) */
    u8 _pad2a[2];                        /* +0x2a..+0x2b */
    s32 local_slot_id;                   /* +0x2c (44) */
    u8 _pad30[0x40];                     /* +0x30..+0x6f */
    void *recv_buf;                      /* +0x70 (112) */
} NetLocalSession;

typedef struct NetWifiDriver {
    Gp4VtblMethod *vtable;               /* +0x00 ([1]=del, [2]=stop, [3]=poll, [6]=peer_id) */
    u8 _pad04[0x18];                     /* +0x04..+0x1b */
    s8 is_busy;                          /* +0x1c (28) */
} NetWifiDriver;

typedef struct NetPeerStatsBlock {
    u32 words[3];                        /* +0x00..+0x0b */
    s32 remote_count;                    /* +0x0c (session +0x16c / 364) */
    u32 tail;                            /* +0x10 */
} NetPeerStatsBlock;                     /* 0x14 (20) bytes */

typedef struct NetWifiSession {
    void *vtable;                        /* +0x00 (DAT_020f9b04) */
    u8 _pad04[0x28];                     /* +0x04..+0x2b */
    NetWifiDriver *driver;               /* +0x2c (44) */
    s32 conn_state;                      /* +0x30 (48) */
    u8 _pad34[8];                        /* +0x34..+0x3b */
    s32 net_role;                        /* +0x3c (60) */
    u8 _pad40[0x120];                    /* +0x40..+0x15f */
    NetPeerStatsBlock peer_stats;        /* +0x160..+0x173 (352..371) */
} NetWifiSession;

typedef struct NetSessionGlobal {
    u8 _pad00[4];                        /* +0x00..+0x03 */
    s8 mode;                             /* +0x04 */
    u8 _pad05[0x1b];                     /* +0x05..+0x1f */
    void *offline_session;               /* +0x20 (32) */
    NetLocalSession *local_session;      /* +0x24 (36) */
    NetWifiSession *wifi_session;        /* +0x28 (40) */
    u8 _pad2c[0xd4];                     /* +0x2c..+0xff */
} NetSessionGlobal;                      /* 0x100 (256) bytes */

typedef struct NetPeerNameBlock {
    s16 chars[10];                       /* 20 bytes */
} NetPeerNameBlock;

typedef struct NetPeerCommentBlock {
    s16 chars[18];                       /* 36 bytes */
} NetPeerCommentBlock;

typedef struct NetPeerMetaBytes {
    u8 bytes[8];                         /* 8 bytes */
} NetPeerMetaBytes;

typedef struct NetPeerProfile {
    NetPeerNameBlock name;               /* +0x00..+0x13 (20 bytes) */
    NetPeerCommentBlock comment;         /* +0x14..+0x37 (36 bytes) */
    NetPeerMetaBytes meta;               /* +0x38..+0x3f (8 bytes) */
    u8 attr0;                            /* +0x40 */
    u8 attr1;                            /* +0x41 */
    u8 attr2;                            /* +0x42 */
    u8 attr3;                            /* +0x43 */
    VecFx32 stats;                       /* +0x44..+0x4f (12 bytes) */
} NetPeerProfile;                        /* 0x50 (80) bytes */

typedef void (*NetClientCallbackFn)(void);

typedef struct NetClientHelper {
    Gp4VtblMethod *vtable;               /* +0x00 */
    u32 _unk04;                          /* +0x04 */
    NetClientCallbackFn callback;        /* +0x08 */
    u32 _unk0c[4];                       /* +0x0c..+0x1b */
} NetClientHelper;                       /* 0x1c (28) bytes */

typedef struct NetClientBase {
    void *vtable;                        /* +0x00 (DAT_020f9ad0) */
    u32 _unk04;                          /* +0x04 */
    u32 _unk08;                          /* +0x08 */
    u32 config_word;                     /* +0x0c */
    u32 _unk10[4];                       /* +0x10..+0x1f */
    NetClientHelper *helper;             /* +0x20 (32) */
} NetClientBase;

typedef struct NetPacketBody14 {
    u16 halfwords[7];                    /* 14 bytes */
} NetPacketBody14;

typedef struct NetPacketHeader16 {
    u8 opcode;                           /* +0x00 */
    u8 subcode;                          /* +0x01 */
    NetPacketBody14 payload;             /* +0x02..+0x0f */
} NetPacketHeader16;                     /* 0x10 (16) bytes */

typedef struct FieldPropInstance {
    u8 _pad00[0x5c];                     /* +0x00..+0x5b */
    VecFx32 pos;                         /* +0x5c (92) */
    u8 _pad68[8];                        /* +0x68..+0x6f */
    MtxFx33 rot;                         /* +0x70 (112) */
    u8 _pad94[0x20];                     /* +0x94..+0xb3 */
    s32 state;                           /* +0xb4 (180) */
    u8 _padb8[0x2c];                     /* +0xb8..+0xe3 */
    s32 flags;                           /* +0xe4 (228) */
} FieldPropInstance;

typedef struct FieldEntitySlot {
    FieldPropInstance *entity;           /* +0x00 */
    s16 flags;                           /* +0x04 */
    s16 _pad06;                          /* +0x06 */
} FieldEntitySlot;                       /* 0x08 bytes */

typedef struct FieldEntityPool {
    u8 _pad00[0x64];                     /* +0x00..+0x63 */
    u8 area_state[0x4c];                 /* +0x64 (100)..+0xaf */
    FieldEntitySlot *slots;              /* +0xb0 (176) */
    s32 slot_count;                      /* +0xb4 (180) */
} FieldEntityPool;

typedef struct FieldHandleEntry {
    void *obj;                           /* +0x00 */
} FieldHandleEntry;

typedef struct FieldActorMover {
    u8 _pad00[0x240];                    /* +0x000..+0x23f */
    s32 action_state;                    /* +0x240 (576) */
    u8 _pad244[8];                       /* +0x244..+0x24b */
    VecFx32 dest_pos;                    /* +0x24c (588) */
} FieldActorMover;

/* =========================================================================
 * Subsystem 4: Field Gimmicks, Switches, Traps, Gates & Chests
 * ========================================================================= */
typedef struct FieldPropSpawnSource {
    u8 _pad00[0x0c];                     /* +0x00..+0x0b */
    s8 *kind_desc;                       /* +0x0c (12) */
} FieldPropSpawnSource;

typedef struct FieldPropTargetRef {
    u32 _unk00;                          /* +0x00 */
    s32 handle;                          /* +0x04 */
    FieldPropInstance *direct_obj;       /* +0x08 */
} FieldPropTargetRef;

typedef struct FieldGimmickBase {
    void *vtable;                        /* +0x00 */
    u32 type_flags;                      /* +0x04 */
    u32 entity_id;                       /* +0x08 */
    u32 owner_arg;                       /* +0x0c */
    s16 param_a;                         /* +0x10 */
    s16 param_b;                         /* +0x12 */
} FieldGimmickBase;                      /* 0x14 (20) bytes */

typedef struct FieldSwitchDesc {
    u8 _pad00[0x12];                     /* +0x00..+0x11 */
    s8 has_sound;                        /* +0x12 (18) */
} FieldSwitchDesc;

typedef struct FieldSwitchObj {
    void *vtable;                        /* +0x00 (DAT_020fa0c8) */
    FieldSwitchDesc *desc;               /* +0x04 */
    u8 _pad08[0x28];                     /* +0x08..+0x2f */
    FieldGimmickBase trap_base;          /* +0x30 (48, vtable DAT_020fa0f0) */
    u8 _pad44[0x10];                     /* +0x44..+0x53 */
    u8 node_a[8];                        /* +0x54 (84) */
    u8 node_b[8];                        /* +0x5c (92) */
    u8 node_c[8];                        /* +0x64 (100) */
    u8 node_d[8];                        /* +0x6c (108) */
    s32 sound_handle;                    /* +0x74 (116) */
} FieldSwitchObj;                        /* 0x78 (120) bytes */

typedef struct FieldTriggerDesc {
    u8 _pad00[4];                        /* +0x00..+0x03 */
    s8 signal_id;                        /* +0x04 */
} FieldTriggerDesc;

typedef struct FieldTriggerObj {
    u32 _pad00[17];                      /* +0x00..+0x43 */
    FieldTriggerDesc *desc;              /* +0x44 (68, [17]) */
    u32 triggered;                       /* +0x48 (72, [18]) */
} FieldTriggerObj;

typedef struct FieldMarkerObj {
    u8 _pad00[0x30];                     /* +0x00..+0x2f */
    s8 *flag_desc;                       /* +0x30 (48) */
} FieldMarkerObj;                        /* 0x34 (52) bytes */

typedef struct FieldGateObj {
    void *vtable;                        /* +0x00 (DAT_020fa1a0) */
    u8 _pad04[0x2c];                     /* +0x04..+0x2f */
    FieldGimmickBase gimmick_base;       /* +0x30 (48, vtable DAT_020fa1c4) */
    u32 _unk44;                          /* +0x44 (68) */
    void *dyn_sub;                       /* +0x48 (72) */
    u8 _pad4c[8];                        /* +0x4c..+0x53 */
    u32 gate_flags;                      /* +0x54 (84) */
    u8 model_sub[8];                     /* +0x58 (88) */
} FieldGateObj;                          /* 0x60 (96) bytes */

typedef struct FieldDropPoint {
    s32 flags;                           /* +0x00 */
    s32 item_kind;                       /* +0x04 */
    s32 item_param;                      /* +0x08 */
    VecFx32 pos;                         /* +0x0c..+0x17 */
} FieldDropPoint;

typedef struct FieldChestObj {
    void *vtable;                        /* +0x00 (DAT_020fa1dc) */
    u8 _pad04[0x18];                     /* +0x04..+0x1b */
    VecFx32 pos;                         /* +0x1c (28) */
    u8 _pad28[8];                        /* +0x28..+0x2f */
    FieldGimmickBase gimmick_base;       /* +0x30 (48, vtable DAT_020fa204) */
    u32 _unk44;                          /* +0x44 (68) */
    void *fx_handle;                     /* +0x48 (72) */
    s32 drop_timer;                      /* +0x4c (76) */
    s32 drop_kind;                       /* +0x50 (80) */
    s32 drop_param;                      /* +0x54 (84) */
    u8 drop_pos[16];                     /* +0x58 (88)..+0x67 */
} FieldChestObj;                         /* 0x68 (104) bytes */

typedef struct FieldObjState {
    u8 active;                           /* +0x00 */
    u8 flags;                            /* +0x01 */
    u8 _pad02[2];                        /* +0x02..+0x03 */
    s32 field04;                         /* +0x04 */
    s32 field08;                         /* +0x08 */
    s32 field0c;                         /* +0x0c */
    s32 field10;                         /* +0x10 */
    s32 field14;                         /* +0x14 */
    s32 handle;                          /* +0x18 (24) */
    s32 clear_words[2];                  /* +0x1c..+0x23 (28..35) */
} FieldObjState;

/* =========================================================================
 * Subsystem 5: Quest HUD, Camera, Async ResLoader & Party Ready
 * ========================================================================= */
typedef struct QuestOverlayHandle {
    s32 handle;                          /* +0x00 */
} QuestOverlayHandle;

typedef struct QuestHudTarget {
    u32 _unk00;                          /* +0x00 */
    u32 queue_id;                        /* +0x04 */
} QuestHudTarget;

typedef struct QuestHudBannerMsg {
    u16 type;                            /* +0x00 */
    u16 field_a;                         /* +0x02 */
    u16 field_b;                         /* +0x04 */
    u16 _pad06;                          /* +0x06 */
    u32 x;                               /* +0x08 */
    u32 y;                               /* +0x0c */
} QuestHudBannerMsg;

typedef struct QuestResultHead {
    u8 bytes[4];                         /* 4 bytes */
} QuestResultHead;

typedef struct QuestResultBody {
    u32 words[4];                        /* 16 bytes */
} QuestResultBody;

typedef struct QuestResultRecord {
    QuestResultHead head;                /* +0x00..+0x03 */
    QuestResultBody body;                /* +0x04..+0x13 */
    u16 tail;                            /* +0x14 (20) */
    u16 _pad16;                          /* +0x16 */
    u32 value;                           /* +0x18 (24) */
} QuestResultRecord;

typedef struct QuestResultGlobal {
    u16 _unk00;                          /* +0x00 */
    u16 flags;                           /* +0x02 */
    u8 _pad04[88];                       /* +0x04..+0x5b */
    u32 value;                           /* +0x5c */
} QuestResultGlobal;

typedef struct QuestActorFxObj {
    u8 _pad00[0xfc];                     /* +0x00..+0xfb */
    u16 model_slots[2];                  /* +0xfc..+0xff (252..255) */
} QuestActorFxObj;

typedef struct QuestCamPreset {
    u8 rot_data[8];                      /* +0x00..+0x07 */
    s32 dist;                            /* +0x08 */
    s32 fov;                             /* +0x0c */
} QuestCamPreset;                        /* 0x10 (16) bytes */

typedef struct QuestCamCtrl {
    void *vtable;                        /* +0x00 (DAT_020fa2dc) */
    u8 _pad04[0x0c];                     /* +0x04..+0x0f */
    s32 blend_speed;                     /* +0x10 (16) */
    u8 _pad14[0x58];                     /* +0x14..+0x6b */
    s32 focus_x;                         /* +0x6c (108) */
    s32 focus_y;                         /* +0x70 (112) */
    s32 focus_z;                         /* +0x74 (116) */
    u32 _unk78;                          /* +0x78 (120) */
    s32 active_dist;                     /* +0x7c (124) */
    u8 active_rot[6];                    /* +0x80 (128)..+0x85 */
    u16 roll_angle;                      /* +0x86 (134) */
    s32 mode;                            /* +0x88 (136) */
    s32 prev_mode;                       /* +0x8c (140) */
    QuestCamPreset presets[3];           /* +0x90..+0xbf (144..191) */
    s32 enabled;                         /* +0xc0 (192) */
    s32 fov_scale;                       /* +0xc4 (196) */
} QuestCamCtrl;

typedef struct QuestCamKey {
    u16 angle_x;                         /* +0x00 */
    u16 angle_y;                         /* +0x02 */
    u16 angle_z;                         /* +0x04 */
    u16 _pad06;                          /* +0x06 */
    u32 dist;                            /* +0x08 */
    u32 fov;                             /* +0x0c */
} QuestCamKey;

typedef struct QuestResLoader {
    s32 res_id;                          /* +0x00 */
    Gp4VtblObj *allocator;               /* +0x04 */
    void *raw_buf;                       /* +0x08 */
    void *parsed_data;                   /* +0x0c */
    u16 load_state;                      /* +0x10 (16) */
    u16 flags;                           /* +0x12 (18) */
} QuestResLoader;

typedef struct QuestReadyState {
    u8 _pad00[0x34];                     /* +0x00..+0x33 */
    u8 *ready_mask_ptr;                  /* +0x34 (52) */
} QuestReadyState;

/* =========================================================================
 * Subsystem 6: RoomGen, AreaCam, PartyMgr, ActorQuery & SaveMgr
 * ========================================================================= */
typedef struct RoomGenQueue {
    u8 items[80];                        /* +0x00..+0x4f */
    s32 count;                           /* +0x50 (80) */
} RoomGenQueue;                          /* 0x54 (84) bytes */

typedef struct RoomGenCtx {
    u8 header[12];                       /* +0x00..+0x0b */
    RoomGenQueue open_queue;             /* +0x0c (12)..+0x5f (count at +92) */
    RoomGenQueue placed_queue;           /* +0x60 (96)..+0xb3 */
    u8 grid_data[1988];                  /* +0xb4 (180)..+0x877 */
    s32 placed_rooms;                    /* +0x878 (2168) */
    s32 target_rooms;                    /* +0x87c (2172) */
    s32 start_x;                         /* +0x880 (2176) */
    s32 start_y;                         /* +0x884 (2180) */
    s32 goal_x;                          /* +0x888 (2184) */
    s32 goal_y;                          /* +0x88c (2188) */
    s32 branch_a;                        /* +0x890 (2192) */
    s32 branch_b;                        /* +0x894 (2196) */
    s32 branch_c;                        /* +0x898 (2200) */
    s32 branch_d;                        /* +0x89c (2204) */
} RoomGenCtx;

typedef struct RoomDirDeck {
    s32 dirs[4];                         /* +0x00..+0x0f */
    s32 remaining;                       /* +0x10 (16) */
} RoomDirDeck;

typedef struct AreaCamUpVec {
    u32 x;                               /* +0x00 */
    u32 y;                               /* +0x04 */
    u32 z;                               /* +0x08 */
    u16 roll;                            /* +0x0c */
} AreaCamUpVec;

typedef struct AreaCamObj {
    u8 _pad00[0x24];                     /* +0x00..+0x23 */
    VecFx32 look_at;                     /* +0x24 (36: y at +40) */
    u8 _pad30[0x3c];                     /* +0x30..+0x6b */
    VecFx32 target_pos;                  /* +0x6c (108) */
    u8 _pad78[0xf4];                     /* +0x78..+0x16b */
    AreaCamUpVec up_vec;                 /* +0x16c (364) */
} AreaCamObj;

typedef struct AreaGlobalInfo {
    u8 _pad00[0x14];                     /* +0x00..+0x13 */
    u8 local_desc[4];                    /* +0x14 (20) */
} AreaGlobalInfo;

typedef struct PartyMemberEntry {
    u8 _pad00[0x2c];                     /* +0x00..+0x2b (mgr +0x04..+0x2f) */
    u8 _stats[12];                       /* +0x2c..+0x37 (mgr +0x30..+0x3b) */
    u16 max_gauge;                       /* +0x38 (mgr +0x3c / 60) */
    u8 _pad3a[0x4a];                     /* +0x3a..+0x83 */
    s32 member_idx;                      /* +0x84 (mgr +0x88 / 136) */
    u8 _pad88[4];                        /* +0x88..+0x8b */
    u8 net_addr[4];                      /* +0x8c (mgr +0x90 / 144) */
    u8 role;                             /* +0x90 (mgr +0x94 / 148) */
    u8 slot_state;                       /* +0x91 (mgr +0x95 / 149) */
    u8 _pad92[2];                        /* +0x92..+0x93 */
} PartyMemberEntry;                      /* 0x94 (148) bytes */

typedef struct PartyGaugeSlot {
    u16 value;                           /* +0x00 */
    u16 _pad02[3];                       /* +0x02..+0x07 */
} PartyGaugeSlot;                        /* 0x08 bytes */

typedef struct PartyStatsView {
    u8 _stats[12];                       /* +0x00..+0x0b */
    u16 max_gauge;                       /* +0x0c (12) */
} PartyStatsView;

typedef struct PartySlotView {
    u8 _pad00[0x88];                     /* +0x00..+0x87 */
    s32 member_idx;                      /* +0x88 (136) */
    u8 _pad8c[9];                        /* +0x8c..+0x94 */
    u8 slot_state;                       /* +0x95 (149) */
} PartySlotView;

typedef struct PartyMgr {
    u32 _unk00;                          /* +0x00 */
    PartyMemberEntry slots[4];           /* +0x04..+0x253 */
    s32 local_slot_idx;                  /* +0x254 (596) */
    u32 _unk258[2];                      /* +0x258..+0x25f */
    PartyGaugeSlot gauges[4];            /* +0x260 (608)..+0x27f */
} PartyMgr;

typedef struct PartyActorRecord {
    u8 _pad00[0xfc];                     /* +0x00..+0xfb */
    s32 owner_id;                        /* +0xfc (252) */
} PartyActorRecord;

typedef struct PartyAddrPacket {
    u32 header;                          /* +0x00 */
    s32 slot_id;                         /* +0x04 */
    u32 addr_payload;                    /* +0x08 */
} PartyAddrPacket;                       /* 0x0c (12) bytes */

typedef struct FieldActorView {
    u8 _pad00[0x9c];                     /* +0x00..+0x9b */
    VecFx32 cur_pos;                     /* +0x9c (156) */
    VecFx32 prev_pos;                    /* +0xa8 (168) */
    VecFx32 world_pos;                   /* +0xb4 (180) */
} FieldActorView;

typedef struct SaveSummaryShorts {
    u16 values[18];                      /* 36 bytes */
} SaveSummaryShorts;

typedef struct SaveSummaryBytes {
    u8 values[8];                        /* 8 bytes */
} SaveSummaryBytes;

typedef struct SaveSummaryWords {
    u32 values[14];                      /* 56 bytes */
} SaveSummaryWords;

typedef struct SaveSummaryRecord {
    SaveSummaryShorts shorts;            /* +0x00..+0x23 (36 bytes) */
    SaveSummaryBytes bytes;              /* +0x24..+0x2b (8 bytes) */
    SaveSummaryWords words;              /* +0x2c..+0x63 (56 bytes) */
} SaveSummaryRecord;                     /* 0x64 (100) bytes */

typedef struct SaveMgr {
    u8 base_obj[16];                     /* +0x00..+0x0f */
    u8 sub_a[12];                        /* +0x10 (16) */
    u8 sub_b[12];                        /* +0x1c (28) */
    u8 sub_c[12];                        /* +0x28 (40) */
    s32 io_state;                        /* +0x34 (52) */
    s32 active_slot;                     /* +0x38 (56) */
    SaveSummaryRecord summary;           /* +0x3c (60)..+0x9f */
    u8 work_tail[3344];                  /* +0xa0..+0xdaf (total 3444B from +0x3c) */
    u8 _pad_db0[0xb78];                  /* +0xdb0..+0x1927 */
    void *io_buf;                        /* +0x1928 (6440) */
    u32 _unk192c[2];                     /* +0x192c..+0x1933 */
    s32 io_mode;                         /* +0x1934 (6452) */
} SaveMgr;

typedef struct SaveBufferObj {
    u8 _pad00[0x640];                    /* +0x000..+0x63f */
    u32 header_state;                    /* +0x640 */
    u8 payload[0x530];                   /* +0x644..+0xb73 */
    u32 footer_state;                    /* +0xb74 */
} SaveBufferObj;

typedef struct SaveSingletonTable {
    Gp4VtblObj *slots[256];              /* slots[2] = SaveMgr singleton */
} SaveSingletonTable;

typedef struct SaveActorDisplay {
    u8 _pad00[0x1c];                     /* +0x00..+0x1b */
    void *panel;                         /* +0x1c (28) */
} SaveActorDisplay;

typedef struct SaveActorObj {
    void *vtable;                        /* +0x00 (DAT_020fa9a4) */
    u8 _pad04[0x2c];                     /* +0x04..+0x2f */
    SaveActorDisplay *display;           /* +0x30 (48) */
    u8 _pad34[0xb4];                     /* +0x34..+0xe7 */
    s32 slot_index;                      /* +0xe8 (232) */
    u8 _padec[0x20];                     /* +0xec..+0x10b */
    s32 active_flag;                     /* +0x10c (268) */
    u8 _pad110[0x6c];                    /* +0x110..+0x17b */
    void *work_buf;                      /* +0x17c (380) */
} SaveActorObj;

/* =========================================================================
 * Exact Global Symbol Bridges (preserves every twin relocation symbol)
 * ========================================================================= */
#define g_FieldObjBaseVtbl               DAT_020f9830
#define g_FieldResObjVtbl                DAT_020f9998
#define g_NetClientBaseVtbl              DAT_020f9ad0
#define g_NetWifiSessionVtbl             DAT_020f9b04
#define g_NetLocalSessionVtbl            DAT_020f9b3c
#define g_FieldGimmickBaseVtbl           DAT_020fa0b0
#define g_FieldSwitchVtbl                DAT_020fa0c8
#define g_FieldSwitchSubVtbl             DAT_020fa0f0
#define g_FieldTrapBaseVtbl              DAT_020fa188
#define g_FieldGateVtbl                  DAT_020fa1a0
#define g_FieldGateSubVtbl               DAT_020fa1c4
#define g_FieldChestVtbl                 DAT_020fa1dc
#define g_FieldChestSubVtbl              DAT_020fa204
#define g_QuestOverlayPathA              DAT_020fa214
#define g_QuestOverlayPathB              DAT_020fa228
#define g_QuestCamCtrlVtbl               DAT_020fa2dc
#define g_SaveActorObjVtbl               DAT_020fa9a4
#define g_VecZeroConst                   DAT_020fc958
#define g_AreaGlobalInfo                 DAT_02108c64
#define g_FieldSignalMgr                 DAT_02108c68
#define g_QuestModelMgr                  DAT_02108c84
#define g_FieldEntityMgr                 DAT_02108cf4
#define g_FieldEntityMgrUnk              UNK_02108cf4
#define g_QuestActorFxMgr                DAT_02108d08
#define g_NetSession                     DAT_0211a210
#define g_QuestResultState               DAT_0211a3b8
#define g_QuestResultPendingRec          DAT_0211a3fc
#define g_PartyMgr                       DAT_0211a52c
#define g_SaveSingletonTbl               DAT_0211a534
#define g_NetClientConfigWord            G_020F9AAC
#define g_QuestCamDefaultRot             UNK_020f2908
#define g_SaveActorSlotTable             data_0211a540
#define g_SaveActorSlotTableAlt          G_0211A540

extern u8 DAT_020f9830[];
extern u8 DAT_020f9998[];
extern u8 DAT_020f9ad0[];
extern u8 DAT_020f9b04[];
extern u8 DAT_020f9b3c[];
extern u8 DAT_020fa0b0[];
extern u8 DAT_020fa0c8[];
extern u8 DAT_020fa0f0[];
extern u8 DAT_020fa188[];
extern u8 DAT_020fa1a0[];
extern u8 DAT_020fa1c4[];
extern u8 DAT_020fa1dc[];
extern u8 DAT_020fa204[];
extern u8 DAT_020fa214[];
extern u8 DAT_020fa228[];
extern u8 DAT_020fa2dc[];
extern u8 DAT_020fa9a4[];
extern VecFx32 DAT_020fc958;
extern AreaGlobalInfo *DAT_02108c64;
extern void *DAT_02108c68;
extern void *DAT_02108c84;
extern void *DAT_02108cf4;
extern void *UNK_02108cf4;
extern void *DAT_02108d08;
extern NetSessionGlobal DAT_0211a210;
extern QuestResultGlobal DAT_0211a3b8;
extern QuestResultRecord DAT_0211a3fc;
extern PartyMgr *DAT_0211a52c;
extern SaveSingletonTable DAT_0211a534;
extern char D_020f25e0[];
extern char D_020f25e2[];
extern char D_020f25e4[];
extern char D_020f25e8[];
extern char D_020f25ec[];
extern u32 G_020F9AAC[];
extern u8 UNK_020f2908[];
extern SaveActorObj *data_0211a540[];
extern SaveActorObj *G_0211A540[];

/* =========================================================================
 * Target Function Bridges (120 functions in Batch 12B)
 * ========================================================================= */
/* Subsystem 1: Combat Resource Triples & AnimGroup Lookup (3) */
#define CombatResTripleList_ReleaseAll   FUN_02050cd8
#define AnimGroup_GetLocalEntryIndex     FUN_02051420
#define AnimGroup_CollectEntriesByKind   FUN_02051b3c

/* Subsystem 2: Field Actor Stats, Model/ResObj, Camera & Popups (13) */
#define FieldActorStats_AddHpClamped     FUN_02070098
#define FieldActorStats_AddPpClamped     FUN_020700d4
#define FieldActorEquip_ApplySlotItem    FUN_02070110
#define FieldResObj_Dtor                 FUN_02070b44
#define FieldResObj_Delete               FUN_02070b78
#define FieldResObj_LoadFromSource       FUN_02070c08
#define FieldAnimTrack_FindKeyIndex      FUN_02070f94
#define FieldCam_SetTargetPosAndYaw      FUN_02070fb4
#define FieldCam_UpdateManualYaw         FUN_020712e8
#define FieldPopup_EmitStatusA           FUN_02071cbc
#define FieldPopup_EmitStatusB           FUN_02071d18
#define FieldPopup_EmitOffsetTag         FUN_02071fc8
#define FieldCam_ApplyPreset             FUN_02072124

/* Subsystem 3: NetSession, NetClient, Wifi/Local Sessions & Field Handles (23) */
#define NetSession_GetActivePeerCount    FUN_02073120
#define NetSession_GetMaxPeerCount       FUN_0207315c
#define NetSession_GetLocalSlotIndex     FUN_02073198
#define NetSession_GetHostSlotIndex      FUN_020731d8
#define NetSession_IsReadyForField       FUN_02073434
#define NetPeerProfile_Copy              FUN_0207355c
#define NetClientBase_Ctor               FUN_02073d0c
#define NetClientBase_Dtor               FUN_02073d44
#define NetClientBase_Delete             FUN_02073d6c
#define NetWifiSession_Dtor              FUN_02073e80
#define NetWifiSession_Delete            FUN_02073ec4
#define NetWifiSession_Tick              FUN_02073f10
#define NetWifiSession_GetLocalPeerId    FUN_02073fd8
#define NetPacketHeader16_Copy           FUN_020743fc
#define NetWifiSession_ResetPeerStats    FUN_02074770
#define NetLocalSession_Dtor             FUN_02074b68
#define NetLocalSession_Delete           FUN_02074bac
#define NetLocalSession_PollStart        FUN_02074c4c
#define NetLocalSession_PollHost         FUN_02074c80
#define NetLocalSession_PollGuest        FUN_02074cb8
#define FieldEntityPool_SyncVisibility   FUN_02074e30
#define FieldHandleTable_ReleaseEntry    FUN_02075068
#define FieldActor_MoveTowardPos         FUN_020750d0

/* Subsystem 4: Field Gimmicks, Switches, Traps, Gates & Chests (32) */
#define FieldProp_ApplySpawnTransform    FUN_02076444
#define FieldProp_DespawnOrDetach        FUN_02076494
#define FieldGimmickBase_Ctor            FUN_02076574
#define FieldGimmickBase_Dtor            FUN_020765b4
#define FieldGimmickBase_Delete          FUN_020765d4
#define FieldGimmickBase_Unregister      FUN_020765f8
#define FieldGimmickBase_DynamicCast     FUN_02076618
#define FieldSwitchObj_Create            FUN_02076638
#define FieldSwitchObj_Dtor              FUN_02076740
#define FieldSwitchObj_Delete            FUN_0207678c
#define FieldSwitchObj_ReleaseSound      FUN_02076a18
#define FieldTriggerObj_PollSignal       FUN_02076d20
#define FieldMarkerObj_Create            FUN_02076dd4
#define FieldMarkerObj_QueryFlag         FUN_02076e40
#define FieldWarpObj_Create              FUN_02076e60
#define FieldTrapBase_Ctor               FUN_02076f0c
#define FieldTrapBase_Dtor               FUN_02076f4c
#define FieldTrapBase_Delete             FUN_02076f6c
#define FieldTrapBase_Unregister         FUN_02076f90
#define FieldTrapBase_DynamicCast        FUN_02076fb0
#define FieldGateObj_Create              FUN_02076fd0
#define FieldGateObj_Dtor                FUN_02077080
#define FieldGateObj_Delete              FUN_020770c8
#define FieldGateObj_OnAreaState         FUN_020771c4
#define FieldGateObj_UpdateUnlock        FUN_0207720c
#define FieldChestObj_Create             FUN_02077334
#define FieldDropPoint_Init              FUN_0207734c
#define FieldChestObj_Dtor               FUN_0207746c
#define FieldChestObj_Delete             FUN_020774a0
#define FieldChestObj_GetPopupHeight     FUN_02077680
#define FieldChestObj_TickDropTimer      FUN_020776b8
#define FieldObjState_Reset              FUN_0207775c

/* Subsystem 5: Quest HUD, Camera, Async ResLoader & Party Ready (20) */
#define QuestOverlay_EnsureLoaded        FUN_02077fa4
#define QuestHud_PostBannerMsg           FUN_0207803c
#define QuestResultRecord_Copy           FUN_02078268
#define QuestResult_ConsumePending       FUN_020782b4
#define QuestArea_ReadActiveDesc         FUN_02078b3c
#define QuestActorFx_Spawn               FUN_02078dac
#define QuestActorFx_SetSlotModel        FUN_02078f48
#define QuestCamCtrl_Ctor                FUN_020793f4
#define QuestCamCtrl_ResetPresets        FUN_0207944c
#define QuestCamKey_Copy                 FUN_020796f4
#define QuestCamCtrl_SetMode             FUN_0207970c
#define QuestResLoader_Ctor              FUN_020797cc
#define QuestResLoader_Dtor              FUN_020797fc
#define QuestResLoader_Update            FUN_0207981c
#define QuestResLoader_RequestLoad       FUN_02079834
#define QuestResLoader_FinishLoad        FUN_02079958
#define QuestResLoader_Unload            FUN_02079970
#define QuestResLoader_OnAsyncReady      FUN_020799a0
#define QuestZoneObj_Create              FUN_020799ac
#define QuestReady_AreAllMembersSet      FUN_02079c48

/* Subsystem 6: RoomGen, AreaCam, PartyMgr, ActorQuery & SaveMgr (29) */
#define RoomGenCtx_Ctor                  FUN_02081e40
#define RoomGenCtx_BuildLayout           FUN_02081f4c
#define RoomGenCtx_PlaceBranches         FUN_02082050
#define RoomGenCtx_ExpandQueue           FUN_020821d0
#define AreaCam_ScaleVecFx32             FUN_02083d30
#define AreaCam_ResetFocusAndUp          FUN_02084064
#define PartyMgr_FindLocalMemberIndex    FUN_02084c80
#define PartyMgr_AdjustMemberGauge       FUN_02085198
#define PartyMgr_GetMemberStatus         FUN_020855bc
#define PartyNet_SendMemberAddrPkt       FUN_02085fe0
#define ActorQuery_GetWorldPos           FUN_02086760
#define ActorQuery_GetDistanceFx         FUN_020867a4
#define ActorQuery_GetVelocityDelta      FUN_0208680c
#define ActorQuery_GetActivePlayer       FUN_02086a1c
#define ActorQuery_IsValidTargetId       FUN_02086a44
#define FieldRng_RollPercentChance       FUN_02086d8c
#define SaveSlot_CopySummaryRecord       FUN_020870e8
#define SaveSlot_IsReady                 FUN_02087138
#define SaveMgr_StartSlotRead            FUN_02087254
#define SaveMgr_StartSlotWrite           FUN_0208728c
#define SaveMgr_IsBusy                   FUN_020872c4
#define SaveBuffer_Init                  FUN_02087384
#define SaveMgr_ResetWorkSlot            FUN_02087458
#define SaveMgr_Dtor                     FUN_0208747c
#define SaveMgr_DestroySingleton         FUN_02087698
#define SaveActorObj_Dtor                FUN_020878d4
#define SaveActorObj_Delete              FUN_02087918
#define SaveActorObj_RefreshDisplay      FUN_02087f64
#define SaveCallback_DispatchIfValid     FUN_02087f8c

/* =========================================================================
 * Target Function Prototypes (inter-batch calls)
 * ========================================================================= */
extern void FUN_02075068(void *table, s32 handle);
extern FieldGimmickBase *FUN_020765f8(FieldGimmickBase *base);
extern void FUN_02076a18(FieldSwitchObj *sw);
extern FieldGimmickBase *FUN_02076f90(FieldGimmickBase *base);
extern QuestResultRecord *FUN_02078268(QuestResultRecord *dst, QuestResultRecord *src);
extern void FUN_0207944c(QuestCamCtrl *cam);
extern void FUN_02079958(QuestResLoader *loader);
extern void FUN_02079970(QuestResLoader *loader);
extern u32 FUN_02082050(RoomGenCtx *ctx, void *room_entry, u32 max_branches);
extern s32 FUN_020855bc(s32 slot_idx);
extern void *FUN_02086a1c(s32 actor_id);
extern s32 FUN_02087138(SaveMgr *mgr);

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define Gp4_PanelRefreshValue            FUN_0201d37c
#define Gp4_SceneNodeBaseDtor            FUN_020303bc
#define Gp4_SceneNodeBaseTick            FUN_0203041c
#define Gp4_SubModelNodeDtor             FUN_020306fc
#define Gp4_SubModelIsPlaying            FUN_02030700
#define Gp4_SubModelPlayAnim             FUN_02030808
#define Gp4_CopyLocalDesc                FUN_020316e8
#define Gp4_GetStageDataMgr              FUN_02031a74
#define Gp4_GetStageRecordTable          FUN_02031c74
#define Gp4_CopyNetAddrPayload           FUN_02032838
#define Gp4_ReadAreaDesc                 FUN_02032dfc
#define Gp4_QueryFieldSignal             FUN_02033418
#define Gp4_SpawnChestDrop               FUN_02033658
#define Gp4_Vec3Assign                   FUN_02034680
#define Gp4_GetFieldSoundMgr             FUN_02034b78
#define Gp4_StopFieldSound               FUN_02035144
#define Gp4_RegisterFieldEntity          FUN_0203526c
#define Gp4_UnregisterFieldEntity        FUN_0203528c
#define Gp4_FindFieldEntityNode          FUN_020352a4
#define Gp4_CastFieldNpcEntity           FUN_020352c0
#define Gp4_RngNextMod                   FUN_02035b60
#define Gp4_NetPktInit                   FUN_02036094
#define Gp4_NetPktSetHeader              FUN_020360a4
#define Gp4_QuestModelAcquire            FUN_02037c88
#define Gp4_QuestModelRelease            FUN_02037d20
#define Gp4_CastFieldPlayerEntity        FUN_02039200
#define Gp4_EquipValidateSub             FUN_0203a1a8
#define Gp4_EquipValidateCategory        FUN_0203a820
#define Gp4_ActorRefreshEquip            FUN_0203b3b4
#define Gp4_ActorIsActionLocked          FUN_0203b41c
#define Gp4_ActorGetMoveSpeed            FUN_0203bee0
#define Gp4_ActorIsAlive                 FUN_0203bf3c
#define Gp4_ActorIsTargetable            FUN_0203bf48
#define Gp4_QuestFxPrepare               FUN_0203e72c
#define Gp4_CamBaseCtor                  FUN_020407cc
#define Gp4_ReleasePropInstance          FUN_020472bc
#define Gp4_SaveActorBaseDtor            FUN_02047434
#define Gp4_DetachPropInstance           FUN_0204b4d4
#define Gp4_EquipApplyHandle             FUN_0204ead0
#define Gp4_ReleaseResTriple             FUN_02050de0
#define Gp4_AnimGroupFindEntry           FUN_020511f4
#define Gp4_QuestAreaClearDesc           FUN_0206d0b8
#define Gp4_AreaIsGateOpen               FUN_0206d428
#define Gp4_ActorStartWalk               FUN_0206f0dc
#define Gp4_ActorCalcHeading             FUN_02070870
#define Gp4_FieldCamSnapYaw              FUN_02071354
#define Gp4_NetIsSessionActive           FUN_0207340c
#define Gp4_NetOnHostStarted             FUN_02073650
#define Gp4_NetOnGuestStarted            FUN_02073664
#define Gp4_NetOnSessionStopped          FUN_02073678
#define Gp4_NetWifiPostTick              FUN_020736b8
#define Gp4_NetClientEventHook           FUN_02073c14
#define Gp4_NetWifiIsReady               FUN_02073f2c
#define Gp4_NetWifiGetPeerCount          FUN_02073f7c
#define Gp4_NetWifiGetMaxPeers           FUN_02073fb0
#define Gp4_NetWifiGetHostSlot           FUN_02074004
#define Gp4_NetWifiPreTick               FUN_0207404c
#define Gp4_NetLocalGetPeerCount         FUN_02074cf8
#define Gp4_NetLocalGetMaxPeers          FUN_02074d08
#define Gp4_NetLocalPollEvent            FUN_02074d50
#define Gp4_FieldHandleLookupSlot        FUN_0207501c
#define Gp4_FieldHandleResolveObj        FUN_02075040
#define Gp4_FieldHandleClearSlot         FUN_02075080
#define Gp4_FieldPropCalcSpawnXform      FUN_02076164
#define Gp4_FieldSwitchCtor              FUN_02076650
#define Gp4_FieldMarkerCtor              FUN_02076dec
#define Gp4_FieldWarpCtor                FUN_02076e78
#define Gp4_FieldGateCtor                FUN_02076fe8
#define Gp4_FieldGateGetSignalMode       FUN_0207725c
#define Gp4_FieldChestCtor               FUN_02077370
#define Gp4_FieldChestIsOpen             FUN_02077664
#define Gp4_ActorIdIsPlayer              FUN_02078188
#define Gp4_ActorIdIsNpc                 FUN_02078198
#define Gp4_QuestGetActiveAreaPtr        FUN_02078310
#define Gp4_QuestCheckStageFlag          FUN_02078b6c
#define Gp4_QuestActorFxCtor             FUN_02078e00
#define Gp4_QuestCamCopyRot              FUN_020794c4
#define Gp4_QuestResLoaderStart          FUN_02079874
#define Gp4_QuestZoneObjCtor             FUN_020799dc
#define Gp4_NetAddrClear                 FUN_0207f3fc
#define Gp4_AreaIsVisibilityActive       FUN_0207f770
#define Gp4_RoomGenBaseInit              FUN_02081e34
#define Gp4_RoomGenTryPlaceDir           FUN_0208209c
#define Gp4_RoomGenGridInit              FUN_02083320
#define Gp4_RoomGenRollBranchCount       FUN_020833ac
#define Gp4_RoomGenConsumeBranch         FUN_0208340c
#define Gp4_RoomDirDeckInit              FUN_02083430
#define Gp4_RoomDirDeckPop               FUN_0208346c
#define Gp4_RoomQueueInit                FUN_020834f0
#define Gp4_RoomQueuePop                 FUN_02083518
#define Gp4_RoomQueueShuffle             FUN_02083590
#define Gp4_PartyGetSlotStatus           FUN_02084d1c
#define Gp4_PartyGetActorRecord          FUN_0208558c
#define Gp4_PartyMatchOwnerDesc          FUN_020857fc
#define Gp4_ActorCalcDistSq              FUN_020867c8
#define Gp4_SaveWorkDataClear            FUN_02086edc
#define Gp4_SaveMgrBeginWriteOp          FUN_0208703c
#define Gp4_SaveMgrBeginReadOp           FUN_020871d8
#define Gp4_SaveActorCalcDisplayVal      FUN_02087f48
#define Gp4_SaveCallbackInvoke           FUN_02087f98
#define Gp4_StageReadRecordEntry         FUN_02094258
#define Gp4_QuestResRegisterParsed       FUN_0209cc0c
#define Gp4_SaveBufPayloadInit           FUN_020a1264
#define Gp4_SaveSubNodeDtor              FUN_020b053c
#define Gp4_SaveMgrBaseDtor              FUN_020b0980
#define Gp4_RoomLayoutBuilderInit        FUN_020b2698
#define Gp4_RoomLayoutBuilderDtor        FUN_020b26f0
#define Gp4_RoomLayoutBuilderReset       FUN_020b2718
#define Gp4_RoomLayoutSelectSeed         FUN_020b2a54
#define Gp4_RoomLayoutApplySeed          FUN_020b2afc
#define Gp4_RoomLayoutLinkRooms          FUN_020b2b50
#define Gp4_RoomLayoutFinalize           FUN_020b2bf4
#define Gp4_ProjectWorldToScreen         FUN_020b8118
#define Gp4_NetTaskBaseCtor              FUN_020b9cb0
#define Gp4_NetTaskBaseDtor              FUN_020b9e28
#define Gp4_ResSourceGetSize             FUN_020ba288
#define Gp4_ResSourceRead                FUN_020ba2d4
#define Gp4_ResParseBuffer               FUN_020ba440
#define Gp4_ResCancelAsync               FUN_020ba494
#define Gp4_HeapGetStats                 FUN_020ba8cc
#define Gp4_AllocZeroed                  FUN_020ba918
#define Gp4_FreeTaskMem                  FUN_020ba940
#define Gp4_NetTransportStartHost        FUN_020baf70
#define Gp4_NetTransportStartGuest       FUN_020baf84
#define Gp4_NetTransportCheckSync        FUN_020bb028
#define Gp4_InputIsKeyTriggered          FUN_020bbf6c
#define Gp4_InputIsKeyHeld               FUN_020bbfa8
#define Gp4_NetSendPacket                FUN_020bce3c
#define Gp4_WifiNotifyPeerCount          FUN_020c0904
#define Gp4_HeapAllocCtor                FUN_020c133c
#define Gp4_HeapAllocAligned             FUN_020c13c8
#define Gp4_HeapFreeBlock                FUN_020c13ec
#define Gp4_SoundPlaySeEx                FUN_020c193c
#define Gp4_ResBindChannel               FUN_020c1ae0
#define Gp4_NetHelperCtor                FUN_020c1f3c
#define Gp4_GetOverlaySys                FUN_020c1fc8
#define Gp4_OverlayLoadNamed             FUN_020c2438
#define Gp4_HudQueuePushMsg              FUN_020c32b4

extern void FUN_0201d37c(void *panel, u32 value);
extern void FUN_020303bc(void *node);
extern void FUN_0203041c(void *node);
extern void FUN_020306fc(void *sub);
extern s32 FUN_02030700(void *sub);
extern void FUN_02030808(void *sub, s32 anim_id, s32 loop_flag);
extern void FUN_020316e8(void *dst, void *src);
extern void *FUN_02031a74(void);
extern void *FUN_02031c74(void *mgr);
extern void FUN_02032838(void *dst, void *src);
extern void FUN_02032dfc(void *out_desc, void *global_info);
extern void *FUN_02033418(void *signal_mgr, s32 kind, s32 arg);
extern void FUN_02033658(s32 kind, s32 param, void *pos);
extern void FUN_02034680(void *dst, void *src);
extern void *FUN_02034b78(void);
extern void FUN_02035144(void *sound_mgr, s32 handle);
extern void FUN_0203526c(void *entity_mgr, u32 id, void *obj);
extern void FUN_0203528c(void *entity_mgr, u32 id);
extern void *FUN_020352a4(void *entity_mgr, s32 id);
extern void *FUN_020352c0(void *node);
extern u32 FUN_02035b60(u32 bound);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 group, s32 subtype, s32 size);
extern u16 FUN_02037c88(void *model_mgr, void *arg, s32 p2, s32 p3);
extern void FUN_02037d20(void *model_mgr, u32 slot_handle);
extern FieldActorView *FUN_02039200(void *node);
extern s32 FUN_0203a1a8(void *key, s32 sub_kind);
extern s32 FUN_0203a820(void *key, s32 category);
extern void FUN_0203b3b4(void *owner);
extern s32 FUN_0203b41c(void *actor);
extern s32 FUN_0203bee0(void *actor);
extern s32 FUN_0203bf3c(void *actor);
extern s32 FUN_0203bf48(void *actor);
extern void FUN_0203e72c(void *fx_mgr, void *desc, s32 idx);
extern void FUN_020407cc(void *cam);
extern void FUN_020472bc(void *prop);
extern void FUN_02047434(void *actor);
extern void FUN_0204b4d4(void *prop);
extern s32 FUN_0204ead0(s32 handle, s32 sub_id, s32 arg);
extern void FUN_02050de0(void *triple);
extern AnimEntryRec *FUN_020511f4(AnimGroupTable *tbl, s32 idx);
extern void FUN_0206d0b8(void *out_desc);
extern s32 FUN_0206d428(void *area_desc);
extern void FUN_0206f0dc(void *actor, s32 angle, s32 speed);
extern s32 FUN_02070870(void *actor, void *target_pos);
extern void FUN_02071354(void *cam, u16 target_yaw);
extern s32 FUN_0207340c(void);
extern void FUN_02073650(void);
extern void FUN_02073664(void);
extern void FUN_02073678(void);
extern void FUN_020736b8(void);
extern void FUN_02073c14(void);
extern s32 FUN_02073f2c(void);
extern s32 FUN_02073f7c(void *wifi);
extern s32 FUN_02073fb0(void *wifi);
extern s32 FUN_02074004(void *wifi);
extern void FUN_0207404c(void *wifi);
extern s32 FUN_02074cf8(void *local);
extern s32 FUN_02074d08(void *local);
extern s32 FUN_02074d50(void *local);
extern FieldHandleEntry *FUN_0207501c(void *table, s32 handle);
extern FieldPropInstance *FUN_02075040(void *table, s32 handle);
extern void FUN_02075080(void *entry);
extern void FUN_02076164(void *mgr, void *desc, VecFx32 *out_pos, MtxFx33 *out_rot);
extern void *FUN_02076650(void *mem, void *init_arg);
extern void *FUN_02076dec(void *mem, void *init_arg);
extern void *FUN_02076e78(void *mem, void *init_arg);
extern void *FUN_02076fe8(void *mem, void *init_arg);
extern s32 FUN_0207725c(void *gate);
extern void *FUN_02077370(void *mem, void *init_arg);
extern s32 FUN_02077664(void *chest);
extern s32 FUN_02078188(s32 actor_id);
extern s32 FUN_02078198(s32 actor_id);
extern s8 *FUN_02078310(void);
extern s32 FUN_02078b6c(s32 flag_idx);
extern void *FUN_02078e00(void *mem, void *desc, s32 idx, s32 mode);
extern void FUN_020794c4(void *dst, void *src);
extern void FUN_02079874(void *loader);
extern void *FUN_020799dc(void *mem, void *init_arg);
extern void FUN_0207f3fc(void *addr_out);
extern s32 FUN_0207f770(void *area_state);
extern void FUN_02081e34(void *ctx);
extern s32 FUN_0208209c(void *ctx, void *room_entry, s32 dir);
extern void FUN_02083320(void *grid);
extern u32 FUN_020833ac(void *ctx, s32 remaining_rooms);
extern void FUN_0208340c(void *ctx, u32 extra_branches);
extern void FUN_02083430(void *deck);
extern s32 FUN_0208346c(void *deck);
extern void FUN_020834f0(void *queue);
extern void *FUN_02083518(void *queue);
extern void FUN_02083590(void *queue);
extern s32 FUN_02084d1c(s32 slot_idx, s32 local_slot_idx);
extern PartyActorRecord *FUN_0208558c(s32 slot_idx);
extern s32 FUN_020857fc(void *desc, s32 owner_id);
extern s32 FUN_020867c8(s32 *out_dist_sq, u32 actor_a, u32 actor_b);
extern void FUN_02086edc(void *work_data);
extern s32 FUN_0208703c(void *mgr, s32 cmd);
extern s32 FUN_020871d8(void *mgr, s32 cmd);
extern u32 FUN_02087f48(void *actor, s32 slot_idx);
extern void FUN_02087f98(void *ctx);
extern void FUN_02094258(void *out_desc, void *record_tbl, s32 area_idx);
extern void FUN_0209cc0c(void *parsed);
extern void FUN_020a1264(void *payload);
extern void FUN_020b053c(void *sub);
extern void FUN_020b0980(void *base);
extern void FUN_020b2698(void *builder, void *desc, void *placed_queue);
extern void FUN_020b26f0(void *builder);
extern void FUN_020b2718(void *builder);
extern s32 FUN_020b2a54(void *builder, s32 mode);
extern void FUN_020b2afc(void *builder, void *placed_queue, s32 seed);
extern void FUN_020b2b50(void *builder, void *placed_queue);
extern void FUN_020b2bf4(void *builder, void *placed_queue);
extern s32 FUN_020b8118(void *world_pos, u32 *out_x, u32 *out_y);
extern void FUN_020b9cb0(void *client, void *parent);
extern void FUN_020b9e28(void *client);
extern s32 FUN_020ba288(void *source);
extern void FUN_020ba2d4(void *source, void *dst_buf);
extern void *FUN_020ba440(void *raw_buf);
extern void FUN_020ba494(void *loader);
extern void FUN_020ba8cc(u32 *out_a, u32 *out_b, void *p2, void *p3);
extern void *FUN_020ba918(u32 size);
extern void FUN_020ba940(void *ptr);
extern void FUN_020baf70(void *transport);
extern void FUN_020baf84(void *transport);
extern s32 FUN_020bb028(void *transport, s32 arg);
extern s32 FUN_020bbf6c(s32 key_mask);
extern s32 FUN_020bbfa8(s32 key_mask);
extern void FUN_020bce3c(void *pkt);
extern void FUN_020c0904(s32 peer_count, s32 arg);
extern Gp4VtblObj *FUN_020c133c(void *mem, u32 size);
extern void *FUN_020c13c8(void *allocator, s32 size, s32 align);
extern void FUN_020c13ec(void *allocator, void *block);
extern void FUN_020c193c(s32 group, s32 se_id, s32 p2, s32 p3, s32 p4);
extern void FUN_020c1ae0(void *res_root, s32 channel);
extern NetClientHelper *FUN_020c1f3c(void *mem);
extern void *FUN_020c1fc8(void);
extern s32 FUN_020c2438(void *ov_sys, void *path_a, void *path_b, s32 mode);
extern void FUN_020c32b4(void *msg, u32 queue_handle);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_GAMEPLAY_V4_H */
