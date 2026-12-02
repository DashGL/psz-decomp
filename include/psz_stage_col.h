/* Clean-room structs, hardware fog definitions, and symbol bridges for
 * Phantasy Star Zero Stage Objects, Area Flag Tables, Scene Collision,
 * Raycast / Floor Queries, Hardware Fog, Camera3D, and Stage Actors
 * (ARM9 0x020302dc..0x02037968).
 */
#ifndef PSZ_STAGE_COL_H
#define PSZ_STAGE_COL_H

#include <psz_core.h>

#ifdef __cplusplus
struct NetMeshVirtualNode {
    virtual void OnUpdate();
    virtual void OnReserved();
    virtual ~NetMeshVirtualNode();
    u32 _unk04;               /* +0x04 */
    u32 state;                /* +0x08: 0 = idle/ready for slot0 update */
    u8 _data[36];             /* +0x0c..+0x2f */
};

typedef struct NetMeshVirtualList {
    NetMeshVirtualNode **entries; /* +0x00 */
    u32 count;                    /* +0x04 */
} NetMeshVirtualList;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Hardware 3D Fog MMIO & Helper Macros
 * ========================================================================= */
#define REG_FOG_COLOR             (*(vu32 *)0x04000358)

typedef enum StageBoolEnum {
    STAGE_FALSE = 0,
    STAGE_TRUE = 1
} StageBoolEnum;

#define STAGE_BOOL(cond)          ((cond) ? 1 : 0)
#define STAGE_ENUM_BOOL(cond)     ((cond) ? STAGE_TRUE : STAGE_FALSE)
#define STAGE_ENUM_TEST(cond)     (STAGE_ENUM_BOOL(cond) != STAGE_FALSE)
#define STAGE_LOW_BYTE(val)       ((u8)(val))
#define STAGE_RNG_HI32(val)       ((u32)((val) >> 32))
#define STAGE_U64(val)            ((u64)(val))
#define STAGE_PACK_RGB15(r, g, b) (((r) | ((g) << 5) | ((b) << 10)) & 0xffff)
#define STAGE_MASK_U16(val)       ((u16)((u32)(val) & 0xffffu))

/* Named stage / collision domain constants */
#define STAGE_AREA_COORD_UNSET    (-1)
#define STAGE_TRIGGER_SLOT_COUNT  4
#define STAGE_TRIGGER_SLOT_EMPTY  (-1)
#define STAGE_TRIGGER_SELECTOR_MAX 2
#define AREA_FLAG_COL_COUNT       41
#define AREA_FLAG_META_COUNT      47
#define STAGE_PARTY_SLOT_COUNT    4
#define STAGE_PARTY_MEMBER_ACTIVE 2
#define STAGE_EFFECT_TYPE_MAX     15
#define STAGE_EFFECT_FLAG_PERSIST 4
#define STAGE_RENDER_LAYER_COUNT  13
#define STAGE_COL_PAIR_COUNT      2
#define LAND_TABLE_SLOT_COUNT     40
#define COLLIDER_SLOT_COUNT       11
#define COLLIDER_EXTRA_COUNT      2
#define COLLIDER_FLAG_ACTIVE      2
#define STAGE_STEP_HEIGHT_NORMAL  256
#define STAGE_STEP_HEIGHT_TALL    384
#define STAGE_DIFFICULTY_COUNT    3
#define STAGE_ACTOR_FLAG_BIT3     8u
#define STAGE_ACTOR_FLAG_WIDE_COL 0x10u
#define STAGE_COL_SPAWN_WIDE_MASK 0x7fff
#define STAGE_COL_SPAWN_KIND_STD  6u
#define STAGE_CHILD_FLAG_ACTIVE   2u
#define STAGE_CTRL_FLAG_LOCKED    1u
#define STAGE_QUEST_BIT3_MASK     8u
#define STAGE_QUEST_MODE_STORY    1
#define STAGE_QUEST_CHAPTER_7     7
#define STAGE_GLOBAL_BIT0_MASK    1u
#define STAGE_MODEL_SLOT_INVALID  0x3fffu
#define STAGE_MODEL_HANDLE_NONE   0xffffu
#define STAGE_DROP_CLASS_COUNT    4
#define STAGE_DROP_STD_MAX        6
#define STAGE_DROP_EXTRA_MIN      7
#define STAGE_DROP_EXTRA_MAX      11
#define STAGE_DROP_TYPE_STD       2
#define STAGE_DROP_TYPE_RARE      3
#define STAGE_DROP_TYPE_SPECIAL   72

/* =========================================================================
 * Stage Object, Area Flag Table & Net Mesh List Structs
 * ========================================================================= */
typedef struct StageAreaCoord {
    s8 zone;                  /* +0x00: 0 = uninitialized */
    s8 sub_zone;              /* +0x01: -1 when unset */
    u8 room_idx;              /* +0x02 */
    u8 _pad03;                /* +0x03 */
} StageAreaCoord;

typedef struct StageAreaCoordRaw {
    s8 zone;                  /* +0x00 */
    s8 sub_zone;              /* +0x01 */
    s8 room_idx;              /* +0x02 */
} StageAreaCoordRaw;

typedef struct StageObjBase {
    void *vtable;             /* +0x00 */
    void *owner_pos;          /* +0x04 */
    u32 _unk08;               /* +0x08 */
    struct StageColPair *col_pair; /* +0x0c */
    void *move_child;         /* +0x10 */
    void *handle_child;       /* +0x14 */
    StageAreaCoord area_coord;/* +0x18..+0x1b */
    u8 _pad1c[0x0c];          /* +0x1c..+0x27 */
    s32 land_table_id;        /* +0x28 */
    u16 heading;              /* +0x2c */
    u8 land_entry_idx;        /* +0x2e */
    u8 _pad2f;                /* +0x2f */
} StageObjBase;

typedef struct StageObjTrigger {
    s16 *slots;               /* +0x00: 4 signed slot IDs (-1 = empty) */
    s8 selector;              /* +0x04: valid range [0, 2) */
    u8 _pad05[3];             /* +0x05..+0x07 */
} StageObjTrigger;

typedef struct StageObjChild {
    void *vtable;             /* +0x00 */
    u32 _unk04;               /* +0x04 */
    u32 enabled;              /* +0x08: normalized boolean 0/1 */
} StageObjChild;

typedef struct StageObjSubInfo {
    u8 _pad00[0x16];          /* +0x00..+0x15 */
    u8 net_slot_id;           /* +0x16 */
} StageObjSubInfo;

typedef struct StageObjNetRef {
    void *vtable;             /* +0x00 */
    StageObjSubInfo *sub_info;/* +0x04 */
} StageObjNetRef;

typedef struct StageAreaGlobal {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    s8 coord[3];              /* +0x14..+0x16 */
} StageAreaGlobal;

typedef struct StageNetKey {
    s8 coord[3];              /* +0x00..+0x02 */
    u8 net_slot_id;           /* +0x03 */
} StageNetKey;

typedef struct AreaFlagBuffer {
    void *data_buf;           /* +0x00 */
    u32 count;                /* +0x04 */
} AreaFlagBuffer;

typedef struct AreaFlagKey {
    s8 reserved;              /* +0x00 */
    s8 kind;                  /* +0x01 */
    s8 room_idx;              /* +0x02 */
    u8 column;                /* +0x03 */
} AreaFlagKey;

typedef struct AreaFlagTable {
    u8 *base;                 /* +0x00 */
    s32 count;                /* +0x04 */
    s32 kind;                 /* +0x08 */
    s32 check_kind;           /* +0x0c */
} AreaFlagTable;

typedef struct StageSubMgr {
    AreaFlagBuffer *tables[2];/* +0x00..+0x07 */
} StageSubMgr;

typedef struct StageSubMgrGlobal {
    u32 _unk00;               /* +0x00 */
    u32 active_flag;          /* +0x04 */
} StageSubMgrGlobal;

typedef struct NetMeshVtable {
    void (*slot0)(void *obj);
    void (*slot1)(void *obj);
    void (*slot2)(void *obj);
    void (*destroy)(void *obj);
} NetMeshVtable;

typedef struct NetMeshNode {
    const NetMeshVtable *vtable; /* +0x00 */
    u32 _unk04;                  /* +0x04 */
    u32 state;                   /* +0x08 */
} NetMeshNode;

typedef struct NetMeshList {
    NetMeshNode **entries;    /* +0x00 */
    u32 count;                /* +0x04 */
} NetMeshList;

typedef struct StageRngState {
    u64 seed;                 /* +0x00 */
    u64 multiplier;           /* +0x08 */
    u64 increment;            /* +0x10 */
} StageRngState;

/* =========================================================================
 * Stage Script, Fade Controller & Quest Context Structs
 * ========================================================================= */
typedef struct StageEventHost {
    u8 _pad00[0x28];          /* +0x00..+0x27 */
    void *spawn_mgr;          /* +0x28 */
} StageEventHost;

typedef struct StageFadeCtrl {
    s32 active;               /* +0x00 */
    u32 _unk04;               /* +0x04 */
    u32 _unk08;               /* +0x08 */
    s32 fade_in;              /* +0x0c */
    s32 use_value;            /* +0x10 */
    s32 fade_value;           /* +0x14 */
} StageFadeCtrl;

typedef struct StageScriptState {
    u32 phase;                /* +0x00 */
    u32 _unk04;               /* +0x04 */
    u32 pending_cmd;          /* +0x08 */
} StageScriptState;

typedef struct StageQuestContext {
    s32 _unk00;               /* +0x00 */
    s32 _unk04;               /* +0x04 */
    s32 session_id;           /* +0x08: >= 0 while quest session active */
    s8 mode;                  /* +0x0c: 1 = story mode */
    s8 difficulty;            /* +0x0d: 0 = Normal, 1 = Hard, 2 = SuperHard */
    u8 _pad0e[2];             /* +0x0e..+0x0f */
} StageQuestContext;

typedef struct StageQuestProgress {
    u8 _pad00[0x0c];          /* +0x00..+0x0b */
    s32 chapter_id;           /* +0x0c */
} StageQuestProgress;

typedef struct StagePartyTracker {
    u32 generation;           /* +0x00 */
    u16 prev_generation;      /* +0x04 */
    u16 _pad06;               /* +0x06 */
    u32 force_active;         /* +0x08 */
    u32 member_active[STAGE_PARTY_SLOT_COUNT]; /* +0x0c..+0x1b */
} StagePartyTracker;

/* =========================================================================
 * Stage Effect List, Audio & Model/Anim Resource Slots
 * ========================================================================= */
typedef struct StageEffectTag {
    u8 bytes[4];              /* +0x00..+0x03 */
} StageEffectTag;

typedef struct StageEffectParams {
    s32 param_a;              /* +0x00 */
    s32 param_b;              /* +0x04 */
} StageEffectParams;

typedef struct StageEffectEntry {
    StageEffectTag tag;       /* +0x00..+0x03 */
    s32 type;                 /* +0x04 */
    StageEffectParams params; /* +0x08..+0x0f */
} StageEffectEntry;           /* 0x10 (16) bytes */

typedef struct StageEffectList {
    StageEffectEntry entries[5]; /* +0x00..+0x4f */
    s32 count;                   /* +0x50 */
} StageEffectList;

typedef struct StageEffectMeta {
    u32 _unk00;               /* +0x00 */
    u32 _unk04;               /* +0x04 */
    u32 flags;                /* +0x08: bit 2 = persist across prune */
} StageEffectMeta;

typedef struct StageDispatchVtable {
    void (*slot0)(void *obj);
    void (*slot1)(void *obj);
    void (*on_trigger)(void *obj);
} StageDispatchVtable;

typedef struct StageDispatchObj {
    const StageDispatchVtable *vtable; /* +0x00 */
} StageDispatchObj;

typedef struct StageGlobalFlags {
    u32 flags;                /* +0x00 */
    u32 counter;              /* +0x04 */
} StageGlobalFlags;

typedef struct StageActorPoseA {
    u8 _pad00[0x10];          /* +0x00..+0x0f */
    VecFx32 pos;              /* +0x10..+0x1b */
} StageActorPoseA;

typedef struct StageActorPoseB {
    u8 _pad00[0x0c];          /* +0x00..+0x0b */
    VecFx32 pos;              /* +0x0c..+0x17 */
} StageActorPoseB;

typedef struct StageScreenCoord {
    s16 x;                    /* +0x00 */
    s16 y;                    /* +0x02 */
} StageScreenCoord;

typedef struct StageModelSlot {
    void *vtable;             /* +0x00 */
    u32 state;                /* +0x04 */
    void *model_handle;       /* +0x08 */
    u32 tex_handle;           /* +0x0c */
    u32 anim_handle;          /* +0x10 */
    u16 model_id;             /* +0x14 */
    u8 sub_state;             /* +0x16 */
    u8 priority;              /* +0x17 */
    u16 loaded : 1;           /* +0x18 bit 0 */
    u16 bound : 1;            /* +0x18 bit 1 */
    u16 slot_id : 14;         /* +0x18 bits 2..15 */
    u16 resource_id;          /* +0x1a */
} StageModelSlot;

typedef struct StageAnimSlot {
    u8 _pad00[0x08];          /* +0x00..+0x07 */
    void *anim_handle;        /* +0x08 */
    u8 _pad0c[0x04];          /* +0x0c..+0x0f */
    u32 playback_state;       /* +0x10 */
    u8 _pad14[0x04];          /* +0x14..+0x17 */
    u16 loaded : 1;           /* +0x18 bit 0 */
    u16 _bits : 15;           /* +0x18 bits 1..15 */
} StageAnimSlot;

/* =========================================================================
 * Scene Camera, Hardware Fog, Render Layers & Land Table Structs
 * ========================================================================= */
typedef struct StageCamGlobal {
    void *_unk[4];            /* +0x00..+0x0f */
    void *active_camera;      /* +0x10 */
} StageCamGlobal;

typedef struct StageFogConfig {
    u8 mode;                  /* +0x00 */
    u8 shift;                 /* +0x01 */
    u8 _pad02[2];             /* +0x02..+0x03 */
    u32 depth_offset;         /* +0x04 */
    u8 color_r;               /* +0x08 */
    u8 color_g;               /* +0x09 */
    u8 color_b;               /* +0x0a */
    u8 color_alpha;           /* +0x0b */
    u8 density_table[32];     /* +0x0c..+0x2b */
} StageFogConfig;

typedef struct StageRenderNode {
    u8 _pad00[0x0c];          /* +0x00..+0x0b */
    struct StageRenderNode *next; /* +0x0c */
} StageRenderNode;

typedef struct StageSceneCtrl {
    u8 _pad00[0x80];          /* +0x00..+0x7f */
    StageRenderNode *layers[STAGE_RENDER_LAYER_COUNT]; /* +0x80..+0xb3 */
    u32 _padb4;               /* +0xb4 */
    u8 cam_params[0xe8];      /* +0xb8..+0x19f */
    StageFogConfig fog_cfg;   /* +0x1a0..+0x1cb (416..459) */
    u32 fog_valid;            /* +0x1cc (460) */
} StageSceneCtrl;

typedef struct StageBannerSlot {
    u32 slots[2];             /* +0x00..+0x07 */
    u32 active_index;         /* +0x08 */
} StageBannerSlot;

typedef struct StageColChild {
    u8 _pad00[0x18];          /* +0x00..+0x17 */
    u32 flags;                /* +0x18: bit 0 = active */
    void *transform_target;   /* +0x1c */
    u8 _pad20[0x70];          /* +0x20..+0x8f */
    u8 rot_mtx[0x24];         /* +0x90..+0xb3 */
    u16 heading;              /* +0xb4 */
    u16 _padb6;               /* +0xb6 */
} StageColChild;

typedef struct StageColPair {
    StageColChild *children[STAGE_COL_PAIR_COUNT]; /* +0x00..+0x07 */
} StageColPair;

typedef struct StageColSelectorEntry {
    u8 _pad00[0x06];          /* +0x00..+0x05 */
    u8 child_selector;        /* +0x06 */
} StageColSelectorEntry;

typedef struct StageColVtable {
    u32 (*slot0)(void *obj, u32 arg);
    u32 (*slot1)(void *obj, u32 arg);
    u32 (*slot2)(void *obj, u32 arg);
    u32 (*slot3)(void *obj, u32 arg);
    u32 (*slot4)(void *obj, u32 arg);
    u32 (*test_flag)(void *obj, u32 arg);
} StageColVtable;

typedef struct StageColBase {
    const StageColVtable *vtable; /* +0x00 */
} StageColBase;

typedef struct LandTableInitEntry {
    s32 slot_idx;             /* +0x00 */
    void *record;             /* +0x04 */
} LandTableInitEntry;

typedef struct LandTableFallback {
    u32 _unk00;               /* +0x00 */
    s8 default_kind;          /* +0x04 */
    u8 flags[3];              /* +0x05..+0x07 */
} LandTableFallback;

/* =========================================================================
 * Collider Manager, Party Actor Table & Stage Actor Structs
 * ========================================================================= */
typedef struct StagePair32 {
    s32 first;                /* +0x00 */
    s32 second;               /* +0x04 */
} StagePair32;

typedef struct ColliderEntry {
    u8 body[0x30];            /* +0x00..+0x2f */
    u8 flags;                 /* +0x30: bit 1 = enabled */
    u8 _pad31[3];             /* +0x31..+0x33 */
} ColliderEntry;              /* 0x34 (52) bytes */

typedef struct ColliderMgr {
    u32 _unk00;               /* +0x00 */
    u16 state;                /* +0x04 */
    u16 _pad06;               /* +0x06 */
    u32 _unk08;               /* +0x08 */
    u32 _unk0c;               /* +0x0c */
    ColliderEntry entries[COLLIDER_SLOT_COUNT]; /* +0x10..+0x24b */
    ColliderEntry extra[COLLIDER_EXTRA_COUNT];  /* +0x24c..+0x2b3 */
} ColliderMgr;

typedef struct StageActorTargetVtable {
    void (*slots[15])(void *obj, void *sender);
    void (*on_notify)(void *obj, void *sender);
} StageActorTargetVtable;

typedef struct StageActorTarget {
    const StageActorTargetVtable *vtable; /* +0x00 */
} StageActorTarget;

typedef struct StageActorConfig {
    s8 byte0;                 /* +0x00 */
    s8 byte1;                 /* +0x01 */
    s8 step_mode;             /* +0x02 */
    s8 _pad03;                /* +0x03 */
    u32 _unk04;               /* +0x04 */
    u32 _unk08;               /* +0x08 */
    u32 col_radius_x;         /* +0x0c */
    u32 col_radius_z;         /* +0x10 */
} StageActorConfig;

typedef struct StageActorParam40 {
    u8 data[40];
} StageActorParam40;

typedef struct StageActorParam20 {
    u8 data[20];
} StageActorParam20;

typedef struct StageActorDataHolder {
    StageActorConfig *config;        /* +0x00 */
    u8 _pad04[0x30];                 /* +0x04..+0x33 */
    StageActorParam40 *param40_table;/* +0x34 (52) */
    u32 _unk38;                      /* +0x38 */
    StageActorParam20 *param20_table;/* +0x3c */
    s32 param20_count;               /* +0x40 */
} StageActorDataHolder;

typedef struct StageAttachEntry {
    void *handle;             /* +0x00 */
    u8 _data[0x6c];           /* +0x04..+0x6f */
} StageAttachEntry;           /* 0x70 (112) bytes */

typedef struct StageActorChildFlags {
    u8 _pad00[0x2c];          /* +0x00..+0x2b */
    u32 flags;                /* +0x2c */
} StageActorChildFlags;

typedef struct StageActorCollider {
    u8 _pad00[0x50];          /* +0x00..+0x4f */
    VecFx32 bounds;           /* +0x50..+0x5b */
    u8 _pad5c[0x88];          /* +0x5c..+0xe3 */
    u32 flags;                /* +0xe4 */
} StageActorCollider;

typedef struct StageColSpawnDesc {
    u32 fields[21];           /* +0x00..+0x53 */
    u32 shape_kind;           /* +0x54 (index 21) */
    u32 tail[3];              /* +0x58..+0x63 */
} StageColSpawnDesc;

typedef struct StageActor {
    void *vtable;                       /* +0x00 */
    u32 target_actor_id;                /* +0x04 */
    u8 _pad08[0x08];                    /* +0x08..+0x0f */
    StageActorChildFlags *child_flags;  /* +0x10 */
    StageActorDataHolder *data_holder;  /* +0x14 */
    u8 _pad18[0x18];                    /* +0x18..+0x2f */
    fx32 base_scale;                    /* +0x30 */
    u32 _unk34;                         /* +0x34 */
    VecFx32 pos;                        /* +0x38..+0x43 */
    u32 _unk44;                         /* +0x44 */
    fx32 scale_factor;                  /* +0x48 */
    u8 _pad4c[0x18];                    /* +0x4c..+0x63 */
    u8 extra_scale_ctx[0x30];           /* +0x64..+0x93 */
    u32 state_flags;                    /* +0x94 */
    StageAttachEntry *attach_table;     /* +0x98 */
    u8 _pad9c[0x28];                    /* +0x9c..+0xc3 */
    StageActorCollider *collider;       /* +0xc4 */
    void *owner_link;                   /* +0xc8 */
} StageActor;

typedef struct StageNetPacketHeader {
    s8 version;               /* +0x00 */
    s8 flags;                 /* +0x01 */
    s8 subtype;               /* +0x02 */
    s8 reserved;              /* +0x03 */
} StageNetPacketHeader;

typedef struct StageHitRecord {
    s32 target_id;            /* +0x00 */
    s32 part_id;              /* +0x04 */
    s8 flags[4];              /* +0x08..+0x0b */
} StageHitRecord;

typedef struct StageStateVtable {
    void (*on_enter)(void *node);
} StageStateVtable;

typedef struct StageStateNode {
    const StageStateVtable *vtable; /* +0x00 */
    void *owner;                    /* +0x04 */
    struct StageStateMachine *machine; /* +0x08 */
    u32 _unk0c;                     /* +0x0c */
    s32 user_data;                  /* +0x10 */
} StageStateNode;

typedef struct StageStateMachine {
    void *vtable;                   /* +0x00 */
    void *owner;                    /* +0x04 */
    StageStateNode *active_state;   /* +0x08 */
    StageStateNode *pending_state;  /* +0x0c */
    StageStateNode *default_state;  /* +0x10 */
    u8 _pad14[0x18];                /* +0x14..+0x2b */
    u32 flags;                      /* +0x2c (index 11) */
} StageStateMachine;

typedef struct StageStateHost {
    u8 _pad00[0x10];                /* +0x00..+0x0f */
    StageStateMachine *machine;     /* +0x10 */
} StageStateHost;

/* =========================================================================
 * External Global Symbols (exact ROM relocation symbol names preserved)
 * ========================================================================= */
extern void *DAT_0210e240;
#define g_StageAreaResolver       DAT_0210e240

extern u8 DAT_02108c50[];
extern u8 DAT_alias_02108c50[];
#define g_AreaFlagFallback        DAT_02108c50
#define g_AreaFlagFallbackAlias   DAT_alias_02108c50

extern StageSubMgrGlobal G_02108C50;
#define g_StageSubMgrState        G_02108C50

extern u32 data_020ec1b4[];
#define g_AreaFlagMetaTable       data_020ec1b4

extern StageAreaGlobal *DAT_02108c64;
#define g_StageAreaGlobal         DAT_02108c64

extern u16 DAT_0211a3b8;
#define g_StageQuestFlags         DAT_0211a3b8

extern StageQuestContext DAT_0211a3c4;
#define g_StageQuestCtx           DAT_0211a3c4

extern const StageEffectMeta DAT_020ec2f8[];
#define g_StageEffectMetaTable    DAT_020ec2f8

extern StageGlobalFlags data_02108c6c;
#define g_StageGlobalCounter      data_02108c6c

extern const VecFx32 DAT_020fc958;
#define g_StageZeroVec3           DAT_020fc958

extern void *DAT_02108cf4;
#define g_PartyActorMgr           DAT_02108cf4

extern u32 DAT_02108c6c;
#define g_StageGlobalFlagWord     DAT_02108c6c

extern u32 D_02108c6c[];
#define g_StageGlobalFlagSet      D_02108c6c

extern u32 G_02108C6C[];
#define g_StageGlobalFlagClear    G_02108C6C

extern u8 DAT_020f6d28[];
#define g_StageModelSlotVtable    DAT_020f6d28

extern StageCamGlobal G_02108C74;
#define g_StageCamGlobal          G_02108C74

extern s16 DAT_020ed83c[];
#define g_StageSinCosLut          DAT_020ed83c

extern s32 DAT_020ece78;
#define g_LandInitEntryCount      DAT_020ece78

extern LandTableInitEntry DAT_020ecebc[];
#define g_LandInitEntries         DAT_020ecebc

extern void *DAT_020f6d6c[LAND_TABLE_SLOT_COUNT];
#define g_LandRecordTable         DAT_020f6d6c

extern u32 DAT_02108cec;
#define g_LandFallbackInitFlags   DAT_02108cec

extern LandTableFallback DAT_020f6d64;
extern LandTableFallback DAT_alias_020f6d64;
#define g_LandFallbackRecord      DAT_020f6d64
#define g_LandFallbackRecordAlias DAT_alias_020f6d64

extern u64 DAT_0211c844[3];
#define g_StageRngGlobal          DAT_0211c844

extern const s32 DAT_020ed0a4[STAGE_DROP_CLASS_COUNT][7];
#define g_StageDropStdTable       DAT_020ed0a4

extern const s32 DAT_020ed048[];
#define g_StageDropExtraTable     DAT_020ed048

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define PSZ_Mul64                 FUN_0200a380
#define StageAnim_IsLoaded        FUN_0201cc18
#define StageAnim_ReleaseHandle   FUN_0201ce50
#define StageCol_ApplyTransform   FUN_0201d37c
#define StageObj_GetLandRecord    FUN_02030574
#define AreaFlagTable_ResetData   FUN_02030918
#define StageScript_ExecCmd       FUN_0203194c
#define StageQuest_GetMgr         FUN_02031a74
#define StageQuest_GetSlot1Prog   FUN_02031c88
#define StageDispatch_FindById    FUN_020335fc
#define SceneCol_ResetGlobal      FUN_02033704
#define StageScreen_ProjectVec3   FUN_020337c0
#define StageModel_DrainChildren  FUN_02033b58
#define StageCamera_UpdateObj     FUN_020343b4
#define StageCamera_ApplyBasis    FUN_0203454c
#define StageBanner_Dtor          FUN_02034790
#define SceneCol_TestFlag         FUN_02034afc
#define SceneCol_QueryFloor       FUN_02034b8c
#define ColliderEntry_TryBind     FUN_02034cf8
#define ColliderEntry_Ctor        FUN_02035010
#define ColliderMgr_Dtor          FUN_020350b0
#define PartyActorMgr_ResolveObj  FUN_020352c0
#define StageColSpawnDesc_Init    FUN_0203666c
#define StageActor_RefreshScale   FUN_02036b30
#define StageSpawn_QueryPose      FUN_02040544
#define StageMove_ApplyHeading    FUN_02044c34
#define StageHandle_Release       FUN_02044d70
#define StageCol_CreateCollider   FUN_02046d94
#define StageArea_LookupCoord     FUN_02050938
#define StageModel_ReleaseHandle  FUN_02050d64
#define StageMtx_SetRotY          FUN_0205abac
#define StageVec3_NormalizeHw     FUN_0205c8cc
#define StageRender_AppendNode    FUN_0206e6c0
#define PartyActor_GetPoseC       FUN_02076618
#define PartyActor_GetPoseA       FUN_02076fb0
#define PartyActor_IsValidId      FUN_020781b0
#define PartyActorMgr_IsValidSlot FUN_020781c8
#define StageActor_GetExtraScale  FUN_0207f920
#define StageParty_GetMemberState FUN_020855bc
#define StageAudio_GetListener    FUN_02090c20
#define StageAudio_CalcPanVol     FUN_02090f74
#define PartyActor_GetPoseB       FUN_0209a4b4
#define PSZ_FreeBuffer            FUN_020ba8b4
#define StageAudio_PlaySfx        FUN_020c1d7c
#define StageScript_NotifySystem  FUN_020c2d94
#define StageCamera_SetParamImpl  FUN_020c6b04
#define StageCamera_ResetImpl     FUN_020c6be4

extern s64 FUN_0200a380(s64 lhs, s64 rhs);
extern int FUN_0201cc18(void *handle);
extern void FUN_0201ce50(void *handle);
extern void FUN_0201d37c(void *target, void *transform);
extern u32 FUN_02030574(void *table, u32 entry_idx);
extern void FUN_02030918(AreaFlagBuffer *buf);
extern void FUN_0203194c(StageScriptState *script, u32 cmd);
extern void *FUN_02031a74(void);
extern StageQuestProgress *FUN_02031c88(void *quest_mgr);
extern StageDispatchObj *FUN_020335fc(u32 obj_id);
extern void FUN_02033704(void *col_mgr);
extern void FUN_020337c0(StageScreenCoord *out_coord, const VecFx32 *world_pos);
extern void FUN_02033b58(StageModelSlot *slot);
extern void FUN_020343b4(void *camera);
extern void FUN_0203454c(void *camera);
extern void FUN_02034790(void *banner);
extern int FUN_02034afc(void *col_obj, u32 flag_mask);
extern int FUN_02034b8c(VecFx32 *pos, s32 step_height);
extern int FUN_02034cf8(ColliderEntry *entry, void *desc);
extern void FUN_02035010(ColliderEntry *entry);
extern void FUN_020350b0(ColliderMgr *mgr);
extern StageActorTarget *FUN_020352c0(void *slot_entry);
extern void FUN_0203666c(StageColSpawnDesc *desc);
extern void FUN_02036b30(StageActor *actor);
extern int FUN_02040544(void *spawn_mgr, void *pos, u16 *heading, u32 idx);
extern void FUN_02044c34(void *child, void *vec, u32 heading);
extern void FUN_02044d70(void *child);
extern StageActorCollider *FUN_02046d94(StageColSpawnDesc *desc, s32 flags, s32 group);
extern void FUN_02050938(StageAreaCoord *out_coord, void *resolver, void *pos);
extern void FUN_02050d64(void *model_handle);
extern void FUN_0205abac(void *mtx, s32 sin_val, s32 cos_val);
extern void FUN_0205c8cc(const VecFx32 *src, VecFx32 *dst);
extern void FUN_0206e6c0(StageRenderNode *head, StageRenderNode *node);
extern StageActorPoseA *FUN_02076618(void *actor_obj);
extern StageActorPoseA *FUN_02076fb0(void *actor_obj);
extern int FUN_020781b0(s32 actor_id);
extern int FUN_020781c8(s32 slot_idx);
extern fx32 FUN_0207f920(void *scale_ctx);
extern int FUN_020855bc(s32 slot_idx);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_pair, void *listener, const VecFx32 *pos, s32 mode);
extern StageActorPoseB *FUN_0209a4b4(void *actor_obj);
extern void FUN_020ba8b4(void *ptr);
extern int FUN_020c1d7c(void *bank, void *sfx, s32 pan, s32 vol, s32 priority);
extern void FUN_020c2d94(s32 a, s32 b, s32 c);
extern void FUN_020c6b04(void *cam_params, s32 idx, s32 val);
extern void FUN_020c6be4(void *cam_params);

/* ARM-mode 3D Fog GX engine helpers (emit BLX from Thumb callers) */
#pragma thumb off
#define GX_SetFog                 FUN_0205e86c
#define GX_SetFogTable            FUN_0205e924
extern void FUN_0205e86c(s32 enable, u32 mode, u32 shift, u32 offset);
extern void FUN_0205e924(const u8 *table);
#pragma thumb reset

static inline fx32 StageFx_MulRound(fx32 lhs, fx32 rhs)
{
    return (fx32)((PSZ_Mul64(lhs, rhs) + FX32_HALF) >> FX32_SHIFT);
}

/* =========================================================================
 * Batch 8A Function Bridges (120 functions in 0x020302dc..0x02037968)
 * ========================================================================= */

/* Stage Object & Trigger Helpers */
#define StageAreaCoord_Reset            FUN_020302dc
#define StageObjBase_MoveChild          FUN_020304c8
#define StageObjBase_ReleaseChildHandle FUN_020304e8
#define StageObjBase_ResolveAreaCoord   FUN_020304f8
#define StageObjBase_GetLandEntry       FUN_02030560
#define StageObjBase_SetHeading         FUN_0203067c
#define StageObjBase_IsReadyDefault     FUN_020306dc
#define StageObjBase_InitNoOp           FUN_020306e0
#define StageObjChild_Dtor              FUN_020306fc
#define StageObjTrigger_HasActiveSlot   FUN_02030738
#define StageObjTrigger_SetSelector     FUN_020308b0

/* Stage Sub-Manager, Area Flag Table & Net Mesh List */
#define AreaFlagTable_Clear             FUN_02030900
#define AreaFlagTable_LookupCell        FUN_02030938
#define StageSubMgr_Dtor                FUN_02030a20
#define StageSubMgr_Reset               FUN_02030a64
#define AreaFlagMeta_GetRecord          FUN_02030acc
#define NetMeshList_Ctor                FUN_02030ae4
#define NetMeshList_Dtor                FUN_02030aec
#define NetMeshList_Update              FUN_02030b2c
#define StageRng_Step                   FUN_02030d20
#define StageObj_DeleteSelf             FUN_02030d88
#define StageObjChild_SetEnabled        FUN_02030d98
#define StageObj_GetNetKey              FUN_02030da8

/* Stage Script & Event Controller */
#define StageEvent_QuerySpawnPose       FUN_02031240
#define StageFadeCtrl_StartFadeIn       FUN_02031408
#define StageFadeCtrl_StartWithParam    FUN_02031418
#define StageFadeCtrl_StartFadeOut      FUN_02031428
#define StageScript_AdvanceStep         FUN_02031498
#define StageScript_OnEventNoOp         FUN_020316e4

/* Quest State, Stage Effect List, Audio & Resource Slots */
#define StageQuest_IsFlagBit3Set        FUN_020330c4
#define StageQuest_IsStoryChapter7      FUN_020330dc
#define StagePartyTrack_RefreshSlots    FUN_02033170
#define StagePartyTrack_HasActiveMember FUN_020331a0
#define StageEffectEntry_Copy           FUN_02033378
#define StageEffectList_PruneOrClear    FUN_020333b4
#define StageEffectList_ContainsType    FUN_02033488
#define LandTable_InitWrapper           FUN_020334a8
#define LandTable_ShutdownWrapper       FUN_020334b0
#define StageDispatch_InvokeById        FUN_02033580
#define StageGlobal_AddCounterByte      FUN_02033644
#define StageAudio_PlayPositionedSfx    FUN_02033690
#define StageActor_GetScreenPos         FUN_02033758
#define StageScale_GetDefaultA          FUN_0203381c
#define StageScale_GetDefaultB          FUN_02033824
#define StageGlobal_IsBit0Set           FUN_0203382c
#define StageGlobal_SetFlags            FUN_02033840
#define StageGlobal_ClearFlags          FUN_02033850
#define StageModelSlot_Reset            FUN_020338a8
#define StageAnimSlot_Reset             FUN_020338e4
#define StageModelSlot_Ctor             FUN_02033904
#define StageAnimSlot_PollReady         FUN_02033a24

/* Scene Camera, Hardware Fog, Render Layers & Land Table */
#define StageCamera_UpdateGlobal        FUN_020343fc
#define StageFog_ApplyHardwareRegs      FUN_02034478
#define StageRenderLayer_InsertNode     FUN_020344d8
#define StageRenderLayer_RemoveHead     FUN_02034504
#define StageCamera_SetParam            FUN_02034534
#define StageCamera_ResetParams         FUN_02034540
#define StageVec3_Assign                FUN_02034680
#define StageCamera_DeleteSelf          FUN_020346e8
#define StageCamera_ApplyBasisWrapper   FUN_020346f8
#define StageBannerSlot_Reset           FUN_02034700
#define StageBanner_DtorWrapper         FUN_02034714
#define StageColPair_SetHeading         FUN_02034904
#define StageColPair_ApplyTransform     FUN_02034948
#define StageColPair_SelectChild        FUN_0203496c
#define StageColPair_ClearActiveBits    FUN_0203497c
#define StageColBase_DispatchSlot4      FUN_02034998
#define LandTable_RegisterDefaults      FUN_020349a4
#define LandTable_ShutdownNoOp          FUN_020349dc
#define LandTable_GetRecord             FUN_02034a70
#define SceneCol_CheckFlagVcall         FUN_02034ad8
#define SceneCol_IsFlagClearVcall       FUN_02034ae4
#define SceneCol_AlwaysTrue             FUN_02034af8
#define SceneCol_IsFlagClear            FUN_02034b14
#define SceneCol_ResetGlobalWrapper     FUN_02034b28

/* Collider Manager, Party Actor Table & Stage PRNG */
#define StagePair32_Copy                FUN_02034e8c
#define ColliderMgr_Ctor                FUN_02035028
#define ColliderMgr_DtorWrapper         FUN_02035060
#define ColliderMgr_Register            FUN_020350d0
#define ColliderMgr_EnableSlot          FUN_0203510c
#define ColliderMgr_DisableSlot         FUN_02035128
#define PartyActorMgr_ClearSlot         FUN_0203528c
#define PartyActorMgr_GetSlot           FUN_020352a4
#define StageStateMachine_ActivatePending FUN_020357e8
#define StagePreview_UpdateNoOp         FUN_0203587c
#define StageActor_DispatchTargetSlot15 FUN_02035938
#define StageRng_RandRange              FUN_02035b60
#define StageActor_GetConfigByte1       FUN_02035d04

/* Actor Floor Collision, Fixed-Point Math & Stage State Machine */
#define StageNetPacket_InitHeader       FUN_02036094
#define StageActor_OnDamageNoOp         FUN_020360b4
#define StageHitRecord_Invalidate       FUN_020360b8
#define StageVec3_NormalizeIfNonZero    FUN_02036368
#define StageActor_SnapToFloor          FUN_02036384
#define StageActor_GetStepMode          FUN_020363b8
#define StageVec3_Add                   FUN_0203647c
#define StageActor_GetDiffParam40       FUN_0203686c
#define StageActor_GetDiffParam20       FUN_02036888
#define StageActor_GetDefaultScale      FUN_020369c0
#define StageActor_SetScaleAndRefresh   FUN_02036b24
#define StageActor_GetEffectiveScale    FUN_02036c34
#define StageActor_GetCombinedScale     FUN_02036c64
#define StageActor_GetAttachHandle      FUN_02036c88
#define StageActor_SpawnCollider        FUN_02036c94
#define StageActor_RandRange            FUN_02037208
#define StageActor_SetStateFlagBit3     FUN_02037558
#define StageActor_ClearStateFlagBit3   FUN_02037568
#define StageQuest_GetDifficulty        FUN_02037578
#define StageActor_ClassifyKind         FUN_02037584
#define StageActor_GetFloorStepHeight   FUN_020375d8
#define StageActor_HasActiveChildFlag   FUN_020375f0
#define StageActor_ResolveDropEntry     FUN_020376d4
#define StageActor_GetConfigByte0       FUN_02037750
#define StageActor_UpdateNoOp           FUN_0203775c
#define StageStateNode_DeleteSelf       FUN_02037814
#define StageStateNode_GetUserData      FUN_0203787c
#define StageStateMachine_CommitNext    FUN_02037880
#define StageStateMachine_QueueNext     FUN_02037910
#define StageStateMachine_QueueDefault  FUN_02037924
#define StageStateNode_OnPacketNoOp     FUN_02037960
#define StageStateMachine_DeleteSelf    FUN_02037968

/* Internal Batch 8A Prototypes (for cross-calls within Batch 8A) */
extern u32 FUN_02030900(AreaFlagBuffer *buf);
extern StageEffectEntry *FUN_02033378(StageEffectEntry *dst, const StageEffectEntry *src);
extern void FUN_02034904(StageColPair *pair, u16 angle);
extern void FUN_020349a4(void);
extern void FUN_020349dc(void);
extern void *FUN_02034a70(s32 slot_idx);
extern void *FUN_020352a4(void **table, u32 slot_idx);
extern u32 FUN_02035b60(u32 limit);
extern s32 FUN_020363b8(StageActor *actor);
extern fx32 FUN_02036c64(const StageActor *actor);
extern void FUN_02037880(StageStateMachine *machine);
extern void FUN_02037910(StageStateMachine *machine, StageStateNode *next_state);

static inline void AreaFlagTable_Destroy(AreaFlagBuffer *buf)
{
    if (buf) {
        AreaFlagTable_Clear(buf);
        psz_delete(buf);
    }
}

static inline void NetMeshNode_Destroy(NetMeshNode *node)
{
    if (node)
        node->vtable->destroy(node);
}

#ifdef __cplusplus
}
#endif

#endif /* PSZ_STAGE_COL_H */
