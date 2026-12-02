/* Clean-room structs, constants, macros, and symbol bridges for Phantasy Star Zero
 * Batch 9B readable layer: GX 3D FIFO commands, StageObj/ItemInfo/HudOverlay helpers,
 * FieldChatMgr, NpcActionCtrl, NpcAiMgr/NpcActorRef/NpcState, NpcDataMgr,
 * WorldEventMgr, TextTableMgr, and WorldFx/QuestEvent helpers (0x020880f4..0x0209fea8).
 */
#ifndef PSZ_NET_EXT_H
#define PSZ_NET_EXT_H

/* Override nitro_sdk.h's swapped MI_CpuFill16/MI_CpuFillFast prototypes so calls
 * use the true NitroSDK (data, dest, size) ABI without editing nitro_sdk.h. */
#define FUN_020654b4 _nitro_swapped_FUN_020654b4
#define FUN_0206557c _nitro_swapped_FUN_0206557c
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_0206557c

/* ---- Codegen-neutral hardware, math, and cast helpers (keeps .c bodies E1/E4/W7-free) ---- */
#define GX_FIFO_WRITE_DIF_AMB(dif, amb, set_vtx_col) \
    (*(volatile u32 *)0x040004c0 = ((dif) | ((amb) << 16)) | ((u32)((set_vtx_col) != 0) << 15))
#define GX_FIFO_WRITE_SPE_EMI(spe, emi, use_shininess) \
    (*(volatile u32 *)0x040004c4 = ((spe) | ((emi) << 16)) | ((u32)((use_shininess) != 0) << 15))
#define GX_FIFO_WRITE_POLY_ATTR(lights, poly_mode, cull_mode, poly_id, alpha, misc_flags) \
    (*(volatile u32 *)0x040004a4 = ((alpha) << 16) | ((lights) | ((poly_mode) << 4) | ((cull_mode) << 6) | (misc_flags) | ((poly_id) << 24)))
#define GX_FIFO_WRITE_VTX16_XY(vx, vy) \
    (*(volatile u32 *)0x0400048c = (u16)(vx) | ((u32)(u16)(vy) << 16))
#define GX_FIFO_WRITE_VTX16_Z(vz) \
    (*(volatile u32 *)0x0400048c = (u16)(vz))

#define STAGE_CAM_Y_FROM_DIR(dir)       (((dir) == 1) ? (-1536) : 1536)
#define NET_EXT_FLAG_BIT(val, mask)     ((((val) & (mask)) != 0) ? 1 : 0)
#define NET_EXT_U8(val)                 ((u8)(val))
#define NET_EXT_S8(val)                 ((s8)(val))
#define NET_EXT_S16(val)                ((s16)(val))
#define NET_EXT_U16(val)                ((u16)(val))
#define NET_EXT_S32(val)                ((s32)(val))
#define NET_EXT_READ_VOLATILE_S32(lhs)  (*(volatile s32 *)&(lhs))
#define NET_EXT_FX_MUL_ROUND(a, b)      ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#define NET_EXT_SLOT_DATA_AT(mgr, idx)  (((NpcAiSlotDataView *)((u32 *)(mgr) + (idx)))->slot_data)
#define NET_EXT_SLOT_BUF_VIEW(mgr, idx) ((NpcAiSlotBufView *)((u8 *)(mgr) + 4 * (idx)))
#define NET_EXT_CHAT_ENTRY_VIEW(mgr, idx) ((FieldChatEntryView *)((u8 *)(mgr) + 8 * (idx)))
#define NET_EXT_ZERO_VEC3_VAL(raw_sym)  (*(NpcTargetVec3 *)(raw_sym))
#define NET_EXT_DATA_SCALE_AT(mgr, idx) (((u32 *)(mgr) + (idx))[10])
#define NET_EXT_BIT_MASK_U32(bit)       (1u << (bit))
#define NET_EXT_BIT_MASK_S8(bit)        ((s8)(1u << (bit)))
#define NET_EXT_IS_ALT_AREA_MODE(mgr)   (((mgr)->area_mode == 1) ? 1 : 0)

#define STAGE_AREA_LOAD_PRIMARY(mgr, out_primary)               \
    do {                                                        \
        volatile StageAreaPair _copy_pair;                      \
        volatile StageAreaPair *_src_pair = &(mgr)->area_pair;  \
        s32 _primary_val = _src_pair->primary;                  \
        s32 _secondary_val = _src_pair->secondary;              \
        _copy_pair.primary = _primary_val;                      \
        _copy_pair.secondary = _secondary_val;                  \
        (out_primary) = _primary_val;                           \
    } while (0)

/* ---- Domain constants ---- */
#define STAGE_CAM_OFFSET_LEFT           (-1365)
#define STAGE_CAM_OFFSET_RIGHT          1365
#define STAGE_CAM_OFFSET_Z              (-5461)

#define STAGE_OBJ_92_SIZE               92u
#define STAGE_OBJ_96_SIZE               96u
#define HUD_OVERLAY_OBJ_SIZE            88u
#define FIELD_CHAT_MGR_SIZE             48u
#define FIELD_CHAT_PAYLOAD_BYTES        768u
#define FIELD_CHAT_TAIL_BYTES           2u
#define FIELD_CHAT_STATE_FILL_BYTES     6u
#define FIELD_CHAT_DEFAULT_TRIGGER_B    5u
#define FIELD_CHAT_DEFAULT_MODE         2

#define ITEM_DESC_DRAW_KIND             63
#define ITEM_DESC_DRAW_X                0xb0000
#define ITEM_DESC_DRAW_Y                0xfb000
#define ITEM_DESC_TEXT_X                72
#define ITEM_DESC_TEXT_Y                12
#define ITEM_DESC_TEXT_ALIGN            2
#define ITEM_EQUIP_ERR_NONE             (-1)
#define ITEM_EQUIP_ERR_SLOT_LOCKED      45
#define ITEM_EQUIP_ERR_UNUSABLE         46
#define ITEM_CAT_CONSUMABLE             3
#define ITEM_SUBTYPE_PORTAL_KEY         11

#define NPC_ACTION_STATE_SPECIAL_A      5
#define NPC_ACTION_STATE_SPECIAL_B      6
#define NPC_ACTION_STATE_PARTY_DOWN     6
#define NPC_ACTION_STATE_FOLLOW         11
#define NPC_ACTION_STATE_REACT          10
#define NPC_ACTION_TIMEOUT_60           0x3c
#define NPC_ACTION_TARGET_MAX           0x20
#define NPC_ACTION_KIND_COUNT           7
#define NPC_ACTION_FLAG_COUNT           5
#define NPC_STATUS_RULE_COUNT           3
#define NPC_SLOT_COUNT                  5
#define NPC_TARGET_SLOT_COUNT           4
#define NPC_BEST_SCORE_INIT             65535u
#define NPC_ACTOR_CATEGORY_PLAYER       3
#define NPC_ACTOR_FLAG_BIT_COUNT        3
#define NPC_DATA_MGR_SIZE               72u
#define NPC_DATA_SUB_COUNT              3
#define NPC_DATA_PRESET_COUNT           3
#define NPC_COOLDOWN_HEAD_BYTES         8u
#define NPC_COOLDOWN_BODY_BYTES         112u

#define FIELD_GAUGE_SLOT_LIMIT          4
#define WORLD_EVENT_RANGE_TAG           4
#define STAGE_TRAP_ACTIVE_FLAG          0x100u
#define AREA_STAGE_FALLBACK_IDX         8
#define AREA_STAGE_STRIDE               3
#define TEXT_TABLE_MGR_SIZE             120u
#define TEXT_TABLE_SENTINEL             65535u
#define WORLD_FX_SLOT_BUF_BYTES         144u
#define WORLD_FX_SLOT_MAX_B             24
#define WORLD_FX_ENTITY_SIZE            72u
#define WORLD_FX_PROP_SIZE              60u
#define WORLD_FX_PORTAL_SIZE            92u
#define FIELD_EFFECT_FLAG_DISABLED      1u
#define QUEST_EVENT_FLAG_READY          1u
#define QUEST_EVENT_FLAG_DONE           2u

/* ---- Shared C structs ---- */
typedef void (*DeletingDtorFn)(void *obj);

typedef struct DeletingObjVtable {
    DeletingDtorFn dtor;                /* [0] +0x00 */
    DeletingDtorFn deleting_dtor;       /* [1] +0x04 */
} DeletingObjVtable;

typedef struct DeletingObj {
    DeletingObjVtable *vtable;          /* +0x00 */
} DeletingObj;

typedef struct StageCamPreset {
    u8 _pad00[0x160];                   /* +0x000..+0x15f */
    s32 base_x;                         /* +0x160 (352) */
    s32 _unk164;                        /* +0x164 (356) */
    s32 align_mode;                     /* +0x168 (360) */
    s32 vertical_dir;                   /* +0x16c (364) */
    u8 _pad170[0x10];                   /* +0x170..+0x17f */
    s32 offset_x;                       /* +0x180 (384) */
    s32 offset_y;                       /* +0x184 (388) */
    s32 offset_z;                       /* +0x188 (392) */
} StageCamPreset;

typedef struct StageTriggerObj {
    u8 _pad00[0x2e];                    /* +0x00..+0x2d */
    u8 active_state;                    /* +0x2e (46) */
    u8 _pad2f[0x19];                    /* +0x2f..+0x47 */
    u8 trigger_primary[8];              /* +0x48 (72) */
    u8 trigger_tertiary[8];             /* +0x50 (80) */
    u8 trigger_secondary[8];            /* +0x58 (88) */
} StageTriggerObj;

typedef struct ItemTag4 {
    u8 bytes[4];                        /* +0x00..+0x03 */
} ItemTag4;

typedef struct ItemWords3 {
    u32 words[3];                       /* +0x00..+0x0b */
} ItemWords3;

typedef struct ItemInfoRec {
    ItemTag4 header;                    /* +0x00..+0x03 */
    s32 words[3];                       /* +0x04..+0x0f */
} ItemInfoRec;

typedef struct ItemInfoCopyRec {
    ItemTag4 tag;                       /* +0x00..+0x03 */
    ItemWords3 words;                   /* +0x04..+0x0f */
} ItemInfoCopyRec;

typedef struct ItemInfoSlot {
    ItemTag4 tag;                       /* +0x00..+0x03 */
    ItemWords3 words;                   /* +0x04..+0x0f */
    u8 prev_rec[0x18];                  /* +0x10..+0x27 (16..39) */
    u32 meta_a;                         /* +0x28 (40) */
    u32 meta_b;                         /* +0x2c (44) */
} ItemInfoSlot;

typedef struct ItemDescWin {
    u8 _pad00[0x20];                    /* +0x00..+0x1f */
    s32 icon_param;                     /* +0x20 (32) */
    u8 _pad24[0x10];                    /* +0x24..+0x33 */
    void *text_layer;                   /* +0x34 (52) */
    s32 header_drawn;                   /* +0x38 (56) */
} ItemDescWin;

typedef struct ItemEntryHeader {
    u8 category;                        /* +0x00 */
    u8 sub_kind;                        /* +0x01 */
    u8 sub_type;                        /* +0x02 */
    u8 flags;                           /* +0x03 */
} ItemEntryHeader;

typedef struct HudTextOverlay {
    DeletingObj *text_box;              /* +0x00 */
} HudTextOverlay;

typedef struct Vec2Fx32 {
    fx32 x;                             /* +0x00 */
    fx32 y;                             /* +0x04 */
} Vec2Fx32;

typedef struct PlayerSyncActor {
    u8 _pad00[0xfc];                    /* +0x00..+0xfb */
    u32 player_id;                      /* +0xfc (252) */
} PlayerSyncActor;

typedef struct FieldChatSlotTable {
    u8 payload[768];                    /* +0x000..+0x2ff */
    u8 flag_a;                          /* +0x300 (768) */
    u8 flag_b;                          /* +0x301 (769) */
    u8 tail[2];                         /* +0x302..+0x303 (770..771) */
} FieldChatSlotTable;

typedef struct FieldChatState {
    u8 body[6];                         /* +0x00..+0x05 */
    u8 flag_a;                          /* +0x06 */
    u8 flag_b;                          /* +0x07 */
} FieldChatState;

typedef struct FieldChatEntryPair {
    s32 key;                            /* +0x00 */
    s32 trigger_id;                     /* +0x04 */
} FieldChatEntryPair;

typedef struct FieldChatOwner {
    u8 _pad00[0x64];                    /* +0x00..+0x63 */
    s32 trigger_idx_a;                  /* +0x64 (100) */
    s32 trigger_idx_b;                  /* +0x68 (104) */
} FieldChatOwner;

typedef struct FieldChatMgrExt {
    u32 _unk00;                         /* +0x00 */
    s32 entry_count;                    /* +0x04 */
    FieldChatEntryPair entries[3];      /* +0x08..+0x1f */
    FieldChatOwner *owner;              /* +0x20 (32) */
    u16 pending_mask;                   /* +0x24 (36) */
    u16 enabled_mask;                   /* +0x26 (38) */
    FieldChatState state;               /* +0x28..+0x2f (40..47) */
} FieldChatMgrExt;

typedef struct NpcActionTarget {
    s16 mode;                           /* +0x00 */
    union {
        s8 byte_val;                    /* +0x02 */
        s16 slot_val;                   /* +0x02 */
    } value;
} NpcActionTarget;

typedef struct NpcActionStateBox {
    s32 state_id;                       /* +0x00 */
    s32 _unk04[3];                      /* +0x04..+0x0f */
    s32 dirty_flag;                     /* +0x10 */
} NpcActionStateBox;

typedef struct NpcActionCtrl {
    s32 category_id;                    /* +0x00 */
    void *ai_mgr;                       /* +0x04 */
    struct NpcActorRef *actor_ref;      /* +0x08 */
    s32 selected_slot;                  /* +0x0c */
    u32 _pad10[5];                      /* +0x10..+0x23 */
    NpcActionTarget target;             /* +0x24 (36) */
    u32 _pad28;                         /* +0x28 (40) */
    s32 timer_ticks;                    /* +0x2c (44) */
    s32 current_state;                  /* +0x30 (48) */
    s32 next_state;                     /* +0x34 (52) */
    s32 next_param;                     /* +0x38 (56) */
    NpcActionStateBox *state_box;       /* +0x3c (60) */
} NpcActionCtrl;

typedef struct NpcActionPair {
    s32 first;                          /* +0x00 */
    s32 second;                         /* +0x04 */
} NpcActionPair;

typedef struct NpcSlotRecordHead {
    u16 code_a;                         /* +0x00 */
    u16 code_b;                         /* +0x02 */
} NpcSlotRecordHead;

typedef struct NpcSlotRecordTail {
    u16 params[4];                      /* +0x00..+0x07 */
} NpcSlotRecordTail;

typedef struct NpcSlotRecord {
    NpcSlotRecordHead head;             /* +0x00..+0x03 */
    NpcSlotRecordTail tail;             /* +0x04..+0x0b */
} NpcSlotRecord;

typedef struct NpcStatusRule {
    s32 status_id;                      /* +0x00 */
    s32 target_state;                   /* +0x04 */
} NpcStatusRule;

typedef struct NpcCandidateScore {
    s32 id;                             /* +0x00 */
    s16 param_a;                        /* +0x04 */
    s16 param_b;                        /* +0x06 */
    s16 param_c;                        /* +0x08 */
    u16 score;                          /* +0x0a */
} NpcCandidateScore;

typedef struct FieldChatEntryView {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    s32 trigger_id;                     /* +0x0c (12) */
} FieldChatEntryView;

typedef struct NpcAiSlotDataView {
    u32 _pad00[20];                     /* +0x00..+0x4f */
    u32 slot_data;                      /* +0x50 (80) */
} NpcAiSlotDataView;

typedef struct NpcAiSlotBufView {
    u32 _pad00[20];                     /* +0x00..+0x4f */
    void *slot_buf;                     /* +0x50 (80) */
} NpcAiSlotBufView;

typedef struct NpcTargetVec3 {
    u32 x;                              /* +0x00 */
    u32 y;                              /* +0x04 */
    u32 z;                              /* +0x08 */
} NpcTargetVec3;

typedef struct NpcCooldownState {
    u8 header[8];                       /* +0x00..+0x07 */
    u8 body[112];                       /* +0x08..+0x77 */
} NpcCooldownState;

typedef struct WorldFxSlotMgrExt {
    u32 _pad00[12];                     /* +0x00..+0x2f */
    void *slot_buf;                     /* +0x30 (48) */
} WorldFxSlotMgrExt;

typedef struct NpcAiMgr {
    s32 *slot_headers[5];               /* +0x000..+0x013 */
    u8 _pad14[0x3c];                    /* +0x014..+0x04f */
    void *slot_buffers[5];              /* +0x050..+0x063 (80..99) */
    u8 _pad64[0x14];                    /* +0x064..+0x077 */
    NpcCooldownState cooldown_state;    /* +0x078..+0x0ef (120..239) */
    u32 target_count_a;                 /* +0x0f0 (240) */
    u32 target_count_b;                 /* +0x0f4 (244) */
    NpcTargetVec3 target_slots[4];      /* +0x0f8..+0x127 (248..295) */
    WorldFxSlotMgrExt *fx_slot_mgr;     /* +0x128 (296) */
} NpcAiMgr;

typedef struct NpcActorRef {
    s32 actor_slot;                     /* +0x00 */
    u32 reserved_tag;                   /* +0x04 */
} NpcActorRef;

typedef struct NpcDispatchKey2 {
    u8 kind;                            /* +0x00 */
    u8 sub_kind;                        /* +0x01 */
} NpcDispatchKey2;

typedef struct NpcPartyActor {
    u8 _pad00[0x9c];                    /* +0x000..+0x09b */
    VecFx32 pos;                        /* +0x09c..+0x0a7 */
    u8 _padA8[0x18];                    /* +0x0a8..+0x0bf */
    s16 yaw_cur;                        /* +0x0c0 */
    s16 yaw_target;                     /* +0x0c2 */
    u8 _padC4[0x7a];                    /* +0x0c4..+0x13d */
    s16 yaw_desired;                    /* +0x13e */
    u8 _pad140[0x174];                  /* +0x140..+0x2b3 */
    u32 status_flags;                   /* +0x2b4 (692) */
} NpcPartyActor;

typedef struct NpcStateLink {
    s32 slot_key;                       /* +0x00 */
    void *ai_mgr;                       /* +0x04 */
} NpcStateLink;

typedef struct NpcStateNode {
    s32 state_id;                       /* +0x00 */
    s32 timer_word;                     /* +0x04 */
    s32 sub_step;                       /* +0x08 */
    NpcStateLink *link;                 /* +0x0c */
} NpcStateNode;

typedef struct NpcDataSlotMeta {
    u32 count;                          /* +0x00 */
    void *table_ptr;                    /* +0x04 */
} NpcDataSlotMeta;

typedef struct NpcDataCell {
    u8 raw[28];                         /* 28-byte cell */
} NpcDataCell;

typedef struct NpcDataMgr {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    NpcDataCell *grid_cells;            /* +0x08 */
    u32 _unk0c;                         /* +0x0c */
    NpcDataSlotMeta *slot_meta;         /* +0x10 */
    u32 _pad14[5];                      /* +0x14..+0x27 */
    u32 category_scales[5];             /* +0x28..+0x3b */
} NpcDataMgr;

typedef struct NpcCategoryPairOut {
    u8 primary_id;                      /* +0x00 */
    u8 _pad01[4];                       /* +0x01..+0x04 */
    u8 secondary_id;                    /* +0x05 */
} NpcCategoryPairOut;

typedef struct FieldGaugeState {
    u8 _pad00[0xcc];                    /* +0x00..+0xcb */
    s8 slot_mask;                       /* +0xcc (204) */
} FieldGaugeState;

typedef struct WorldEventMgrExt {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 tick_counter;                   /* +0x08 */
    void *node_buf;                     /* +0x0c */
    u8 _pad10[0x94];                    /* +0x10..+0xa3 */
    void *active_list;                  /* +0xa4 (164) */
} WorldEventMgrExt;

typedef struct WorldEventRangeSlot {
    s8 tag;                             /* +0x00 */
    u8 _pad01;                          /* +0x01 */
    u16 rolled_value;                   /* +0x02 */
} WorldEventRangeSlot;

typedef struct StageAreaPair {
    s32 primary;                        /* +0x00 */
    s32 secondary;                      /* +0x04 */
} StageAreaPair;

typedef struct StageAreaMgr {
    u8 _pad00[0x14];                    /* +0x00..+0x13 */
    s8 area_mode;                       /* +0x14 */
    u8 _pad15[0x23];                    /* +0x15..+0x37 */
    StageAreaPair area_pair;            /* +0x38..+0x3f */
} StageAreaMgr;

typedef struct TextTableObj {
    void *text_buf;                     /* +0x00 */
    void *index_ptr;                    /* +0x04 */
} TextTableObj;

typedef struct TextTableMgrExt {
    u32 _unk00;                         /* +0x00 */
    TextTableObj *primary_table;        /* +0x04 */
    DeletingObj *secondary_obj;         /* +0x08 */
    u32 active_id;                      /* +0x0c */
} TextTableMgrExt;

typedef struct WorldFxSlotOwner {
    WorldFxSlotMgrExt *slot_mgr;        /* +0x00 */
} WorldFxSlotOwner;

typedef struct FieldEffectObjExt {
    u8 _pad00[0x54];                    /* +0x00..+0x53 */
    u16 effect_flags;                   /* +0x54 (84) */
} FieldEffectObjExt;

typedef struct QuestEventObjExt {
    u8 _pad00[0x48];                    /* +0x00..+0x47 */
    s32 trigger_a;                      /* +0x48 */
    s32 _unk4c;                         /* +0x4c */
    s32 trigger_b;                      /* +0x50 */
    s32 _unk54;                         /* +0x54 */
    s32 _unk58;                         /* +0x58 */
    s32 _unk5c;                         /* +0x5c */
    s32 status_flags;                   /* +0x60 */
} QuestEventObjExt;

/* ---- C++-only types for member-function-pointer and MI helpers ---- */
#ifdef __cplusplus
struct NetStateObjCpp {
    u8 kind;
    u8 state_tag;
    u8 _pad02[0x22];
    s32 handler_idx;
};
typedef void (NetStateObjCpp::*NetStateHandlerFn)(void);
struct NetStateHandlerTableCpp {
    NetStateHandlerFn handlers[3];
};

struct NpcActionFlagObjCpp {
    u8 _pad00[0x50];
    u32 pending_mask;
};
typedef int (NpcActionFlagObjCpp::*NpcActionFlagFn)(void);

struct NpcStateObjCpp {
    s32 state_id;
    s32 timer_word;
    s32 sub_step;
};
typedef void (NpcStateObjCpp::*NpcStateEnterFn)(s32, s32);
typedef void (NpcStateObjCpp::*NpcStateUpdateFn)(void);
typedef void (NpcStateObjCpp::*NpcStateExitFn)(s32);
struct NpcStateTableEntryCpp {
    NpcStateEnterFn on_enter;
    NpcStateUpdateFn on_update;
    NpcStateExitFn on_exit;
};

struct WorldEventRecCpp {
    u8 _pad00[0x22];
    u16 event_id;
};
struct WorldEventTableCpp {
    u16 count;
    u16 _pad02;
    WorldEventRecCpp *recs;
    u8 _pad08[0x48];
    WorldEventRecCpp fallback;
};

struct StageTrapBase1Cpp {
    u8 _pad00[0x30];
};
struct StageTrapBase2Cpp {
    s32 header_word;
    u32 trap_flags;
};
struct StageTrapDerivedCpp : StageTrapBase1Cpp, StageTrapBase2Cpp {
};
#define STAGE_TRAP_DOWNCAST(base_ptr) (static_cast<StageTrapDerivedCpp *>(base_ptr))

struct WorldFxSlotKeyCpp {
    s16 group_idx;
    s16 slot_idx;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Corrected NitroSDK fill prototypes ---- */
extern void FUN_020654b4(u32 data, void *dest, u32 size);
extern void FUN_0206557c(u32 data, void *dest, u32 size);

/* ---- Exact global symbol bridges ---- */
#define g_StageGlobalPair               DAT_0211a560
#define g_HudTextOverlay                DAT_0211a56c
#define g_Overlay4Singleton             DAT_overlay_4__02197f24
#define g_NetPlayerSyncBuf              DAT_0211a5c4
#define g_ActivePlayer                  DAT_02108d04
#define g_WorldAreaMgr                  DAT_02108c64
#define g_QuestSessionState             DAT_0211a3c4
#define g_FieldChatMgr                  DAT_0211a600
#define g_FieldChatPriorityTable        D_020f44fc
#define g_NpcActionKindTable            G_020F454C
#define g_NpcStatusRuleTable            D_020f4534
#define g_NpcTurnDispatchKey            D_020f4590
#define g_NpcZeroVec3                   DAT_020fc958
#define g_NpcDataMgr                    DAT_0211a618
#define g_NpcCategoryPrimaryTable       D_020f46fc
#define g_NpcCategorySecondaryTable     D_020f46f4
#define g_NpcDataMatrix                 DAT_020f46b8
#define g_NpcDataMatrixDefault          DAT_020fc988
#define g_NpcPresetVecTable             data_020fb39c
#define g_WorldEventMgr                 DAT_0211a61c
#define g_AreaOverrideActive            G_0211A500
#define g_AreaOverrideSub               G_0211A501
#define g_AreaOverrideStage             G_0211A502
#define g_TextTableCache                DAT_0211a620
#define g_TextTableMgr                  DAT_0211a624
#define g_ActiveWorldFxSlotMgr          DAT_0211a628
#ifdef __cplusplus
#define g_NetStateHandlers              D_020f3f38
#define g_NpcActionFlagHandlers         D_020f4568
#define g_NpcStateEnterTable            D_020fb200
#define g_NpcStateTable                 DAT_020fb200
#endif

/* ---- Function symbol bridges (Batch 9B definitions: 120 functions) ---- */
/* Group 1: GX 3D FIFO & StageObj helpers (13) */
#define GxFifo_SetDiffuseAmbient        FUN_020880f4
#define GxFifo_SetSpecularEmission      FUN_02088114
#define GxFifo_SetPolygonAttr           FUN_02088134
#define GxFifo_SubmitVertex16           FUN_02088158
#define StageCamPreset_ComputeOffset    FUN_02088488
#define StageObjHook_NoopA              FUN_02088668
#define StageObjGlobal_ClearPair        FUN_0208866c
#define StageObjHook_NoopB              FUN_0208867c
#define StageObjHook_ForwardDispatch    FUN_02088680
#define StageObj92_Create               FUN_02088688
#define StageObj96_Create               FUN_020889f0
#define StageTriggerObj_IsModeActive    FUN_02088adc
#define StageTriggerObj_ArmSecondary    FUN_02088b54

/* Group 2: ItemInfo/Equip, HudOverlay, Vec2 & PlayerNetSync (14) */
#define ItemInfoRec_Equals              FUN_02088d74
#define ItemInfoSlot_CopyAndSetMeta     FUN_02088dd8
#define NetStateObj_Dispatch            FUN_0208902c
#define ItemDescWin_DrawHeader          FUN_0208afa8
#define ItemEquip_GetErrorCode          FUN_0208b768
#define ItemEntry_HasSubType            FUN_0208b8a0
#define ItemEquip_CanUseInField         FUN_0208b8cc
#define HudTextOverlay_Dtor             FUN_0208bcc0
#define HudTextOverlay_GetInstance      FUN_0208bce4
#define HudTextOverlay_Create           FUN_0208bcf0
#define Overlay4Singleton_Get           FUN_0208bda0
#define Vec2Fx32_Normalize              FUN_0208e1f4
#define PlayerNetSync_SendGuardEnter    FUN_02094860
#define PlayerNetSync_SendGuardExit     FUN_02094878

/* Group 3: FieldChatMgr (15) */
#define FieldChatSlotTable_Clear        FUN_020963b0
#define FieldChatMgr_Create             FUN_0209643c
#define FieldChatMgr_Destroy            FUN_02096460
#define FieldChatMgr_GetInstance        FUN_02096488
#define FieldChatState_Clear            FUN_02096598
#define FieldChatMgr_CountPending       FUN_020967a4
#define FieldChatMgr_CountPriorityAtMost FUN_0209680c
#define FieldChatMgr_SetSlotEnabled     FUN_020968a0
#define FieldChatMgr_ClearSlotBits      FUN_02096934
#define FieldChatMgr_ResetMasks         FUN_02096948
#define FieldChatMgr_GetTriggerCodeA    FUN_020969fc
#define FieldChatMgr_GetTriggerCodeB    FUN_02096a10
#define FieldChatMgr_SubmitAllEntries   FUN_02096a8c
#define FieldChatMgr_ForwardWithMode    FUN_02096af8
#define FieldChatMgr_ForwardDefault     FUN_02096b08

/* Group 4: NpcActionCtrl (13) */
#define NpcActionCtrl_IsIdle            FUN_02097078
#define NpcActionCtrl_ApplyTransition   FUN_02097088
#define NpcActionCtrl_PollPartyState    FUN_020970c4
#define NpcActionCtrl_IsTimerExpired    FUN_02097114
#define NpcActionTarget_IsInvalid       FUN_02097134
#define NpcActionCtrl_FetchSlotRecord   FUN_020972d4
#define NpcActionCtrl_SetActionKind     FUN_0209785c
#define NpcActionCtrl_SelectSlot        FUN_0209794c
#define NpcActionCtrl_ProcessPendingFlags FUN_02097998
#define NpcActionCtrl_TryStatusTransition FUN_02097a58
#define NpcActionCtrl_TryReactState     FUN_02097aa4
#define NpcActionCtrl_TickTimer         FUN_02097b04
#define NpcActionPair_Reset             FUN_02097b90

/* Group 5: NpcAiMgr, NpcActorRef & NpcState (26) */
#define NpcAiMgr_ForwardQuery4          FUN_02098064
#define NpcAiMgr_FindBestSlotId         FUN_0209806c
#define NpcAiMgr_QuerySlotAlt           FUN_02098108
#define NpcAiMgr_GetSlotData            FUN_02098248
#define NpcAiMgr_RemoveFxType           FUN_020982d0
#define NpcAiMgr_GetSlotHeaderWord      FUN_020983f8
#define NpcAiMgr_ClearSlotBuffers       FUN_02098414
#define NpcAiMgr_ClearFxSlots           FUN_02098444
#define NpcAiMgr_ResetCooldownState     FUN_02098458
#define NpcAiMgr_ResetTargetSlots       FUN_02098464
#define NpcActorRef_GetActor            FUN_0209854c
#define NpcActorRef_GetPlayerActor      FUN_02098558
#define NpcActorRef_CalcApproachRatio   FUN_02098574
#define NpcActorRef_ApplyYawFromVec     FUN_020987d0
#define NpcActorRef_FaceAndDispatch     FUN_02098960
#define NpcActorRef_TurnAndDispatch     FUN_020989b4
#define NpcActorRef_HasPlayerFlagBit    FUN_02098dcc
#define NpcActorRef_Init                FUN_02098df8
#define NpcStateHook_NoopA              FUN_02098e00
#define NpcStateHook_NoopB              FUN_02098e20
#define NpcState_Enter                  FUN_02098e24
#define NpcState_Update                 FUN_02098e68
#define NpcState_Exit                   FUN_02098e9c
#define NpcState_QueryLinkedSlot        FUN_02098ed0
#define NpcState_TryQueryLinkedSlot     FUN_02098ee8
#define NpcState_HasLinkedSlot          FUN_02098f20

/* Group 6: NpcDataMgr (12) */
#define NpcDataMgr_Create               FUN_020993f8
#define NpcDataMgr_Destroy              FUN_0209941c
#define NpcDataMgr_GetInstance          FUN_02099444
#define NpcDataMgr_ReleaseEntry         FUN_02099480
#define NpcDataMgr_ReadCategoryPair     FUN_02099978
#define NpcDataMgr_CopyEntryWord        FUN_02099d30
#define NpcDataMgr_GetMatrixCell        FUN_02099d44
#define NpcDataMgr_GetCategoryScale     FUN_02099d78
#define NpcDataMgr_GetPresetVec         FUN_02099d8c
#define NpcDataMgr_GetGridCell          FUN_02099dac
#define NpcDataMgr_GetSlotCount         FUN_02099de0
#define NpcDataMgr_GetSlotTablePtr      FUN_02099df8

/* Group 7: WorldEventMgr, AreaStage & StageTrapObj (11) */
#define FieldGauge_HasSlotBit           FUN_0209a3b4
#define WorldEventMgr_Destroy           FUN_0209a888
#define WorldEventMgr_Dtor              FUN_0209a8b0
#define WorldEventMgr_TickCounter       FUN_0209a908
#define WorldEventMgr_ResetActiveList   FUN_0209a9bc
#define WorldEventTable_FindOccurrence  FUN_0209ab74
#define WorldEventRange_Roll            FUN_0209ae8c
#define StageTrapObj_CastIfActive       FUN_0209b2a4
#define AreaStage_ComputeSlotIndex      FUN_0209c3b8
#define AreaOverride_Read               FUN_0209c410
#define NpcCooldownState_Clear          FUN_0209c588

/* Group 8: TextTableMgr & WorldFx/QuestEvent (16) */
#define TextTableCache_Destroy          FUN_0209c9d8
#define TextTableMgr_Create             FUN_0209debc
#define TextTableMgr_Destroy            FUN_0209df38
#define TextTableMgr_DispatchUpdate     FUN_0209df84
#define TextTableMgr_ReleaseAll         FUN_0209e000
#define TextTableMgr_ReleasePrimary     FUN_0209e01c
#define TextTableMgr_ReleaseSecondary   FUN_0209e03c
#define TextTable_Dtor                  FUN_0209e1f8
#define WorldFxSlotMgr_DestroyIfActive  FUN_0209ec8c
#define WorldFxSlotKey_IsValid          FUN_0209ed38
#define WorldFxSlotMgr_ClearBuffer      FUN_0209ef50
#define FieldEffectObj_SetEnabled       FUN_0209f3d0
#define WorldFxEntity_Create            FUN_0209f480
#define WorldFxProp_Create              FUN_0209f980
#define WorldFxPortal_Create            FUN_0209fab4
#define QuestEventObj_CheckCondition    FUN_0209fea8

/* ---- External callee symbol bridges ---- */
#define TechMath_DivInt                 FUN_0200a3a0
#define StageTrigger_IsActive           FUN_02030700
#define StageChildTrigger_Arm           FUN_02030808
#define StageArea_CanUsePortalItem      FUN_02032d40
#define Vec3_Sub                        FUN_02036348
#define BattleItemEntry_Copy            FUN_02039534
#define PlayerEquipItem_IsEmpty         FUN_0203a1fc
#define BattlePartyActor_IsDead         FUN_0203ae60
#define PlayerActor_GetEffectiveSpeed   FUN_0203bee0
#define BattleItemKey_HasCategory       FUN_0204db98
#define FX_Atan2Idx                     FUN_0205c9e4
#define BattlePlayer_CanUseItem         FUN_020703e8
#define SaveItem_FindTableIndex         FUN_02084b14
#define PartyMgr_GetLocalSlotIndex      FUN_0208546c
#define PartyMgr_SetSlotDisabled        FUN_02085488
#define PartyMgr_GetMemberActor         FUN_0208555c
#define PartyMgr_GetMemberState         FUN_020855bc
#define SaveMgr_GetInstance             FUN_02086e3c
#define SaveMgr_IsFieldActive           FUN_02087138
#define StageObj92_Ctor                 FUN_020886a0
#define StageObj96_Ctor                 FUN_02088a08
#define NetStateObj_HandleSpecial       FUN_02089c30
#define ItemDescWin_ResolveOffset       FUN_0208b09c
#define ItemEquip_IsAllowedForActor     FUN_0208b7d0
#define ItemEquip_GetSlotLockState      FUN_0208b94c
#define ItemEquip_MatchesClass          FUN_0208b99c
#define HudTextOverlay_Ctor             FUN_0208bc20
#define NetSync_SendEnterGuard          FUN_0208d9f4
#define NetSync_SendExitGuard           FUN_0208da28
#define Vec2Fx32_ScaleByPtr             FUN_0208e25c
#define StageObjTarget_Dispatch         FUN_02091708
#define FieldChat_GetTriggerCode        FUN_02096424
#define FieldChatMgr_Dtor               FUN_020964f4
#define FieldChatMgr_Init               FUN_020965b0
#define FieldChatMgr_IsTriggerPending   FUN_020967cc
#define FieldChatMap_FindValueByKey     FUN_0209685c
#define NpcActionCtrl_NeedsFollow       FUN_02097650
#define FieldChatOwner_SubmitEntry      FUN_02097d5c
#define NpcAiMgr_QuerySlotCore          FUN_0209803c
#define NpcAiMgr_NotifySelection        FUN_020980b8
#define NpcAiMgr_QuerySlotData          FUN_020980dc
#define FieldChatOwner_ForwardMsg       FUN_020982e8
#define NpcAiMgr_CollectCandidates      FUN_02098320
#define NpcActorRef_SetYaw              FUN_020987e8
#define NpcActorRef_DispatchAction      FUN_0209885c
#define NpcDataMgr_ReleaseInternal      FUN_02099498
#define NpcDataMgr_Ctor                 FUN_020994ac
#define NpcDataMgr_Dtor                 FUN_020995c8
#define NpcDataMgr_ResolveEntryPtr      FUN_02099e14
#define MinimapNodeList_Reset           FUN_0209a9d8
#define WorldRng_NextBounded            FUN_0209ad1c
#define WorldEventMgr_Reload            FUN_0209b030
#define WorldEventMgr_Cleanup           FUN_0209b0b8
#define TextTableMgr_Ctor               FUN_0209dee0
#define TextTableMgr_Dtor               FUN_0209df5c
#define TextTableMgr_UpdatePrimary      FUN_0209dfb8
#define TextTableMgr_UpdateAlt          FUN_0209dfdc
#define TextTable_LookupString          FUN_0209e1a8
#define WorldFxSlotMgr_RemoveType       FUN_0209ed6c
#define WorldFxSlotMgr_Dtor             FUN_0209f0ec
#define FieldEffectObj_EnsureResource   FUN_0209f290
#define FieldEffectObj_ReleaseResource  FUN_0209f2bc
#define WorldFxEntity_Ctor              FUN_0209f498
#define WorldFxProp_Ctor                FUN_0209f998
#define WorldFxPortal_Ctor              FUN_0209facc
#define PartyStatus_HasEffect           FUN_020b7fdc
#define Rel_UnregisterSlot              FUN_020ba494
#define psz_delete_buf                  FUN_020ba8b4
#define Fx32_InvSqrtPtr                 FUN_020bc638
#define UiSprite_DrawAt                 FUN_020c331c
#define TextLayer_DrawControlStr        FUN_020c3788
#define HudTextBox_Clear                FUN_020c38f0
#define Overlay4Singleton_Init          FUN_02129958

/* ---- External function prototypes ---- */
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern s32 FUN_02030700(void *trigger);
extern void FUN_02030808(void *trigger, s32 state, s32 param);
extern s32 FUN_02032d40(void *area_mgr);
extern void FUN_02036348(VecFx32 *out, const VecFx32 *lhs, const VecFx32 *rhs);
extern void FUN_02039534(void *dst, void *src);
extern s32 FUN_0203a1fc(void *item);
extern s32 FUN_0203ae60(void *actor);
extern s32 FUN_0203bee0(void *actor);
extern s32 FUN_0204db98(void *item, s32 category);
extern s16 FUN_0205c9e4(fx32 x, fx32 z);
extern s32 FUN_020703e8(void *player, void *item, s32 mode);
extern s32 FUN_02084b14(s32 stage_id);
extern s32 FUN_0208546c(void);
extern void FUN_02085488(s32 slot_id, s32 disabled);
extern NpcPartyActor *FUN_0208555c(s32 actor_slot);
extern s32 FUN_020855bc(s32 actor_slot);
extern void *FUN_02086e3c(void);
extern s32 FUN_02087138(void *save_mgr);
extern void *FUN_020886a0(void *obj, void *init_arg);
extern void *FUN_02088a08(void *obj, void *init_arg);
extern void FUN_02089c30(void *obj);
extern s32 FUN_0208b09c(void *win, void *desc);
extern s32 FUN_0208b7d0(void *ctx, void *item);
extern s32 FUN_0208b8a0(ItemEntryHeader *item, s32 sub_type);
extern s32 FUN_0208b94c(void *ctx, s32 slot_idx);
extern s32 FUN_0208b99c(void *ctx, void *item);
extern HudTextOverlay *FUN_0208bc20(HudTextOverlay *overlay);
extern void FUN_0208d9f4(void *sync_buf, u32 player_id);
extern void FUN_0208da28(void *sync_buf, u32 player_id);
extern void FUN_0208e25c(Vec2Fx32 *vec, fx32 *inv_len);
extern void FUN_02091708(void *obj);
extern u32 FUN_02096424(s32 trigger_idx);
extern void FUN_0209643c(void);
extern void FUN_020964f4(FieldChatMgrExt *mgr);
extern void FUN_02096598(FieldChatState *state);
extern FieldChatMgrExt *FUN_020965b0(FieldChatMgrExt *mgr);
extern s32 FUN_020967cc(FieldChatMgrExt *mgr, s32 trigger_id);
extern s32 FUN_0209685c(FieldChatMgrExt *mgr, s32 slot_idx);
extern void FUN_02097088(NpcActionCtrl *ctrl);
extern s32 FUN_02097134(NpcActionTarget *target);
extern s32 FUN_02097650(NpcActionCtrl *ctrl);
extern void FUN_0209794c(NpcActionCtrl *ctrl, s32 slot_val);
extern void FUN_02097d5c(FieldChatOwner *owner, FieldChatEntryPair *entry, s32 mode);
extern s32 FUN_0209803c(void *ai_mgr, s32 slot_idx, u32 flags, void *out_buf);
extern void FUN_020980b8(void *ai_mgr, s32 category_id, s32 selected_slot);
extern s32 FUN_020980dc(void *ai_mgr, s32 slot_key, void *out_buf);
extern s32 FUN_02098108(void *ai_mgr, s32 slot_key, void *out_buf);
extern void FUN_020982e8(FieldChatOwner *owner, void *msg_arg, s32 mode);
extern s32 FUN_02098320(void *ai_mgr, NpcCandidateScore *records, s32 category, s32 arg_val, s32 extra_val);
extern NpcPartyActor *FUN_02098558(NpcActorRef *ref);
extern void FUN_020987e8(void *ref, s32 yaw);
extern void FUN_0209885c(NpcActorRef *ref, void *action_arg, s32 param_val, s32 flags);
extern s32 FUN_02098dcc(NpcActorRef *actor_ref, s32 flag_bit);
#ifdef __cplusplus
extern void FUN_02098e24(NpcStateObjCpp *state_obj, s32 prev_state, s32 param_val);
extern void FUN_02098e9c(NpcStateObjCpp *state_obj, s32 next_state);
#else
extern void FUN_02098e24(NpcActionStateBox *state_box, s32 prev_state, s32 param_val);
extern void FUN_02098e9c(NpcActionStateBox *state_box, s32 next_state);
#endif
extern s32 FUN_02098ed0(NpcStateNode *node, void *out_buf);
extern void FUN_020993f8(void);
extern NpcDataMgr *FUN_02099444(void);
extern void FUN_02099498(NpcDataMgr *mgr, void *entry);
extern NpcDataMgr *FUN_020994ac(NpcDataMgr *mgr);
extern void FUN_020995c8(NpcDataMgr *mgr);
extern u32 FUN_02099de0(NpcDataMgr *mgr, s32 category_idx);
extern NpcSlotRecord *FUN_02099df8(NpcDataMgr *mgr, s32 category_idx);
extern u32 *FUN_02099e14(u32 owner, s32 kind, s32 selection);
extern WorldEventMgrExt *FUN_0209a8b0(WorldEventMgrExt *mgr);
extern void FUN_0209a9d8(WorldEventMgrExt *mgr, void *active_list);
extern u32 FUN_0209ad1c(u32 bound);
extern void FUN_0209b030(WorldEventMgrExt *mgr);
extern void FUN_0209b0b8(WorldEventMgrExt *mgr);
extern s32 FUN_0209c410(s32 *out_stage, s32 *out_sub);
extern void FUN_0209c588(NpcCooldownState *cooldown_state);
extern TextTableMgrExt *FUN_0209dee0(TextTableMgrExt *mgr);
extern void FUN_0209df5c(TextTableMgrExt *mgr);
extern void FUN_0209dfb8(TextTableMgrExt *mgr);
extern void FUN_0209dfdc(TextTableMgrExt *mgr);
extern void FUN_0209e01c(TextTableMgrExt *mgr);
extern void FUN_0209e03c(TextTableMgrExt *mgr);
extern void *FUN_0209e1a8(s32 text_id, s32 bank_idx);
extern TextTableObj *FUN_0209e1f8(TextTableObj *table);
extern void FUN_0209ed6c(void *slot_mgr, s32 type_id);
extern void FUN_0209ef50(WorldFxSlotMgrExt *slot_mgr);
extern void FUN_0209f0ec(WorldFxSlotMgrExt *slot_mgr);
extern void FUN_0209f290(FieldEffectObjExt *effect_obj);
extern void FUN_0209f2bc(FieldEffectObjExt *effect_obj);
extern void *FUN_0209f498(void *obj, void *init_arg);
extern void *FUN_0209f998(void *obj, void *init_arg);
extern void *FUN_0209facc(void *obj, void *init_arg);
extern s32 FUN_020b7fdc(s32 status_id, s32 party_slot);
extern void FUN_020ba494(void *slot_obj);
extern void FUN_020ba8b4(void *buf);
extern void FUN_020bc638(fx32 *out_inv_sqrt, fx32 *in_sq);
extern void FUN_020c331c(s32 kind, s32 pos_x, s32 pos_y, s32 icon_param);
extern void FUN_020c3788(void *text_layer, void *text_ptr, s32 x, s32 y, s32 align);
extern void FUN_020c38f0(void *text_box, s32 mode);
extern void FUN_02129958(void);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NET_EXT_H */
