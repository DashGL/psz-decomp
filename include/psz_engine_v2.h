/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * Batch 10D engine & gameplay-support subsystems (0x020b51e8..0x020c4f10):
 * Combat/Event Effect Schedulers & Actor Flags, Character & Equipment Stat
 * Calculator, Party/Quest Record Manager & Target/Stage/Damage Helpers, and
 * Core Engine Task/RingBuf/Wireless/Input/Vec2/Archive/Save Helpers.
 */
#ifndef PSZ_ENGINE_V2_H
#define PSZ_ENGINE_V2_H

#include <psz_core.h>

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4-free) ---- */
#define ENG2_SCALE_DIV10(base, mult)    ((s32)((base) * (mult)) / 10)
#define ENG2_EXTRACT_S32_BITS(word, mask, shift) \
    ((s32)((word) & (mask)) >> (shift))
#define ENG2_WEAPON_BONUS_BITS(packed, idx) \
    (((s32)(packed) >> (5 * (idx))) & WEAPON_BONUS_KIND_MASK)
#define ENG2_ITEM_GRIND_BONUS(word) \
    ((u8)(((s32)((word) & ITEM_GRIND_MASK) >> ITEM_GRIND_SHIFT) * 2))
#define ENG2_U32_SUB_WRAP(val, base)    ((u32)((s32)(val)) - (base))
#define ENG2_MUL64(lhs, rhs)            ((s64)(lhs) * (s64)(rhs))
#define ENG2_FX_ROUND(prod64)           ((s32)(((prod64) + FX32_HALF) >> FX32_SHIFT))
#define ENG2_HALF_U32(val)              ((u32)(val) >> 1)
#define ENG2_SAFE_DELETE(ptr)           do { if (ptr) psz_delete(ptr); } while (0)
#define ENG2_SAFE_DESTROY_OBJ(obj)      do { if (obj) (obj)->vtbl->destroy(obj); } while (0)

/* ---- Domain constants ---- */
#define EVENT_HIT_DELAY_1               0x26000
#define EVENT_HIT_DELAY_2               0x2a000
#define EVENT_HIT_DELAY_3               0x3c000
#define EVENT_HIT_PARAM_KIND            4
#define BURST_WAVE_COUNT                8
#define ACTOR_FX_PRIORITY_DEFAULT       8
#define ACTOR_FX_SCALE_DEFAULT          0x28000
#define ACTOR_FX_ANIM_ID_DEFAULT        0x36
#define ACTOR_FX_FLAG_LOCK_OWNER        0x800000
#define ACTOR_FLAG_VISIBLE_BIT          0x01000000u
#define ACTOR_FLAG_VISIBLE_CLEAR_MASK   0xfeffffffu
#define ACTOR_NOTIFY_EVENT_ID           24
#define DROP_TIER_MIN                   7
#define DROP_TIER_MAX                   15

#define ITEM_CATEGORY_MAG_MAIN          0
#define ITEM_CATEGORY_MAG_SUB           17
#define ITEM_CATEGORY_ARMOR             1
#define MAG_POWER_MASK                  (127u << 18)
#define MAG_POWER_SHIFT                 18
#define MAG_GUARD_MASK                  (127u << 4)
#define MAG_GUARD_SHIFT                 4
#define MAG_MIND_MASK                   (127u << 24)
#define MAG_MIND_SHIFT                  24
#define MAG_HIT_MASK                    (254u << 10)
#define MAG_HIT_SHIFT                   11
#define ITEM_GRIND_MASK                 0xfe000000u
#define ITEM_GRIND_SHIFT                25

#define EQUIP_UNIT_SLOT_COUNT           4
#define EQUIP_ITEM_LIST_COUNT           5
#define EQUIP_ITEM_WORDS_TOTAL          20
#define EQUIP_BONUS_SLOT_COUNT          3
#define EQUIP_SPECIAL_BONUS_SLOT_COUNT  2
#define EQUIP_BONUS_HI_OFFSET           0x2c
#define WEAPON_BONUS_KIND_MASK          31
#define WEAPON_BONUS_SLOT2_OFFSET       44
#define BONUS_KIND_ATA                  2
#define BONUS_KIND_EVP                  3
#define BONUS_KIND_DFP                  4
#define BONUS_KIND_TECH_BOOST           29
#define BONUS_KIND_SPECIAL              0x2d
#define STATUS_IMMUNITY_FREEZE          37
#define STATUS_IMMUNITY_ALL             39
#define TECH_GROUP_NONE                 (-1)
#define TECH_CLASS_SCALE_UNITY          4096
#define TECH_CLASS_TYPE_FORCE           2
#define TECH_KIND_BASE_ID               19
#define TECH_KIND_ELEMENT_SLOTS         5
#define TECH_KIND_RESTA                 29
#define TECH_SLOT_COUNT                 11
#define UNIT_EFFECT_RANGE_BASE          41u
#define UNIT_EFFECT_RANGE_SPAN          2u

#define PARTY_TIER_COUNT                7
#define PARTY_REC_MEMBER_SLOTS          4
#define PARTY_REC_ENTRY_COUNT           20
#define PARTY_REC_MGR_SIZE              412u
#define PARTY_MEMBER_EMPTY              (-1)

#define TARGET_BOSS_MIN                 61
#define TARGET_BOSS_MAX                 68
#define TARGET_TRAP_BASE                52u
#define TARGET_TRAP_SPAN                2u
#define TARGET_FLAG_BIT16               16u
#define TARGET_GROUP_A_COUNT            8u
#define TARGET_GROUP_B_COUNT            3u
#define PARTY_STATUS_DISPATCH_COUNT     0x1b

#define DOOR_FX_CATEGORY_COUNT          3
#define DOOR_FX_PAIR_COUNT              2
#define DOOR_FX_TRIPLE_COUNT            3
#define STAGE_HOOK_SLOT_COUNT           4
#define STAGE_OBJ39_SIZE                48u
#define STAGE_OBJ39_KIND                39
#define COMBAT_ACTOR_EFFECT_SLOTS       3
#define COMBAT_HIT_EVENT_KIND           4
#define DAMAGE_SCALE_DENOM              100
#define STAGE_PARAM_SEL_MIN             5
#define STAGE_PARAM_SEL_MAX             7

#define WM_MEMBER_SLOT_COUNT            4
#define WM_SUBQUEUE_COUNT               3
#define WM_MODE_IDLE                    0u
#define WM_MODE_PARENT                  1u
#define WM_MODE_CHILD                   2u

/* ---- Subsystem 1: Combat/Event Effect Schedulers & Actor Flags ---- */
typedef struct PacketHdr8 {
    s8 tag0;                  /* +0x00 */
    s8 tag1;                  /* +0x01 */
    s16 code;                 /* +0x02 */
    u32 payload;              /* +0x04 */
} PacketHdr8;

typedef struct BurstWaveTable {
    s32 delays[BURST_WAVE_COUNT]; /* +0x00 */
} BurstWaveTable;

typedef struct EffectSpawnDesc {
    u8 category;              /* +0x00 */
    u8 effect_id;             /* +0x01 */
} EffectSpawnDesc;

typedef struct ActorFxWork {
    u8 _pad00[0x44];          /* +0x00..+0x43 */
    s32 scale;                /* +0x44 */
    u8 _pad48[0x04];          /* +0x48..+0x4b */
    s32 owner_param;          /* +0x4c */
    u8 _pad50[0x48];          /* +0x50..+0x97 */
    s32 priority;             /* +0x98 */
    u8 _pad9c[0x48];          /* +0x9c..+0xe3 */
    s32 flags;                /* +0xe4 */
} ActorFxWork;

typedef struct ActorFlagObj {
    u8 _pad00[0xe4];          /* +0x00..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    u32 actor_id;             /* +0xe8 (232) */
} ActorFlagObj;

/* ---- Subsystem 2: Character & Equipment Stat Calculator ---- */
typedef struct EquipItemKey {
    u8 bytes[4];              /* +0x00..+0x03 */
} EquipItemKey;

typedef struct EquipItemTail {
    s32 words[3];             /* +0x00..+0x0b */
} EquipItemTail;

typedef struct EquipItemSlot {
    EquipItemKey head;        /* +0x00..+0x03 */
    EquipItemTail tail;       /* +0x04..+0x0f */
} EquipItemSlot;

typedef struct EquipItemRaw {
    s32 words[4];             /* +0x00..+0x0f */
} EquipItemRaw;

typedef struct EquipSetRelation {
    s16 bonuses[5];           /* +0x00..+0x09: [0]=ATP, [1]=ATA, [2]=DFP, [3]=EVP, [4]=MST */
} EquipSetRelation;

typedef struct CharStatBlock {
    u8 _pad00[0x24];          /* +0x00..+0x23 */
    s8 race;                  /* +0x24 (36) */
    s8 gender;                /* +0x25 (37) */
    s8 class_type;            /* +0x26 (38) */
    u8 _pad27[0x19];          /* +0x27..+0x3f */
    u16 base_atp;             /* +0x40 (64) */
    u16 base_ata;             /* +0x42 (66) */
    u16 base_dfp;             /* +0x44 (68) */
    u16 base_evp;             /* +0x46 (70) */
    u16 base_mst;             /* +0x48 (72) */
    u16 max_hp;               /* +0x4a (74) */
    u8 base_pp;               /* +0x4c (76) */
    u8 _pad4d[0x07];          /* +0x4d..+0x53 */
    u8 mat_atp;               /* +0x54 (84) */
    u8 mat_ata;               /* +0x55 (85) */
    u8 mat_dfp;               /* +0x56 (86) */
    u8 mat_evp;               /* +0x57 (87) */
    u8 mat_mst;               /* +0x58 (88) */
    u8 mat_pp;                /* +0x59 (89) */
    u8 _pad5a;                /* +0x5a */
    u8 tech_levels[TECH_SLOT_COUNT]; /* +0x5b..+0x65 */
} CharStatBlock;

typedef struct StatMultTable {
    u8 atp_scale;             /* +0x00 */
    u8 mst_scale;             /* +0x01 */
    u8 ata_scale;             /* +0x02 */
} StatMultTable;

typedef struct MagItemDesc {
    u8 main_kind;             /* +0x00 */
    u8 sub_kind;              /* +0x01 */
    u8 _pad02[2];             /* +0x02..+0x03 */
    u32 stat_word0;           /* +0x04 */
    u32 stat_word1;           /* +0x08 */
} MagItemDesc;

typedef struct EquipBonusRecord {
    u16 header;               /* +0x00 */
    u16 bonus_lo : 13;        /* +0x02 bits 0..12 */
    u16 bonus_hi : 3;         /* +0x02 bits 13..15 */
    u32 primary_kind : 4;     /* +0x04 bits 0..3 */
    u32 primary_rest : 28;    /* +0x04 bits 4..31 */
} EquipBonusRecord;

typedef struct WeaponBonusRecord {
    u8 _pad00[0x10];          /* +0x00..+0x0f */
    u16 packed_kinds;         /* +0x10 (16) */
} WeaponBonusRecord;

typedef struct ArmorBonusRecord {
    u8 _pad00[6];             /* +0x00..+0x05 */
    s8 mod_value;             /* +0x06 */
    u8 _pad07;                /* +0x07 */
    u16 bonus_kind : 6;       /* +0x08 bits 0..5 */
    u16 bonus_rest : 10;      /* +0x08 bits 6..15 */
} ArmorBonusRecord;

typedef struct UnitBonusRecord {
    u8 low_bits : 5;          /* +0x00 bits 0..4 */
    u8 hi_kind : 3;           /* +0x00 bits 5..7 */
    s8 slot2_value;           /* +0x01 */
    u8 slot_kinds[3];         /* +0x02..+0x04 */
    s8 slot_values[8];        /* +0x05..+0x0c */
} UnitBonusRecord;

typedef struct ArmorDefInfo {
    u16 pad_lo : 5;           /* +0x00 bits 0..4 */
    u16 def_val : 10;         /* +0x00 bits 5..14 */
    u16 pad_hi : 1;           /* +0x00 bit 15 */
} ArmorDefInfo;

typedef struct ArmorEvpInfo {
    u16 header;               /* +0x00 */
    u16 evp_val : 10;         /* +0x02 bits 0..9 */
    u16 pad_hi : 6;           /* +0x02 bits 10..15 */
} ArmorEvpInfo;

typedef struct ArmorItemPacket {
    EquipItemKey key;         /* +0x00..+0x03 */
    u32 grind_word;           /* +0x04 */
} ArmorItemPacket;

typedef struct EquipQueryObj EquipQueryObj;

typedef struct EquipQueryVtbl {
    void (*v0)(void);
    void (*v1)(void);
    void (*v2)(void);
    void (*v3)(void);
    void (*get_equip)(EquipQueryObj *owner, EquipItemSlot *out_item);
} EquipQueryVtbl;

struct EquipQueryObj {
    EquipQueryVtbl *vtbl;     /* +0x00 */
};

/* ---- Subsystem 3: Party Record, Target Classifiers, Stage Hooks & Damage ---- */
typedef struct PartyTierDesc {
    u8 raw[8];                /* +0x00..+0x07 */
} PartyTierDesc;

typedef struct PartyRecEntry {
    u32 flags;                /* +0x00 */
    u16 counts[PARTY_REC_MEMBER_SLOTS]; /* +0x04..+0x0b */
    s8 members[PARTY_REC_MEMBER_SLOTS]; /* +0x0c..+0x0f */
    u8 state_a;               /* +0x10 */
    u8 state_b;               /* +0x11 */
    u16 reserved;             /* +0x12 */
} PartyRecEntry;              /* 0x14 (20) bytes */

typedef struct PartyRecSlotBlock {
    u8 _pad00[0x18];          /* +0x00..+0x17 */
    s8 member_slots[PARTY_REC_MEMBER_SLOTS]; /* +0x18..+0x1b */
} PartyRecSlotBlock;

typedef struct PartyRecMgr {
    u8 active_flag;           /* +0x00 */
    u8 _pad01[3];             /* +0x01..+0x03 */
    s32 active_idx;           /* +0x04 */
    u32 _pad08;               /* +0x08 */
    PartyRecEntry entries[PARTY_REC_ENTRY_COUNT]; /* +0x0c..+0x19b (400B) */
} PartyRecMgr;                /* 0x19c (412) bytes */

typedef struct TargetKindHolder {
    s8 kind_tag;              /* +0x00 */
} TargetKindHolder;

typedef struct TargetUnit {
    u8 _pad00[0x14];          /* +0x00..+0x13 */
    TargetKindHolder **kind_ref; /* +0x14 (20) */
    u8 _pad18[0x4c];          /* +0x18..+0x63 */
    u8 sub_info[0x30];        /* +0x64 (100) */
    u32 status_flags;         /* +0x94 (148) */
} TargetUnit;

typedef int (*PartyStatusQueryFn)(void *actor, int effect_id);

typedef struct PartyStatusHandler {
    PartyStatusQueryFn fn;    /* +0x00 */
    int effect_id;            /* +0x04 */
} PartyStatusHandler;

typedef struct DoorFxPair {
    s32 ids[DOOR_FX_PAIR_COUNT]; /* +0x00..+0x07 */
} DoorFxPair;

typedef struct DoorFxTriple {
    s32 ids[DOOR_FX_TRIPLE_COUNT]; /* +0x00..+0x0b */
} DoorFxTriple;

typedef struct DoorFxPos {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 z;                    /* +0x08 */
} DoorFxPos;

typedef struct StageHookObj StageHookObj;

typedef struct StageHookVtbl {
    int (*invoke)(StageHookObj *hook);
} StageHookVtbl;

struct StageHookObj {
    StageHookVtbl *vtbl;      /* +0x00 */
};

typedef struct StageObj39 {
    void *vtable;             /* +0x00 */
    u8 _body[0x2c];           /* +0x04..+0x2f */
} StageObj39;

typedef struct CombatHitActor {
    u8 _pad00[0xfc];          /* +0x00..+0xfb */
    s32 actor_slot;           /* +0xfc */
    u8 _pad100[0x58];         /* +0x100..+0x157 */
    u8 state_buf[0x60];       /* +0x158..+0x1b7 */
    void *fx_slots[COMBAT_ACTOR_EFFECT_SLOTS]; /* +0x1b8..+0x1c3 */
    u8 _pad1c4[0x88];         /* +0x1c4..+0x24b */
    u8 hit_ctx[4];            /* +0x24c..+0x24f */
} CombatHitActor;

typedef struct Vec3Int {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 z;                    /* +0x08 */
} Vec3Int;

typedef struct DamageSourceActor {
    u8 _pad00[0x5c];          /* +0x00..+0x5b */
    u16 primary_power;        /* +0x5c (92) */
    u16 secondary_power;      /* +0x5e (94) */
    u8 _pad60[0x194];         /* +0x60..+0x1f3 */
    s16 power_percent;        /* +0x1f4 (500) */
    s16 crit_flag;            /* +0x1f6 (502) */
} DamageSourceActor;

typedef struct DamagePacketOut {
    s32 valid;                /* +0x00 */
    u8 _pad04[0xa4];          /* +0x04..+0xa7 */
    u32 primary_dmg;          /* +0xa8 (168) */
    u32 secondary_dmg;        /* +0xac (172) */
    u32 effect_flags;         /* +0xb0 (176) */
    u32 status_flags;         /* +0xb4 (180) */
} DamagePacketOut;

typedef struct CombatTrackCtx {
    u8 _pad00[0xc0];          /* +0x00..+0xbf */
    s32 cached_tag;           /* +0xc0 (192) */
} CombatTrackCtx;

typedef struct CombatTagSource {
    void *_pad00[3];          /* +0x00..+0x0b */
    s8 *tag_ptr;              /* +0x0c */
} CombatTagSource;

typedef struct CombatTagOut {
    s32 _pad00[3];            /* +0x00..+0x0b */
    s32 tag_value;            /* +0x0c */
} CombatTagOut;

/* ---- Subsystem 4: Core Engine Task, RingBuf, Wireless, Input, Math & Save ---- */
typedef struct TaskObj TaskObj;

typedef struct TaskVtbl {
    void (*dtor)(TaskObj *obj);
    void (*destroy)(TaskObj *obj);
} TaskVtbl;

struct TaskObj {
    TaskVtbl *vtbl;           /* +0x00 */
};

typedef struct TaskLinkNode {
    void *_pad00[4];          /* +0x00..+0x0f */
    TaskObj *task;            /* +0x10 */
} TaskLinkNode;

typedef struct TaskListOwner {
    void *_pad00[7];          /* +0x00..+0x1b */
    TaskLinkNode *head;       /* +0x1c */
} TaskListOwner;

typedef struct NetRingBuf {
    s32 capacity_flags;       /* +0x00 */
    u8 *data;                 /* +0x04 */
    s32 capacity;             /* +0x08 */
    s32 read_pos;             /* +0x0c */
    s32 write_pos;            /* +0x10 */
    s32 last_read_pos;        /* +0x14 */
} NetRingBuf;

typedef struct NetPacketHeader {
    u8 word_count;            /* +0x00 */
} NetPacketHeader;

typedef struct WmSession {
    u32 _pad00[3];            /* +0x00..+0x0b */
    u8 member_flags[WM_MEMBER_SLOT_COUNT]; /* +0x0c..+0x0f */
    u32 _pad10;               /* +0x10 */
    s32 tx_state;             /* +0x14 (20) */
    s32 rx_state;             /* +0x18 (24) */
    u8 primary_queue[0x24];   /* +0x1c..+0x3f (28..63) */
    void *sub_queues[WM_SUBQUEUE_COUNT]; /* +0x40..+0x4b (64..75) */
    u32 mode;                 /* +0x4c (76 = word 19) */
    u32 _pad50[2];            /* +0x50..+0x57 */
    u32 send_done;            /* +0x58 (88 = word 22) */
} WmSession;

typedef struct PadStateBuf {
    u16 held_mask;            /* +0x00 */
} PadStateBuf;

typedef struct TouchStateBuf {
    u16 _pad00[8];            /* +0x00..+0x0f */
    u16 x;                    /* +0x10 */
    u16 y;                    /* +0x12 */
} TouchStateBuf;

typedef struct TouchRect {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 width;                /* +0x08 */
    s32 height;               /* +0x0c */
} TouchRect;

typedef struct Vec2Fx32 {
    fx32 x;                   /* +0x00 */
    fx32 y;                   /* +0x04 */
} Vec2Fx32;

typedef struct SaveCrcCtx {
    u8 _pad00[0x4c];          /* +0x00..+0x4b */
    u8 crc_table[4];          /* +0x4c */
} SaveCrcCtx;

/* ---- Global symbol bridges (exact twin relocation symbol names preserved) ---- */
#define g_BurstWaveDelays               D_020f58b4
#define g_DropCounter                   DAT_0211b274
#define g_DropCounterRaw                D_0211b274
#define g_UnitBonusIdMap                D_020f58f4
#define g_TechClassScaleTable           DAT_020f5914
#define g_StatusImmunityMap             D_020f5944
#define g_PartyTierFallback             DAT_020f5968
#define g_PartyTierTable                data_020f5978
#define g_PartyRecMgrInst               DAT_0211b278
#define g_TargetGroupBTags              DAT_020f59e0
#define g_TargetGroupATags              DAT_020f59ec
#define g_PartyStatusHandlers           D_020f5a0c
#define g_DoorFxPairs                   DAT_020f5ae8
#define g_DoorFxTriples                 DAT_020f5b00
#define g_StageParamTable               G_020F5B24
#define g_StageHookSlots                data_020fc854
#define g_StageHookRawSlots             G_020FC854
#define g_StageHookObjects              D_020fc854
#define g_StageObj39Vtable              DAT_020fc86c
#define g_TaskMgrInst                   DAT_0211b280
#define g_WmSessionInst                 DAT_0211b2bc
#define g_PadState                      DAT_0211b330
#define g_TouchState                    G_0211B360
#define g_ZarcVtable                    DAT_020fcb54

/* ---- Global extern declarations ---- */
extern const BurstWaveTable D_020f58b4;
extern s32 DAT_0211b274;
extern u32 D_0211b274;
extern s32 D_020f58f4[];
extern s16 DAT_020f5914[][6];
extern s8 D_020f5944[];
extern u8 DAT_020f5968[];
extern PartyTierDesc data_020f5978[];
extern PartyRecMgr *DAT_0211b278;
extern const s32 DAT_020f59e0[];
extern const s32 DAT_020f59ec[];
extern PartyStatusHandler D_020f5a0c[];
extern DoorFxPair DAT_020f5ae8[];
extern DoorFxTriple DAT_020f5b00[];
extern u32 G_020F5B24[];
extern u32 data_020fc854[];
extern u32 G_020FC854[];
extern StageHookObj *D_020fc854[];
extern u8 DAT_020fc86c[];
extern TaskObj *DAT_0211b280;
extern WmSession *DAT_0211b2bc;
extern PadStateBuf DAT_0211b330[];
extern TouchStateBuf G_0211B360[];
extern u8 DAT_020fcb54[];

/* ---- Batch 10D function symbol bridges (118 + ZARC_Dtor/ZARC_Delete = 120) ---- */
/* Subsystem 1: Combat/Event Effect Schedulers & Actor Flags (10) */
#define PacketHdr_Copy8                 FUN_020b51e8
#define EventSeq_ScheduleTripleHit      FUN_020b551c
#define EventSeq_ScheduleBurstWaves     FUN_020b559c
#define ActorFx_SpawnTimedEffect        FUN_020b56b4
#define ActorObj_SetVisibilityFlag      FUN_020b5ab8
#define ActorObj_NotifyFlag24           FUN_020b5ad8
#define ActorObj_ClearVisibilityFlag    FUN_020b5aec
#define ActorObj_SetParam24             FUN_020b5b10
#define DropCounter_GetTier             FUN_020b5b28
#define DropCounter_Increment           FUN_020b5b4c

/* Subsystem 2: Character & Equipment Stat Calculator (49) */
#define CharStat_GetBaseAtp             FUN_020b5c58
#define CharStat_CalcTotalDfp           FUN_020b5ce4
#define CharStat_GetRawDfp              FUN_020b5d44
#define CharStat_GetBaseMst             FUN_020b5e48
#define CharStat_GetBaseAta             FUN_020b5f50
#define CharStat_GetRawEvp              FUN_020b6028
#define CharStat_GetScaledAtp           FUN_020b60d8
#define MagStat_GetPowerBonus           FUN_020b6100
#define EquipBonus_GetKind              FUN_020b6170
#define EquipSlots_CopyUnitItem         FUN_020b61a8
#define EquipSet_GetAtpBonus            FUN_020b6264
#define CharStat_GetRawDfpAlt           FUN_020b63d0
#define MagStat_GetGuardBonus           FUN_020b63e0
#define EquipSet_GetDfpBonus            FUN_020b646c
#define CharStat_GetScaledMst           FUN_020b6568
#define MagStat_GetMindBonus            FUN_020b6590
#define EquipSet_GetMstBonus            FUN_020b65c8
#define WeaponBonus_GetKind             FUN_020b67c0
#define CharStat_GetScaledAta           FUN_020b67d8
#define MagStat_GetHitBonus             FUN_020b6800
#define ArmorBonus_GetAtaValue          FUN_020b681c
#define UnitBonus_CalcTotalAta          FUN_020b6850
#define UnitBonus_SumAtaFromList        FUN_020b6868
#define UnitRecord_GetBonusKind         FUN_020b68bc
#define UnitRecord_GetBonusValue        FUN_020b68d8
#define EquipSet_GetAtaBonus            FUN_020b68f8
#define ArmorStat_CalcDefValue          FUN_020b6940
#define CharStat_GetRawEvpAlt           FUN_020b6984
#define CharStat_GetZeroBonus           FUN_020b6994
#define ArmorBonus_GetEvpValue          FUN_020b6998
#define UnitBonus_CalcTotalEvp          FUN_020b69dc
#define UnitBonus_SumEvpFromList        FUN_020b69f4
#define EquipSet_GetEvpBonus            FUN_020b6a48
#define ArmorStat_CalcEvpValue          FUN_020b6a90
#define CharStat_GetElementResist       FUN_020b6d34
#define CharStat_HasStatusImmunity      FUN_020b6d7c
#define CharStat_HasAllStatusImmunity   FUN_020b6da4
#define CharStat_HasFreezeOrAllImmunity FUN_020b6db0
#define TechKind_GetGroupIndex          FUN_020b6f00
#define CharStat_GetTechClassScale      FUN_020b6fa0
#define TechKind_ToElementSlot          FUN_020b701c
#define CharStat_GetTechLevel           FUN_020b7030
#define CharStat_GetMaxPpRaw            FUN_020b7134
#define CharStat_GetRawMaxHp            FUN_020b721c
#define CharStat_GetSpecialEquipBonus   FUN_020b72a0
#define CharStat_GetMappedUnitBonus     FUN_020b7358
#define UnitEffect_IsSpecialSelector    FUN_020b745c
#define CharStatCalc_Delete             FUN_020b747c
#define CharStatCalc_Nop                FUN_020b7488

/* Subsystem 3: Party Record, Target Classifiers, Stage Hooks & Damage (38) */
#define PartyRec_GetTierDesc            FUN_020b748c
#define PartyRec_ResetEntry             FUN_020b74a8
#define PartyRec_ClearEntry             FUN_020b74cc
#define PartyRec_GetMemberSlot          FUN_020b769c
#define PartyRecMgr_ClearAll            FUN_020b7774
#define PartyRecMgr_GetEntry            FUN_020b7798
#define PartyRecMgr_Create              FUN_020b77a4
#define PartyRecMgr_Destroy             FUN_020b77c8
#define PartyRecMgr_GetInstance         FUN_020b77e4
#define Vec3Fx_CopyNormalize            FUN_020b78d0
#define TargetUnit_IsBossType           FUN_020b7b90
#define TargetUnit_IsTrapType           FUN_020b7ba8
#define TargetUnit_HasFlag16            FUN_020b7bbc
#define TargetUnit_IsGroupATag          FUN_020b7bd0
#define TargetUnit_IsGroupBTag          FUN_020b7bf8
#define TargetUnit_ResolveById          FUN_020b7c20
#define TargetUnit_IsActiveById         FUN_020b7c5c
#define TargetUnit_MatchesSubKind       FUN_020b7ed0
#define PartyStatus_DispatchQuery       FUN_020b7fdc
#define StageDoorFx_PlayCategory        FUN_020b800c
#define StageDoorFx_GetEntryList        FUN_020b8070
#define StageHookTable_Register         FUN_020b80ac
#define StageHookTable_Unregister       FUN_020b80c0
#define StageHookTable_ClearAll         FUN_020b80d8
#define StageHookTable_Invoke           FUN_020b80f0
#define StageObj39_Create               FUN_020b8338
#define StageObj39_Ctor                 FUN_020b8350
#define StageObj39_Dtor                 FUN_020b8368
#define StageObj39_Delete               FUN_020b8374
#define CombatActor_ApplyHitAndClear    FUN_020b860c
#define Vec3Int_Zero                    FUN_020b8dec
#define DamageInfo_BuildScaled          FUN_020b9260
#define DamageInfo_BuildDirect          FUN_020b92c8
#define DamageInfo_BuildHalfPrimary     FUN_020b9304
#define DamageInfo_BuildFull            FUN_020b933c
#define StageParam_GetModeValue         FUN_020b9810
#define CombatTrack_CacheInitialTag     FUN_020b99fc
#define CombatTrack_ExceedsCachedTag    FUN_020b9a2c

/* Subsystem 4: Core Engine Task, RingBuf, Wireless, Input, Math & Archive (23) */
#define TaskList_DestroyAll             FUN_020b9e9c
#define TaskList_Nop                    FUN_020b9eb8
#define TaskMgr_Dtor                    FUN_020ba054
#define TaskMgr_Delete                  FUN_020ba06c
#define TaskMgr_DestroyGlobal           FUN_020ba0a4
#define TaskMgr_HasActiveTask           FUN_020ba234
#define NetRing_WritePacket             FUN_020ba9cc
#define NetRing_ReadWrap                FUN_020baa54
#define WmSession_ResetQueues           FUN_020baca8
#define WmSession_StartParent           FUN_020baf70
#define WmSession_StartChild            FUN_020baf84
#define WmSession_Stop                  FUN_020baf98
#define WmSession_Nop                   FUN_020bafe8
#define WmSession_SendIfParent          FUN_020bb028
#define WmSession_OnSendComplete        FUN_020bb03c
#define InputPad_TestHeldMask           FUN_020bbfa8
#define InputTouch_IsInsideRect         FUN_020bc2ac
#define Vec2Fx_Sub                      FUN_020bc8fc
#define Vec2Fx_Cross                    FUN_020bc9c0
#define Vec2Fx_Dot                      FUN_020bf62c
/* ZARC_Dtor = FUN_020c3d04 and ZARC_Delete = FUN_020c3d18 come from psz_core.h */
#define SaveTask_CalcCrc32              FUN_020c4f10

/* ---- External engine / SDK callee bridges ---- */
#define FixedMath_Div                   FUN_0200a3a0
#define StageObjBase_Ctor               FUN_0203020c
#define StageObjBase_Dtor               FUN_020303bc
#define Actor_IsInactive                FUN_020375f0
#define EquipItem_IsEmpty               FUN_0203a1fc
#define ActorFx_ComputePos              FUN_02046020
#define ActorFx_ResolveParam            FUN_0204630c
#define ActorFx_ReleaseSlot             FUN_020472bc
#define ActorFx_Spawn                   FUN_02048d20
#define ActorFx_PlayAnim                FUN_02049944
#define ActorEventMgr_GetInstance       FUN_0204a580
#define ActorEventMgr_NotifyFlag        FUN_0204a63c
#define ActorEventMgr_SetParam          FUN_0204a6ac
#define DropCounter_IsEligible          FUN_0204dab0
#define EventTimer_Schedule             FUN_02050018
#define EventSeq_TripleHitCb            FUN_020b5564
#define EventSeq_BurstWaveCb            FUN_020b55ec
#define Crc32_UpdateTable               FUN_0205fe18
#define ActorId_IsValid                 FUN_02078188
#define ActorState_ResetBuf             FUN_0207f4fc
#define ActorSub_GetKind                FUN_0207f770
#define ItemDB_LookupArmorBonus         FUN_02084568
#define ItemDB_LookupEquipInfo          FUN_020845a8
#define ItemDB_LookupUnitBonus          FUN_020845fc
#define TechDB_GetMaxLevel              FUN_02084758
#define ItemDB_MapBonusValue            FUN_020848e0
#define EquipSet_LookupRelation         FUN_02084ad0
#define ActorMgr_ResolveById            FUN_0208555c
#define EquipBag_GetInstance            FUN_02086e3c
#define CombatHit_Submit                FUN_0208d7e4
#define EquipBag_GetUnitItem            FUN_020b091c
#define EquipBonus_GetValue             FUN_020b618c
#define CharStat_GatherEquipList        FUN_020b6200
#define CharStat_GetArmorBonusDfp       FUN_020b63fc
#define CharStat_GetEquipBaseDfp        FUN_020b64b4
#define CharStat_CalcResistBySlot       FUN_020b6c68
#define CharStat_SumEquipBonusKind      FUN_020b737c
#define CharStat_HasEquipEffect         FUN_020b73fc
#define PartyRecMgr_Init                FUN_020b74f0
#define TargetUnit_LookupById           FUN_020b7c38
#define TaskMgrBase_Dtor                FUN_020b9e28
#define TaskMgr_FindActive              FUN_020ba26c
#define ZarcBase_Close                  FUN_020ba494
#define TaskMem_Free                    FUN_020ba940
#define NetRing_WriteRaw                FUN_020ba9d8
#define NetRing_GetAvailable            FUN_020baa40
#define NetRing_Reset                   FUN_020bab74
#define WmDriver_StartParent            FUN_020bb240
#define WmDriver_StartChild             FUN_020bb288
#define WmDriver_Stop                   FUN_020bb2d0
#define WmDriver_SendPacket             FUN_020bbc80
#define StageFxMgr_GetInstance          FUN_02129ed4
#define StageFxMgr_TriggerAtPos         FUN_0212a3cc
#define StageFxMgr_PreloadEntry         FUN_0212a980

/* ---- External callee prototypes ---- */
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void FUN_0203020c(void *obj, void *init_arg, s32 kind);
extern void FUN_020303bc(void *obj);
extern s32 FUN_020375f0(void *actor);
extern s32 FUN_0203a1fc(void *item);
extern void FUN_02046020(void *owner, void *out_pos, const void *desc, s32 mode);
extern s32 FUN_0204630c(void *owner, const void *desc);
extern void FUN_020472bc(void *fx_slot);
extern ActorFxWork *FUN_02048d20(u8 fx_id, void *pos, s32 rot, void *owner,
                                 s32 param, s32 priority, s32 opt0, s32 opt1);
extern void FUN_02049944(ActorFxWork *fx, s32 anim_id);
extern void *FUN_0204a580(void);
extern void FUN_0204a63c(void *mgr, u32 actor_id, s32 event_id);
extern void FUN_0204a6ac(void *mgr, u32 actor_id, s32 event_id, u32 value);
extern s32 FUN_0204dab0(s32 drop_id);
extern s32 FUN_02050018(s32 delay, void (*cb)(void), s32 owner_id, s32 param);
extern void FUN_020b5564(void);
extern void FUN_020b55ec(void);
extern void FUN_0205fe18(void *table, u32 *crc, const void *data, u32 size);
extern s32 FUN_02078188(s32 actor_id);
extern void FUN_0207f4fc(void *state_buf);
extern s32 FUN_0207f770(void *sub_info);
extern ArmorBonusRecord *FUN_02084568(EquipItemKey *key);
extern void *FUN_020845a8(EquipItemKey *key);
extern UnitBonusRecord *FUN_020845fc(EquipItemKey *key);
extern s32 FUN_02084758(s32 tech_idx, s32 race, s32 class_type);
extern s32 FUN_020848e0(s32 kind, s32 raw_val);
extern EquipSetRelation *FUN_02084ad0(EquipItemKey *first, EquipItemKey *second);
extern void *FUN_0208555c(s32 actor_id);
extern void *FUN_02086e3c(void);
extern void FUN_0208d7e4(void *hit_ctx, s32 actor_slot, s16 damage, s32 opt, s32 kind);
extern EquipItemSlot *FUN_020b091c(void *bag, u32 slot_idx);
extern s32 FUN_020b618c(void *info, s32 slot_idx);
extern s32 FUN_020b6200(void *actor, void *out_list);
extern s32 FUN_020b63fc(void *actor);
extern s32 FUN_020b64b4(void *actor, void *armor, s32 mode);
extern s32 FUN_020b6c68(void *actor, void *equip_set, s32 elem_slot);
extern s32 FUN_020b737c(void *actor, void *equip_list, s32 bonus_kind);
extern s32 FUN_020b73fc(void *actor, s32 effect_id);
extern PartyRecMgr *FUN_020b74f0(PartyRecMgr *mgr);
extern void *FUN_020b7c38(s32 actor_id);
extern void FUN_020b9e28(void *mgr);
extern void *FUN_020ba26c(void *mgr);
extern void FUN_020ba494(void *zarc);
extern void FUN_020ba940(void *ptr);
extern s32 FUN_020ba9d8(void *ring, const void *src, s32 byte_len);
extern s32 FUN_020baa40(NetRingBuf *ring);
extern void FUN_020bab74(void *queue);
extern void FUN_020bb240(void);
extern void FUN_020bb288(void);
extern void FUN_020bb2d0(void);
extern s32 FUN_020bbc80(void *packet);
extern void *FUN_02129ed4(void);
extern void FUN_0212a3cc(void *mgr, s32 x, s32 z, s32 fx_id, u16 angle);
extern void FUN_0212a980(void *mgr, s32 fx_id);

/* ---- Batch 10D function prototypes ---- */
extern void FUN_020b51e8(PacketHdr8 *dst, const PacketHdr8 *src);
extern void FUN_020b551c(s32 ctx, s32 owner_id, s32 rate);
extern void FUN_020b559c(s32 ctx, s32 owner_id, s32 rate);
extern void FUN_020b56b4(void *ctx, void *owner, const EffectSpawnDesc *desc, s32 owner_param);
extern void FUN_020b5ab8(void *ctx, u32 target_id, ActorFlagObj *actor);
extern void FUN_020b5ad8(void *ctx, u32 target_id);
extern void FUN_020b5aec(void *ctx, u32 target_id, ActorFlagObj *actor);
extern void FUN_020b5b10(void *ctx, u32 target_id, u32 param_val);
extern s32 FUN_020b5b28(s32 drop_id);
extern void FUN_020b5b4c(s32 drop_id);

extern s32 FUN_020b5c58(CharStatBlock *stats);
extern s32 FUN_020b5ce4(CharStatBlock *stats, void *armor, MagItemDesc *mag, void *weapon, void *unit_list);
extern u32 FUN_020b5d44(CharStatBlock *stats);
extern s32 FUN_020b5e48(CharStatBlock *stats);
extern s32 FUN_020b5f50(CharStatBlock *stats);
extern u32 FUN_020b6028(CharStatBlock *stats);
extern s32 FUN_020b60d8(CharStatBlock *stats, const StatMultTable *mult);
extern u32 FUN_020b6100(void *ctx, const MagItemDesc *mag);
extern u32 FUN_020b6170(EquipBonusRecord *rec, s32 slot_mode);
extern s32 FUN_020b61a8(void *ctx, EquipItemSlot *out_slot, u32 slot_idx);
extern s32 FUN_020b6264(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key);
extern u32 FUN_020b63d0(CharStatBlock *stats);
extern u32 FUN_020b63e0(void *ctx, const MagItemDesc *mag);
extern s32 FUN_020b646c(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key);
extern s32 FUN_020b6568(CharStatBlock *stats, const StatMultTable *mult);
extern u32 FUN_020b6590(void *ctx, const MagItemDesc *mag);
extern s32 FUN_020b65c8(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key);
extern u32 FUN_020b67c0(WeaponBonusRecord *rec, s32 slot_idx);
extern s32 FUN_020b67d8(CharStatBlock *stats, const StatMultTable *mult);
extern u32 FUN_020b6800(void *ctx, const MagItemDesc *mag);
extern s32 FUN_020b681c(void *ctx, EquipItemKey *item_key);
extern u32 FUN_020b6850(void *actor);
extern s32 FUN_020b6868(void *ctx, EquipItemSlot *equip_slots);
extern u32 FUN_020b68bc(UnitBonusRecord *rec, s32 slot_idx);
extern s32 FUN_020b68d8(UnitBonusRecord *rec, s32 slot_idx);
extern s32 FUN_020b68f8(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key);
extern s32 FUN_020b6940(void *ctx, ArmorItemPacket *armor_pkt);
extern u32 FUN_020b6984(CharStatBlock *stats);
extern s32 FUN_020b6994(void);
extern s32 FUN_020b6998(void *ctx, EquipItemKey *item_key);
extern u32 FUN_020b69dc(void *actor);
extern s32 FUN_020b69f4(void *ctx, EquipItemSlot *equip_slots);
extern s32 FUN_020b6a48(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key);
extern s32 FUN_020b6a90(void *ctx, ArmorItemPacket *armor_pkt);
extern s32 FUN_020b6d34(void *actor, void *equip_set, s32 elem_idx);
extern s32 FUN_020b6d7c(void *actor, s32 status_idx);
extern s32 FUN_020b6da4(void *actor);
extern s32 FUN_020b6db0(void *actor);
extern s32 FUN_020b6f00(void *ctx, s32 tech_kind);
extern s32 FUN_020b6fa0(CharStatBlock *stats, s32 tech_kind);
extern s32 FUN_020b701c(void *ctx, s32 tech_kind);
extern s32 FUN_020b7030(CharStatBlock *stats, s32 tech_idx);
extern u32 FUN_020b7134(CharStatBlock *stats);
extern u32 FUN_020b721c(CharStatBlock *stats);
extern s32 FUN_020b72a0(EquipQueryObj *owner);
extern u32 FUN_020b7358(void *actor, u32 bonus_idx);
extern s32 FUN_020b745c(void *ctx, u32 effect_sel);
extern void *FUN_020b747c(void *calc);
extern void FUN_020b7488(void);

extern void *FUN_020b748c(s32 tier_idx);
extern void FUN_020b74a8(PartyRecEntry *entry);
extern void FUN_020b74cc(PartyRecEntry *entry);
extern s32 FUN_020b769c(PartyRecSlotBlock *block, s32 slot_idx);
extern void FUN_020b7774(PartyRecMgr *mgr);
extern PartyRecEntry *FUN_020b7798(PartyRecMgr *mgr, u32 entry_idx);
extern void FUN_020b77a4(void);
extern void FUN_020b77c8(void);
extern PartyRecMgr *FUN_020b77e4(void);
extern void FUN_020b78d0(VecFx32 *dst_vec, const VecFx32 *src_vec);
extern s32 FUN_020b7b90(TargetUnit *unit);
extern s32 FUN_020b7ba8(TargetUnit *unit);
extern s32 FUN_020b7bbc(TargetUnit *unit);
extern s32 FUN_020b7bd0(TargetUnit *unit);
extern s32 FUN_020b7bf8(TargetUnit *unit);
extern void *FUN_020b7c20(s32 actor_id);
extern s32 FUN_020b7c5c(s32 actor_id);
extern s32 FUN_020b7ed0(TargetUnit *unit, s32 expected_kind);
extern s32 FUN_020b7fdc(s32 handler_idx, s32 actor_id);
extern void FUN_020b800c(s32 fx_type, s32 chosen_idx, s32 cat_idx, const DoorFxPos *pos, u16 angle);
extern s32 FUN_020b8070(s32 **out_list, s32 *out_count, s32 fx_type, s32 cat_idx);
extern void FUN_020b80ac(s32 slot_idx, u32 hook_val);
extern void FUN_020b80c0(s32 slot_idx);
extern void FUN_020b80d8(void);
extern s32 FUN_020b80f0(s32 slot_idx);
extern StageObj39 *FUN_020b8338(void *init_arg);
extern StageObj39 *FUN_020b8350(StageObj39 *obj, void *init_arg);
extern StageObj39 *FUN_020b8368(StageObj39 *obj);
extern StageObj39 *FUN_020b8374(StageObj39 *obj);
extern void FUN_020b860c(CombatHitActor *actor, const s16 *dmg_ptr);
extern void FUN_020b8dec(Vec3Int *vec);
extern void FUN_020b9260(DamageSourceActor *src_actor, DamagePacketOut *pkt);
extern void FUN_020b92c8(DamageSourceActor *src_actor, DamagePacketOut *pkt);
extern void FUN_020b9304(DamageSourceActor *src_actor, DamagePacketOut *pkt);
extern void FUN_020b933c(DamageSourceActor *src_actor, DamagePacketOut *pkt);
extern u32 FUN_020b9810(s32 mode_sel);
extern void FUN_020b99fc(CombatTrackCtx *track, CombatTagSource *src_tag, CombatTagOut *out_tag);
extern s32 FUN_020b9a2c(CombatTrackCtx *track, s32 tag_val);

extern void FUN_020b9e9c(TaskListOwner *list_owner);
extern void FUN_020b9eb8(void);
extern void *FUN_020ba054(void *mgr);
extern void *FUN_020ba06c(void *mgr);
extern void FUN_020ba0a4(void);
extern s32 FUN_020ba234(void);
extern s32 FUN_020ba9cc(void *ring, const NetPacketHeader *pkt);
extern s32 FUN_020baa54(NetRingBuf *ring, u8 *dst_buf, s32 max_len);
extern void FUN_020baca8(WmSession *session);
extern void FUN_020baf70(WmSession *session);
extern void FUN_020baf84(WmSession *session);
extern void FUN_020baf98(WmSession *session);
extern void FUN_020bafe8(void);
extern s32 FUN_020bb028(WmSession *session, void *pkt);
extern void FUN_020bb03c(s32 status_code);
extern s32 FUN_020bbfa8(u32 button_mask);
extern s32 FUN_020bc2ac(const TouchRect *bounds);
extern void FUN_020bc8fc(Vec2Fx32 *out_diff, const Vec2Fx32 *lhs, const Vec2Fx32 *rhs);
extern void FUN_020bc9c0(fx32 *out_cross, const Vec2Fx32 *lhs, const Vec2Fx32 *rhs);
extern fx32 FUN_020bf62c(const Vec2Fx32 *lhs, const Vec2Fx32 *rhs);
extern ZARCArchive *FUN_020c3d04(ZARCArchive *zarc);
extern ZARCArchive *FUN_020c3d18(ZARCArchive *zarc);
extern u32 FUN_020c4f10(SaveCrcCtx *ctx, const void *buf, u32 byte_len);

#define ENG2_INIT_TIMED_FX(fx_work, param_val) \
    do { \
        if (fx_work) { \
            (fx_work)->priority = ACTOR_FX_PRIORITY_DEFAULT; \
            (fx_work)->scale = ACTOR_FX_SCALE_DEFAULT; \
            ActorFx_PlayAnim((fx_work), ACTOR_FX_ANIM_ID_DEFAULT); \
            if (!((fx_work)->flags & ACTOR_FX_FLAG_LOCK_OWNER)) \
                (fx_work)->owner_param = (param_val); \
        } \
    } while (0)

#endif /* PSZ_ENGINE_V2_H */
