/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * Batch 13D core engine subsystems (0x020b5a50..0x020c5168):
 * Equipment & Character Stat Calculator, Battle/Stage Camera & Task Tree,
 * Async Loader / RingBuffer / WM Wireless Transport, NavMesh / Geometry & DWC
 * Wi-Fi Session, 2D Collision Handle Table / Hit-Node Pool / Shapes,
 * Friend Roster / Profile & NitroSound Manager, 2D Resource Manager / Fade /
 * OAM / VRAM Pool / ZARC, and Text Formatting / Backup Save / LZ.
 */
#ifndef PSZ_ENGINE_V5_H
#define PSZ_ENGINE_V5_H

#include <psz_core.h>

typedef enum Eng5Bool {
    ENG5_FALSE = 0,
    ENG5_TRUE = 1
} Eng5Bool;

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free) ---- */
#define ENG5_VTBL_PTR(sym)                  ((const void *)(sym))
#define ENG5_VTBL_ADDR(sym)                 ((const void *)&(sym))
#define ENG5_FN_PTR(fn)                     ((void *)(fn))
#define ENG5_TO_PTR(sym)                    ((void *)(sym))
#define ENG5_U32_TO_PTR(val)                ((void *)(val))
#define ENG5_PTR_TO_U32(ptr)                ((u32)(ptr))
#define ENG5_U32_VAL(val)                   ((u32)(val))
#define ENG5_BYTE_TO_U8(val)                ((u8)(val))
#define ENG5_U16_FROM_S32(val)              ((u16)(val))
#define ENG5_S32_SUB_U32(a, b)              ((s32)((u32)(a) - (u32)(b)))
#define ENG5_S32_ADD_U32(a, b)              ((s32)((u32)(a) + (u32)(b)))
#define ENG5_ALIGN_UP_4(val)                (((val) + 3u) & ~3u)
#define ENG5_ALIGN_UP_32(val)               (((val) + 31u) & ~31u)
#define ENG5_FX_MUL(a, b)                   ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define ENG5_FX_MUL_U32(a, b)               ((u32)(((s64)(s32)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
#define ENG5_FX_PCT(val)                    (((u32)(val) << FX32_SHIFT) / 100u)
#define ENG5_ANGLE_TO_LUT(ang)              ((s32)((ang) >> 4))
#define ENG5_WEAPON_GRIND_BONUS(word4) \
    ((u8)((((s32)(word4) & (s32)0xfe000000u) >> 25) << 1))
#define ENG5_TECH_DISK_LEVEL(word4)         (((s32)(word4) & 0x3fc000) >> 14)
#define ENG5_IS_BIT_SET(val, mask)          (((val) & (mask)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_IS_NULL_PTR(ptr)               (((ptr) == 0) ? 1 : 0)
#define ENG5_IS_EMPTY_SLOT(ptr)             (!(ptr))
#define ENG5_EQ_BOOL(a, b)                  (((a) == (b)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_NE_BOOL(a, b)                  (((a) != (b)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_LT_BOOL(a, b)                  (((a) < (b)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_GE_BOOL(a, b)                  (((a) >= (b)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_U8_EQ_BOOL(val, expected)      (((u8)(val) == (expected)) ? ENG5_TRUE : ENG5_FALSE)
#define ENG5_VOLATILE_READ_S32(val)         (*(volatile s32 *)&(val))
#define ENG5_VOLATILE_READ_U32(val)         (*(volatile u32 *)&(val))
#define ENG5_HIT_DISP_PTR(node) \
    ((Vec2Fx *)(((s32)(node) + 0xc) & 0xffffffffffffffffULL))
#define ENG5_READ_WM_PACKET(ring)           ((WmPacketHeader *)RingBuf_ReadPacket(ring))
#define ENG5_CLEAR_ARRAY(dst, len)          crt_clear((u8 *)(dst), (len))
#define ENG5_STRNCPY(dst, src, len)         crt_strncpy((char *)(dst), (const char *)(src), (len))
#define ENG5_STRNCAT(dst, src, len)         crt_strncat((char *)(dst), (const char *)(src), (len))
#define ENG5_MEMCPY_RAW(dst, src, len)      crt_memcpy((void *)(dst), (const void *)(src), (len))
#define ENG5_MI_CPU_FILL_FAST(val, dst, sz) MI_CpuFillFast((void *)(val), (u32)(dst), (sz))
#define ENG5_SAFE_DESTROY_V1(obj) \
    do { if (obj) (obj)->vtbl->destroy(obj); } while (0)
#define ENG5_SAFE_FREE_ARRAY_2X(slot) \
    do { if (slot) { if (slot) { psz_delete_array(slot); (slot) = 0; } } } while (0)
#define ENG5_COPY_ITEM_DESC(dst, src) \
    do { \
        *(EquipItemKey *)(dst) = *(const EquipItemKey *)(src); \
        *(EquipItemTail *)((u8 *)(dst) + 4) = *(const EquipItemTail *)((const u8 *)(src) + 4); \
    } while (0)

static inline fx32 Eng5_FxMul(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + FX32_HALF) >> FX32_SHIFT);
}

/* ---- Domain constants ---- */
#define EQUIP_PAIR_SLOT_COUNT               2
#define EQUIP_PAIR_MODE_DISABLE             0
#define EQUIP_PAIR_MODE_ENABLE              1
#define EQUIP_PAIR_MODE_RESET               2

#define EQUIP_CAT_WEAPON                    0
#define EQUIP_CAT_UNIT                      2
#define EQUIP_UNIT_SLOT_COUNT               5
#define EQUIP_UNIT_EDIT_LIMIT               4
#define EQUIP_UNIT_SLOT_NONE                (-1)
#define EQUIP_ARMOR_EFFECT_COUNT            2
#define EQUIP_WEAPON_EFFECT_COUNT           3
#define EQUIP_UNIT_EFFECT_COUNT             3
#define EQUIP_SUBTYPE_SPECIAL_WEAPON        17
#define EQUIP_STAT_MASK_11BIT               2047

#define EQUIP_EFF_ATP                       1
#define EQUIP_EFF_DFP                       4
#define EQUIP_EFF_MST                       5
#define EQUIP_EFF_HP_MOD                    15
#define EQUIP_EFF_PP_MOD                    16
#define EQUIP_EFF_SPECIAL_28                28
#define EQUIP_EFF_SPECIAL_40                40
#define EQUIP_EFF_RANGE_MIN                 41u
#define EQUIP_EFF_RANGE_SPAN                2u
#define EQUIP_EFF_WEAPON_UNIT_45            45
#define EQUIP_EFF_ARMOR_WEAPON_46           46
#define EQUIP_ELEM_KIND_FALLBACK            29
#define EQUIP_ELEM_INDEX_FALLBACK           5

#define TECH_INDEX_MIN                      19
#define TECH_INDEX_MAX                      29
#define TECH_TYPE_MAX                       10
#define TECH_LEVEL_MIN                      1
#define TECH_LEVEL_MAX                      15

#define MATERIAL_CATEGORY_COUNT             8
#define MATERIAL_CATEGORY_RESET             8

#define BATTLE_REFLECT_SCALE                8192
#define BATTLE_REFLECT_TIMER_FRAMES         60

#define STAGE_CAM_NEAR_FX                   0x1000
#define STAGE_CAM_FAR_FX                    (0x4b << 14)
#define STAGE_CAM_SCALE_W                   0x1000
#define STAGE_RENDER_MASK_PROJ              0x50u
#define STAGE_RENDER_MASK_VIEW              0xe8u

#define ACTOR_GAUGE_MIN_LEVEL               10
#define ACTOR_GAUGE_RATIO_SCALE             1000
#define ACTOR_GAUGE_TIER_COUNT              6
#define ACTOR_GAUGE_MAX_VALUE               10000
#define ACTOR_FLAG_STAT_OVERRIDE            (1u << 16)

#define TASK_FLAG_DELETE                    0x01u
#define TASK_FLAG_DETACH                    0x04u
#define TASK_FLAG_SKIP_CHILDREN             0x08u
#define TASK_FLAG_ANY_PENDING               0x17u
#define TASK_FLAG_DESTROYED                 0x40u

#define ASYNC_STATE_READING                 1

#define WM_SEND_RINGBUF_SIZE                0x3fc
#define WM_PEER_RINGBUF_ALLOC_SIZE          0x24u
#define WM_PEER_QUEUE_COUNT                 3
#define WM_WORK_BUF_SIZE                    0x200u
#define WM_WORK_BUF_ALIGN                   0x20
#define WM_STATE_HOST                       1
#define WM_STATE_CLIENT                     2
#define WM_STATE_ERROR                      3
#define WM_MAX_PEERS                        4
#define WM_CTRL_PKT_CAT                     0
#define WM_CTRL_PKT_SUB                     1
#define WM_CTRL_PKT_WORDS                   2

#define DWC_STATE_IDLE                      0
#define DWC_STATE_STARTING                  1
#define DWC_STATE_LOGIN                     2
#define DWC_STATE_LOGIN_WAIT                3
#define DWC_STATE_READY                     4
#define DWC_STATE_POLL_A                    5
#define DWC_STATE_MATCH_A                   6
#define DWC_STATE_MATCH_B                   7
#define DWC_STATE_MATCH_C                   8
#define DWC_STATE_POLL_B                    9
#define DWC_STATE_IN_MATCH                  10
#define DWC_STATE_SHUTDOWN                  11
#define DWC_STATE_FATAL                     12
#define DWC_LOGIN_GAME_CODE                 0x2d0c
#define DWC_FRIEND_COUNT                    64
#define DWC_FRIEND_PAYLOAD_BYTES            0x14
#define DWC_STATUS_STR_MAX                  0xffu
#define DWC_KICK_PKT_BYTES                  8
#define DWC_ERR_ACT_DISCONNECT              1
#define DWC_ERR_ACT_RECONNECT               2
#define DWC_ERR_ACT_CLOSE                   3
#define DWC_ERR_ACT_RESET                   6
#define DWC_ERR_ACT_FATAL                   7

#define COL2D_SLOT_CAPACITY                 100
#define COL2D_HANDLE_INVALID                (-1)
#define COL2D_HIT_DIST_THRESHOLD            4
#define COL2D_POOL_NODE_COUNT               0x60
#define COL2D_POOL_OBJ_STRIDE               0x2c
#define COL2D_POOL_SHAPE_BYTES              0x1380
#define COL2D_POOL_OBJ_BYTES                0x1080
#define COL2D_POOL_NODE_BYTES               0x1c80

#define FRIEND_UID_MAX_ATTEMPTS             65
#define FRIEND_ROSTER_CAPACITY              64
#define FRIEND_PROFILE_NAME_LEN             8

#define SOUND_SLOT_COUNT                    3
#define SOUND_DEFAULT_VOLUME                127u
#define SOUND_ARCH_STRIDE                   0x94u

#define G2D_RES_SLOT_COUNT                  8
#define G2D_RES_HANDLE_INVALID              (-1)
#define G2D_PATH_MAX_LEN                    127u
#define G2D_LOAD_ALIGN                      (-32)
#define G2D_VRAM_SCREEN_BYTES               0x10400u

#define FADE_CHANNEL_COUNT                  3
#define FADE_MODE_AUTO                      0
#define FADE_MODE_IN                        1
#define FADE_MODE_OUT                       2
#define FADE_DIR_BLACK                      1
#define FADE_DIR_WHITE                      2
#define FADE_BRIGHTNESS_MIN                 (-16)
#define FADE_BRIGHTNESS_MAX                 16
#define FADE_STEP_SIZE                      4

#define VRAM_BANK_COUNT                     3
#define VRAM_NODES_PER_BANK                 8

#define ZARC_HEADER_WORDS                   6
#define ZARC_HEADER_BYTES                   24
#define ZARC_MAGIC_BYTES                    4

#define TEXT_FMT_BUF_SIZE                   64
#define TEXT_FMT_MAX_SCAN                   128
#define TEXT_ALIGN_RIGHT                    1
#define TEXT_ALIGN_LEFT                     2
#define TEXT_TAG_NARROW                     1

#define SAVE_ERR_CHECKSUM_MISMATCH          0x66
#define CARD_MEDIA_EEPROM                   1
#define CARD_MEDIA_FLASH                    2
#define CARD_CMD_READ                       6
#define CARD_CMD_WRITE_FLASH                7
#define CARD_CMD_WRITE_EEPROM               8
#define CARD_READ_RETRY                     1
#define CARD_WRITE_RETRY                    10
#define CARD_WRITE_MODE                     2

#define LZ_TAIL_STACK_LIMIT                 256u
#define LZ_TAIL_HEAP_ALIGN                  16u

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Shared polymorphic C vtable helpers ---- */
typedef struct Eng5Vtbl {
    void (*dtor)(void *self);
    void (*destroy)(void *self);
} Eng5Vtbl;

typedef struct Eng5VtblObj {
    const Eng5Vtbl *vtbl;
} Eng5VtblObj;

/* ---- Common MSL_C / runtime prototypes not in nitro_sdk.h ---- */
#define crt_memcpy            FUN_020014f4
#define crt_strncat           FUN_02003dd4
#define crt_fx_div_s32        FUN_0200a3a0
#define crt_construct_array   FUN_0200c394
#define crt_register_atexit   FUN_0200c594
#define psz_new_zeroed        FUN_020ba8a0
#define psz_free_checked      FUN_020ba8b4
#define psz_new_aligned       FUN_020ba8bc

extern void *FUN_020014f4(void *dst, const void *src, u32 len);
extern char *FUN_02003dd4(char *dst, const char *src, u32 len);
extern s32 FUN_0200a3a0(s32 numer, s32 denom);
extern void FUN_0200c394(void *base, s32 count, s32 stride, void (*ctor)(void), void (*dtor)(void));
extern void FUN_0200c594(void *obj, void *dtor_fn, void *link_node);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, u32 align);

/* ==========================================================================
 * Subsystem 1: Equipment & Character Stat Calculator (0x020b5a50..0x020b73fc)
 * ========================================================================== */

typedef struct EquipPairOwner {
    u8 _pad_00[0x14];
    void *primary_entry;                /* +0x14 */
    void *secondary_entry;              /* +0x18 */
} EquipPairOwner;

typedef struct EquipItemKey {
    u8 bytes[4];
} EquipItemKey;

typedef struct EquipItemTail {
    s32 words[3];
} EquipItemTail;

typedef struct EquipItemRaw {
    s32 words[4];
} EquipItemRaw;

typedef struct EquipItemRecord {
    EquipItemKey key;                   /* +0x00 */
    s32 payload[3];                     /* +0x04..+0x0f */
} EquipItemRecord;                      /* 16 bytes */

typedef struct EquipWeaponDesc {
    u8 category;                        /* +0x00 */
    u8 subtype;                         /* +0x01 */
    u8 tech_or_mat_id;                  /* +0x02 */
    u8 _pad_03;                         /* +0x03 */
    s32 attr_word;                      /* +0x04 */
    u8 _pad_08[8];
} EquipWeaponDesc;                      /* 16 bytes */

typedef struct EquipWeaponTableRow {
    u8 _pad_00[0x0a];
    u16 base_stat;                      /* +0x0a */
} EquipWeaponTableRow;

typedef struct EquipArmorTableRow {
    u8 _pad_00[0x0b];
    s8 effect_val_primary;              /* +0x0b */
    s8 effect_val_secondary;            /* +0x0c */
} EquipArmorTableRow;

typedef struct EquipConvertedItem {
    u8 _pad_00[4];
    u16 base_stat;                      /* +0x04 */
    u8 _pad_06[7];
    s8 slot_values[3];                  /* +0x0d..+0x0f */
    u8 _pad_10[8];
} EquipConvertedItem;                   /* 24 bytes */

typedef struct TechTableEntry {
    u8 primary_pct;                     /* +0x00 */
    u8 _pad_01[5];
    u8 secondary_pct;                   /* +0x06 */
    u8 _pad_07[5];
    u8 required_stat;                   /* +0x0c */
    u8 _pad_0d;
} TechTableEntry;                       /* 14 bytes */

typedef struct CharStatBlock {
    u8 _pad_00[0x0c];
    u16 max_hp;                         /* +0x0c (+0x3c in CharEquipCtx) */
    u16 max_pp;                         /* +0x0e (+0x3e in CharEquipCtx) */
    u8 _pad_10[0x06];
    u16 base_evp;                       /* +0x16 (+0x46 in CharEquipCtx) */
    u8 _pad_18[0x0a];
    u8 mat_hp_count;                    /* +0x22 (+0x52 in CharEquipCtx) */
    u8 mat_pp_count;                    /* +0x23 (+0x53 in CharEquipCtx) */
    u8 _pad_24[3];
    u8 bonus_evp;                       /* +0x27 (+0x57 in CharEquipCtx) */
    u8 _pad_28[2];
    u8 char_level;                      /* +0x2a (+0x5a in CharEquipCtx) */
    u8 tech_levels[11];                 /* +0x2b (+0x5b)..+0x35 (+0x65) */
    u8 _pad_36[2];                      /* +0x36..+0x37 -> 0x38 bytes */
} CharStatBlock;

typedef struct EquipBaseVtbl {
    void (*v0)(void *self);
    void (*v1)(void *self);
    s32 (*get_weapon)(void *self, void *out_item);
} EquipBaseVtbl;

typedef struct CharEquipCtx {
    const EquipBaseVtbl *vtbl;          /* +0x00 */
    u8 profile_key[0x20];               /* +0x04..+0x23 */
    s8 race_id;                         /* +0x24 (36) */
    u8 _pad_25;                         /* +0x25 */
    s8 class_id;                        /* +0x26 (38) */
    u8 _pad_27[9];                      /* +0x27..+0x2f */
    CharStatBlock stats;                /* +0x30 (48)..+0x67 */
    s32 item_db_handle;                 /* +0x68 (104) */
} CharEquipCtx;

typedef struct CharMaterialCtx {
    u8 _pad_00[0x52];
    u8 used_materials[8];               /* +0x52..+0x59 (82..89) */
} CharMaterialCtx;

typedef struct ClassMaterialLimits {
    s8 _pad_00[5];
    s8 max_total;                       /* +0x05 */
    s8 _pad_06[2];
} ClassMaterialLimits;

/* Subsystem 1 global */
extern s32 UNK_020f58fc[];
#define g_EquipElementEffectTable       UNK_020f58fc

/* Subsystem 1 external callees */
#define EquipItem_CopyDesc              FUN_02039534
#define EquipItem_IsEmpty               FUN_0203a1fc
#define EquipEntry_SetActive            FUN_0204c6c4
#define EquipEntry_Reset                FUN_0204c7ac
#define EquipItem_HasCategory           FUN_0204db98
#define EquipPair_HasPrimary            FUN_0204fbb4
#define EquipPair_HasSecondary          FUN_0204fbd0
#define CharStats_LoadBase              FUN_0206e930
#define CharStats_GetMaterialLimits     FUN_0206e98c
#define ItemDb_FindWeaponRow            FUN_02084568
#define ItemDb_FindArmorRow             FUN_020845a8
#define ItemDb_FindUnitRow              FUN_020845fc
#define ItemDb_ConvertItem              FUN_02084684
#define TechDb_GetMaxLevel              FUN_02084758
#define TechDb_GetEntry                 FUN_02084778
#define ItemEffect_ScaleValue           FUN_020848e0
#define GlobalEquip_GetState            FUN_02086e3c
#define Weapon_GetElementAdjust         FUN_02089928
#define GlobalEquip_GetTertiaryPtr      FUN_020b07b0
#define GlobalEquip_GetSecondaryPtr     FUN_020b0828
#define GlobalEquip_GetPrimaryPtr       FUN_020b08a0
#define EquipStat_ComputeTotalDfp       FUN_020b5ce4
#define EquipStat_GetAtpDescBonus       FUN_020b60d8
#define EquipStat_GetAtpMagBonus        FUN_020b6100
#define EquipArmor_GetEffectId          FUN_020b6170
#define EquipStat_GetAtpComboBonus      FUN_020b6264
#define EquipStat_GetAtpWeaponBase      FUN_020b62ac
#define EquipStat_GetMstDescBonus       FUN_020b6568
#define EquipStat_GetMstMagBonus        FUN_020b6590
#define EquipStat_GetMstComboBonus      FUN_020b65c8
#define EquipStat_GetMstWeaponBase      FUN_020b6610
#define EquipWeapon_GetEffectId         FUN_020b67c0
#define EquipStat_GetAtaDescBonus       FUN_020b67d8
#define EquipStat_GetAtaMagBonus        FUN_020b6800
#define EquipStat_GetAtaWeaponBonus     FUN_020b681c
#define EquipStat_GetAtaUnitBonus       FUN_020b6868
#define EquipUnit_GetEffectId           FUN_020b68bc
#define EquipUnit_GetEffectVal          FUN_020b68d8
#define EquipStat_GetAtaComboBonus      FUN_020b68f8
#define EquipStat_GetAtaArmorBonus      FUN_020b6940
#define EquipStat_GetEvpWeaponBonus     FUN_020b6998
#define EquipStat_GetEvpUnitBonus       FUN_020b69f4
#define EquipStat_GetEvpComboBonus      FUN_020b6a48
#define EquipStat_GetEvpArmorBonus      FUN_020b6a90
#define EquipItem_MapElementIndex       FUN_020b701c
#define TechStat_GetLearnedLevel        FUN_020b7030
#define EquipUnit_EffectTakesMax        FUN_020b745c

extern void FUN_02039534(void *dst, void *src);
extern s32 FUN_0203a1fc(void *item);
extern void FUN_0204c6c4(void *entry, s32 enable);
extern void FUN_0204c7ac(void *entry);
extern s32 FUN_0204db98(void *item, s32 category);
extern s32 FUN_0204fbb4(void *owner);
extern s32 FUN_0204fbd0(void *owner);
extern void FUN_0206e930(void *profile_key, s32 level, void *out_stats);
extern s32 FUN_0206e98c(void *out_limits);
extern EquipWeaponTableRow *FUN_02084568(void *key);
extern EquipArmorTableRow *FUN_020845a8(void *key);
extern void *FUN_020845fc(void *key);
extern s32 FUN_02084684(s32 db_handle, void *key, void *out_conv);
extern s32 FUN_02084758(s32 tech_type, s32 race_id, s32 class_id);
extern TechTableEntry *FUN_02084778(s32 group, s32 level);
extern s32 FUN_020848e0(s32 effect_id, s32 raw_val);
extern void *FUN_02086e3c(void);
extern s32 FUN_02089928(void *item, s32 mode);
extern EquipItemRaw *FUN_020b07b0(void *state);
extern EquipItemRaw *FUN_020b0828(void *state);
extern EquipItemRaw *FUN_020b08a0(void *state);
extern s32 FUN_020b5ce4(void *ctx, void *weapon, void *mag, void *armor, void *units);
extern s32 FUN_020b60d8(void *ctx, void *desc);
extern s32 FUN_020b6100(void *ctx, void *mag);
extern u32 FUN_020b6170(void *armor_row, s32 slot);
extern s32 FUN_020b6264(void *ctx, void *weapon, void *armor);
extern s32 FUN_020b62ac(void *ctx, void *weapon, s32 direct);
extern s32 FUN_020b6568(void *ctx, void *desc);
extern s32 FUN_020b6590(void *ctx, void *mag);
extern s32 FUN_020b65c8(void *ctx, void *weapon, void *armor);
extern s32 FUN_020b6610(void *ctx, void *weapon, s32 direct);
extern s32 FUN_020b67c0(void *conv, s32 slot);
extern s32 FUN_020b67d8(void *ctx, void *desc);
extern s32 FUN_020b6800(void *ctx, void *mag);
extern s32 FUN_020b681c(void *ctx, void *weapon);
extern s32 FUN_020b6868(void *ctx, void *units);
extern s32 FUN_020b68bc(void *unit_row, s32 slot);
extern s32 FUN_020b68d8(void *unit_row, s32 slot);
extern s32 FUN_020b68f8(void *ctx, void *weapon, void *armor);
extern s32 FUN_020b6940(void *ctx, void *armor);
extern s32 FUN_020b6998(void *ctx, void *weapon);
extern s32 FUN_020b69f4(void *ctx, void *units);
extern s32 FUN_020b6a48(void *ctx, void *weapon, void *armor);
extern s32 FUN_020b6a90(void *ctx, void *armor);
extern s32 FUN_020b701c(void *ctx, s32 kind);
extern s32 FUN_020b7030(void *ctx, s32 group);
extern s32 FUN_020b745c(void *ctx, s32 effect_id);

/* Batch 13D Subsystem 1 functions */
#define EquipPair_DispatchAction        FUN_020b5a50
#define EquipStat_PreviewAtpWithItem    FUN_020b5b64
#define EquipStat_ComputeTotalAtp       FUN_020b5be4
#define EquipStat_PreviewDfpWithItem    FUN_020b5c64
#define EquipStat_PreviewMstWithItem    FUN_020b5d54
#define EquipStat_ComputeTotalMst       FUN_020b5dd4
#define EquipStat_PreviewAtaWithItem    FUN_020b5e54
#define EquipStat_ComputeTotalAta       FUN_020b5eec
#define EquipStat_PreviewEvpWithItem    FUN_020b5f5c
#define EquipStat_ComputeTotalEvp       FUN_020b5fdc
#define EquipSlot_CopyPrimaryItem       FUN_020b6038
#define EquipSlot_CopySecondaryItem     FUN_020b6088
#define EquipStat_SumArmorEffectAtp     FUN_020b611c
#define EquipArmor_EvalEffectSlot       FUN_020b618c
#define EquipUnit_CollectAllSlots       FUN_020b6200
#define EquipUnit_SumEffectAtp          FUN_020b6248
#define EquipWeapon_GetGrindAtpBonus    FUN_020b6388
#define EquipStat_SumArmorEffectDfp     FUN_020b63fc
#define EquipUnit_SumEffectDfp          FUN_020b6450
#define EquipWeapon_GetBaseStat         FUN_020b64b4
#define EquipUnit_SumEffectMst          FUN_020b65ac
#define EquipWeapon_GetGrindMstBonus    FUN_020b66ec
#define EquipItem_GetElementScale       FUN_020b6724
#define EquipSlot_CopyTertiaryItem      FUN_020b6ad4
#define EquipStat_SumArmorEffectMst     FUN_020b6b24
#define EquipUnit_SumEffect28           FUN_020b6dd4
#define EquipUnit_SumEffect40           FUN_020b6df0
#define EquipUnit_SumEffectRange        FUN_020b6e0c
#define TechStat_GetPowerMultiplier     FUN_020b6f3c
#define TechDisk_CanLearn               FUN_020b707c
#define Material_CanUse                 FUN_020b70e8
#define EquipStat_SumArmorAndUnitEffect46 FUN_020b7144
#define EquipStat_SumWeaponEffect46     FUN_020b71b0
#define EquipStat_SumWeaponAndUnitEffect45 FUN_020b7224
#define CharStats_RefreshFromBase       FUN_020b72f8
#define EquipUnit_AggregateEffect       FUN_020b737c
#define EquipUnit_HasEffect             FUN_020b73fc

extern s32 FUN_020b618c(EquipArmorTableRow *armor_row, s32 slot);
extern s32 FUN_020b737c(void *ctx, EquipItemRecord *unit_slots, s32 effect_id);
#ifndef __cplusplus
extern s32 FUN_020b5fdc(CharEquipCtx *ctx, void *weapon, void *mag, void *armor, void *units);
extern s32 FUN_020b6200(void *ctx, EquipItemRecord *out_units);
#endif

/* ==========================================================================
 * Subsystem 2: Battle/Stage Camera, Actor Gauge & Task Tree
 *              (0x020b77f4..0x020b9f68)
 * ========================================================================== */

typedef struct BattleReflectOwner {
    u8 _pad_00[0x08];
    void *mover;                        /* +0x08 */
    u8 _pad_0c[0x34];
    VecFx32 center;                     /* +0x40 */
} BattleReflectOwner;

typedef struct BattleReflectTask {
    u8 _pad_00[0x08];
    s32 timer;                          /* +0x08 */
    BattleReflectOwner *owner;          /* +0x0c */
} BattleReflectTask;

typedef struct StageCameraCfg {
    u8 _pad_00[0x18];
    VecFx32 eye;                        /* +0x18 */
    VecFx32 target;                     /* +0x24 */
    VecFx32 up;                         /* +0x30 */
} StageCameraCfg;

typedef struct StageRenderFlags {
    u8 _pad_00[0x7c];
    u32 dirty_mask;                     /* +0x7c */
} StageRenderFlags;

typedef struct ActorGaugeTable {
    u16 level_scales[4];                /* +0x00..+0x07 */
    u8 _pad_08[0x40];
    u16 ratio_thresholds[6];            /* +0x48..+0x53 (72..83) */
    u16 tier_weights[6];                /* +0x54..+0x5f (84..95) */
    u8 _pad_60[0x21];
    u8 global_scale;                    /* +0x81 (129) */
} ActorGaugeTable;

typedef struct ActorGaugeState {
    u8 _pad_00[0x20];
    u8 base_stats[0xd8];                /* +0x20..+0xf7 */
    u32 state_flags;                    /* +0xf8 */
    u8 _pad_fc[0x58];
    s16 charge_value;                   /* +0x154 (340) */
    u8 _pad_156[0x4a];
    u8 rank_state[0x4c];                /* +0x1a0 (416)..+0x1eb */
    s32 override_stat;                  /* +0x1ec */
} ActorGaugeState;

typedef struct TaskNode {
    const void *vtbl;                   /* +0x00 */
    u32 flags;                          /* +0x04 */
    u32 serial_id;                      /* +0x08 */
    u32 reserved;                       /* +0x0c */
    struct TaskNode *prev;              /* +0x10 */
    struct TaskNode *next;              /* +0x14 */
    struct TaskNode *parent;            /* +0x18 */
    struct TaskNode *first_child;       /* +0x1c */
} TaskNode;

/* Subsystem 2 globals (exact twin symbols preserved) */
extern fx32 DAT_020fc794[4];
extern MtxFx44 DAT_02105724;
extern MtxFx43 DAT_02105768;
extern StageRenderFlags DAT_0210579c;
extern VecFx32 DAT_0210595c;
extern VecFx32 DAT_02105968;
extern VecFx32 DAT_02105974;
extern u8 DAT_020fc88c[];
extern u32 D_0211b27c;

#define g_StageOrthoBounds              DAT_020fc794
#define g_StageProjMtx                  DAT_02105724
#define g_StageViewMtx                  DAT_02105768
#define g_StageRenderState              DAT_0210579c
#define g_StageCamEye                   DAT_0210595c
#define g_StageCamUp                    DAT_02105968
#define g_StageCamTarget                DAT_02105974
#define g_TaskNodeVtbl                  DAT_020fc88c
#define g_TaskNodeNextId                D_0211b27c

/* Subsystem 2 external callees */
#define Vec3_CopyAlt                    FUN_02034680
#define Actor_IsIncapacitated           FUN_0203b41c
#define Actor_IsPlayerControlled        FUN_0203beb4
#define Stage_GetDifficultyRank         FUN_02085438
#define ActorRank_GetLevel              FUN_0208a094
#define Actor_GetGaugeTable             FUN_0209554c
#define BattleMover_SetTargetPos        FUN_020989b4
#define BattleTarget_QueryPos           FUN_02098ed0
#define ActorBase_GetStat               FUN_020b7134
#define TaskNode_DetachChildren         FUN_020b9e9c

extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern s32 FUN_0203b41c(void *actor);
extern s32 FUN_0203beb4(void *actor);
extern s32 FUN_02085438(void);
extern s32 FUN_0208a094(void *rank_state);
extern ActorGaugeTable *FUN_0209554c(void *actor);
extern void FUN_020989b4(void *mover, VecFx32 *pos);
extern s32 FUN_02098ed0(void *task, VecFx32 *out_pos);
extern s32 FUN_020b7134(void *base_stats);
extern void FUN_020b9e9c(void *node);

/* Batch 13D Subsystem 2 functions */
#define BattleTarget_ReflectAcrossCenter FUN_020b77f4
#define StageCamera_ApplyOrthoAndLookAt FUN_020b7b04
#define ActorGauge_AddDamageCharge      FUN_020b9730
#define ActorState_GetOverrideOrBaseStat FUN_020b97e4
#define TaskNode_Ctor                   FUN_020b9cb0
#define TaskNode_CtorAlt                FUN_020b9cf4
#define TaskTree_UpdateChildren         FUN_020b9ebc
#define TaskTree_PruneChildren          FUN_020b9f68

/* ==========================================================================
 * Subsystem 3: Async Loader, RingBuffer & WM Wireless Transport
 *              (0x020ba730..0x020bb054)
 * ========================================================================== */

typedef struct AsyncReadTask {
    u8 _pad_00[0x20];
    s32 state;                          /* +0x20 */
} AsyncReadTask;

typedef struct RingBuf {
    const Eng5Vtbl *vtbl;               /* +0x00 */
    u8 *data;                           /* +0x04 */
    s32 capacity;                       /* +0x08 */
    s32 read_off;                       /* +0x0c */
    s32 write_off;                      /* +0x10 */
    u32 _pad_14;                        /* +0x14 */
    void *wrap_buf;                     /* +0x18 */
    u32 _pad_1c;                        /* +0x1c */
    s32 overflow_err;                   /* +0x20 */
} RingBuf;                              /* 0x24 bytes */

typedef struct WmTransport {
    const void *vtbl;                   /* +0x00 */
    u8 _pad_04[0x08];                   /* +0x04..+0x0b */
    s8 peer_states[4];                  /* +0x0c..+0x0f */
    u8 _pad_10[0x04];                   /* +0x10..+0x13 */
    s32 tx_bytes;                       /* +0x14 */
    u8 _pad_18[0x04];                   /* +0x18 */
    RingBuf send_ring;                  /* +0x1c..+0x3f (0x24 bytes) */
    Eng5VtblObj *peer_rings[3];         /* +0x40..+0x4b */
    s32 state;                          /* +0x4c */
    void *work_buf;                     /* +0x50 */
    s16 flags_54;                       /* +0x54 */
    u16 _pad_56;                        /* +0x56 */
    s32 field_58;                       /* +0x58 */
} WmTransport;

typedef struct WmPacketHeader {
    u8 word_len;                        /* +0x00 */
    u8 sender_aid;                      /* +0x01 */
    u8 category;                        /* +0x02 */
    u8 subtype;                         /* +0x03 */
} WmPacketHeader;

typedef struct WmPeerStatePkt {
    u8 hdr[4];                          /* +0x00 */
    s8 peer_states[4];                  /* +0x04 */
} WmPeerStatePkt;

/* Subsystem 3 globals (exact twin symbols preserved) */
extern void *DAT_020fc8f4;
extern s32 D_020fc8f4;
extern WmTransport *DAT_0211b2bc;
extern s32 D_0211b2bc;

#define g_WmTransportVtbl               DAT_020fc8f4
#define g_WmTransportVtblDel            D_020fc8f4
#define g_WmTransportInstance           DAT_0211b2bc
#define g_WmTransportInstanceDel        D_0211b2bc

/* Subsystem 3 external callees */
#define AsyncTask_FinishAbort           FUN_020ba748
#define AsyncTask_CleanupStream         FUN_020ba768
#define RingBuf_Ctor                    FUN_020ba948
#define RingBuf_Dtor                    FUN_020ba984
#define RingBuf_WritePacket             FUN_020ba9cc
#define RingBuf_GetUsedBytes            FUN_020baa40
#define RingBuf_ReadPacket              FUN_020bab0c
#define WmTransport_ResetPeers          FUN_020baca8
#define WmTransport_OnRecvCallback      FUN_020bad50
#define WmTransport_PollLink            FUN_020baea8
#define WmTransport_HandlePeerCtrl      FUN_020bb098
#define WmDriver_Init                   FUN_020bb158
#define WmDriver_GetState               FUN_020bb30c
#define WmDriver_SetRecvCallback        FUN_020bb37c
#define WmDriver_Shutdown               FUN_020bbd78
#define NetBase_Ctor                    FUN_020bcdb4
#define NetBase_Dtor                    FUN_020bce18
#define NetBase_DeliverPacket           FUN_020bce24
#define NetBase_BroadcastPacket         FUN_020bce3c

extern void FUN_020ba748(void *task);
extern void FUN_020ba768(void *task);
extern void *FUN_020ba948(void *ring, s32 heap_arg, s32 capacity);
extern void FUN_020ba984(void *ring);
extern s32 FUN_020ba9cc(void *ring, void *pkt);
extern s32 FUN_020baa40(void *ring);
extern void *FUN_020bab0c(void *ring);
extern void FUN_020baca8(void *wm);
extern void FUN_020bad50(void);
extern void FUN_020baea8(void *wm);
extern void FUN_020bb098(void *wm, void *pkt);
extern void FUN_020bb158(s32 channel, s32 arg1, s32 arg2, s32 arg3);
extern u32 FUN_020bb30c(void);
extern void FUN_020bb37c(void (*cb)(void));
extern void FUN_020bbd78(void);
extern void FUN_020bcdb4(void *base);
extern void FUN_020bce18(void *base);
extern void FUN_020bce24(void *base, void *pkt);
extern void FUN_020bce3c(void *pkt);

/* Batch 13D Subsystem 3 functions */
#define AsyncTask_AbortIfReading        FUN_020ba730
#define RingBuf_Write                   FUN_020ba9d8
#define WmTransport_Ctor                FUN_020bab7c
#define WmTransport_Delete              FUN_020bac54
#define WmTransport_CheckActive         FUN_020bacdc
#define WmTransport_Update              FUN_020bacf8
#define WmTransport_DrainPeerQueue      FUN_020badc8
#define WmTransport_DrainClientQueue    FUN_020bae04
#define WmTransport_SendPacket          FUN_020bae44
#define WmTransport_BroadcastPeerState  FUN_020bb054

/* ==========================================================================
 * Subsystem 4: NavMesh / Geometry & DWC Wi-Fi Session (0x020bc6d4..0x020be304)
 * ========================================================================== */

typedef struct Vec2Fx {
    fx32 x;
    fx32 y;
} Vec2Fx;

typedef struct Vec2U32 {
    u32 x;
    u32 y;
} Vec2U32;

typedef struct NavMeshCreateArg {
    s32 kind;                           /* +0x00 */
    s32 node_cfg;                       /* +0x04 */
} NavMeshCreateArg;

typedef struct DwcGlobalSlot {
    s32 field_00;
    s32 field_04;
    s32 active_session;                 /* +0x08 */
} DwcGlobalSlot;

typedef struct DwcFriendPayload {
    s32 words[4];                       /* +0x00..+0x0f */
    s8 state_flag;                      /* +0x10 */
    s8 sub_flag;                        /* +0x11 */
    s16 meta_word;                      /* +0x12 */
} DwcFriendPayload;                     /* 0x14 (20) bytes */

typedef struct DwcFriendEntry {
    s8 status_code;                     /* +0x00 */
    s8 _pad_01;                         /* +0x01 */
    s8 joinable;                        /* +0x02 */
    s8 _pad_03;                         /* +0x03 */
    DwcFriendPayload payload;           /* +0x04..+0x17 */
} DwcFriendEntry;                       /* 0x18 (24) bytes */

typedef struct DwcKickPacket {
    s32 header_word;                    /* +0x00 */
    s8 target_aid;                      /* +0x04 */
    s8 padding[3];                      /* +0x05..+0x07 */
} DwcKickPacket;                        /* 8 bytes */

typedef struct DwcSession {
    const void *vtbl;                   /* +0x00 */
    u8 _pad_04[0x18];                   /* +0x04..+0x1b */
    s8 state;                           /* +0x1c */
    u8 _pad_1d[0x37];                   /* +0x1d..+0x53 */
    u8 dwc_work[0xe78];                 /* +0x54..+0xecb */
    u16 login_name[26];                 /* +0xecc..+0xeff */
    u8 self_status[0x38];               /* +0xf00..+0xf37 */
    Eng5VtblObj *sub_obj;               /* +0xf38 */
    u8 _pad_f3c[0x14];                  /* +0xf3c..+0xf4f */
    DwcFriendEntry *friend_entries;     /* +0xf50 */
    u8 _pad_f54[0x0a];                  /* +0xf54..+0xf5d */
    u16 cooldown_timer;                 /* +0xf5e */
} DwcSession;

/* Subsystem 4 globals (exact twin symbols preserved) */
extern void *DAT_0211b3a4;
extern s32 DAT_0211b3a8;
extern s32 DAT_0211b3a0;
extern s32 DAT_0211b3ac;
extern s32 DAT_020fc988;
extern s32 UNK_020fc988;
extern const void *D_020fc9f4;
extern DwcGlobalSlot D_0211b3bc;
extern const s32 DAT_020f5b30[];
extern char DAT_020f5b64[];

#define g_NavMeshFactoryPtr             DAT_0211b3a4
#define g_NavMeshFactoryInitFlags       DAT_0211b3a8
#define g_NavMeshFactoryStorage         DAT_0211b3a0
#define g_NavMeshFactoryAtexit          DAT_0211b3ac
#define g_Geom2dTriEps                  DAT_020fc988
#define g_Geom2dQuadEps                 UNK_020fc988
#define g_DwcSessionVtbl                D_020fc9f4
#define g_DwcSessionState               D_0211b3bc
#define g_DwcLoginConfig                DAT_020f5b30
#define g_DwcGameName                   DAT_020f5b64

/* Subsystem 4 external callees */
#define NetPkt_InitHeader               FUN_02036094
#define NetPkt_SetFields                FUN_020360a4
#define NavMeshFactory_Dtor             FUN_020bc74c
#define Geom2D_SubVec                   FUN_020bc8fc
#define Geom2D_CrossVec                 FUN_020bc9c0
#define NavMeshFactory_AllocNode        FUN_020bcaf0
#define DwcSession_CloseAll             FUN_020bd198
#define DwcSession_FinishShutdown       FUN_020bd1e8
#define DwcSession_TransmitMetered      FUN_020bd348
#define DwcSession_TransmitRaw          FUN_020bd3a0
#define DwcSession_PollReady            FUN_020bd3dc
#define DwcSession_PollMatching         FUN_020bd44c
#define DwcFriend_CopyPayload           FUN_020bd57c
#define DwcSession_OnLoginDone          FUN_020bd628
#define DwcSession_OnPeerKicked         FUN_020bdd0c
#define DwcFriend_GetRegionFlag         FUN_020be2d8
#define DwcFriend_SetStatusCode         FUN_020be2f4
#define DwcSession_RecoverError         FUN_020be37c
#define FriendMgr_GetProfileData        FUN_020c0724
#define FriendMgr_GetFriendList         FUN_020c072c
#define FriendMgr_GetInstance           FUN_020c0c0c
#define FriendMgr_ClearCache            FUN_020c0c40
#define TextTag_CopyNarrow              FUN_020c4450
#define DwcLib_GetLastError             FUN_020e04a4
#define DwcLib_GetErrorDetail           FUN_020e04b8
#define DwcLib_ClearError               FUN_020e0544
#define DwcLib_IsInetConnected          FUN_020e07a8
#define DwcLib_ProcessInet              FUN_020e07e0
#define DwcLib_CloseConnectionsAsync    FUN_020e09c8
#define DwcLib_InitFriendsMatch         FUN_020e0c50
#define DwcLib_ShutdownFriendsMatch     FUN_020e0df4
#define DwcLib_ProcessFriendsMatch      FUN_020e0ee4
#define DwcLib_LoginAsync               FUN_020e1098
#define DwcLib_CloseConnectionHard      FUN_020e143c
#define DwcLib_SetOwnStatusData         FUN_020e26a8
#define DwcLib_SetGameName              FUN_020e36d8

extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 cat, s32 sub, s32 bytes);
extern void FUN_020bc74c(void);
#ifndef __cplusplus
extern void FUN_020bc8fc(void *out, const void *a, const void *b);
extern void FUN_020bc9c0(s32 *out, const void *a, const void *b);
#endif
extern void FUN_020bd198(void *session);
extern void FUN_020bd1e8(void *session);
extern void FUN_020bd348(void *session, u8 *pkt);
extern void FUN_020bd3a0(void *session, u8 *pkt);
extern void FUN_020bd3dc(void *session);
extern void FUN_020bd44c(void *session);
extern void FUN_020bd57c(void *dst, const void *src);
extern void FUN_020bd628(void);
extern void FUN_020bdd0c(void *session, s32 peer_idx);
extern s32 FUN_020be2d8(const void *payload);
extern void FUN_020be2f4(void *entry, s32 status_code);
extern void FUN_020be37c(void *session);
extern s32 FUN_020c0724(void);
extern s32 FUN_020c072c(void);
extern void FUN_020c0c0c(void);
extern void FUN_020c0c40(void);
extern void FUN_020c4450(void *dst, void *src);
extern s32 FUN_020e04a4(s32 arg);
extern s32 FUN_020e04b8(s32 *out_code, s32 *out_type);
extern void FUN_020e0544(void);
extern s32 FUN_020e07a8(void);
extern void FUN_020e07e0(void *session);
extern s32 FUN_020e09c8(void *session);
extern void FUN_020e0c50(void *work, s32 profile, s32 game_code, s32 p3, s32 p4, s32 p5, s32 p6, s32 friend_list, s32 max_friends);
extern void FUN_020e0df4(void);
extern void FUN_020e0ee4(void);
extern void FUN_020e1098(void *name, s32 p1, void *cb, s32 p3);
extern void FUN_020e143c(u8 aid);
extern void FUN_020e26a8(const s8 *str, u32 aligned_len, const void *payload, s32 payload_len);
extern void FUN_020e36d8(s32 idx, const void *name, s32 len);

/* Batch 13D Subsystem 4 functions */
#define NavMesh_CreateNode              FUN_020bc6d4
#define Geom2D_PointInTriangle          FUN_020bc910
#define Geom2D_PointInQuad              FUN_020bca08
#define NetSession_NoOpA                FUN_020bce7c
#define NetSession_NoOpB                FUN_020bce80
#define DwcSession_Dtor                 FUN_020bd0dc
#define DwcSession_Delete               FUN_020bd138
#define DwcSession_Update               FUN_020bd244
#define DwcSession_SendPacket           FUN_020bd31c
#define DwcSession_SendPacketUnmetered  FUN_020bd380
#define DwcSession_StartLogin           FUN_020bd5a4
#define DwcSession_NoOpCallback         FUN_020bd830
#define DwcSession_KickPeer             FUN_020bdd60
#define DwcFriend_UpdateStatus          FUN_020be14c
#define DwcFriend_ApplyStatusChange     FUN_020be21c
#define DwcSession_PollError            FUN_020be304

extern void FUN_020bd5a4(DwcSession *session);
extern void FUN_020be21c(DwcFriendEntry *entry, s32 dwc_status, const DwcFriendPayload *payload, const void *self_status);
#ifndef __cplusplus
extern void FUN_020be304(DwcSession *session);
#endif

/* ==========================================================================
 * Subsystem 5: 2D Collision Handle Table, Hit-Node Pool & Shapes
 *              (0x020be4f8..0x020c0408)
 * ========================================================================== */

typedef struct Col2dSlot {
    u32 flags;                          /* +0x00 */
    u16 generation;                     /* +0x04 */
    u16 _pad_06;                        /* +0x06 */
    u32 group_mask;                     /* +0x08 */
    void *payload;                      /* +0x0c */
    u32 list_prev;                      /* +0x10 */
    u32 list_next;                      /* +0x14 */
} Col2dSlot;                            /* 0x18 (24) bytes */

typedef struct Col2dHandleTable {
    Col2dSlot slots[COL2D_SLOT_CAPACITY]; /* +0x000..+0x95f */
    s32 next_slot_idx;                  /* +0x960 */
} Col2dHandleTable;

typedef struct Col2dHitInfo {
    s32 flags;                          /* +0x00 */
    Vec2Fx disp;                        /* +0x04..+0x0b */
    s32 _pad_0c[13];                    /* +0x0c..+0x3f */
    s32 target_handle;                  /* +0x40 */
} Col2dHitInfo;

typedef struct Col2dHitNode {
    u8 active;                          /* +0x00 */
    u8 _pad_01[3];                      /* +0x01..+0x03 */
    struct Col2dHitNode *next;          /* +0x04 */
    Col2dHitInfo info;                  /* +0x08..+0x4b */
} Col2dHitNode;                         /* 0x4c bytes */

typedef struct Col2dHitOwner {
    s32 _pad_00;                        /* +0x00 */
    s32 self_handle;                    /* +0x04 */
} Col2dHitOwner;

typedef struct Col2dReciprocalPack {
    Col2dSlot *slot;                    /* +0x00 */
    u32 *hit_vec;                       /* +0x04 */
    u8 *contact_info;                   /* +0x08 */
    u8 contact_count;                   /* +0x0c */
} Col2dReciprocalPack;

typedef struct Col2dPool {
    u8 shape_used[COL2D_POOL_NODE_COUNT];     /* +0x0000 */
    u8 shape_buf[COL2D_POOL_SHAPE_BYTES];     /* +0x0060 */
    u8 obj_used[COL2D_POOL_NODE_COUNT];       /* +0x13e0 */
    u8 obj_buf[COL2D_POOL_OBJ_BYTES];         /* +0x1440 */
    Col2dHitNode *free_head;                  /* +0x24c0 */
    Col2dHitNode nodes[COL2D_POOL_NODE_COUNT];/* +0x24c4 */
} Col2dPool;

typedef struct Col2dShapeInner {
    s32 data[9];                        /* 36 bytes */
} Col2dShapeInner;

typedef struct Col2dShapeEntry {
    s32 kind;                           /* +0x00 */
    s32 flags;                          /* +0x04 */
    s32 layer;                          /* +0x08 */
    Col2dShapeInner inner;              /* +0x0c..+0x2f */
    s32 user_tag;                       /* +0x30 */
} Col2dShapeEntry;                      /* 0x34 (52) bytes */

typedef struct Col2dShapeSet {
    s32 header;                         /* +0x00 */
    Col2dShapeEntry *entries;           /* +0x04 */
    s32 entry_count;                    /* +0x08 */
    s32 bounds_a;                       /* +0x0c */
    s32 bounds_b;                       /* +0x10 */
    s32 bounds_c;                       /* +0x14 */
    s32 offset_x;                       /* +0x18 */
    s32 offset_y;                       /* +0x1c */
} Col2dShapeSet;

typedef struct Col2dCircle {
    Vec2Fx center;                      /* +0x00 */
    fx32 radius;                        /* +0x08 */
} Col2dCircle;

typedef struct Col2dObb {
    Vec2U32 center;                     /* +0x00 */
    Vec2U32 axis[2];                    /* +0x08..+0x17 */
    s32 extent[2];                      /* +0x18..+0x1f */
} Col2dObb;

typedef struct Col2dObbRaw {
    u32 center[2];                      /* +0x00 */
    u32 axis0[2];                       /* +0x08 */
    u32 axis1[2];                       /* +0x10 */
    u32 extent0;                        /* +0x18 */
    u32 extent1;                        /* +0x1c */
} Col2dObbRaw;

/* Subsystem 5 global */
extern Vec2U32 DAT_020f5be4[];
#define g_Col2dDefaultVecs              DAT_020f5be4

/* Subsystem 5 external callees */
#define Vec2_ScaleFx                    FUN_02034e98
#define Col2D_FindOwner                 FUN_020be550
#define Col2D_GetHitList                FUN_020be5ec
#define Col2D_ComputeAverageHit         FUN_020be6b4
#define Col2D_FillHitNode               FUN_020bec10
#define Col2D_AttachHitNode             FUN_020becac
#define Col2D_ResolveHandle             FUN_020bee50
#define Col2D_RelinkSlotGroup           FUN_020bf014
#define Col2D_ResetSlotFields           FUN_020bf060
#define Col2D_UnlinkSlot                FUN_020bf0b4
#define Col2D_GetPool                   FUN_020bf12c
#define Col2D_AllocShapeEntries         FUN_020bf1e0
#define Col2D_ReleaseShapeObj           FUN_020bf278
#define Col2D_AllocHitNode              FUN_020bf29c
#define Col2D_ShapeObjCtor              FUN_020bf2d8
#define Col2D_ShapeObjDtor              FUN_020bf2fc
#define Col2D_ShapeObjTeardown          FUN_020bf30c
#define Vec2_Sub                        FUN_020bf618
#define Vec2_Dot                        FUN_020bf62c
#define Vec2_Add                        FUN_020bf66c
#define Vec2_Normalize                  FUN_020bfa04
#define Math_AbsS32                     FUN_020c1334

extern void FUN_02034e98(void *vec, fx32 scale);
extern Col2dHitOwner *FUN_020be550(s32 mgr, s32 handle);
extern Col2dHitNode *FUN_020be5ec(s32 mgr, s32 handle);
extern void FUN_020be6b4(s32 mgr, s32 handle, void *out_avg);
extern void FUN_020bec10(s32 ctx, void *node, u8 cnt_a, u32 *vec_a, u8 *cur_b, u8 cnt_b, void *payload_b);
extern void FUN_020becac(s32 ctx, void *slot, void *node);
extern Col2dSlot *FUN_020bee50(void *table, u32 handle);
extern void FUN_020bf014(void *table, Col2dSlot *slot, s32 group);
extern void FUN_020bf060(void *slot);
extern void FUN_020bf0b4(void *slot);
extern Col2dPool *FUN_020bf12c(void);
extern Col2dShapeEntry *FUN_020bf1e0(Col2dPool *pool, s32 count);
extern void FUN_020bf278(Col2dPool *pool, void *shape_obj);
extern Col2dHitNode *FUN_020bf29c(Col2dPool *pool);
extern void FUN_020bf2d8(void);
extern void FUN_020bf2fc(void);
extern void FUN_020bf30c(void *shape_obj);
extern void FUN_020bf618(void *out, const void *a, const void *b);
extern fx32 FUN_020bf62c(const void *a, const void *b);
extern void FUN_020bf66c(void *out, const void *a, const void *b);
extern void FUN_020bfa04(void *vec);
extern s32 FUN_020c1334(s32 val);

/* Batch 13D Subsystem 5 functions */
#define Col2D_SetSlotGroup              FUN_020be4f8
#define Col2D_HasSignificantHit         FUN_020be610
#define Col2D_RecordReciprocalHit       FUN_020beb84
#define Col2D_AllocHandle               FUN_020bed4c
#define Col2D_ClearSlot                 FUN_020bf078
#define Col2D_PoolInit                  FUN_020bf138
#define Col2D_FreeHitNode               FUN_020bf2bc
#define Col2D_ShapeSetEntries           FUN_020bf3ac
#define Col2D_MergeBoundingCircles      FUN_020bf470
#define Col2D_RayCircleIntersect        FUN_020bf584
#define Col2D_TestCircleCircle          FUN_020bf938
#define Col2D_TestObbObb                FUN_020c024c
#define Col2D_ClosestPointOnObb         FUN_020c0408

extern void FUN_020bf2bc(Col2dPool *pool, Col2dHitNode *node);

/* ==========================================================================
 * Subsystem 6: Friend Roster / Save Profile & NitroSound Manager
 *              (0x020c0598..0x020c16e8)
 * ========================================================================== */

typedef struct ProfileName9 {
    u16 chars[9];
} ProfileName9;

typedef struct ProfileName10 {
    ProfileName9 base;                  /* +0x00..+0x11 */
    u16 tail;                           /* +0x12 */
} ProfileName10;                        /* 20 bytes */

typedef struct DsOwnerInfo {
    u32 header;                         /* +0x00 */
    ProfileName10 nickname;             /* +0x04..+0x17 */
    u32 rest[15];                       /* +0x18..+0x53 */
} DsOwnerInfo;                          /* 84 bytes (21 words) */

typedef struct FriendKey12 {
    u8 raw[12];
} FriendKey12;

typedef struct FriendRecord {
    u32 flags;                          /* +0x00 */
    u16 _pad_04;                        /* +0x04 */
    vu16 uid;                           /* +0x06 */
    u64 friend_id;                      /* +0x08 */
    u8 rest[36];                        /* +0x10..+0x33 */
} FriendRecord;                         /* 52 bytes */

typedef struct FriendSaveState {
    u16 next_uid;                       /* +0x00 */
    u16 _pad_02;                        /* +0x02 */
    ProfileName10 player_name;          /* +0x04..+0x17 */
    u8 login_key[0x40];                 /* +0x18..+0x57 */
    FriendKey12 keys[FRIEND_ROSTER_CAPACITY];   /* +0x58..+0x357 */
    FriendRecord records[FRIEND_ROSTER_CAPACITY]; /* +0x358..+0x1057 */
} FriendSaveState;

typedef struct SoundFadeSlot {
    s32 track_id;                       /* +0x00 */
    s32 remain_frames;                  /* +0x04 */
    u32 handle;                         /* +0x08 */
} SoundFadeSlot;                        /* 12 bytes */

typedef struct SoundOneShotSlot {
    s32 track_id;                       /* +0x00 */
    u32 active_flag;                    /* +0x04 */
} SoundOneShotSlot;                     /* 8 bytes */

typedef struct SoundMgr {
    const void *vtbl;                   /* +0x00 */
    void *main_heap_buf;                /* +0x04 */
    void *main_snd_heap;                /* +0x08 */
    s32 bank_count;                     /* +0x0c */
    void **bank_buffers;                /* +0x10 */
    void **bank_heaps;                  /* +0x14 */
    void *field_18;                     /* +0x18 */
    void *bank_states;                  /* +0x1c */
    u8 archive_area[0x94];              /* +0x20..+0xb3 */
    void *archive_slots;                /* +0xb4 */
    u32 bgm_handle;                     /* +0xb8 */
    u32 se_handle;                      /* +0xbc */
    u32 strm_handle;                    /* +0xc0 */
    SoundFadeSlot fade_slots[SOUND_SLOT_COUNT];       /* +0xc4..+0xe7 */
    SoundOneShotSlot oneshot_slots[SOUND_SLOT_COUNT]; /* +0xe8..+0xff */
    u32 bgm_vol;                        /* +0x100 */
    u32 se_vol;                         /* +0x104 */
    u32 strm_vol;                       /* +0x108 */
    u32 paused;                         /* +0x10c */
} SoundMgr;

/* Subsystem 6 globals (exact twin symbols preserved) */
extern FriendSaveState DAT_0211b3ec;
extern u8 DAT_0211b404[];
extern FriendKey12 DAT_0211b444[FRIEND_ROSTER_CAPACITY];
extern FriendRecord DAT_0211b744[FRIEND_ROSTER_CAPACITY];
extern s32 DAT_020fca28[];
extern s32 data_020fca28[];
extern u8 DAT_020fca6c[];
extern SoundMgr *DAT_0211c85c;

#define g_FriendSaveState               DAT_0211b3ec
#define g_FriendLoginKey                DAT_0211b404
#define g_FriendKeyTable                DAT_0211b444
#define g_FriendRecordTable             DAT_0211b744
#define g_FriendSaveSlotStatus          DAT_020fca28
#define g_FriendSaveSlotResult          data_020fca28
#define g_SoundMgrVtbl                  DAT_020fca6c
#define g_SoundMgrInstance              DAT_0211c85c

/* Subsystem 6 external callees */
#define NNS_SndInit                     FUN_0200d460
#define NNS_SndMain                     FUN_0200d4e8
#define NNS_SndPlayerStopSeq            FUN_0200d74c
#define NNS_SndHandleInit               FUN_0200d7ac
#define NNS_SndHeapCreate               FUN_0200f048
#define NNS_SndStrmHandleInit           FUN_020103d0
#define OS_GetOwnerInfo                 FUN_02068510
#define FriendRecord_SetComment         FUN_020c06ac
#define SoundFadeSlot_Init              FUN_020c14e0
#define ProfileName_Sanitize            FUN_020c3768
#define SaveMgr_IsReady                 FUN_020c4848
#define SaveMgr_StartAsyncLoad          FUN_020c4870
#define DwcFriendKey_IsValid            FUN_020dd6c4
#define DwcFriendKey_IsDirty            FUN_020dd7cc
#define DwcFriendKey_ClearDirty         FUN_020dd7e4
#define DwcFriendKey_Equals             FUN_020dd920

extern void FUN_0200d460(void);
extern void FUN_0200d4e8(void);
extern void FUN_0200d74c(void *handle, s32 fade_frames);
extern void FUN_0200d7ac(void *handle);
extern void *FUN_0200f048(void *buf, u32 size);
extern void FUN_020103d0(void *strm_handle);
extern void FUN_02068510(void *owner_info);
extern void FUN_020c06ac(void *rec, const void *text);
extern void FUN_020c14e0(void *slot);
extern void FUN_020c3768(void *name);
extern s32 FUN_020c4848(void);
extern s32 FUN_020c4870(s32 slot, void *dst, s32 *out_status);
extern s32 FUN_020dd6c4(const void *key);
extern s32 FUN_020dd7cc(void *login_key);
extern void FUN_020dd7e4(void *login_key);
extern s32 FUN_020dd920(const void *a, const void *b);

/* Batch 13D Subsystem 6 functions */
#define FriendRoster_AllocUniqueId      FUN_020c0598
#define FriendProfile_InitDefaultName   FUN_020c0734
#define FriendRoster_UpdateByKey        FUN_020c0ed0
#define FriendSave_BeginAsyncLoad       FUN_020c1234
#define SoundMgr_Ctor                   FUN_020c14f0
#define SoundMgr_Update                 FUN_020c1668
#define SoundMgr_AllocArchiveBanks      FUN_020c16e8

/* ==========================================================================
 * Subsystem 7: 2D Resource Manager, Fade, OAM Renderer, VRAM Bank Pool
 *              & ZARC (0x020c2090..0x020c3ca0)
 * ========================================================================== */

typedef struct G2dResSlotRecord {
    s32 node_ptr;                       /* +0x00 */
    s32 reserved;                       /* +0x04 */
    s32 active_id;                      /* +0x08 (-1 if free) */
} G2dResSlotRecord;

typedef struct G2dResMgrTable {
    G2dResSlotRecord **slots;           /* +0x00 */
} G2dResMgrTable;

typedef struct G2dResMgrOwner {
    u8 _pad_00[0x50];
    u32 canceled;                       /* +0x50 */
} G2dResMgrOwner;

typedef struct G2dPalHeader {
    u32 _pad_00[2];
    u32 byte_size;                      /* +0x08 */
} G2dPalHeader;

typedef struct G2dScrnHeader {
    u32 _pad_00[4];
    u32 byte_size;                      /* +0x10 */
} G2dScrnHeader;

typedef struct G2dResBundle {
    void *char_buf;                     /* +0x00 */
    void *scrn_buf;                     /* +0x04 */
    void *pal_buf;                      /* +0x08 */
    void *char_data;                    /* +0x0c */
    G2dScrnHeader *scrn_data;           /* +0x10 */
    G2dPalHeader *pal_data;             /* +0x14 */
    u32 scrn_extra;                     /* +0x18 */
    u32 char_extra;                     /* +0x1c */
    u32 _pad_20[6];                     /* +0x20..+0x37 (total 56 bytes) */
} G2dResBundle;

typedef struct G2dAsyncResSlots {
    u32 buf_chan2;                      /* +0x00 */
    u32 buf_chan0;                      /* +0x04 */
    u32 buf_chan1;                      /* +0x08 */
    u32 _pad_0c[8];
    u32 task_chan2;                     /* +0x2c (word 11) */
    u32 task_chan0;                     /* +0x30 (word 12) */
    u32 task_chan1;                     /* +0x34 (word 13) */
} G2dAsyncResSlots;

typedef struct G2dBgLayerData {
    u32 chan0_ready;                    /* +0x00 */
    u32 chan1_ready;                    /* +0x04 */
    u32 chan2_ready;                    /* +0x08 */
    void *buf_chan2;                    /* +0x0c */
    void *buf_chan0;                    /* +0x10 */
    void *buf_chan1;                    /* +0x14 */
    void *pal_data;                     /* +0x18 */
    void *char_data;                    /* +0x1c */
    void *scrn_data;                    /* +0x20 */
    void *char_extra_data;              /* +0x24 */
    u32 _pad_28[5];
    u32 task_chan0;                     /* +0x3c */
    u32 task_chan1;                     /* +0x40 */
    u32 _pad_44;                        /* +0x44 */
    u32 char_base;                      /* +0x48 */
    u32 scrn_base;                      /* +0x4c */
    u32 vram_char_size;                 /* +0x50 (word 20) */
    u32 vram_scrn_size;                 /* +0x54 */
    u32 target_bg;                      /* +0x58 */
} G2dBgLayerData;

typedef struct G2dBgLayerOwner {
    G2dBgLayerData *data;               /* +0x00 */
} G2dBgLayerOwner;

typedef struct G2dBgLayerOwnerVolatile {
    G2dBgLayerData *volatile data;      /* +0x00 */
} G2dBgLayerOwnerVolatile;

typedef struct G2dOamItem {
    u16 cell_idx;                       /* +0x00 */
    u16 rot_angle;                      /* +0x02 */
    u32 _pad_04;                        /* +0x04 */
    u32 pos_x;                          /* +0x08 */
    u32 pos_y;                          /* +0x0c */
} G2dOamItem;

typedef struct G2dOamResource {
    u8 _pad_00[0x14];
    void *cell_bank;                    /* +0x14 (20) */
    u8 image_proxy[0x24];               /* +0x18 (24)..+0x3b */
    u8 palette_proxy[0x10];             /* +0x3c (60) */
} G2dOamResource;

typedef struct G2dDisplayFlags {
    u32 main_enabled;                   /* +0x00 */
    u32 oam_enabled;                    /* +0x04 */
} G2dDisplayFlags;

typedef struct VramPoolNode {
    u32 base;                           /* +0x00 */
    u32 used;                           /* +0x04 */
    u32 size;                           /* +0x08 */
    u32 reserved;                       /* +0x0c */
    struct VramPoolNode *next;          /* +0x10 */
    struct VramPoolNode *prev;          /* +0x14 */
    u32 active;                         /* +0x18 */
    u32 bank;                           /* +0x1c */
} VramPoolNode;

typedef struct VramBankPool {
    VramPoolNode *tail[VRAM_BANK_COUNT];
    VramPoolNode nodes[VRAM_BANK_COUNT][VRAM_NODES_PER_BANK];
} VramBankPool;

/* Subsystem 7 globals (exact twin symbols preserved) */
extern char DAT_0211c864[];
extern const char DAT_020fcac8[];
extern const char DAT_020fcad0[];
extern const char DAT_020fcad8[];
extern u8 DAT_020fcae0[];
extern u8 DAT_020fcae8[];
extern u8 DAT_020fcaf0[];
extern s32 D_0211c8e4[FADE_CHANNEL_COUNT];
extern s32 DAT_0211c8e4[FADE_CHANNEL_COUNT];
extern s32 D_020fcb14[FADE_CHANNEL_COUNT];
extern s32 DAT_020fcb14[FADE_CHANNEL_COUNT];
extern G2dDisplayFlags DAT_020fcb20;
extern u8 DAT_0211c9b8[];
extern s16 DAT_020ed83c[];
extern u8 DAT_020fcb54[];
extern u8 DAT_020fcb5c[];

#define g_G2dPathScratch                DAT_0211c864
#define g_G2dExtScrn                    DAT_020fcac8
#define g_G2dExtChar                    DAT_020fcad0
#define g_G2dExtPal                     DAT_020fcad8
#define g_G2dExtAsync0                  DAT_020fcae0
#define g_G2dExtAsync1                  DAT_020fcae8
#define g_G2dExtAsync2                  DAT_020fcaf0
#define g_FadeModeResetTable            D_0211c8e4
#define g_FadeModeTable                 DAT_0211c8e4
#define g_FadeDirResetTable             D_020fcb14
#define g_FadeDirTable                  DAT_020fcb14
#define g_G2dDisplayFlags               DAT_020fcb20
#define g_G2dOamRenderer                DAT_0211c9b8
#define g_SinCosLut                     DAT_020ed83c
#define g_ZarcVtbl                      DAT_020fcb54
#define g_ZarcMagic                     DAT_020fcb5c

/* Subsystem 7 external callees */
#define NNS_G2dGetCellDataByIdx         FUN_02012914
#define NNS_G2dGetUnpackedCharData      FUN_02012a24
#define NNS_G2dGetUnpackedCharExtra     FUN_02012a60
#define NNS_G2dGetUnpackedScreenData    FUN_02012b3c
#define NNS_G2dDrawCell                 FUN_02014488
#define NNS_G2dPushMtx                  FUN_020144f0
#define NNS_G2dPopMtx                   FUN_02014714
#define NNS_G2dTranslate                FUN_02014764
#define NNS_G2dRotZ                     FUN_020148c4
#define NNS_G2dBeginRendering           FUN_020149ec
#define NNS_G2dBGLoadElements           FUN_02015c1c
#define G2_GetBG0CharPtr                FUN_0205e260
#define G2_GetBG0ScrPtr                 FUN_0205e464
#define AsyncLoader_SubmitFile          FUN_020ba174
#define AsyncLoader_GetLastTaskId       FUN_020ba50c
#define G2dResMgr_GetInstance           FUN_020c1fc8
#define G2dResMgr_LoadCharSync          FUN_020c21a8
#define G2dResMgr_LoadPalSync           FUN_020c21f0
#define G2dResMgr_LoadScrnSync          FUN_020c2228
#define G2dResMgr_OnChan0Loaded         FUN_020c2830
#define G2dResMgr_OnChan2Loaded         FUN_020c2904
#define G2dResMgr_ReleaseBundle         FUN_020c2974
#define G2dResSlot_Dtor                 FUN_020c2a08
#define G2dResBundle_Init               FUN_020c2b30
#define G2dBgLayer_Reset                FUN_020c2cd0
#define G2dBgLayer_FinalizeLoad         FUN_020c2cdc
#define G2dBgLayer_IsReady              FUN_020c2d1c
#define ScreenFade_GetBrightnessRaw     g_FUN_020c2fc8
#define ScreenFade_GetBrightness        FUN_020c2fc8
#define ScreenFade_SetBrightness        FUN_020c3018

extern void *FUN_02012914(void *cell_bank, u32 cell_idx);
extern s32 FUN_02012a24(void *raw_buf, void *out_char);
extern s32 FUN_02012a60(void *raw_buf, void *out_extra);
extern s32 FUN_02012b3c(void *raw_buf, void *out_scrn);
extern void FUN_02014488(void *cell);
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern void FUN_02014764(u32 x, u32 y, u32 z);
extern void FUN_020148c4(s32 sin_val, s32 cos_val);
extern void FUN_020149ec(void *renderer, void *img_proxy, void *pal_proxy);
extern void FUN_02015c1c(u32 bg, void *pal, void *scrn, void *chr, u32 scrn_ext, u32 chr_ext, u32 chr_base, u32 scrn_base);
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
extern u32 FUN_020ba174(void *path, void *callback, u32 user_arg, s32 align);
extern u32 FUN_020ba50c(void);
extern G2dResMgrOwner *FUN_020c1fc8(void);
extern void *FUN_020c21a8(void *mgr, void *out_data, void *out_extra, const void *path);
extern void *FUN_020c21f0(void *mgr, void *out_data, const void *path);
extern void *FUN_020c2228(void *mgr, void *out_data, void *out_extra, const void *path);
extern void FUN_020c2830(G2dBgLayerData *layer);
extern void FUN_020c2904(void);
extern void FUN_020c2974(void *mgr, void *bundle);
extern void *FUN_020c2a08(void *slot);
extern void FUN_020c2b30(void *bundle);
extern void FUN_020c2cd0(void *data);
extern void FUN_020c2cdc(void *data);
extern s32 FUN_020c2d1c(void *data);
extern s32 g_FUN_020c2fc8(u32 channel);
extern s8 FUN_020c2fc8(s32 channel);
extern s32 FUN_020c3018(s32 channel, s8 brightness);

/* Batch 13D Subsystem 7 functions (ZARC_Open bridged in psz_core.h) */
#define G2dResMgr_Cleanup               FUN_020c2090
#define G2dResMgr_FindNode              FUN_020c2680
#define G2dResMgr_LoadBundleSync        FUN_020c26a0
#define G2dResMgr_LoadChan0Async        FUN_020c2730
#define G2dResMgr_LoadChan1Async        FUN_020c2774
#define G2dResMgr_LoadChan2Async        FUN_020c27b4
#define G2dResMgr_CancelAndFreeSlots    FUN_020c27f4
#define G2dResMgr_OnChan1Loaded         FUN_020c28a4
#define G2dBgLayer_NoOpA                FUN_020c2ac0
#define G2dBgLayer_NoOpB                FUN_020c2ad0
#define G2dBgLayer_LoadSync             FUN_020c2b84
#define G2dBgLayer_LoadAsync            FUN_020c2bfc
#define G2dBgLayer_ClearVramIfReady     FUN_020c2c4c
#define ScreenFade_NoOp                 FUN_020c2d90
#define ScreenFade_Start                FUN_020c2d94
#define ScreenFade_DetectDefaultMode    FUN_020c2e90
#define ScreenFade_StepIn               FUN_020c2ec8
#define ScreenFade_StepOut              FUN_020c2f30
#define OamRenderer_DrawRotatedCell     FUN_020c3388
#define VramBankPool_AllocNode          FUN_020c3b4c

extern void FUN_020c26a0(void *mgr, G2dResBundle *bundle, const void *path);
extern void FUN_020c2730(G2dResMgrOwner *mgr, G2dAsyncResSlots *slots, const void *path, u32 ctx);
extern void FUN_020c2774(G2dResMgrOwner *mgr, G2dAsyncResSlots *slots, const void *path, u32 ctx);
extern void FUN_020c27b4(G2dResMgrOwner *mgr, G2dAsyncResSlots *slots, const void *path, u32 ctx);
extern void FUN_020c28a4(G2dBgLayerData *layer);
extern void FUN_020c2e90(s32 *out_mode, s32 *out_dir, s32 channel);

/* ==========================================================================
 * Subsystem 8: Text Formatting, Backup Save & LZ Stream (0x020c4320..0x020c5168)
 * ========================================================================== */

typedef void (*SaveErrCallback)(s32 code);

typedef struct TextTagHeader {
    s8 encoding;                        /* +0x00 (1 = narrow, else UTF-16) */
    s8 _pad_01;                         /* +0x01 */
    union {
        s8 narrow[2];
        u16 wide[1];
    } data;                             /* +0x02 */
} TextTagHeader;

typedef struct SaveMgr {
    u8 _pad_00[0x10];
    u32 lock_id;                        /* +0x10 (word 4) */
    u8 _pad_14[0x08];
    SaveErrCallback err_callback;       /* +0x1c */
    u32 _pad_20;                        /* +0x20 */
    u32 last_error;                     /* +0x24 (word 9) */
    u8 _pad_28[0x14];
    s32 expected_crc;                   /* +0x3c */
    u8 _pad_40[0x41c];
    s32 size_shift;                     /* +0x45c */
} SaveMgr;

typedef struct LzStreamCtx {
    u32 _pad_00[3];
    u32 tail_src_addr;                  /* +0x0c (word 3) */
    u32 tail_buf_addr;                  /* +0x10 (word 4) */
} LzStreamCtx;

/* Subsystem 8 external callees */
#define CARD_GetResultCode              FUN_02055bb8
#define CARD_LockBackup                 FUN_02055c40
#define CARD_UnlockBackup               FUN_02055c50
#define CARD_TransferBackup             FUN_020561b0
#define CARD_GetBackupMediaType         FUN_02056298
#define PSZ_StrLenControl1              FUN_020c3f6c
#define SaveMgr_ResolveSlotRange        FUN_020c4898
#define SaveMgr_ComputeChecksum         FUN_020c4f10
#define SaveMgr_DecryptBuffer           FUN_020c4f70
#define LzStream_DecompressCore         FUN_020c51dc

extern u32 FUN_02055bb8(void);
extern void FUN_02055c40(u32 lock_id);
extern void FUN_02055c50(u32 lock_id);
extern s32 FUN_020561b0(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 cmd, u32 retry, u32 mode);
extern u32 FUN_02056298(void);
extern u32 FUN_020c3f6c(const s8 *text, u32 max_len);
extern s32 FUN_020c4898(void *mgr, s32 slot_id, s32 *out_off, u32 *out_len);
extern s32 FUN_020c4f10(void *mgr, void *buf, u32 len);
extern void FUN_020c4f70(void *mgr, void *dst, void *src, u32 len);
extern u32 FUN_020c51dc(void *stream, u32 dst, u32 src);

/* Batch 13D Subsystem 8 functions */
#define TextFmt_PadToWidth              FUN_020c4320
#define TextFmt_PadDecimal              FUN_020c439c
#define TextTag_DecodeUtf16             FUN_020c4500
#define SaveMgr_ReadAndVerifySlot       FUN_020c4a0c
#define CardBackup_ReadSync             FUN_020c4bfc
#define CardBackup_WriteSync            FUN_020c4ca4
#define LzStream_DecompressWithTail     FUN_020c5168

extern s32 FUN_020c4bfc(SaveMgr *mgr, u32 offset, u32 dst_addr, u32 len);

/* ---- Shared C / C++ global for G2dResMgrState (DAT_0211c860) ---- */
typedef struct G2dResMgrGlobal {
    u8 _pad_00[0x50];
    u32 canceled;                       /* +0x50 */
#ifdef __cplusplus
    inline ~G2dResMgrGlobal() {}
    inline void operator delete(void *ptr) { psz_delete(ptr); }
#endif
} G2dResMgrGlobal;

extern G2dResMgrGlobal *DAT_0211c860;
#define g_G2dResMgrState                DAT_0211c860

#ifdef __cplusplus
}
#endif

/* ==========================================================================
 * C++ virtual dispatch classes & inline helpers (for //cpp twins only)
 * ========================================================================== */
#ifdef __cplusplus

struct EquipStatObj {
    virtual void v0();
    virtual void v1();
    virtual void GetWeapon(void *out_weapon);
    virtual void GetMag(void *out_mag);
    virtual s32 GetArmor(void *out_armor);
    virtual s32 GetUnitSlot(void *out_unit, u32 slot_idx);
    virtual void *GetDescriptor();
    u8 _pad_04[0x64];
    s32 item_db_handle;                 /* +0x68 (104) */
};

extern "C" {
extern s32 FUN_020b5be4(EquipStatObj *ctx, EquipWeaponDesc *weapon, void *mag, void *armor, EquipItemRecord *units);
extern s32 FUN_020b5dd4(EquipStatObj *ctx, EquipWeaponDesc *weapon, void *mag, void *armor, EquipItemRecord *units);
extern s32 FUN_020b5eec(EquipStatObj *ctx, void *weapon, void *mag, void *armor, void *units);
extern s32 FUN_020b5fdc(EquipStatObj *ctx, void *weapon, void *mag, void *armor, void *units);
extern s32 FUN_020b611c(EquipStatObj *ctx);
extern s32 FUN_020b6200(EquipStatObj *ctx, EquipItemRecord *out_units);
extern s32 FUN_020b6388(void *unused_ctx, EquipWeaponDesc *weapon);
extern s32 FUN_020b66ec(void *unused_ctx, EquipWeaponDesc *weapon);
extern s32 FUN_020b6b24(EquipStatObj *ctx);
}

#pragma always_inline on
enum EquipGrindMatch {
    EQUIP_GRIND_NONE = 0,
    EQUIP_GRIND_OK = 1
};

static inline EquipGrindMatch EquipWeapon_IsMeleeRange(s32 subtype)
{
    EquipGrindMatch match = EQUIP_GRIND_NONE;
    if (subtype >= 1 && subtype <= 7)
        match = EQUIP_GRIND_OK;
    return match;
}

static inline EquipGrindMatch EquipWeapon_IsRangedRange(s32 subtype)
{
    return (subtype >= 8 && subtype <= 13) ? EQUIP_GRIND_OK : EQUIP_GRIND_NONE;
}

static inline EquipGrindMatch EquipWeapon_IsTechRange(s32 subtype)
{
    EquipGrindMatch match = EQUIP_GRIND_NONE;
    if (subtype >= 14 && subtype <= 16)
        match = EQUIP_GRIND_OK;
    return match;
}
#pragma always_inline reset

struct TaskNodeCpp {
    virtual void v0();
    virtual void DestroySelf();
    virtual void v2();
    virtual void OnTick();
    u32 flags;                          /* +0x04 */
    s32 _pad_08[3];                     /* +0x08..+0x13 */
    TaskNodeCpp *next;                  /* +0x14 */
    s32 _pad_18;                        /* +0x18 */
    TaskNodeCpp *first_child;           /* +0x1c */
};

struct TaskNodePruneCpp {
    virtual ~TaskNodePruneCpp();
    u32 flags;                          /* +0x04 */
    s32 _pad_08[3];                     /* +0x08..+0x13 */
    TaskNodePruneCpp *next;             /* +0x14 */
    s32 _pad_18;                        /* +0x18 */
    TaskNodePruneCpp *first_child;      /* +0x1c */
    inline s32 HasFlag(u32 mask)
    {
        return (flags & mask) ? 1 : 0;
    }
};

struct WmTransportCpp {
    virtual void v0();
    virtual void v1();
    virtual void Disconnect();
    u8 _pad_04[0x09];
    s8 peer_states[3];                  /* +0x0d..+0x0f */
    u8 _pad_10[0x0c];
    RingBuf send_ring;                  /* +0x1c..+0x3f */
    RingBuf *peer_queues[3];            /* +0x40..+0x4b */
    s32 state;                          /* +0x4c */
};

extern "C" {
extern s32 FUN_020bacdc(WmTransportCpp *wm);
extern void FUN_020badc8(WmTransportCpp *wm, RingBuf *queue);
extern void FUN_020bae04(WmTransportCpp *wm);
}

struct WmTransportPeerCpp {
    virtual void v0();
    virtual void v1();
    virtual void Disconnect();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 GetLocalAid();
    u8 _pad_04[0x08];
    s8 peer_states[4];                  /* +0x0c..+0x0f */
    u8 _pad_10[0x04];
    s32 tx_bytes;                       /* +0x14 */
    u8 _pad_18[0x04];
    RingBuf send_ring;                  /* +0x1c..+0x3f */
    u8 _pad_40[0x0c];
    s32 state;                          /* +0x4c */
};

struct NavMeshNodeCpp {
    virtual void v0();
    virtual void DestroySelf();
    virtual void v2();
    virtual void v3();
    virtual s32 Validate(s32 node_cfg);
};

extern "C" NavMeshNodeCpp *FUN_020bcaf0(void *factory, NavMeshCreateArg *arg);

struct GeomFix32Cpp {
    s32 val;
    GeomFix32Cpp();
    GeomFix32Cpp(const GeomFix32Cpp &other);
};

#define Geom2D_SubVecCpp                FUN_020bc8fc
#define Geom2D_CrossVecCpp              FUN_020bc9c0
extern "C" Vec2Fx FUN_020bc8fc(const Vec2Fx *a, const Vec2Fx *b);
extern "C" GeomFix32Cpp FUN_020bc9c0(const Vec2Fx &a, const Vec2Fx &b);

struct DwcSessionSendCpp {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 GetLocalAid();
    s32 _pad_04[4];
    u32 tx_bytes;                       /* +0x14 */
};

struct DwcSessionKickCpp {
    virtual void v0();
    virtual void v1();
    virtual void DisconnectSelf();
    u8 _pad_04[0xf15];
    s8 local_aid;                       /* +0xf19 */
};

struct DwcSessionErrCpp {
    virtual void v0();
    virtual void v1();
    virtual void DisconnectSelf();
    u8 _pad_04[0x18];
    s8 state;                           /* +0x1c */
    u8 _pad_1d[0x2b];
    s32 err_result;                     /* +0x48 */
    s32 err_code;                       /* +0x4c */
    s32 err_type;                       /* +0x50 */
    u8 _pad_54[0xf0c];
    void (*err_callback)(s32 code, s32 type); /* +0xf60 */
};

extern "C" void FUN_020be304(DwcSessionErrCpp *session);

struct G2dResSlotCpp {
    inline ~G2dResSlotCpp() { G2dResSlot_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct G2dResMgrCpp {
    G2dResSlotCpp **slots;              /* +0x00 */
};

#endif /* __cplusplus */

#endif /* PSZ_ENGINE_V5_H */
