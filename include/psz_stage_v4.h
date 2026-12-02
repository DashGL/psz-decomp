/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 12A:
 *   1. Stage Zones, Scene Renderers, Cameras & Resource Slots (0x020302f8..0x020379dc)
 *   2. Player Actor Appearance, Animations, HP/PP & Net Sync  (0x02038464..0x0203e504)
 *   3. Stage Event Tracks, Model3D Lifecycle & Weapon Archive (0x0203f878..0x02046660)
 *   4. Aura/Tech Effect Nodes, Weapon FX Holders & Battle FX  (0x02046bf8..0x0204ff48)
 */
#ifndef PSZ_STAGE_V4_H
#define PSZ_STAGE_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Helper Macros & Domain Constants
 * ========================================================================= */
#define STAGE_V4_HANDLE_NONE            (-1)
#define STAGE_V4_U16_NONE               0xffffu
#define STAGE_V4_U8_NONE                0xffu
#define STAGE_V4_SENTINEL_NONE          (~0u)

#define STAGE_V4_ASSIGN_VTABLE(dst, sym) \
    ((dst) = (void *)(sym))
#define STAGE_V4_ASSIGN_CB(dst, sym) \
    ((dst) = (void *)(sym))
#define STAGE_V4_ZERO_BYTES(ptr, sz) \
    crt_clear((u8 *)(ptr), (sz))
#define STAGE_V4_U8(val) \
    ((u8)(val))
#define STAGE_V4_S16(val) \
    ((s16)(val))
#define STAGE_V4_FRAME_TO_FX32(frame) \
    ((s32)(frame) << FX32_SHIFT)
#define STAGE_V4_U8_TO_FX32(val) \
    ((u32)(val) << FX32_SHIFT)
#define STAGE_V4_LAST_NODE_INDEX(prog) \
    ((s32)((u32)QuestProgress_GetNodeCountV4(prog) - 1u))
#define STAGE_V4_ADD_CLAMP_SUM(cur, delta) \
    ((s32)((u32)(cur) + (u32)(delta)))
#define STAGE_V4_DIV_ANGLE_THIRD(val) \
    ((u16)FixedMath_DivV4((s32)((u32)(val) << 16), 3))
#define STAGE_V4_NEG_SCALE2_FX32(val) \
    ((s32)(0u - ((u32)(s32)(val) << 13)) >> FX32_SHIFT)
#define STAGE_V4_STATUS_LEVEL(val) \
    ((s32)((u32)FixedMath_DivV4((val), 5) + 1u))
#define STAGE_V4_EXTRACT_MODEL_SEL(rec) \
    (((rec)->packed << 14) >> 27)
#define STAGE_V4_EXTRACT_TECH_LEVEL(word) \
    (((word) & 0x3fc000) >> 14)
#define STAGE_V4_FX32_SQR_SUM(vx, vy, vz) \
    ((u32)(((s64)(vz) * (vz) + FX32_HALF) >> FX32_SHIFT) \
     + ((u32)(((s64)(vx) * (vx) + FX32_HALF) >> FX32_SHIFT) \
        + (u32)(((s64)(vy) * (vy) + FX32_HALF) >> FX32_SHIFT)))
#define STAGE_V4_TABLE_ENTRY(base, off, stride, idx) \
    ((void *)((u8 *)(base) + (off) + 4 + (stride) * (idx)))
#define STAGE_V4_TABLE_STRIDE(base, off) \
    (*(const u16 *)((const u8 *)(base) + (off)))
#define STAGE_V4_COPY_OFFSET_WORD(dst_field, obj, type, src_field) \
    do { \
        u32 _addr = (u32)(obj) + (u32)&(((type *)0)->src_field); \
        if (_addr) \
            (dst_field) = *(u32 *)_addr; \
    } while (0)
#define STAGE_V4_GET_RES_MGR() \
    ((StageResMgrV4 *)g_ResMgrV4)
#define STAGE_V4_CALL_POSE_VOID(obj, slot_idx) \
    (((StageV4Vfn)((obj)->vtable[(slot_idx)]))(obj))
#define STAGE_V4_CALL_POSE_VEC(obj, slot_idx, out_vec) \
    (((StageV4VecGetterVfn)((obj)->vtable[(slot_idx)]))((out_vec), (obj)))
#define STAGE_V4_LOAD_ZERO_VEC() \
    (*(const VecFx32 *)g_StageEventZeroVecV4)
#define STAGE_V4_BIT0_BOOL(val) \
    ((u32)(((val) & 1) != 0))

/* Hardware Geometry Engine MTX_SCALE FIFO register (0x0400048c) */
#define REG_GX_MTX_SCALE_V4             (*(vu32 *)0x0400048c)
#define GX_WRITE_MTX_SCALE_V4(x, y, z) \
    do { \
        REG_GX_MTX_SCALE_V4 = (u16)(x) | ((u32)(u16)(y) << 16); \
        REG_GX_MTX_SCALE_V4 = (u16)(z); \
    } while (0)

/* C++ delete / null-guarded virtual destructor expansions */
#define STAGE_V4_DELETE_MEMBER(holder, field, dtor_fn) \
    do { \
        void *_del_obj = (holder)->field; \
        if (_del_obj) { \
            if (_del_obj) { \
                (dtor_fn)(_del_obj); \
                psz_delete(_del_obj); \
            } \
            (holder)->field = 0; \
        } \
    } while (0)

#define STAGE_V4_DELETE_VT4(holder, field) \
    do { \
        StageStateChildV4 *_del_obj = (holder)->field; \
        if (_del_obj) { \
            if (_del_obj) \
                _del_obj->vtable[4](_del_obj); \
            (holder)->field = 0; \
        } \
    } while (0)

#define STAGE_V4_DELETE_GLOBAL_VT1(sym) \
    do { \
        StageV4VtableObj *_del_obj = (StageV4VtableObj *)(sym); \
        if (_del_obj) { \
            if (_del_obj) { \
                if (_del_obj) \
                    _del_obj->vtable[1](_del_obj); \
                (sym) = 0; \
            } \
        } \
    } while (0)

#define STAGE_V4_TRIPLE_GUARD_VT(obj, slot_idx) \
    do { \
        if ((obj) && (obj) && (obj)) { \
            StageV4Vfn _vfn = (obj)->vtable[(slot_idx)]; \
            _vfn(obj); \
        } \
    } while (0)

/* Domain constants */
#define STAGE_ZONE_MESH_SLOTS           6
#define STAGE_RENDER_LAYER_BUCKETS      13
#define STAGE_RENDER_FLAG_VISIBLE       1u
#define STAGE_CMD_SYNC_ROOM             11u
#define STAGE_BANNER_SLOT_COUNT         2
#define STAGE_BANNER_MODEL_KIND         4
#define STAGE_MODEL_FLAG_ACTIVE         1u
#define STAGE_OBJ_SLOT_PRED_MAX         6u
#define STAGE_OBJ_BIND_TYPE_MAX         1u
#define STAGE_ANIM_SLOT_MAX             5
#define STAGE_AUDIO_DEFAULT_PRIO        4
#define STAGE_AUDIO_VOICE_PRIO          (-1)
#define STAGE_FX_EFFECT_FOOTSTEP        147u
#define STAGE_FX_EFFECT_DEFAULT         149u
#define STAGE_FX_EFFECT_SHADOW          54u
#define STAGE_FX_FLAG_LOCKED            2u
#define STAGE_FX_FLAG_HIGH_PRIO         0x10000u
#define STAGE_FX_FLAG_BILLBOARD_YAW     0x10000u
#define STAGE_FX_FLAG_BILLBOARD_PITCH   0x20000u
#define STAGE_FX_FLAG_BILLBOARD_MASK    0x30000u
#define STAGE_ANGLE_FULL_CIRCLE         0x10000u
#define STAGE_ANGLE_HALF_CIRCLE         0x8000u
#define STAGE_ANGLE_MASK                0xffffu
#define STAGE_FULL_ANGLE_YAW            65536u
#define STAGE_LAND_HOLDER_SIZE          4u
#define STAGE_COLLIDER_MGR_SIZE         0x2b4u
#define STAGE_ATTACHED_MODEL_SIZE       316u
#define STAGE_SCENE_RENDER_EX_SIZE      212u
#define STAGE_MODEL3D_SIZE              304u
#define STAGE_STATE_CHILD_SIZE          12u
#define STAGE_ENEMY_CACHE_SIZE          40u
#define STAGE_EVENT_SLOT_SIZE           280u
#define STAGE_EVENT_TRACK_COUNT         10
#define STAGE_FX_LAYER_DEFAULT_ALPHA    8
#define STAGE_FX_BEAM_DEFAULT_COUNT     6
#define STAGE_FX_COL_INIT_RADIUS        2048
#define STAGE_FILE_ALIGN_16             16
#define STAGE_PATH_BUF_LEN              64u

#define PLAYER_NPC_APPEARANCE_BASE      14
#define PLAYER_NPC_APPEARANCE_COUNT     5
#define PLAYER_PC_APPEARANCE_COUNT      14u
#define PLAYER_ANIM_TABLE_COUNT         22
#define PLAYER_STATE_MOVE_MIN           4u
#define PLAYER_STATE_MOVE_SPAN          1u
#define PLAYER_VOICE_BANK_COUNT         34u
#define PLAYER_VOICE_KIND_COUNT         2
#define PLAYER_PA_PART_SLOTS            8u
#define PLAYER_SPECIAL_STATE_REVIVE     14
#define PLAYER_REVIVE_KIND_FULL         33
#define PLAYER_REVIVE_KIND_HALF         34
#define PLAYER_REVIVE_KIND_ONE_HP       39
#define PLAYER_QUEST_FLOW_FIELD         7
#define PLAYER_MAG_HUD_EVENT_REVIVE     3
#define PLAYER_COMBAT_RAND_BASE         100u
#define PLAYER_EQUIP_TIER_MIN           1
#define PLAYER_EQUIP_TIER_MAX           5
#define PLAYER_ITEM_CAT_WEAPON          0
#define PLAYER_ITEM_SUB_SABER           0
#define PLAYER_ITEM_SUB_SLICER          16
#define PLAYER_ITEM_SUB_MAG             17
#define PLAYER_WEAPON_HOLDER_SLOTS      2
#define BATTLE_STATUS_TYPE_COUNT        6
#define BATTLE_STATUS_LEVEL_MAX         5
#define BATTLE_PARTY_MAX_SLOT           3
#define BATTLE_TECH_PARAM_GROUP         5
#define BATTLE_ACTOR_FLAG_ACTIVE        2u

/* =========================================================================
 * Common Virtual-Object & Callback Types
 * ========================================================================= */
typedef void (*StageV4Vfn)(void *obj);
typedef void (*StageV4VecGetterVfn)(VecFx32 *out, void *obj);
typedef int (*StageV4SlotPredFn)(void *obj, u32 cmd_arg);
typedef void (*StageV4SlotBindFn)(void *obj, u32 cmd_arg);

typedef struct StageV4VtableObj {
    StageV4Vfn *vtable;                 /* +0x00 */
} StageV4VtableObj;

typedef struct StageV4PoseVtableObj {
    void **vtable;                      /* +0x00 */
} StageV4PoseVtableObj;

/* =========================================================================
 * Subsystem 1: Stage Zones, Scene Renderers, Cameras & Resource Slots
 * ========================================================================= */
typedef struct StageColliderHostV4 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[2];                      /* +0x04..+0x0b */
    void *banner;                       /* +0x0c */
    void *col_trigger;                  /* +0x10 */
    void *col_box;                      /* +0x14 */
} StageColliderHostV4;

typedef struct StageZoneCtrlV4 {
    void *vtable;                       /* +0x00 */
    void *mesh_lists[6];                /* +0x04..+0x1b */
    void *area_mesh;                    /* +0x1c */
    void *wall_mesh;                    /* +0x20 */
    void *portal_ctrl;                  /* +0x24 */
    void *track_ctrl;                   /* +0x28 */
} StageZoneCtrlV4;

typedef struct StageAreaEntryV4 {
    u8 _pad00[0x15];                    /* +0x00..+0x14 */
    s8 area_node_id;                    /* +0x15 */
} StageAreaEntryV4;

typedef struct StageCmd11PacketV4 {
    u32 header[2];                      /* +0x00..+0x07 */
    u32 value;                          /* +0x08 */
    u8 param_x;                         /* +0x0c */
    u8 param_y;                         /* +0x0d */
    u8 param_z;                         /* +0x0e */
    u8 _pad0f;                          /* +0x0f */
} StageCmd11PacketV4;

typedef struct ResModelSlotHostV4 {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    void *res_handle;                   /* +0x0c */
    void *model_data;                   /* +0x10 */
    u16 res_group;                      /* +0x14 */
    u16 _pad16;                         /* +0x16 */
    u16 _pad18;                         /* +0x18 */
    u16 model_id;                       /* +0x1a */
} ResModelSlotHostV4;

typedef struct StageLightChildSlotV4 {
    u8 _opaque[28];                     /* 0x1c bytes */
} StageLightChildSlotV4;

typedef struct StageLightCtrlV4 {
    u32 _pad00;                         /* +0x00 */
    StageLightChildSlotV4 *slots;       /* +0x04 */
    u32 _pad08[2];                      /* +0x08..+0x0f */
    u16 slot_count;                     /* +0x10 */
    u16 _pad12;                         /* +0x12 */
    u32 _pad14[3];                      /* +0x14..+0x1f */
    struct StageLightCtrlV4 *next_ctrl; /* +0x20 */
    u32 _pad24[7];                      /* +0x24..+0x3f */
    StageV4VtableObj *cameras[9];       /* +0x40..+0x63 */
    u32 active_cam_idx;                 /* +0x64 */
    u32 _pad68[20];                     /* +0x68..+0xb7 */
    u8 light_env[4];                    /* +0xb8 */
} StageLightCtrlV4;

typedef struct StageCameraV4 {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    VecFx32 eye_pos;                    /* +0x18..+0x23 */
    VecFx32 look_at;                    /* +0x24..+0x2f */
    VecFx32 up_vec;                     /* +0x30..+0x3b */
} StageCameraV4;

typedef struct StageBannerModelV4 {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    u32 flags;                          /* +0x18 */
} StageBannerModelV4;

typedef struct StageObjCmdEntryV4 {
    u8 arg;                             /* +0x00 */
    u8 cmd_type;                        /* +0x01 */
    u8 _pad02[6];                       /* +0x02..+0x07 */
} StageObjCmdEntryV4;                   /* 8 bytes */

typedef struct StageObjCmdSeqV4 {
    StageObjCmdEntryV4 *entries;        /* +0x00 */
    u8 count;                           /* +0x04 */
} StageObjCmdSeqV4;

typedef struct StageObjBindEntryV4 {
    u8 cmd_type;                        /* +0x00 */
    u8 arg;                             /* +0x01 */
} StageObjBindEntryV4;                  /* 2 bytes */

typedef struct StageObjBindSeqV4 {
    u8 _pad00[3];                       /* +0x00..+0x02 */
    u8 count;                           /* +0x03 */
    const StageObjBindEntryV4 *entries; /* +0x04 */
} StageObjBindSeqV4;

typedef struct SceneCollisionMgrV4 {
    void *land_holder;                  /* +0x00 */
    void *collider_mgr;                 /* +0x04 */
} SceneCollisionMgrV4;

typedef struct StageActorAnimSlotV4 {
    u16 res_id;                         /* +0x00 */
    s16 flags;                          /* +0x02 */
    u32 _pad04;                         /* +0x04 */
} StageActorAnimSlotV4;                 /* 8 bytes */

typedef struct StageActorRecordV4 {
    void *model_obj;                    /* +0x00 */
    u32 _pad04[17];                     /* +0x04..+0x47 */
    StageActorAnimSlotV4 anim_slots[5]; /* +0x48..+0x6f */
} StageActorRecordV4;                   /* 112 bytes */

typedef struct StageActorTableV4 {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    s8 **species_ptr;                   /* +0x14 */
    u32 _pad18[32];                     /* +0x18..+0x97 */
    StageActorRecordV4 *records;        /* +0x98 */
} StageActorTableV4;

typedef struct StageEmoteCmdV4 {
    u32 _pad00;                         /* +0x00 */
    u32 actor_id;                       /* +0x04 */
    s8 emote_idx;                       /* +0x08 */
    s8 emote_param;                     /* +0x09 */
} StageEmoteCmdV4;

typedef struct StageAimMoverV4 {
    u32 _pad00[14];                     /* +0x00..+0x37 */
    VecFx32 origin;                     /* +0x38..+0x43 */
    u32 _pad44[5];                      /* +0x44..+0x57 */
    u16 yaw;                            /* +0x58 */
    u16 _pad5a;                         /* +0x5a */
    u32 speed;                          /* +0x5c */
    u32 duration;                       /* +0x60 */
} StageAimMoverV4;

typedef struct StageScaleDescV4 {
    u32 _pad00[11];                     /* +0x00..+0x2b */
    fx32 uniform_scale;                 /* +0x2c */
} StageScaleDescV4;

typedef struct StageFootstepHostV4 {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    StageScaleDescV4 **scale_desc;      /* +0x14 */
} StageFootstepHostV4;

typedef struct TechSpawnReqV4 {
    u16 model_id;                       /* +0x00 */
    u16 sub_id;                         /* +0x02 */
    u16 anim_ids[5];                    /* +0x04..+0x0d */
    u16 _pad0e;                         /* +0x0e */
    s32 bank_a;                         /* +0x10 */
    s32 bank_b;                         /* +0x14 */
    fx32 anim_speed;                    /* +0x18 */
    u32 flags;                          /* +0x1c */
    VecFx32 pos;                        /* +0x20..+0x2b */
    VecFx32 scale;                      /* +0x2c..+0x37 */
    u16 rot_x;                          /* +0x38 */
    u16 rot_y;                          /* +0x3a */
    u16 rot_z;                          /* +0x3c */
    u16 rot_pad;                        /* +0x3e */
    s32 extra_handles[4];               /* +0x40..+0x4f */
    s32 user_param;                     /* +0x50 */
    s32 effect_id;                      /* +0x54 */
    s32 owner_id;                       /* +0x58 */
    s32 duration;                       /* +0x5c */
    s32 tail_flag;                      /* +0x60 */
} TechSpawnReqV4;                       /* 100 bytes (25 words) */

typedef struct StageColHitEntryV4 {
    s32 shape_id;                       /* +0x00 */
    u32 _pad04[7];                      /* +0x04..+0x1f */
    s16 flags;                          /* +0x20 */
    u16 _pad22;                         /* +0x22 */
    u32 _pad24[4];                      /* +0x24..+0x33 */
} StageColHitEntryV4;                   /* 52 bytes */

typedef struct StageColHitSetV4 {
    u32 _pad00[40];                     /* +0x00..+0x9f */
    StageColHitEntryV4 *entries;        /* +0xa0 */
    s32 entry_count;                    /* +0xa4 */
} StageColHitSetV4;

typedef struct StageScoreBucketV4 {
    u32 _opaque[3];                     /* 12 bytes */
} StageScoreBucketV4;

typedef struct StageStateChildV4 {
    StageV4Vfn *vtable;                 /* +0x00 */
    void *owner;                        /* +0x04 */
    void *host;                         /* +0x08 */
} StageStateChildV4;

typedef struct StageStateHostV4 {
    void *vtable;                       /* +0x00 */
    void *owner;                        /* +0x04 */
    StageStateChildV4 *active_state;    /* +0x08 */
    void *pending_state;                /* +0x0c */
    StageStateChildV4 *child_state;     /* +0x10 */
    StageScoreBucketV4 score_primary;   /* +0x14..+0x1f */
    StageScoreBucketV4 score_secondary; /* +0x20..+0x2b */
    u32 tail_word;                      /* +0x2c */
} StageStateHostV4;

typedef struct ResAnimSlotV4 {
    void *vtable;                       /* +0x00 */
    u16 res_id;                         /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    void *archive;                      /* +0x08 */
    void *anim_data;                    /* +0x0c */
    u8 ref_count;                       /* +0x10 */
    u8 sub_index;                       /* +0x11 */
    u8 kind;                            /* +0x12 */
    u8 state_flag;                      /* +0x13 */
} ResAnimSlotV4;

/* =========================================================================
 * Subsystem 2: Player Actor Appearance, Animations, HP/PP & Net Sync
 * ========================================================================= */
typedef struct PlayerAnimIdTableV4 {
    u16 header[2];                      /* +0x00..+0x03 */
    u16 anim_ids[22];                   /* +0x04..+0x2f */
} PlayerAnimIdTableV4;

typedef struct PlayerProfileBytes8V4 {
    u8 bytes[8];                        /* 8 bytes */
} PlayerProfileBytes8V4;

typedef struct PlayerProfileBlock56V4 {
    u32 words[14];                      /* 56 bytes */
} PlayerProfileBlock56V4;

typedef struct PlayerProfileInitSrcV4 {
    u8 str_a[16];                       /* +0x00..+0x0f */
    u8 str_b[16];                       /* +0x10..+0x1f */
    s8 tag0;                            /* +0x20 */
    s8 tag1;                            /* +0x21 */
    s8 tag2;                            /* +0x22 */
    s8 tag3;                            /* +0x23 */
    PlayerProfileBytes8V4 meta8;        /* +0x24..+0x2b */
    PlayerProfileBlock56V4 stats56;     /* +0x2c..+0x63 */
} PlayerProfileInitSrcV4;

typedef struct PlayerProfileObjV4 {
    void *vtable;                       /* +0x00 */
    u8 str_a[16];                       /* +0x04..+0x13 */
    u8 str_b[16];                       /* +0x14..+0x23 */
    s8 tag0;                            /* +0x24 */
    s8 tag1;                            /* +0x25 */
    s8 tag2;                            /* +0x26 */
    s8 tag3;                            /* +0x27 */
    PlayerProfileBytes8V4 meta8;        /* +0x28..+0x2f */
    PlayerProfileBlock56V4 stats56;     /* +0x30..+0x67 */
    u32 owner_slot;                     /* +0x68 */
} PlayerProfileObjV4;

typedef struct PlayerProfileDataV4 {
    u8 str_a[16];                       /* +0x00..+0x0f */
    u8 str_b[16];                       /* +0x10..+0x1f */
    s8 flags[10];                       /* +0x20..+0x29 */
    u8 _pad2a[10];                      /* +0x2a..+0x33 */
    s32 score;                          /* +0x34 */
    s16 base_scale_x;                   /* +0x38 */
    s16 base_scale_y;                   /* +0x3a */
    s16 offset_a;                       /* +0x3c */
    s16 offset_b;                       /* +0x3e */
    s16 offset_c;                       /* +0x40 */
    s16 offset_d;                       /* +0x42 */
    u32 _pad44;                         /* +0x44 */
    s8 head_flag;                       /* +0x48 */
    s8 slot_a[5];                       /* +0x49..+0x4d */
    s8 slot_b[8];                       /* +0x4e..+0x55 */
    s8 ready_flag;                      /* +0x56 */
    s8 tech_levels[11];                 /* +0x57..+0x61 */
} PlayerProfileDataV4;

typedef struct PlayerPAAnimEntryV4 {
    u8 _pad00[2];                       /* +0x00..+0x01 */
    u8 step_frame_a;                    /* +0x02 */
    u8 step_frame_b;                    /* +0x03 */
    u8 _pad04[4];                       /* +0x04..+0x07 */
    u8 part_ids[8];                     /* +0x08..+0x0f */
} PlayerPAAnimEntryV4;

typedef struct PlayerCombatParamsV4 {
    u32 head_a;                         /* +0x00 */
    u32 head_b;                         /* +0x04 */
    u32 _pad08[8];                      /* +0x08..+0x27 */
    u32 combat_flags;                   /* +0x28 */
    u32 _pad2c[35];                     /* +0x2c..+0xb7 */
    u32 rand_power;                     /* +0xb8 (w[46]) */
    u32 hit_mult_a;                     /* +0xbc (w[47]) */
    u32 hit_mult_b;                     /* +0xc0 (w[48]) */
    fx32 scale_a;                       /* +0xc4 (w[49]) */
    fx32 scale_b;                       /* +0xc8 (w[50]) */
    u32 rate_a;                         /* +0xcc (w[51]) */
    u32 rate_b;                         /* +0xd0 (w[52]) */
    u32 rate_c;                         /* +0xd4 (w[53]) */
    fx32 scale_c;                       /* +0xd8 (w[54]) */
    u32 flag_a;                         /* +0xdc (w[55]) */
    u32 flag_b;                         /* +0xe0 (w[56]) */
    u32 flag_c;                         /* +0xe4 (w[57]) */
} PlayerCombatParamsV4;

typedef union PlayerItemRecord16V4 {
    s32 words[4];                       /* +0x00..+0x0f */
    u8 bytes[16];                       /* +0x00..+0x0f */
} PlayerItemRecord16V4;

typedef struct PlayerSaveDataV4 {
    u8 _pad00[0x2c];                    /* +0x00..+0x2b */
    u8 stat_block[0x2b];                /* +0x2c..+0x56 */
    u8 tech_levels[16];                 /* +0x57..+0x66 */
} PlayerSaveDataV4;

typedef struct QuestSceneFlowV4 {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    s32 cur_state;                      /* +0x08 */
} QuestSceneFlowV4;

typedef struct ActorPanelSlotV4 {
    u32 _pad00[13];                     /* +0x00..+0x33 */
    u32 state_flags;                    /* +0x34 */
    u32 _pad38[2];                      /* +0x38..+0x3f */
    u32 target_id;                      /* +0x40 */
    u8 _pad44[0xcc];                    /* +0x44..+0x10f */
    u8 active_flag;                     /* +0x110 */
} ActorPanelSlotV4;

typedef struct PlayerActorV4 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[7];                      /* +0x04..+0x1f */
    void *sub_vtable;                   /* +0x20: stat/tech sub-object */
    VecFx32 pos;                        /* +0x24..+0x2f */
    u32 _pad30[8];                      /* +0x30..+0x4f */
    u8 stat_copy_buf[12];               /* +0x50..+0x5b (80) */
    u16 max_hp;                         /* +0x5c (92) */
    u16 max_pp;                         /* +0x5e (94) */
    u32 _pad60[3];                      /* +0x60..+0x6b */
    VecFx32 anchor_vec;                 /* +0x6c..+0x77 */
    u8 _pad78[3];                       /* +0x78..+0x7a */
    s8 tech_levels[17];                 /* +0x7b..+0x8b (123) */
    void *model_obj;                    /* +0x8c (140) */
    PlayerAnimIdTableV4 *anim_table;    /* +0x90 (144) */
    u32 _pad94;                         /* +0x94 */
    u8 pa_slot_idx;                     /* +0x98 (152) */
    u8 _pad99[3];                       /* +0x99..+0x9b */
    VecFx32 sound_pos;                  /* +0x9c..+0xa7 (156) */
    u32 _pada8[6];                      /* +0xa8..+0xbf */
    u16 yaw;                            /* +0xc0 (192) */
    u16 _padc2;                         /* +0xc2 */
    u32 _padc4[3];                      /* +0xc4..+0xcf */
    u32 pa_anim_id;                     /* +0xd0 (208) */
    u32 _padd4[3];                      /* +0xd4..+0xdf */
    void *active_fx;                    /* +0xe0 (224) */
    u32 _pade4;                         /* +0xe4 */
    u32 action_state;                   /* +0xe8 (232) */
    u32 _padec[4];                      /* +0xec..+0xfb */
    u32 actor_id;                       /* +0xfc (252) */
    u32 _pad100[19];                    /* +0x100..+0x14b */
    u16 _pad14c;                        /* +0x14c */
    u16 cur_hp;                         /* +0x14e (334) */
    u16 cur_pp;                         /* +0x150 (336) */
    u16 _pad152;                        /* +0x152 */
    u32 _pad154[23];                    /* +0x154..+0x1af */
    void *mag_render;                   /* +0x1b0 (432) */
    u8 _pad1b4[0x4d];                   /* +0x1b4..+0x200 */
    s8 hit_cb_cleared;                  /* +0x201 (513) */
    u8 _pad202[0x3e];                   /* +0x202..+0x23f */
    s32 special_state;                  /* +0x240 (576) */
    u8 _pad244;                         /* +0x244 */
    s8 step_flag_a;                     /* +0x245 (581) */
    s8 step_flag_b;                     /* +0x246 (582) */
    u8 _pad247;                         /* +0x247 */
    u32 _pad248;                        /* +0x248 */
    u8 net_sync_ctx[0x34];              /* +0x24c..+0x27f (588) */
    s32 quest_bank_a;                   /* +0x280 */
    s32 quest_bank_b;                   /* +0x284 */
    s32 quest_bank_c;                   /* +0x288 */
    u32 _pad28c[2];                     /* +0x28c..+0x293 */
    void *shadow_fx;                    /* +0x294 (660) */
    u8 _pad298[0x864];                  /* +0x298..+0xafb */
    u32 lock_target_id;                 /* +0xafc */
} PlayerActorV4;

/* Separate clean view for overlapping byte offsets in PlayerActorV4 */
typedef struct PlayerAppearanceV4 {
    u8 _pad00[0x24];                    /* +0x00..+0x23 */
    u8 model_class_id;                  /* +0x24 */
    u8 _pad25[0x28];                    /* +0x25..+0x4c */
    u8 voice_index;                     /* +0x4d (77) */
    u8 _pad4e[0x02];                    /* +0x4e..+0x4f */
    u8 stat_copy_buf[0x0c];             /* +0x50..+0x5b (80) */
    u16 max_hp;                         /* +0x5c (92) */
    u16 max_pp;                         /* +0x5e (94) */
    u8 _pad60[0x3c];                    /* +0x60..+0x9b */
    VecFx32 sound_pos;                  /* +0x9c..+0xa7 (156) */
    u8 _pada8[0xa1];                    /* +0xa8..+0x148 */
    s8 combat_boost_flag;               /* +0x149 (329) */
    u8 _pad14a[0x04];                   /* +0x14a..+0x14d */
    u16 cur_hp;                         /* +0x14e (334) */
    u16 cur_pp;                         /* +0x150 (336) */
    u8 _pad152[0xaf];                   /* +0x152..+0x200 */
    s8 hit_cb_cleared;                  /* +0x201 (513) */
} PlayerAppearanceV4;

/* =========================================================================
 * Subsystem 3: Stage Event Tracks, Model3D Lifecycle & Weapon Archive
 * ========================================================================= */
typedef struct StageLandLoaderV4 {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    void *raw_file;                     /* +0x18 (24) */
    void *rel_table;                    /* +0x1c (28) */
} StageLandLoaderV4;

typedef struct StageEventTrackItemV4 {
    u8 _opaque[20];                     /* 0x14 bytes */
} StageEventTrackItemV4;

typedef struct StageEventSlotV4 {
    void *sequence;                     /* +0x00 */
    s32 slot_id;                        /* +0x04 */
    s32 param_a;                        /* +0x08 */
    s32 param_b;                        /* +0x0c */
    s32 state_a;                        /* +0x10 */
    u32 prev_time_a;                    /* +0x14 (20) */
    u32 prev_time_b;                    /* +0x18 (24) */
    u32 _pad1c;                         /* +0x1c */
    s32 state_b;                        /* +0x20 */
    s32 state_c;                        /* +0x24 */
    VecFx32 origin;                     /* +0x28..+0x33 (40) */
    StageEventTrackItemV4 tracks[10];   /* +0x34..+0xfb (52..251) */
    u32 cur_time_a;                     /* +0xfc (252) */
    u32 cur_time_b;                     /* +0x100 (256) */
    fx32 speed_a;                       /* +0x104 (260) */
    s32 flags_a;                        /* +0x108 (264) */
    fx32 speed_b;                       /* +0x10c (268) */
    s32 flags_b;                        /* +0x110 (272) */
    s32 flags_c;                        /* +0x114 (276) */
} StageEventSlotV4;                     /* 280 bytes (0x118) */

typedef struct StageEventMetaV4 {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    s32 slot_count;                     /* +0x0c */
} StageEventMetaV4;

typedef struct StageEventMgrV4 {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    StageEventMetaV4 *meta;             /* +0x14 */
    u32 _pad18[40];                     /* +0x18..+0xb7 */
    StageEventSlotV4 *slots;            /* +0xb8 */
    s32 slot_count;                     /* +0xbc */
} StageEventMgrV4;

typedef struct Model3DNodeV4 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[60];                     /* +0x04..+0xf3 */
    void *anim_buf_a;                   /* +0xf4 */
    void *anim_buf_b;                   /* +0xf8 */
} Model3DNodeV4;

typedef struct CombatDamageCtxV4 {
    u32 words[59];                      /* +0x00..+0xeb */
} CombatDamageCtxV4;

typedef struct CombatHitCtxV4 {
    s32 words[29];                      /* +0x00..+0x73 */
} CombatHitCtxV4;

typedef struct WeaponArchiveBankV4 {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    void *zarc_handle;                  /* +0x14 (f[5]) */
    u32 _pad18[3];                      /* +0x18..+0x23 */
    s32 ref_count;                      /* +0x24 (f[9]) */
    s32 _rest[246];                     /* +0x28..+0x3ff */
} WeaponArchiveBankV4;

typedef struct CompactTableHdrV4 {
    u8 version;                         /* +0x00 */
    u8 entry_count;                     /* +0x01 */
    u16 _pad02;                         /* +0x02 */
    u16 _pad04;                         /* +0x04 */
    u16 data_offset;                    /* +0x06 */
} CompactTableHdrV4;

typedef struct WeaponGrindRecV4 {
    u32 packed;                         /* +0x00 */
} WeaponGrindRecV4;

/* =========================================================================
 * Subsystem 4: Aura/Tech Effect Nodes, Weapon FX Holders & Battle FX
 * ========================================================================= */
typedef struct BattleItemKey4V4 {
    u8 bytes[4];                        /* 4 bytes */
} BattleItemKey4V4;

typedef struct TechEffectMetaV4 {
    u32 flags;                          /* +0x00 */
    s8 bank_a;                          /* +0x04 */
    s8 bank_b;                          /* +0x05 */
    s16 duration;                       /* +0x06 */
} TechEffectMetaV4;

typedef struct TechEffectModelV4 {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    u32 flags;                          /* +0x18 */
    u32 _pad1c[29];                     /* +0x1c..+0x8f */
    MtxFx33 rot_mtx;                    /* +0x90..+0xb3 (144) */
} TechEffectModelV4;

typedef struct CombatFxKeyV4 {
    u16 model_id;                       /* +0x00 */
    u16 sub_id;                         /* +0x02 */
    u16 anim_ids[5];                    /* +0x04..+0x0d */
} CombatFxKeyV4;

typedef struct CombatFxReqV4 {
    u16 model_id;                       /* +0x00 */
    u16 sub_id;                         /* +0x02 */
    u16 anim_ids[5];                    /* +0x04..+0x0d */
    u16 _pad0e;                         /* +0x0e */
    s32 bank_a;                         /* +0x10 */
    s32 bank_b;                         /* +0x14 */
    fx32 anim_speed;                    /* +0x18 */
    u32 flags;                          /* +0x1c */
    VecFx32 pos;                        /* +0x20..+0x2b */
    VecFx32 scale;                      /* +0x2c..+0x37 */
    u16 rot_x;                          /* +0x38 */
    u16 rot_y;                          /* +0x3a */
    u16 rot_z;                          /* +0x3c */
    u16 rot_pad;                        /* +0x3e */
    s32 extra_handles[4];               /* +0x40..+0x4f */
    s32 user_param;                     /* +0x50 */
} CombatFxReqV4;                        /* 84 bytes (21 words) */

typedef struct StageCameraNodeV4 {
    StageV4Vfn *vtable;                 /* +0x00 */
    u32 _pad04[5];                      /* +0x04..+0x17 */
    VecFx32 pos;                        /* +0x18..+0x23 (24) */
    u32 _pad24[23];                     /* +0x24..+0x7f */
    u16 pitch;                          /* +0x80 (128) */
    u16 yaw;                            /* +0x82 (130) */
} StageCameraNodeV4;

typedef struct StageResMgrV4 {
    u32 _pad00[16];                     /* +0x00..+0x3f */
    StageCameraNodeV4 *cameras[9];      /* +0x40..+0x63 */
    s32 active_cam_idx;                 /* +0x64 (100) */
} StageResMgrV4;

typedef struct AuraFxBaseV4 {
    void *vtable;                       /* +0x00 */
    u32 _pad04[11];                     /* +0x04..+0x2f */
    TechEffectModelV4 *model_obj;       /* +0x30 (48) */
    u32 _pad34[7];                      /* +0x34..+0x4f */
    VecFx32 scale;                      /* +0x50..+0x5b (80) */
    VecFx32 pos;                        /* +0x5c..+0x67 (92) */
    u16 rot_x;                          /* +0x68 (104) */
    u16 rot_y;                          /* +0x6a (106) */
    u16 rot_z;                          /* +0x6c (108) */
    u16 _pad6e;                         /* +0x6e */
    MtxFx33 rot_mtx;                    /* +0x70..+0x93 (112) */
    u32 _pad94[5];                      /* +0x94..+0xa7 */
    s32 alpha_val;                      /* +0xa8 (168) */
    s32 model_kind;                     /* +0xac (172) */
    u32 _padb0[8];                      /* +0xb0..+0xcf */
    BattleItemKey4V4 item_key_d0;       /* +0xd0 (208) */
    u32 _padd4[4];                      /* +0xd4..+0xe3 */
    u32 flags;                          /* +0xe4 (228) */
    u32 owner_slot;                     /* +0xe8 (232) */
    u32 _padec[5];                      /* +0xec..+0xff */
} AuraFxBaseV4;                         /* 0x100 (256) bytes */

typedef struct AuraFxDerivedV4 {
    AuraFxBaseV4 base;                  /* +0x000..+0x0ff */
    u32 _pad100;                        /* +0x100 (256) */
    s32 sub_a;                          /* +0x104 (260) */
    s32 sub_b;                          /* +0x108 (264) */
    s32 sub_c;                          /* +0x10c (268) */
    u32 sub_d;                          /* +0x110 (272) */
    u32 sub_e;                          /* +0x114 (276) */
    s32 sub_f;                          /* +0x118 (280) */
} AuraFxDerivedV4;

typedef struct FxSoundNodeV4 {
    AuraFxBaseV4 base;                  /* +0x000..+0x0ff */
    u32 _pad100;                        /* +0x100 */
    s32 state_a;                        /* +0x104 (260) */
    s32 state_b;                        /* +0x108 (264) */
    s32 state_c;                        /* +0x10c (268) */
    u8 col_circle[36];                  /* +0x110..+0x133 (272) */
    u8 col_query_work[8];               /* +0x134..+0x13b (308) */
    fx32 query_scale;                   /* +0x13c (316) */
    u8 hit_proxy[40];                   /* +0x140..+0x167 (320) */
    s32 sound_handle;                   /* +0x168 (360) */
    s32 cb_bound;                       /* +0x16c (364) */
    u16 cb_enabled;                     /* +0x170 (368) */
} FxSoundNodeV4;

typedef struct FxBeamNodeV4 {
    AuraFxBaseV4 base;                  /* +0x000..+0x0ff */
    u32 _pad100;                        /* +0x100 */
    s32 beam_id;                        /* +0x104 (260) */
    VecFx32 beam_vel;                   /* +0x108..+0x113 (264) */
    s32 param_a;                        /* +0x114 (276) */
    s32 param_b;                        /* +0x118 (280) */
    s32 param_c;                        /* +0x11c (284) */
    s16 angle_a;                        /* +0x120 (288) */
    s16 _pad122;                        /* +0x122 */
    s32 param_d;                        /* +0x124 (292) */
    s32 param_e;                        /* +0x128 (296) */
    s16 angle_b;                        /* +0x12c (300) */
    s16 _pad12e;                        /* +0x12e */
    s32 param_f;                        /* +0x130 (304) */
    s32 param_g;                        /* +0x134 (308) */
    u8 motion_work[52];                 /* +0x138..+0x16b (312) */
    s32 active_flag;                    /* +0x16c (364) */
    s32 segment_count;                  /* +0x170 (368) */
    s32 state_x;                        /* +0x174 (372) */
    s32 state_y;                        /* +0x178 (376) */
    s32 state_z;                        /* +0x17c (380) */
} FxBeamNodeV4;

typedef struct FxFollowNodeV4 {
    AuraFxBaseV4 base;                  /* +0x000..+0x0ff */
    u32 _pad100;                        /* +0x100 */
    AuraFxBaseV4 *child_node;           /* +0x104 (260) */
} FxFollowNodeV4;

typedef struct FxColliderNodeV4 {
    AuraFxBaseV4 base;                  /* +0x000..+0x0ff */
    u32 _pad100;                        /* +0x100 */
    s32 state_a;                        /* +0x104 (260) */
    s32 state_b;                        /* +0x108 (264) */
    s32 state_c;                        /* +0x10c (268) */
    s16 rot_a;                          /* +0x110 (272) */
    s16 rot_b;                          /* +0x112 (274) */
    s16 rot_c;                          /* +0x114 (276) */
    s16 scale_w;                        /* +0x116 (278) */
    s32 param_a;                        /* +0x118 (280) */
    s32 param_b;                        /* +0x11c (284) */
    s32 param_c;                        /* +0x120 (288) */
    s32 param_d;                        /* +0x124 (292) */
    s32 param_e;                        /* +0x128 (296) */
    s16 angle_z;                        /* +0x12c (300) */
    s16 _pad12e;                        /* +0x12e */
    s32 center_xz[2];                   /* +0x130..+0x137 (304) */
    u8 col_box[36];                     /* +0x138..+0x15b (312) */
    u8 motion_work[52];                 /* +0x15c..+0x18f (348) */
    s32 col_handle;                     /* +0x190 (400) */
    s32 tail_a;                         /* +0x194 (404) */
    s32 tail_b;                         /* +0x198 (408) */
} FxColliderNodeV4;

typedef struct FxShiftAnchorV4 {
    u32 _pad00[9];                      /* +0x00..+0x23 */
    VecFx32 pos;                        /* +0x24..+0x2f (36) */
} FxShiftAnchorV4;

typedef struct ComboTrailPosV4 {
    StageV4Vfn *vtable;                 /* +0x00 */
    u32 _pad04[8];                      /* +0x04..+0x23 */
    VecFx32 tip_pos;                    /* +0x24..+0x2f (36) */
} ComboTrailPosV4;

typedef struct WeaponActorNodeV4 {
    u32 _pad00[12];                     /* +0x00..+0x2f */
    void *model_obj;                    /* +0x30 (48) */
    u32 _pad34[53];                     /* +0x34..+0x107 */
    BattleItemKey4V4 item_key;          /* +0x108 (264) */
    u32 _pad10c[3];                     /* +0x10c..+0x117 */
    ComboTrailPosV4 *combo_trail;       /* +0x118 (280) */
} WeaponActorNodeV4;

typedef struct WeaponFxHolderV4 {
    s32 state_flag;                     /* +0x00 */
    WeaponActorNodeV4 *owner_actor;     /* +0x04 */
    StageV4VtableObj *slots[2];         /* +0x08..+0x0f */
} WeaponFxHolderV4;

typedef struct BattleActorObjV4 {
    u32 _pad00[8];                      /* +0x00..+0x1f */
    u8 tech_stats[0x14];                /* +0x20..+0x33 */
    u32 payload_word;                   /* +0x34 */
    u32 _pad38[11];                     /* +0x38..+0x63 */
    u8 status_timers[4];                /* +0x64 (100) */
} BattleActorObjV4;

typedef struct BattleStatusRecV4 {
    u8 status_type;                     /* +0x00 */
    u8 status_level;                    /* +0x01 */
    u8 _pad02[2];                       /* +0x02..+0x03 */
    s32 amount;                         /* +0x04 */
    u32 rest[4];                        /* +0x08..+0x17 */
} BattleStatusRecV4;

typedef struct BattleTechRangeSubV4 {
    u8 bytes[6];                        /* 6 bytes */
} BattleTechRangeSubV4;

typedef struct BattleTechRangeRecV4 {
    u8 head[6];                         /* +0x00..+0x05 */
    BattleTechRangeSubV4 sub;           /* +0x06..+0x0b */
    u8 tail[2];                         /* +0x0c..+0x0d */
} BattleTechRangeRecV4;                 /* 14 bytes */

typedef struct MagEffectCallbackHostV4 {
    u32 _pad00[75];                     /* +0x00..+0x12b */
    void *on_hit_cb;                    /* +0x12c */
    void *on_hit_arg;                   /* +0x130 */
    void *on_end_cb;                    /* +0x134 */
    void *on_end_arg;                   /* +0x138 */
    u32 _pad13c[15];                    /* +0x13c..+0x177 */
    u32 param_a;                        /* +0x178 */
    u32 param_b;                        /* +0x17c */
    u32 param_c;                        /* +0x180 */
    u32 param_d;                        /* +0x184 */
    u32 target_payload;                 /* +0x188 */
} MagEffectCallbackHostV4;

/* =========================================================================
 * Exact Global Symbol Bridges (preserve exact ROM relocation symbols)
 * ========================================================================= */
#define g_StageColliderHostVtableV4     DAT_020f6bfc
#define g_StageZoneCtrlVtableV4         DAT_020f6c34
#define g_StageStateBaseVtableV4        DAT_020f6fb0
#define g_StageStateDerivedVtableV4     DAT_020f6fcc
#define g_StageStateHostVtableV4        DAT_020f6fe8
#define g_ResAnimSlotVtableV4           DAT_020f700c
#define g_PlayerNpcScaleTableV4         data_020f7028
#define g_PlayerPcScaleTableV4          data_020f703c
#define g_PlayerBaseVtableAV4           DAT_020f7088
#define g_PlayerBaseVtableBV4           DAT_020f70a4
#define g_PlayerProfileVtableV4         DAT_020fc770
#define g_StageEventZeroVecV4           DAT_020fc958
#define g_Model3DVtableV4               DAT_020f8e08
#define g_FxSoundNodeVtableV4           DAT_020f8fd4
#define g_FxColliderNodeVtableV4        DAT_020f9034
#define g_FxBeamNodeVtableV4            DAT_020f9114
#define g_StageEmoteIdTableV4           data_020ed034
#define g_PlayerVoiceCueTableAV4        D_020ed204
#define g_PlayerVoiceCueTableBV4        D_020ed28c
#define g_PlayerVoiceBankTableV4        D_020ed314
#define g_StageSceneResetDataV4         DAT_020ed3bc
#define g_StageObjBindTableV4           D_020ec3c4
#define g_StageObjPredTableV4           D_020ecff4
#define g_PlayerHitCbThumbV4            DAT_020ac409
#define g_StageEventSlotCtorThumbV4     DAT_02040b45
#define g_WeaponArchiveCloseCbThumbV4   DAT_020464a1
#define g_FxSoundPreDrawCbThumbV4       DAT_02049fe9
#define g_FxSimplePreDrawCbThumbV4      DAT_0204a47d
#define g_MagEffectOnHitCbThumbV4       DAT_0204ff49
#define g_MagEffectOnEndCbThumbV4       DAT_0204ff79
#define g_StageLandPathFmtV4            DAT_020f8bb0
#define g_StageLandPathRootV4           DAT_020f8bc0
#define g_StageLandPathSubV4            DAT_020f8bc8
#define g_StageLandPathExtV4            DAT_020f8bd0
#define g_StageScriptMgrV4              DAT_02108c58
#define g_StageAreaMgrV4                DAT_02108c64
#define g_ResMgrV4                      DAT_02108c84
#define g_SceneColMgrV4                 DAT_02108cf0
#define g_PartyActorMgrV4               DAT_02108cf4
#define g_PartyActorMgrSlotV4           data_02108cf4
#define g_ActivePlayerV4                DAT_02108d04
#define g_PlayerManagerV4               DAT_02108d08
#define g_StageSubMgrV4                 DAT_02108d5c
#define g_GroundZoneMgrV4               DAT_02108d64
#define g_StageEventMgrGlobalV4         DAT_02108d68
#define g_WeaponArchiveBankV4           DAT_02108d6c
#define g_StageAreaResolverV4           DAT_0210e240
#define g_GameLinkConfigV4              DAT_0211a51c
#define g_CatalogDialogBanksV4          DAT_0211a640

extern u8 DAT_020f6bfc[];
extern u8 DAT_020f6c34[];
extern u8 DAT_020f6fb0[];
extern u8 DAT_020f6fcc[];
extern u8 DAT_020f6fe8[];
extern u8 DAT_020f700c[];
extern u32 data_020f7028[];
extern u32 data_020f703c[];
extern u8 DAT_020f7088[];
extern u8 DAT_020f70a4[];
extern u8 DAT_020fc770[];
extern u8 DAT_020fc958[];
extern u8 DAT_020f8e08[];
extern u8 DAT_020f8fd4[];
extern u8 DAT_020f9034[];
extern u8 DAT_020f9114[];
extern u32 data_020ed034[];
extern u32 D_020ed204[];
extern u32 D_020ed28c[];
extern u32 D_020ed314[];
extern u8 DAT_020ed3bc[];
extern StageV4SlotBindFn D_020ec3c4[];
extern StageV4SlotPredFn D_020ecff4[];
extern u8 DAT_020ac409[];
extern u8 DAT_02040b45[];
extern u8 DAT_020464a1[];
extern u8 DAT_02049fe9[];
extern u8 DAT_0204a47d[];
extern u8 DAT_0204ff49[];
extern u8 DAT_0204ff79[];
extern const char DAT_020f8bb0[];
extern const char DAT_020f8bc0[];
extern const char DAT_020f8bc8[];
extern const char DAT_020f8bd0[];
extern void *DAT_02108c58;
extern void *DAT_02108c64;
extern void *DAT_02108c84;
extern SceneCollisionMgrV4 *DAT_02108cf0;
extern void *DAT_02108cf4;
extern void *data_02108cf4[];
extern void *DAT_02108d04;
extern void *DAT_02108d08;
extern void *DAT_02108d5c;
extern void *DAT_02108d64;
extern void *DAT_02108d68;
extern WeaponArchiveBankV4 DAT_02108d6c;
extern void *DAT_0210e240;
extern u8 DAT_0211a51c[];
extern u8 DAT_0211a640[];

/* =========================================================================
 * External Callee Bridges & Prototypes
 * ========================================================================= */
#define crt_abs_v4                      FUN_02000ec4
#define FixedMath_DivV4                 FUN_0200a3a0
#define crt_new_array_v4                FUN_0200c2dc
#define ResAnim_ResolveDataV4           FUN_0201d7b4
#define StageObjBase_GetLandEntryV4     FUN_02030560
#define NetMeshList_DtorV4              FUN_02030aec
#define StageColliderHost_BaseDtorV4    FUN_02030d94
#define StageScriptMgr_PauseV4          FUN_02030f50
#define QuestManager_GetInstanceV4      FUN_02031a74
#define QuestManager_GetProgressV4      FUN_02031c74
#define AreaManager_ClearMapLayoutV4    FUN_02032960
#define AreaMgr_GetAreaKeyV4            FUN_02032dfc
#define StageCmd_Init1ArgV4             FUN_020331d4
#define StageCmdQueue_PushV4            FUN_02033338
#define StageMgr_ResumeGlobalV4         FUN_020334dc
#define StageDispatch_InvokeByIdV4      FUN_02033580
#define StageNodeList_AppendV4          FUN_02033a4c
#define ResModelSlot_UpdateChildV4      FUN_02033b7c
#define ResMgr_CreateModelBV4           FUN_02033d60
#define ResMgr_DestroyModelV4           FUN_02033db0
#define ResMgr_AttachAnimByHandleV4     FUN_02033dec
#define ResMgr_AttachAnimTypeBV4        FUN_02033e74
#define StageFog_ApplyHardwareRegsV4    FUN_02034478
#define StageScene_BindSlotDataV4       FUN_02034528
#define StageCamera_SetParamV4          FUN_02034534
#define VecFx32_AssignV4                FUN_02034680
#define StageBanner_DtorWrapperV4       FUN_02034714
#define ColliderMgr_CtorV4              FUN_02035028
#define PartyActorMgr_GetSlotV4         FUN_020352a4
#define PartyActorMgr_ResolveObjV4      FUN_020352c0
#define FieldRand_ModV4                 FUN_02035b60
#define VecFx32_SubV4                   FUN_02036348
#define VecFx32_NormalizeSafeV4         FUN_02036368
#define StageFootstep_GetPosV4          FUN_02036730
#define StageActor_PlayEmoteV4          FUN_020369c8
#define LandModelHolder_CtorV4          FUN_02037a10
#define PlayerActor_TeleportVecV4       FUN_02037ff0
#define PlayerBase_SetPosV4             FUN_0203807c
#define PlayerBase_ReleaseModelV4       FUN_02038154
#define PlayerBase_ReleaseResHandlesV4  FUN_0203819c
#define PlayerBase_GetPAAnimEntryV4     FUN_020384a4
#define PlayerActor_SetHitCallbackV4    FUN_02039038
#define PlayerActor_IsInAnimLoadV4      FUN_020390f4
#define BattleItemEntry_CopyV4          FUN_02039534
#define BattleItemEntry_ClearV4         FUN_0203955c
#define PlayerActor_SpawnStepFxV4       FUN_0203aa58
#define PlayerActor_TriggerStepSfxV4    FUN_0203b298
#define PlayerActor_MapKindToIndexV4    FUN_0203c2c8
#define PlayerActor_HasAnchorV4         FUN_0203d34c
#define PlayerActor_ResetComboStateV4   FUN_0203df7c
#define PlayerStats_CopyBlockV4         FUN_0203e31c
#define PlayerActor_SyncHpPacketV4      FUN_0203e43c
#define PlayerAppearance_IsNPCV4        FUN_0203eb00
#define PlayerManager_GetPAEntryV4      FUN_0203efb4
#define EnemyResourceCache_CtorV4       FUN_0203f8d8
#define EnemyResourceCache_GetResIdV4   FUN_0203ffa8
#define StageTrackCtrl_DtorV4           FUN_020403cc
#define StageTrackState_ResetV4         FUN_02040b30
#define StageEventSlot_StepAV4          FUN_02040e5c
#define StageEventSlot_StepBV4          FUN_0204123c
#define CombatFxReq_InitV4              FUN_02041510
#define SceneLandManager_StubBV4        FUN_02041570
#define SceneLandManager_FormatFloorV4  FUN_02041a50
#define Model3D_CtorExV4                FUN_02041d80
#define Model3D_AttachAnimV4            FUN_020422fc
#define Model3D_DetachAllAnimsV4        FUN_02042388
#define Model3D_GetAnimFrameV4          FUN_0204243c
#define Model3D_GetAnimLengthV4         FUN_020424b4
#define Model3D_SetAnimSpeedV4          FUN_020424fc
#define StageEventMgr_PauseV4           FUN_02042858
#define ColliderBox_DtorV4              FUN_02044864
#define ColliderTrigger_DtorV4          FUN_02044920
#define AttachedModel3D_CtorV4          FUN_02044d98
#define EffectIdDB_GetMetaV4            FUN_0204570c
#define ItemModelPool_InvalidateV4      FUN_020458ac
#define WeaponModelPool_InvalidateV4    FUN_02045aac
#define TechReq_InitFromSrcV4           FUN_02046d00
#define TechEffect_DispatchV4           FUN_02046d94
#define ActorFx_ReleaseSlotV4           FUN_020472bc
#define TechEffectBase_CtorV4           FUN_0204734c
#define FxNodeSubA_CreateV4             FUN_020474cc
#define AuraFx_IsStateFinishedV4        FUN_0204770c
#define TechHitProxy_BindColliderV4     FUN_02047798
#define FxSoundNode_BaseUpdateV4        FUN_02047958
#define AuraFxSlotSet_CreateV4          FUN_02048304
#define TechSpawnObj_CreateFromSrcV4    FUN_02048f5c
#define TechSpawnObj_SetVisibleV4       FUN_02049138
#define TechSpawnObj_ResetV4            FUN_02049228
#define AuraFxMgr_GetInstanceV4         FUN_0204a580
#define FxHeading_GetTargetsV4          FUN_0204a9bc
#define AuraFxNode_BaseTickV4           FUN_0204b5cc
#define Effect_UpdateRotMtxV4           FUN_0204bf88
#define WeaponFxHolder_UpdateV4         FUN_0204d83c
#define WeaponFxHolder_ApplyEquipV4     FUN_0204d870
#define BattleItemKey_HasSubCatV4       FUN_0204dbc4
#define BattleParty_ApplyRangeBuffV4    FUN_0204e2c0
#define BattleParty_IsInRangeV4         FUN_0204e738
#define UiConsumable_TryConsumeV4       FUN_0204ea84
#define MagMgr_GetInstanceV4            FUN_0204f3b8
#define MagMgr_ReleaseRenderV4          FUN_0204f458
#define MagHolder_CreateV4              FUN_0204fa34
#define EventTimer_ScheduleV4           FUN_02050018
#define StageObjectMgr_GetHandlesV4     FUN_020508ec
#define BattleKnockback_CopyEntryV4     FUN_0205256c
#define BattleKnockback_HasEntryV4      FUN_020525b8
#define FX_AcosIdxV4                    FUN_0205cc08
#define GxRender_BeginLayerV4           FUN_0205e6b0
#define GxRender_SetupProjectionV4      FUN_0205e7dc
#define AreaKey_FormatRoomNameV4        FUN_0206d2e4
#define AreaKey_IsSpecialRoomV4         FUN_0206d47c
#define SceneRenderObj_CreateExV4       FUN_0206e40c
#define SceneRenderObj_BaseDtorV4       FUN_0206e5bc
#define SceneRenderObj_SetPreDrawCbV4   FUN_0206e728
#define SceneRenderObj_SetPreDrawArgV4  FUN_0206e738
#define PlayerAction_EnterSpecialV4     FUN_0206ea9c
#define QuestSceneFlow_GetInstanceV4    FUN_02072af0
#define QuestSceneFlow_RequestStateV4   FUN_02072c20
#define PartyActor_GetPoseAV4           FUN_02076fb0
#define QuestTracker_GetInstanceV4      FUN_02077930
#define QuestTracker_SetBankSlotV4      FUN_02077c78
#define PartyActor_IsValidIdV4          FUN_020781b0
#define StatusTimers_ExportStateV4      FUN_0207f934
#define StatusTimers_ImportStateV4      FUN_0207f960
#define CombatItemDB_GetWeaponGrindV4   FUN_02084568
#define TechParam_LookupRecordV4        FUN_02084778
#define GameConfig_IsLocalHostV4        FUN_02084ce8
#define PartyMgr_GetActiveAreaIdV4      FUN_0208546c
#define PartyMgr_GetMemberActorV4       FUN_0208555c
#define PartyMgr_GetSlotByPlayerIdV4    FUN_02085880
#define PartyMgr_GetMemberPosV4         FUN_020866b4
#define PartyMgr_GetMemberYawV4         FUN_02086868
#define SaveMgr_GetInstanceV4           FUN_02086e3c
#define SaveMgr_GetActiveSaveV4         FUN_020870c4
#define CombatHit_SubmitV4              FUN_0208d7e4
#define NetSync_SendCompactStateV4      FUN_0208de20
#define NetSync_SendPlayerTurnV4        FUN_0208de5c
#define NetAreaMesh_DtorV4              FUN_0208dee4
#define NetWallMesh_DtorV4              FUN_0208e2e8
#define PartyScore_ClearV4              FUN_0208e668
#define PartyScore_AddV4                FUN_0208e684
#define SubHud_GetGlobalContextV4       FUN_02090c20
#define SubHud_CalcSpatialAudioV4       FUN_02090f74
#define QuestArea_CheckGateV4           FUN_02093ff4
#define QuestProgress_GetNodeCountV4    FUN_02094270
#define PartyActor_GetPoseBV4           FUN_0209a4b4
#define StagePortalCtrl_DtorV4          FUN_0209c4a4
#define TextTableMgr_ReleaseAllV4       FUN_0209e000
#define CatalogDialog_UnloadBanksV4     FUN_020a0bbc
#define PlayerEquip_GetTierV4           FUN_020a8bb0
#define WeaponEquip_MatchesSlotV4       FUN_020a8c38
#define PlayerMagHud_UpdateSlotV4       FUN_020a8e54
#define ActorPanel_GetSlotV4            FUN_020ac3b4
#define ActorPanel_QueryActiveSlot3V4   FUN_020ac3cc
#define CharStat_GetTechLevelV4         FUN_020b7030
#define CharStat_LearnTechV4            FUN_020b707c
#define CharStat_RecalcTotalsV4         FUN_020b72f8
#define TaskMgrBase_DtorV4              FUN_020b9e28
#define File_LoadAlignedV4              FUN_020ba374
#define Rel_ResolveTableV4              FUN_020ba440
#define psz_free_secondary_v4           FUN_020ba940
#define Math_RotateVecYV4               FUN_020bbfbc
#define ColTable_GetInstanceV4          FUN_020be450
#define ColTable_GetShapeGeomV4         FUN_020be5c0
#define ColCircle_InitV4                FUN_020bf680
#define ColBox_InitV4                   FUN_020bf6e0
#define ColShape_ComputeAabbV4          FUN_020bf73c
#define Col2DQueryWork_ResetV4          FUN_020c0488
#define StageAudio_PlayCueV4            FUN_020c193c
#define StageAudio_PlaySfxV4            FUN_020c1d7c
#define PSZ_Str16_CopyV4                FUN_020c4450
#define ProfileTail_ClearV4             FUN_020c4560
#define StageLightEnv_UpdateV4          FUN_020c6948

extern void FUN_0205aaa4(const void *src, MtxFx43 *dst);
extern void FUN_0205b16c(MtxFx43 *mtx);
extern s32 FUN_02000ec4(s32 x);
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void *FUN_0200c2dc(u32 count, u32 elem_size, u32 flags, void *ctor_fn, void *dtor_fn);
extern void *FUN_0201d7b4(void *archive, u32 sub_idx);
extern StageObjCmdSeqV4 *FUN_02030560(void *obj);
extern void FUN_02030aec(void *mesh_list);
extern void FUN_02030d94(void *host);
extern void FUN_02030f50(void *mgr);
extern void *FUN_02031a74(void);
extern void *FUN_02031c74(void *mgr);
extern void FUN_02032960(void *mgr);
extern void FUN_02032dfc(void *out_key, void *area_mgr);
extern void FUN_020331d4(void *pkt, u32 cmd_id);
extern s32 FUN_02033338(void *queue, void *pkt);
extern void FUN_020334dc(void);
extern void FUN_02033580(u32 target_id);
extern void FUN_02033a4c(void *host, void *node);
extern void FUN_02033b7c(void *slot);
extern StageBannerModelV4 *FUN_02033d60(void *res_mgr, u32 model_id, s32 kind, u32 opt);
extern void FUN_02033db0(void *res_mgr, void *model_obj);
extern void FUN_02033dec(void *res_mgr, void *model_obj, u32 anim_id);
extern void FUN_02033e74(void *res_mgr, void *model_obj, u32 anim_id);
extern void FUN_02034478(void *layer, s32 enable);
extern void FUN_02034528(void *res_mgr, s32 slot, void *data, s32 opt);
extern void FUN_02034534(void *res_mgr, s32 a, s32 b);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern void FUN_02034714(void *banner);
extern void *FUN_02035028(void *mgr);
extern void *FUN_020352a4(void *mgr, u32 id);
extern void *FUN_020352c0(void *slot);
extern u32 FUN_02035b60(u32 limit);
extern void FUN_02036348(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern void FUN_02036368(VecFx32 *vec);
extern s32 FUN_02036730(void *host, VecFx32 *out_pos);
extern void FUN_020369c8(void *actor, s32 channel, u32 emote_id, s32 param);
extern void *FUN_02037a10(void *holder);
extern void FUN_02037ff0(void *actor, void *pos);
extern void FUN_0203807c(void *model, fx32 x, fx32 y, fx32 z);
extern void FUN_02038154(void *actor);
extern void FUN_0203819c(void *actor);
extern PlayerPAAnimEntryV4 *FUN_020384a4(void *actor, u32 pa_id);
extern void FUN_02039038(void *actor, u32 slot_idx, void *cb_addr);
extern s32 FUN_020390f4(void *actor);
extern void FUN_02039534(void *dst, const void *src);
extern void FUN_0203955c(void *entry);
extern void FUN_0203aa58(void *actor, s32 kind, VecFx32 *pos);
extern void FUN_0203b298(void *actor, u32 arg);
extern s32 FUN_0203c2c8(void *actor, s32 selector);
extern s32 FUN_0203d34c(void *actor);
extern void FUN_0203df7c(void *actor);
extern void FUN_0203e31c(void *dst, const void *src);
extern void FUN_0203e43c(void *actor);
extern s32 FUN_0203eb00(void *actor);
extern u32 FUN_0203efb4(void *mgr, u32 slot_idx, u32 query_id);
extern void *FUN_0203f8d8(void *cache);
extern u32 FUN_0203ffa8(void *cache, s32 species, s32 slot, s32 subindex);
extern void FUN_020403cc(void *ctrl);
extern void FUN_02040b30(void *track_state);
extern void FUN_02040e5c(void *mgr, void *seq, void *slot);
extern void FUN_0204123c(void *mgr, void *seq, void *slot);
extern void FUN_02041510(void *req);
extern void FUN_02041570(void *mgr);
extern void FUN_02041a50(char *out_locale);
extern void *FUN_02041d80(void *obj, void *res, void *data, u32 group, u32 id, s32 mode);
extern void FUN_020422fc(void *model, s32 index, void *resource);
extern void FUN_02042388(void *model);
extern s32 FUN_0204243c(void *model, s32 slot);
extern s32 FUN_020424b4(void *model, s32 slot);
extern void FUN_020424fc(void *model, s32 slot, s32 speed);
extern void FUN_02042858(void *mgr);
extern void FUN_02044864(void *box);
extern void FUN_02044920(void *trigger);
extern void *FUN_02044d98(void *obj, void *res, void *data, u32 group, u32 id, s32 mode);
extern void FUN_0204570c(TechEffectMetaV4 *out_meta, s32 effect_id);
extern void FUN_020458ac(s32 id, BattleItemKey4V4 *key);
extern void FUN_02045aac(s32 id, BattleItemKey4V4 *key);
extern void FUN_02046d00(TechSpawnReqV4 *dst, const TechSpawnReqV4 *src);
extern s32 FUN_02046d94(TechSpawnReqV4 *req, s32 a, s32 b);
extern void FUN_020472bc(void *fx);
extern void FUN_0204734c(void *node);
extern void *FUN_020474cc(CombatFxReqV4 *req);
extern s32 FUN_0204770c(void *node);
extern void FUN_02047798(void *proxy, void *col);
extern s32 FUN_02047958(void *node);
extern void *FUN_02048304(TechSpawnReqV4 *req, s32 a, s32 b);
extern void *FUN_02048f5c(TechSpawnReqV4 *req);
extern void FUN_02049138(void *fx, s32 visible);
extern void FUN_02049228(void *fx);
extern void *FUN_0204a580(void);
extern void FUN_0204a9bc(void *mgr, s16 *out_x, s16 *out_z);
extern s32 FUN_0204b5cc(void *node);
extern void FUN_0204bf88(void *node);
extern void FUN_0204d83c(void *holder);
extern void FUN_0204d870(void *holder, void *item_entry);
extern s32 FUN_0204dbc4(const void *key, s32 sub_cat);
extern void FUN_0204e2c0(s32 actor_id, s32 party_slot, s32 tech_id);
extern s32 FUN_0204e738(s32 actor_id, s32 party_slot, u32 range_fx);
extern s32 FUN_0204ea84(void *item_rec, s32 count);
extern void *FUN_0204f3b8(void);
extern void FUN_0204f458(void *mgr, void *render);
extern void *FUN_0204fa34(s32 actor_id, const void *key);
extern void FUN_02050018(s32 kind, void *cb_addr, void *arg, s32 delay);
extern u16 *FUN_020508ec(void *table, void *key);
extern s32 FUN_0205256c(void *slot, u32 idx, VecFx32 *out_vec);
extern s32 FUN_020525b8(void *slot, u32 idx, void *out_rec);
extern u32 FUN_0205cc08(s32 cos_val);
extern void FUN_0205e6b0(void);
extern void FUN_0205e7dc(void);
extern s32 FUN_0206d2e4(const s32 *area_key, char *out_name);
extern s32 FUN_0206d47c(const void *area_key);
extern void *FUN_0206e40c(void *obj, void *res, void *data, u32 id, void *c, void *a, void *b);
extern void FUN_0206e5bc(void *obj);
extern void FUN_0206e728(void *model, void *cb_addr);
extern void FUN_0206e738(void *model, void *cb_arg);
extern void FUN_0206ea9c(void *actor, u32 a, u32 b);
extern QuestSceneFlowV4 *FUN_02072af0(void);
extern void FUN_02072c20(QuestSceneFlowV4 *flow, s32 a, s32 b);
extern StageV4PoseVtableObj *FUN_02076fb0(void *slot);
extern void *FUN_02077930(void);
extern void FUN_02077c78(void *tracker, s32 bank_id, s32 slot_idx);
extern s32 FUN_020781b0(u32 id);
extern void FUN_0207f934(void *timers, BattleStatusRecV4 *out_rec);
extern void FUN_0207f960(void *timers, BattleStatusRecV4 *rec);
extern WeaponGrindRecV4 *FUN_02084568(const void *item_key);
extern const BattleTechRangeRecV4 *FUN_02084778(s32 group_id, s32 tech_id);
extern s32 FUN_02084ce8(void *cfg);
extern u32 FUN_0208546c(void);
extern BattleActorObjV4 *FUN_0208555c(s32 actor_id);
extern s32 FUN_02085880(u32 player_id);
extern s32 FUN_020866b4(s32 actor_id, VecFx32 *out_pos);
extern s32 FUN_02086868(u32 actor_id, u16 *out_angles);
extern void *FUN_02086e3c(void);
extern PlayerSaveDataV4 *FUN_020870c4(void *save_mgr);
extern void FUN_0208d7e4(void *net_ctx, u32 actor_id, s32 amount, s32 a, s32 b);
extern void FUN_0208de20(void *net_ctx, u32 actor_id, u32 tech_idx, u32 level);
extern void FUN_0208de5c(void *net_ctx, u32 actor_id, void *pos, u32 yaw);
extern void FUN_0208dee4(void *mesh);
extern void FUN_0208e2e8(void *mesh);
extern void FUN_0208e668(void *bucket);
extern void FUN_0208e684(void *bucket, u32 val, s32 idx);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_pair, void *hud_ctx, const void *world_pos, s32 flag);
extern s32 FUN_02093ff4(s32 gate_type, s32 node_id);
extern s32 FUN_02094270(void *progress);
extern StageV4PoseVtableObj *FUN_0209a4b4(void *slot);
extern void FUN_0209c4a4(void *portal_ctrl);
extern void FUN_0209e000(void);
extern void FUN_020a0bbc(void *banks);
extern s32 FUN_020a8bb0(const void *item_buf);
extern s32 FUN_020a8c38(const void *item_buf, s32 slot_arg);
extern void FUN_020a8e54(s32 event_id);
extern ActorPanelSlotV4 *FUN_020ac3b4(void *panel, void *arg);
extern ActorPanelSlotV4 *FUN_020ac3cc(void *arg);
extern s32 FUN_020b7030(void *stat_sub, s32 category);
extern s32 FUN_020b707c(void *stat_sub, PlayerItemRecord16V4 *rec);
extern void FUN_020b72f8(void *stat_sub);
extern void FUN_020b9e28(void *task_base);
extern void *FUN_020ba374(const char *path, s32 *out_size, s32 align);
extern void *FUN_020ba440(void *raw_buf);
extern void FUN_020ba940(void *ptr);
extern void FUN_020bbfbc(VecFx32 *vec, u32 angle);
extern void *FUN_020be450(void);
extern void *FUN_020be5c0(void *col_tbl, s32 shape_id, s32 mode);
extern void FUN_020bf680(void *circle, const fx32 *center_xz, s32 radius);
extern void FUN_020bf6e0(void *box, const s32 *center_xz, s32 a, s32 b, s32 c);
extern void FUN_020bf73c(void *geom, u32 *out_aabb);
extern void FUN_020c0488(void *work);
extern void FUN_020c193c(u32 bank_id, u32 cue_id, s32 vol, s32 pan, s32 prio);
extern void FUN_020c1d7c(u32 bank_id, u32 cue_id, s32 vol, s32 pan, s32 prio);
extern void *FUN_020c4450(void *dst, const void *src);
extern void FUN_020c4560(void *buf);
extern void FUN_020c6948(void *light_env);

/* =========================================================================
 * Batch 12A Function Bridges (120 functions)
 * ========================================================================= */
/* Subsystem 1: Stage Zones, Scene Renderers, Cameras & Resource Slots (43) */
#define StageColliderHost_Dtor          FUN_020302f8
#define StageColliderHost_Delete        FUN_02030358
#define StageTriggerPred_Eval           FUN_02030700
#define StageZoneCtrl_Dtor              FUN_02030e98
#define StageZoneCtrl_Delete            FUN_02030ed0
#define StageZoneCtrl_ReleaseAll        FUN_02030fa0
#define StageSession_TeardownSubsystems FUN_02031704
#define StageArea_CheckQuestGate        FUN_0203306c
#define StageCmdQueue_EnqueueSyncRoom   FUN_02033448
#define PartyActor_TriggerPoseAction    FUN_0203354c
#define PartyActor_QueryPosePosition    FUN_02033594
#define ResModelSlot_AllocAttachedModel FUN_02033a60
#define ResModelSlot_AllocSceneRenderEx FUN_02033abc
#define ResModelSlot_AllocModel3D       FUN_02033afc
#define StageRenderLayer_DrawRecursive  FUN_020343b4
#define StageLightCtrl_UpdateRecursive  FUN_02034410
#define StageCamera_RecomputeUpBasis    FUN_0203454c
#define StageBanner_CreatePairModels    FUN_02034720
#define StageObj_FindFirstActiveCmd     FUN_02034a00
#define StageObj_DispatchBindCmds       FUN_02034a40
#define SceneColMgr_Ctor                FUN_02034ba8
#define StageActorTable_BindSlotAnim    FUN_02035880
#define StageEmote_DispatchFromCmd      FUN_020362b0
#define StageAimMover_OrientToTarget    FUN_020362ec
#define TechSpawnReq_ResetDefaults      FUN_0203666c
#define StageFootstep_EmitEffect        FUN_020366e4
#define PartyActor_GetForwardVector     FUN_020370ec
#define StageAudio_PlayCueAtPos         FUN_02037214
#define StageAudio_PlaySfxAtPos         FUN_02037254
#define VecFx32_MagSqrRounded           FUN_02037390
#define StageColHitSet_FindFirstAabb    FUN_02037668
#define StageStateHost_CtorA            FUN_02037760
#define StageStateHost_CtorB            FUN_0203779c
#define StageStateChild_Ctor            FUN_020377d8
#define StageStateHost_DtorA            FUN_020377f0
#define StageStateHost_Delete           FUN_02037820
#define StageStateHost_DtorB            FUN_02037848
#define StageStateCtrl_BindOwner        FUN_0203786c
#define StageStateHost_ClearActiveState FUN_020378a4
#define StageStateHost_AddNegativeScore FUN_02037930
#define ResAnimSlot_Acquire             FUN_02037974
#define ResAnimSlot_ReleaseRef          FUN_020379b4
#define ResAnimSlot_Ctor                FUN_020379dc

/* Subsystem 2: Player Actor Appearance, Animations, HP/PP & Net Sync (34) */
#define PlayerAppearance_GetModelScale  FUN_02038464
#define PlayerActor_QueryPAAttribute    FUN_020384c4
#define PlayerActor_PlayTableAnim       FUN_020386b4
#define PlayerActor_HasActiveAnimFrame  FUN_02038790
#define PlayerProfileObj_CopyInit       FUN_02038a0c
#define PlayerProfileData_ResetDefaults FUN_02038a84
#define PlayerActorBase_DtorA           FUN_02038d78
#define PlayerActorBase_Delete          FUN_02038db8
#define PlayerActorBase_DtorB           FUN_02038e00
#define CombatItem_IsSubCategory        FUN_0203a1a8
#define CombatItem_IsCategory           FUN_0203a820
#define PlayerActor_ReleaseMagRender    FUN_0203a834
#define PlayerActor_InitCombatParams    FUN_0203a9e0
#define PlayerActor_PlayVoiceCue        FUN_0203aaf0
#define PlayerActor_StepFootstepSfx     FUN_0203afe8
#define PlayerActor_StepFootstepFx      FUN_0203b06c
#define PlayerActor_SpawnEffectAtPos    FUN_0203b8a0
#define PlayerActor_HasValidEquipTier   FUN_0203beb4
#define ActivePlayer_DestroyGlobal      FUN_0203c2a8
#define PlayerActor_GetMappedTechLevel  FUN_0203c338
#define PlayerActor_AdjustHp            FUN_0203c34c
#define PlayerActor_AdjustPp            FUN_0203c38c
#define PlayerActor_CopyAnchorVec       FUN_0203cfb4
#define PlayerActor_UseTechDisk         FUN_0203d060
#define PlayerActor_HandleReviveAction  FUN_0203d200
#define PlayerActor_HasValidLockTarget  FUN_0203d2a4
#define ActorPanel_GetKnockbackPos      FUN_0203d4e8
#define ActorPanel_TriggerActiveTarget  FUN_0203d53c
#define PlayerActor_EnterSpecialAction  FUN_0203da18
#define PlayerActor_SyncShadowFx        FUN_0203e038
#define PlayerActor_RecalcStatsAndClamp FUN_0203e2b0
#define PlayerActor_ResetComboAndQuest  FUN_0203e3c4
#define PlayerActor_TeleportAndSync     FUN_0203e4a0
#define StageScene_ResetActivePlayer    FUN_0203e504

/* Subsystem 3: Stage Event Tracks, Model3D Lifecycle & Weapon Archive (13) */
#define StageSubMgr_CreateGlobal        FUN_0203f878
#define StageLandLoader_LoadFloorTable  FUN_020402a4
#define StageEventMgr_AllocSlots        FUN_02040a6c
#define StageEventSlot_Reset            FUN_02040ac4
#define StageEventMgr_UpdateSlots       FUN_02040e10
#define Model3D_DtorA                   FUN_02041e60
#define Model3D_Delete                  FUN_02041e98
#define Model3D_DtorB                   FUN_02041ed4
#define CombatDamageCtx_ResetDefaults   FUN_02043680
#define CombatHitCtx_ResetDefaults      FUN_02043780
#define WeaponArchive_ReleaseRef        FUN_02046474
#define CompactTable_GetEntry           FUN_020465a8
#define Weapon_ExtractModelSelector     FUN_02046660

/* Subsystem 4: Aura/Tech Effect Nodes, Weapon FX Holders & Battle FX (30) */
#define CombatFx_CreateFromKey          FUN_02046bf8
#define TechEffect_CreateFromRequest    FUN_02046ca4
#define TechSpawnReq_ApplyMetaDefaults  FUN_020472cc
#define AuraFxBase_UpdateBillboard      FUN_02047440
#define FxSoundNode_Ctor                FUN_0204772c
#define FxDescendNode_Update            FUN_020482ac
#define AuraFxSlotSet_VirtualDelete     FUN_02048330
#define FxLayerNode_InitScaleAndAngle   FUN_020487d8
#define FxBeamNode_Ctor                 FUN_020488a4
#define FxFollowNode_Update             FUN_02048efc
#define FxColliderNode_Ctor             FUN_0204960c
#define GxFifo_WriteScaleCmd            FUN_02049ef0
#define FxSoundNode_UpdatePreDraw       FUN_02049f9c
#define FxCameraOffsetNode_Update       FUN_0204a34c
#define FxSimpleNode_UpdatePreDraw      FUN_0204a438
#define FxShiftAnchor_ComputeWorldPos   FUN_0204a8fc
#define AuraFxNode_VirtualDestroy       FUN_0204adbc
#define AuraFxBase_ReleaseModel         FUN_0204bf3c
#define WeaponActor_QueryModelSelector  FUN_0204c1d8
#define WeaponActor_ClearSlicerTrail    FUN_0204c594
#define WeaponActor_GetSlicerTrailPos   FUN_0204c624
#define ComboTrail_VirtualDelete        FUN_0204cdf4
#define WeaponFxHolder_RefreshEquip     FUN_0204d784
#define CombatFxReq_ResetBasic          FUN_0204da50
#define BattleActor_GetTechCategoryLvl  FUN_0204dd54
#define BattleActor_ApplyStatusEffect   FUN_0204e254
#define BattleParty_ApplyAreaTechBuff   FUN_0204e3a8
#define MagMgr_RefreshAndCreateHolder   FUN_0204f400
#define MagEffectHost_BindCallbacks     FUN_0204ff00
#define MagEffectHost_CaptureTargetWord FUN_0204ff48

/* In-batch prototypes needed by callers within Batch 12A */
extern void FUN_02030fa0(StageZoneCtrlV4 *ctrl);
extern TechSpawnReqV4 *FUN_0203666c(TechSpawnReqV4 *req);
extern StageStateChildV4 *FUN_020377d8(StageStateChildV4 *child);
extern s32 FUN_0203a1a8(const u8 *item, s32 subtype);
extern s32 FUN_0203a820(const u8 *item, s32 category);
extern void FUN_02040ac4(StageEventSlotV4 *slot);
extern s32 FUN_02046660(u32 unused_owner, const void *item_key);
extern s32 FUN_02047440(AuraFxBaseV4 *node);
extern void FUN_0204adbc(StageV4VtableObj *node);
extern void FUN_0204cdf4(ComboTrailPosV4 *trail);

#ifdef __cplusplus
}

/* =========================================================================
 * C++ Virtual & Member-Pointer Layouts (for //cpp twins in Batch 12A)
 * ========================================================================= */
struct StageTriggerPredV4 {
    s16 *ids;                           /* +0x00 */
    s8 kind;                            /* +0x04 */
    s8 fallback;                        /* +0x05 */
};
typedef int (StageTriggerPredV4::*StageTriggerPredFnV4)();
extern StageTriggerPredFnV4 DAT_020ec1a4[];
#define g_StageTriggerPredTableV4       DAT_020ec1a4

struct StageRenderNodeV4 {
    virtual void v0();
    virtual void v1();
    virtual void OnDraw();
    u32 _pad04[2];                      /* +0x04..+0x0b */
    StageRenderNodeV4 *next;            /* +0x0c */
};

struct StageRenderLayerV4 {
    u32 _pad00[8];                      /* +0x00..+0x1f */
    StageRenderLayerV4 *next_layer;     /* +0x20 */
    u32 flags;                          /* +0x24 */
    u32 _pad28[22];                     /* +0x28..+0x7f */
    StageRenderNodeV4 *buckets[13];     /* +0x80..+0xb3 */
};

struct StageStateCtrlV4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void *GetInitialState();
    void *owner;                        /* +0x04 */
    void *active;                       /* +0x08 */
    void *pending;                      /* +0x0c */
    void *child;                        /* +0x10 */
};

struct PlayerStatusQueryV4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int CopyEquipSlot(void *out_item);
};

struct PlayerActorStatusHostV4 {
    u32 _pad00[8];                      /* +0x00..+0x1f */
    PlayerStatusQueryV4 status_iface;   /* +0x20 */
};

#endif /* __cplusplus */

#endif /* PSZ_STAGE_V4_H */
