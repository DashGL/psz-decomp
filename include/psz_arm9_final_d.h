/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 21D (final ARM9 sweep, 0x020b5000..0x020effff).
 */
#ifndef PSZ_ARM9_FINAL_D_H
#define PSZ_ARM9_FINAL_D_H

#define FUN_020654b4 _fd_orig_FUN_020654b4
#define FUN_02065510 _fd_orig_FUN_02065510
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_02065510

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-neutral primitive & pointer helpers (keeps .c bodies E1/E2/W7-free)
 * ========================================================================= */
typedef volatile u8  FdVu8;
typedef volatile u16 FdVu16;
typedef volatile u32 FdVu32;
typedef volatile s32 FdVs32;

#define FD_SELECT_BOOL(cond)            ((cond) ? 1 : 0)
#define FD_IS_ZERO(v)                   ((v) == 0)
#define FD_NOT_ZERO(v)                  ((v) != 0)
#define FD_AS_S8(v)                     ((s8)(v))
#define FD_AS_U8(v)                     ((u8)(v))
#define FD_AS_S16(v)                    ((s16)(v))
#define FD_AS_U16(v)                    ((u16)(v))
#define FD_AS_S32(v)                    ((s32)(v))
#define FD_AS_U32(v)                    ((u32)(v))
#define FD_AS_S64(v)                    ((s64)(v))
#define FD_AS_U64(v)                    ((u64)(v))
#define FD_AS_INT(v)                    ((int)(v))
#define FD_AS_UINT(v)                   ((unsigned int)(v))
#define FD_AS_CHAR(v)                   ((char)(v))
#define FD_AS_UCHAR(v)                  ((unsigned char)(v))
#define FD_AS_VOID_PTR(v)               ((void *)(v))
#define FD_AS_CVOID_PTR(v)              ((const void *)(v))
#define FD_AS_CHAR_PTR(v)               ((char *)(v))
#define FD_AS_CCHAR_PTR(v)              ((const char *)(v))
#define FD_AS_U8_PTR(v)                 ((u8 *)(v))
#define FD_AS_CU8_PTR(v)                ((const u8 *)(v))
#define FD_AS_U16_PTR(v)                ((u16 *)(v))
#define FD_AS_S16_PTR(v)                ((s16 *)(v))
#define FD_AS_INT_PTR(v)                ((int *)(v))
#define FD_AS_U32_PTR(v)                ((u32 *)(v))
#define FD_AS_PTR_AS(T, v)              ((T *)(v))
#define FD_FN_PTR(fn)                   ((void *)(fn))
#define FD_VOL_INT(v)                   ((volatile int)(v))
#define FD_VOL_LOAD_U8(ref)             (*(volatile u8 *)&(ref))
#define FD_VOL_LOAD_U16(ref)            (*(volatile u16 *)&(ref))
#define FD_VOL_LOAD_U32(ref)            (*(volatile u32 *)&(ref))
#define FD_VOL_LOAD_S32(ref)            (*(volatile s32 *)&(ref))
#define FD_VOL_LOAD_PTR(ref)            (*(void *volatile *)&(ref))

/* =========================================================================
 * Wave 1 (ARM): NitroWiFi RC4 & DS Protect v1.20 cipher/wrapper routines
 * ========================================================================= */
#define FD_RC4_MAX_KEY_LEN              16
#define FD_RC4_SBOX_LEN                 256
#define FD_RC4_SBOX_MASK                255
#define FD_DSPROTECT_KEY_LEN            16
#define FD_DSPROTECT_KEY_FLIP_MASK      255
#define FD_DSPROTECT_ERR_UNALIGNED      (-1)

typedef struct FdRc4WordCtx {
    u32 idx_x;                          /* +0x000 */
    u32 idx_y;                          /* +0x004 */
    u32 sbox[FD_RC4_SBOX_LEN];          /* +0x008 */
} FdRc4WordCtx;

typedef struct FdDsProtectRc4Ctx {
    u32 idx_x;                          /* +0x000 */
    u32 idx_y;                          /* +0x004 */
    u8 sbox[FD_RC4_SBOX_LEN];           /* +0x008 */
} FdDsProtectRc4Ctx;

#define FdRc4Word_Init                  FUN_020b9a3c
#define FdDsProtect_DecryptRegion       FUN_020c52b8
#define FdDsProtect_EncryptRegion       FUN_020c5380
#define FdDsProtect_Rc4Init             FUN_020c61ec
#define FdDsProtect_Rc4NextByte         FUN_020c6260
#define FdDsProtect_BuildXor1Table      FUN_020c62ac
#define FdDsProtect_CryptWords          FUN_020c62d0
#define FdDsProtect_DecryptWords        FUN_020c636c
#define FdDsProtect_EncryptBuffer       FUN_020c6378
#define FdDsProtect_DecryptBuffer       FUN_020c63d0
#define FdIc_InvalidateRange            FUN_02067448

extern void FUN_02067448(const void *start_addr, u32 nbytes);
extern void FUN_020b9a3c(FdRc4WordCtx *ctx, u8 *key, u32 key_len);
extern void FUN_020c52b8(u32 *region_start);
extern void FUN_020c5380(u32 *region_end);
extern void FUN_020c61ec(FdDsProtectRc4Ctx *ctx, const u8 *key, u32 key_len);
extern u32 FUN_020c6260(FdDsProtectRc4Ctx *ctx);
extern u32 FUN_020c62ac(u8 *table_out);
extern int FUN_020c62d0(FdDsProtectRc4Ctx *ctx, const u8 *src, u8 *dst, u32 size);
extern int FUN_020c636c(FdDsProtectRc4Ctx *ctx, const u8 *src, u8 *dst, u32 size);
extern int FUN_020c6378(const void *key, const void *src, void *dst, u32 size);
extern int FUN_020c63d0(const void *key, const void *src, void *dst, u32 size);

/* =========================================================================
 * Wave 2: Combat/Stat calculators, 2D Collision/OBB, 3D Audio, Formatter
 * ========================================================================= */
#define FD_FX_ONE                       4096
#define FD_FX_HALF                      2048
#define FD_FX_MUL(a, b)                 ((int)(((long long)(a) * (b) + 2048) >> 12))
#define FD_FX_MUL64(a, b)               ((int)(((a) * (b) + 2048) >> 12))
#define FD_FX_SQUARE(v)                 ((int)(((long long)(v) * (v) + 2048) >> 12))

typedef struct FdItemKey {
    u8 bytes[4];
} FdItemKey;

typedef struct FdEquipItem {
    u8 kind;                            /* +0x00 */
    u8 category;                        /* +0x01 */
    u8 sub_id;                          /* +0x02 */
    u8 rarity;                          /* +0x03 */
    u32 flags_word;                     /* +0x04 */
    u32 elem_word;                      /* +0x08 */
    u32 extra_word;                     /* +0x0c */
} FdEquipItem;

typedef struct FdWeaponMeta {
    u32 base_stat : 12;                 /* +0x00 bits 0..11 */
    u32 special_flag : 1;               /* +0x00 bit 12 */
    u32 _pad0 : 19;
    u8 _pad4[2];
    s8 param_index;                     /* +0x06 */
    u8 _pad7;
    u16 sub_kind : 6;                   /* +0x08 bits 0..5 */
    u16 _pad8 : 10;
} FdWeaponMeta;

typedef struct FdArmorResistInfo {
    int header;                         /* +0x00 */
    u32 _bits0 : 4;
    u32 resist_fire : 7;
    u32 resist_ice : 7;
    u32 resist_light : 7;
    u32 resist_dark : 7;
    s8 resist_elec;                     /* +0x08 */
} FdArmorResistInfo;

typedef struct FdStatSubObj {
    u8 _pad00[0x68];
    int owner_id;                       /* +0x68 */
} FdStatSubObj;

typedef struct FdDamagePacket {
    s16 hp_delta;                       /* +0x00 */
    s16 _unk02;                         /* +0x02 */
    s16 _unk04;                         /* +0x04 */
    s16 _unk06;                         /* +0x06 */
    s16 flags;                          /* +0x08 */
    s8 _c0a, _c0b, _c0c, _c0d, _c0e;
    u8 _u0f, _u10, _u11, _u12;
    s8 _c13, _c14, severity, _c16, _c17;
} FdDamagePacket;

#define FD_DMG_FLAG_INSTANT_KILL        0x0001
#define FD_DMG_FLAG_EVADED              0x0004
#define FD_DMG_FLAG_STRONG_FLINCH       0x0008
#define FD_DMG_FLAG_SURVIVE_LETHAL      0x0010
#define FD_DMG_FLAG_NONLETHAL           0x0020
#define FD_DMG_FLAG_INVULN_NOTIFY       0x0080
#define FD_DMG_FLAG_GUARDABLE           0x0200
#define FD_DMG_FLAG_REACT               0x0400
#define FD_ACTOR_FLAG_SUPER_ARMOR       0x00000100u
#define FD_ACTOR_FLAG_GUARDING          0x00200000u
#define FD_REACTION_NONE                19
#define FD_REACTION_EVADE               12
#define FD_REACTION_GUARD               13
#define FD_REACTION_HEAL                3
#define FD_REACTION_KNOCKDOWN           7

typedef struct FdAttackParam {
    int is_support;                     /* +0x00 */
    int attack_mode;                    /* +0x04 (0=melee, 1=ranged, 2=tech, 3=pb) */
    int tech_param;                     /* +0x08 */
    int attr_bonus[4];                  /* +0x0c..+0x1b */
    int hit_level;                      /* +0x1c */
    u8 _pad20[8];
    u32 flags;                          /* +0x28 */
    int weapon_mastery;                 /* +0x2c */
    u8 _pad30[4];
    int range_val;                      /* +0x34 */
    int charge_tier;                    /* +0x38 */
    int status_type;                    /* +0x3c */
    int status_level;                   /* +0x40 */
    int status_rate;                    /* +0x44 */
    int status_param;                   /* +0x48 */
    int status_flag;                    /* +0x4c */
    int debuff_val;                     /* +0x50 */
    int debuff_rate;                    /* +0x54 */
    int debuff_dur;                     /* +0x58 */
    int debuff_flag;                    /* +0x5c */
    u8 _pad60[0x20];
    int pb_dmg_base;                    /* +0x80 */
    int pb_dmg_scale;                   /* +0x84 */
    int pb_dmg_extra;                   /* +0x88 */
    int elem_id;                        /* +0x8c */
    int elem_level;                     /* +0x90 */
    int elem_rate;                      /* +0x94 */
    int pb_kind;                        /* +0x98 */
    int pb_power;                       /* +0x9c */
    int pb_chain_id;                    /* +0xa0 */
    int pb_chain_count;                 /* +0xa4 */
    u8 _pada8[4];
    int heal_rate;                      /* +0xac */
    int buff_mask;                      /* +0xb0 */
    int support_flags;                  /* +0xb4 */
    int base_atk;                       /* +0xb8 */
    int bonus_atk;                      /* +0xbc */
    int weapon_atk;                     /* +0xc0 */
    int power_scale;                    /* +0xc4 */
    int action_scale;                   /* +0xc8 */
    int base_ata;                       /* +0xcc */
    int bonus_ata;                      /* +0xd0 */
    int weapon_ata;                     /* +0xd4 */
    int ata_scale;                      /* +0xd8 */
    int crit_rate;                      /* +0xdc */
    int crit_bonus;                     /* +0xe0 */
    int crit_mult;                      /* +0xe4 */
    int current_hp;                     /* +0xe8 */
} FdAttackParam;

typedef struct FdDefenseParam {
    int _unk00;                         /* +0x00 */
    int base_def;                       /* +0x04 */
    int bonus_def;                      /* +0x08 */
    int unit_def;                       /* +0x0c */
    int _unk10;                         /* +0x10 */
    int _unk14;                         /* +0x14 */
    int elem_resist[5];                 /* +0x18..+0x2b */
    int _pad2c[5];
    int base_mst;                       /* +0x40 */
    int bonus_mst;                      /* +0x44 */
    int unit_mst;                       /* +0x48 */
    int evade_base;                     /* +0x4c */
    int evade_bonus;                    /* +0x50 */
    int evade_extra;                    /* +0x54 */
    int _pad58[2];
    int def_flags;                      /* +0x60 */
    int max_hp;                         /* +0x64 */
    int max_pp;                         /* +0x68 */
    int status_a;                       /* +0x6c */
    int status_b;                       /* +0x70 */
} FdDefenseParam;

typedef struct FdPbMagTable {
    u8 _pad00[0x64];
    u8 dmg_scale[4];                    /* +0x64 */
    u8 buff_chain_mul;                  /* +0x68 */
    u8 buff_sync_mul;                   /* +0x69 */
    u8 debuff_chain_mul;                /* +0x6a */
    u8 debuff_sync_mul;                 /* +0x6b */
} FdPbMagTable;

typedef struct FdVec2Fx {
    int x, y;
} FdVec2Fx;

typedef struct FdObb2D {
    FdVec2Fx center;
    FdVec2Fx axis[2];
    int extent[2];
} FdObb2D;

typedef struct FdCircle2D {
    FdVec2Fx center;
    int radius;
} FdCircle2D;

typedef struct FdCollShape2D {
    u8 _pad00[0x30];
    u32 flags;                          /* +0x30 */
} FdCollShape2D;

typedef struct FdCollMask2D {
    u32 category;                       /* +0x00 */
    u32 push_mask;                      /* +0x04 */
    u32 sensor_mask;                    /* +0x08 */
} FdCollMask2D;

typedef struct FdCollNodeData2D {
    int header;                         /* +0x00 */
    FdCollShape2D *shapes;              /* +0x04 */
    int count;                          /* +0x08 */
    FdCollMask2D mask;                  /* +0x0c */
} FdCollNodeData2D;

typedef struct FdCollNode2D {
    u8 _pad00[0x0c];
    FdCollNodeData2D *data;             /* +0x0c */
} FdCollNode2D;

typedef struct FdCollHit2D {
    FdCollNode2D *node;                 /* +0x00 */
    FdVec2Fx *point;                    /* +0x04 */
    FdCollShape2D *shape;               /* +0x08 */
    u8 index;                           /* +0x0c */
    u8 _pad0d[3];
} FdCollHit2D;

typedef struct FdSinCosPair {
    s16 sin_val;
    s16 cos_val;
} FdSinCosPair;

typedef char *FdVaList;
#define FD_VA_START(last)               ((FdVaList)(((u32)&(last) & ~3u) + 4u))
#define FD_VA_ARG(ap, t)                (*(t *)(((ap) += ((sizeof(t) + 3u) & ~3u)) - ((sizeof(t) + 3u) & ~3u)))
#define FD_AS_FLOAT(v)                  ((float)(v))
#define FD_AS_DOUBLE(v)                 ((double)(v))

/* Wave 2 function bridges */
#define FdStat_CalcWeaponBaseStat       FUN_020b6610
#define FdStat_CalcElementResist        FUN_020b6c68
#define FdCam_UpdateFromAttachedNode    FUN_020b7974
#define FdCombat_ApplyDamage            FUN_020b8388
#define FdCombat_BuildWeaponAttack      FUN_020b8704
#define FdCombat_BuildTechAttack        FUN_020b8df8
#define FdCombat_BuildPhotonBlast       FUN_020b90f4
#define FdCombat_BuildDefenseFull       FUN_020b940c
#define FdCombat_BuildDefenseLite       FUN_020b95b8
#define FdColl2D_TestNodePair           FUN_020be8cc
#define FdColl2D_CircleVsObb            FUN_020bfdf4
#define FdAudio3D_CalcAttenAndPan       FUN_020c1bd4
#define FdText_FormatControl1           FUN_020c3f90

/* Wave 2 extern callees & globals */
#define FdCrt_Abs                       FUN_02000ec4
#define FdVec3_Set                      FUN_02034680
#define FdVec2_Copy                     FUN_02034e8c
#define FdVec2_ScaleInPlace             FUN_02034e98
#define FdRng_NextRange                 FUN_02035b60
#define FdActor_GetActionArg            FUN_020384a4
#define FdActor_GetPaArg                FUN_020384c4
#define FdItem_Clear                    FUN_0203955c
#define FdItem_IsEmpty                  FUN_0203a1fc
#define FdActor_IsInvulnerable          FUN_0203ae60
#define FdActor_GetChainCount           FUN_0203b820
#define FdActor_GetChainId              FUN_0203b874
#define FdActor_GetWeaponMastery        FUN_0203bcac
#define FdNode_GetTransformMtx          FUN_0204260c
#define FdItem_HasTrait                 FUN_0204db98
#define FdItem_HasSpecialTrait          FUN_0204dbc4
#define FdFx_AtanIdx                    FUN_0205cc08
#define FdActor_IsPlayerSource          FUN_02078198
#define FdStatus_LogDamage              FUN_0207f540
#define FdStatus_GetMask                FUN_0207f770
#define FdStatus_GetStatMultiplier      FUN_0207f8dc
#define FdItemDB_GetWeaponMeta          FUN_02084568
#define FdItemDB_GetArmorResist         FUN_020845a8
#define FdItemDB_GetWeaponLimits        FUN_02084684
#define FdItemDB_GetPaMultiplier        FUN_02084798
#define FdItemDB_GetSubKindStat         FUN_020848e0
#define FdItem_GetAttrPercent           FUN_02089928
#define FdItem_GetMagPower              FUN_0208a094
#define FdHud_PushDamagePopup           FUN_0208d7e4
#define FdActor_NotifyInvulnHit         FUN_02095508
#define FdActor_GetPbMagTable           FUN_0209554c
#define FdActor_GetSpecialStatOverride  FUN_020aa4b4
#define FdStat_CalcBaseAtp              FUN_020b60d8
#define FdStat_CalcArmorAtp             FUN_020b6100
#define FdStat_CalcBuffAtp              FUN_020b611c
#define FdStat_GetUnitList              FUN_020b6200
#define FdStat_CalcClassAtp             FUN_020b6248
#define FdStat_CalcEquipSetAtp          FUN_020b6264
#define FdStat_CalcWeaponAtp            FUN_020b62ac
#define FdStat_CalcGrindAtp             FUN_020b6388
#define FdStat_CalcBaseAta              FUN_020b63d0
#define FdStat_CalcArmorAta             FUN_020b63e0
#define FdStat_CalcBuffAta              FUN_020b63fc
#define FdStat_CalcClassAta             FUN_020b6450
#define FdStat_CalcEquipSetAta          FUN_020b646c
#define FdStat_CalcWeaponAta            FUN_020b64b4
#define FdStat_CalcBaseMst              FUN_020b6568
#define FdStat_CalcArmorMst             FUN_020b6590
#define FdStat_CalcClassMst             FUN_020b65ac
#define FdStat_CalcEquipSetMst          FUN_020b65c8
#define FdStat_CalcGrindMst             FUN_020b66ec
#define FdStat_CalcTechBonus            FUN_020b6724
#define FdStat_CalcBaseDfp              FUN_020b67d8
#define FdStat_CalcArmorDfp             FUN_020b6800
#define FdStat_CalcWeaponDfp            FUN_020b681c
#define FdStat_CalcClassDfp             FUN_020b6850
#define FdStat_CalcEquipSetDfp          FUN_020b68f8
#define FdStat_CalcUnitDfp              FUN_020b6940
#define FdStat_CalcBaseEvp              FUN_020b6984
#define FdStat_CalcArmorEvp             FUN_020b6994
#define FdStat_CalcWeaponEvp            FUN_020b6998
#define FdStat_CalcClassEvp             FUN_020b69dc
#define FdStat_CalcEquipSetEvp          FUN_020b6a48
#define FdStat_CalcUnitEvp              FUN_020b6a90
#define FdStat_CalcBuffMst              FUN_020b6b24
#define FdStat_GetTechStatusInfo        FUN_020b6b78
#define FdStat_CalcUnitResist           FUN_020b6d34
#define FdStat_GetElemLevelBonus        FUN_020b6dd4
#define FdStat_GetActionHitLevel        FUN_020b6e34
#define FdStat_GetTechHitLevel          FUN_020b6f00
#define FdStat_GetTechActionScale       FUN_020b6f3c
#define FdStat_GetTechPowerScale        FUN_020b6fa0
#define FdStat_GetTechParam             FUN_020b701c
#define FdStat_GetCritBonus             FUN_020b7144
#define FdStat_GetCritMult              FUN_020b71b0
#define FdStat_GetEvadeBase             FUN_020b721c
#define FdStat_GetEvadeBonus            FUN_020b7224
#define FdStat_GetEvadeExtra            FUN_020b72a0
#define FdStat_SumUnitBonus             FUN_020b737c
#define FdCombat_ApplyLethalHit         FUN_020b860c
#define FdCombat_ClearElemProc          FUN_020b8dec
#define FdFx_MulRef                     FUN_020bc5cc
#define FdFx_DivRef                     FUN_020bc610
#define FdColl2D_DispatchOneWay         FUN_020beb44
#define FdColl2D_DispatchTwoWay         FUN_020beb84
#define FdColl2D_RayVsCircle            FUN_020bf584
#define FdVec2_Sub                      FUN_020bf618
#define FdVec2_Dot                      FUN_020bf62c
#define FdVec2_Add                      FUN_020bf66c
#define FdVec2_LenSq                    FUN_020bf7d8
#define FdVec2_Normalize                FUN_020bfa04
#define FdVec2_Scale                    FUN_020c020c
#define FdColl2D_ClosestPointOnObb      FUN_020c0408
#define FdColl2D_TestShapePair          FUN_020c04ac
#define FdFx_Abs                        FUN_020c1334
#define FdText_PadInteger               FUN_020c4320
#define FdText_PadFloat                 FUN_020c439c

#define FdCam_ForwardAxisDat            DAT_020f59bc
#define FdCam_UpAxisDat                 DAT_020f59c8
#define FdColl2D_ZeroPointDat           DAT_020f5bfc
#define FdAudio3D_ZeroYDat              DAT_020fc988
#define FdAudio3D_SinCosTableDat        DAT_020ed83c
#define FdText_ScratchBuf               data_0211ced8
#define FdText_FmtIntDat                data_020fcb64
#define FdText_FmtFloatDat              data_020fcb68

extern const VecFx32 DAT_020f59bc;
extern const VecFx32 DAT_020f59c8;
extern const FdVec2Fx DAT_020f5bfc;
extern int DAT_020fc988;
extern FdSinCosPair DAT_020ed83c[];
extern s8 data_0211ced8[];
extern s8 data_020fcb64[];
extern s8 data_020fcb68[];

extern int FUN_02000ec4(int v);
extern void FUN_02034680(void *dst, const void *src);
extern void FUN_02034e8c(FdVec2Fx *dst, const FdVec2Fx *src);
extern void FUN_02034e98(FdVec2Fx *vec, int scale);
extern int FUN_02035b60(int range);
extern int FUN_020384a4(void *actor, int val);
extern int FUN_020384c4(void *actor);
extern void FUN_0203955c(void *item);
extern int FUN_0203a1fc(const void *item);
extern int FUN_0203ae60(void *actor);
extern int FUN_0203b820(void *actor);
extern int FUN_0203b874(void *actor);
extern int FUN_0203bcac(void *actor, int weapon_type);
extern int FUN_0204260c(void *node, int idx, void *mtx43, void *mtx33);
extern int FUN_0204db98(const void *item, int trait);
extern int FUN_0204dbc4(const void *item, int trait);
extern u16 FUN_0205cc08(int z_val);
extern int FUN_02078198(int source_id);
extern void FUN_0207f540(void *status_mgr, const void *dmg);
extern int FUN_0207f770(void *status_mgr);
extern int FUN_0207f8dc(void *status_mgr, int kind);
extern FdWeaponMeta *FUN_02084568(void *key);
extern FdArmorResistInfo *FUN_020845a8(void *key);
extern int FUN_02084684(int owner_id, void *key, void *out_buf);
extern u8 *FUN_02084798(int weapon_type, int pa_id);
extern int FUN_020848e0(int sub_kind, int param_idx);
extern int FUN_02089928(const void *item, int attr_idx);
extern int FUN_0208a094(const void *item);
extern void FUN_0208d7e4(void *hud, int actor_id, s16 delta, int arg3, u16 reaction);
extern void FUN_02095508(void *actor, int event_id);
extern FdPbMagTable *FUN_0209554c(void *actor);
extern int FUN_020aa4b4(void *actor);
extern int FUN_020b60d8(void *stat, int override_val);
extern int FUN_020b6100(void *stat, void *armor);
extern int FUN_020b611c(void *stat);
extern int FUN_020b6200(void *stat, void *out_units);
extern int FUN_020b6248(void *stat);
extern int FUN_020b6264(void *stat, void *weapon, void *accessory);
extern int FUN_020b62ac(void *stat, void *weapon, int flag);
extern int FUN_020b6388(void *stat, void *weapon);
extern int FUN_020b63d0(void *stat);
extern int FUN_020b63e0(void *stat, void *armor);
extern int FUN_020b63fc(void *stat);
extern int FUN_020b6450(void *stat);
extern int FUN_020b646c(void *stat, void *weapon, void *accessory);
extern int FUN_020b64b4(void *stat, void *weapon, int flag);
extern int FUN_020b6568(void *stat, int override_val);
extern int FUN_020b6590(void *stat, void *armor);
extern int FUN_020b65ac(void *stat);
extern int FUN_020b65c8(void *stat, void *weapon, void *accessory);
extern int FUN_020b6610(FdStatSubObj *stat, FdItemKey *item, int randomize);
extern int FUN_020b66ec(void *stat, void *weapon);
extern int FUN_020b6724(void *stat, void *weapon, int tech_kind);
extern int FUN_020b67d8(void *stat, int override_val);
extern int FUN_020b6800(void *stat, void *armor);
extern int FUN_020b681c(void *stat, void *weapon);
extern int FUN_020b6850(void *stat);
extern int FUN_020b68f8(void *stat, void *weapon, void *accessory);
extern int FUN_020b6940(void *stat, void *accessory);
extern int FUN_020b6984(void *stat);
extern int FUN_020b6994(void *stat, void *armor);
extern int FUN_020b6998(void *stat, void *weapon);
extern int FUN_020b69dc(void *stat);
extern int FUN_020b6a48(void *stat, void *weapon, void *accessory);
extern int FUN_020b6a90(void *stat, void *accessory);
extern int FUN_020b6b24(void *stat);
extern int FUN_020b6b78(int *out_type, int *out_level, int *out_rate, int tech_kind);
extern int FUN_020b6d34(void *stat, void *accessory, int elem_idx);
extern int FUN_020b6dd4(void *stat);
extern int FUN_020b6e34(void *stat, int action, int arg, int extra);
extern int FUN_020b6f00(void *stat, int tech_kind);
extern int FUN_020b6f3c(void *stat, int tech_kind);
extern int FUN_020b6fa0(void *stat, int tech_kind);
extern int FUN_020b701c(void *stat, int tech_kind);
extern int FUN_020b7144(void *stat);
extern int FUN_020b71b0(void *stat);
extern int FUN_020b721c(void *stat);
extern int FUN_020b7224(void *stat);
extern int FUN_020b72a0(void *stat);
extern int FUN_020b737c(void *stat, void *units, int bonus_id);
extern void FUN_020b860c(void *actor, void *dmg);
extern void FUN_020b8dec(void *elem_block);
extern void FUN_020bc5cc(int *out, const int *a, const int *b);
extern void FUN_020bc610(int *out, const int *a, const int *b);
extern void FUN_020beb44(void *world, FdCollHit2D *hit_a, FdCollHit2D *hit_b);
extern void FUN_020beb84(void *world, FdCollHit2D *hit_a, FdCollHit2D *hit_b);
extern void FUN_020bf584(const FdVec2Fx *origin, FdVec2Fx *dir, const FdCircle2D *circle, FdVec2Fx *out_pt);
extern void FUN_020bf618(FdVec2Fx *out, const FdVec2Fx *a, const FdVec2Fx *b);
extern int FUN_020bf62c(const FdVec2Fx *a, const FdVec2Fx *b);
extern void FUN_020bf66c(FdVec2Fx *out, const FdVec2Fx *a, const FdVec2Fx *b);
extern u32 FUN_020bf7d8(const FdVec2Fx *v);
extern void FUN_020bfa04(FdVec2Fx *v);
extern void FUN_020c020c(FdVec2Fx *out, const FdVec2Fx *v, int scale);
extern void FUN_020c0408(const FdVec2Fx *pt, FdObb2D obb, FdVec2Fx *out_pt);
extern int FUN_020c04ac(FdCollShape2D *a, FdVec2Fx *pt_a, FdCollShape2D *b, FdVec2Fx *pt_b);
extern int FUN_020c1334(int val);
extern void FUN_020c4320(s8 *buf, int width, int align, u32 max_len, int pad_ch);
extern void FUN_020c439c(s8 *buf, u32 width, u32 prec, int align, u32 max_len);

#ifdef __cplusplus
}

/* C++-only virtual class hierarchies & fixed-point wrapper for Wave 2 */
enum FdWeaponCatBool {
    FD_WCAT_FALSE = 0,
    FD_WCAT_TRUE  = 1
};

struct FdResistOwner {
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual void v0c(); virtual void v10(); virtual void v14();
    virtual u8 *get_class_mult();
    u8 _pad04[0x4d - 4];
    u8 base_resist[5];                  /* +0x4d */
};

struct FdAttachCamera {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70();
    virtual void on_detached_update();  /* +0x74 */
    u8 _pad04[0x14];
    VecFx32 eye_pos;                    /* +0x18 */
    VecFx32 target_pos;                 /* +0x24 */
    VecFx32 up_vec;                     /* +0x30 */
    u8 _pad3c[0x90 - 0x3c];
    void *attached_node;                /* +0x90 */
};

struct FdCombatActor {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36();
    virtual void on_player_hit(int delta, int max_hp); /* v37 = 0xdc */
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40();
    virtual int get_crit_rate();        /* v41 / v65 = 0x104 */
    virtual int get_armor(void *);      /* v42 / v66 = 0x108 */
    virtual int get_accessory(void *);  /* v43 / v67 = 0x10c */
    virtual void v44();                 /* v44 / v68 = 0x110 */
    virtual int get_weapon(void *);     /* v45 / v69 = 0x114 */

    u8 _pad04[0x20 - 4];
    FdStatSubObj stat_block;            /* +0x20 (starts at 0x20; owner_id at +0x88?) */
};

struct FdCombatActorFull : FdCombatActor {
};

/* Explicit layout views for actor member access without raw byte offsets */
struct FdDamageActor {
    u8 _pad04[0x5c - 4];
    u16 max_hp;                         /* +0x5c */
    u8 _pad5e[0xf8 - 0x5e];
    u32 actor_flags;                    /* +0xf8 */
    int actor_id;                       /* +0xfc */
    u8 _pad100[0x14e - 0x100];
    u16 current_hp;                     /* +0x14e */
    u8 _pad150[0x158 - 0x150];
    u8 status_mgr[0x24c - 0x158];       /* +0x158 */
    u8 hud_popup[4];                    /* +0x24c */

    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8();
    virtual void on_player_hit(int delta, int max_hp); /* +0xdc */
};

struct FdBattleActorBase {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40();
    virtual int get_crit_rate();        /* 0x104 */
    virtual int get_armor(void *);      /* 0x108 */
    virtual int get_accessory(void *);  /* 0x10c */
    virtual void v44();                 /* 0x110 */
    virtual int get_weapon(void *);     /* 0x114 */
};

struct FdBattleActor : FdBattleActorBase {
    u8 _pad04[0x20 - 4];
    u8 stat_sub[0x46 - 0x20];           /* +0x20 */
    s8 actor_kind;                      /* +0x46 */
    u8 _pad47[0x5c - 0x47];
    u16 max_hp;                         /* +0x5c */
    u16 max_pp;                         /* +0x5e */
    u8 _pad60[0x7a - 0x60];
    u8 mag_power_base;                  /* +0x7a */
    u8 _pad7b[0xd0 - 0x7b];
    int action_slot;                    /* +0xd0 */
    u8 _padd4[0xfc - 0xd4];
    int owner_id;                       /* +0xfc */
    u8 _pad100[0x149 - 0x100];
    s8 low_hp_flag;                     /* +0x149 */
    u8 _pad14a[0x14e - 0x14a];
    u16 current_hp;                     /* +0x14e */
    u8 _pad150[0x158 - 0x150];
    int status_mgr;                     /* +0x158 */
    u8 _pad15c[0x201 - 0x15c];
    s8 combo_extra;                     /* +0x201 */
    u8 _pad202[0x210 - 0x202];
    int charge_scale;                   /* +0x210 */
};

struct FdFx {
    int raw;
    FdFx() {}
    FdFx(int v) : raw(v) {}
    FdFx operator-(const FdFx &rhs) const { return FdFx(raw - rhs.raw); }
    FdFx operator+(const FdFx &rhs) const { return FdFx(raw + rhs.raw); }
    FdFx operator/(const FdFx &rhs) const {
        FdFx out;
        FdFx_DivRef(&out.raw, &raw, &rhs.raw);
        return out;
    }
    FdFx operator*(const FdFx &rhs) const {
        FdFx out;
        FdFx_MulRef(&out.raw, &raw, &rhs.raw);
        return out;
    }
    int operator>(const FdFx &rhs) const { return (raw > rhs.raw) ? FD_WCAT_TRUE : FD_WCAT_FALSE; }
    int operator<(const FdFx &rhs) const { return (raw < rhs.raw) ? FD_WCAT_TRUE : FD_WCAT_FALSE; }
    int operator<=(const FdFx &rhs) const { return (raw <= rhs.raw) ? FD_WCAT_TRUE : FD_WCAT_FALSE; }
    int operator>=(const FdFx &rhs) const { return (raw >= rhs.raw) ? FD_WCAT_TRUE : FD_WCAT_FALSE; }
};

struct FdAudio3DCfg {
    FdFx pan_scale;                     /* +0x00 */
    int far_dist;                       /* +0x04 */
    int near_dist;                      /* +0x08 */
    int min_pan_dist;                   /* +0x0c */
};

extern "C" {
extern FdAudio3DCfg DAT_020fca54;
extern FdFx UNK_020fca54;
}
#define FdAudio3D_CfgDat                DAT_020fca54
#define FdAudio3D_PanScaleDat           UNK_020fca54
#define FD_AS_ITEM_KEY_REF(obj)         (*(FdItemKey *)&(obj))
#define FD_AS_CITEM_KEY_REF(ptr)        (*(const FdItemKey *)(ptr))

extern "C" {
#endif

/* =========================================================================
 * Wave 3: GameSpy GP (BuddyStatusInfo, Login, Connect, GetInfo, SetInfo, Peer)
 * ========================================================================= */
#define FD_HTONL(x) \
    ((((u32)(x) << 24) & 0xff000000u) | \
     ((((u32)(x) << 8) & 0x00ff0000u) | \
      ((((u32)(x) >> 24) & 0x000000ffu) | \
       (((u32)(x) >> 8) & 0x0000ff00u))))

#define FD_GP_OK                        0
#define FD_GP_ERR_MEMORY                1
#define FD_GP_ERR_PARAM                 2
#define FD_GP_ERR_NETWORK               3
#define FD_GP_ERR_SERVER                4

typedef struct FdGpCallback {
    void *func;
    void *param;
} FdGpCallback;

typedef struct FdGpBuddyStatusInfo {
    u32 buddy_index;                    /* +0x00 */
    u32 status_state;                   /* +0x04 */
    char *rich_status;                  /* +0x08 */
    char *game_type;                    /* +0x0c */
    char *game_variant;                 /* +0x10 */
    char *game_map;                     /* +0x14 */
    u32 quiet_mode_flags;               /* +0x18 */
    u32 host_ip;                        /* +0x1c */
    u16 host_port;                      /* +0x20 */
    u16 _pad22;
    u32 host_private_ip;                /* +0x24 */
    u32 query_ip;                       /* +0x28 */
    u16 host_private_port;              /* +0x2c */
    u16 query_port;                     /* +0x2e */
    u32 product_id;                     /* +0x30 */
    u32 session_flags;                  /* +0x34 */
    void *extended_keys;                /* +0x38 */
} FdGpBuddyStatusInfo;

typedef struct FdGpLegacyStatus {
    u32 buddy_index;                    /* +0x00 */
} FdGpLegacyStatus;

typedef struct FdGpProfile {
    u32 profile_id;                     /* +0x00 */
    u32 user_id;                        /* +0x04 */
    FdGpLegacyStatus *buddy_status;     /* +0x08 */
    FdGpBuddyStatusInfo *buddy_info;    /* +0x0c */
    u8 _pad10[0x0c];
    char *peer_sig;                     /* +0x1c */
} FdGpProfile;

typedef struct FdGpBuddyStatusArg {
    u32 profile_id;                     /* +0x00 */
    u32 timestamp;                      /* +0x04 */
    u32 buddy_index;                    /* +0x08 */
} FdGpBuddyStatusArg;

typedef struct FdGpConnectRespArg {
    u32 result;                         /* +0x00 */
    u32 profile_id;                     /* +0x04 */
    char uniquenick[24];                /* +0x08 */
} FdGpConnectRespArg;

typedef struct FdGpGetInfoRespArg {
    u32 result;                         /* +0x00 */
    u32 profile_id;                     /* +0x04 */
    u8 payload[508];                    /* +0x08..+0x203 */
} FdGpGetInfoRespArg;

typedef struct FdGpPeerEventArg {
    int profile_id;                     /* +0x00 */
    int timestamp;                      /* +0x04 */
    char *message;                      /* +0x08 */
} FdGpPeerEventArg;

typedef struct FdGpConnectData {
    char server_challenge[0x80];        /* +0x000 */
    char client_challenge[0x21];        /* +0x080 */
    char password_hash[0x21];           /* +0x0a1 */
    char authtoken[0x100];              /* +0x0c2 */
    char partner_challenge[0x142];      /* +0x1c2 */
    u32 is_new_user;                    /* +0x304 */
} FdGpConnectData;

typedef struct FdGpOperation {
    u32 type;                           /* +0x00 */
    void *data;                         /* +0x04 */
    u32 blocking;                       /* +0x08 */
    FdGpCallback callback;              /* +0x0c */
    u32 state;                          /* +0x14 */
} FdGpOperation;

typedef struct FdGpPeer {
    int state;                          /* +0x00 */
    int _unk04;                         /* +0x04 */
    int ip;                             /* +0x08 */
    u16 port;                           /* +0x0c */
    u16 _pad0e;
    int profile_id;                     /* +0x10 */
    int timeout;                        /* +0x14 */
    int _unk18;                         /* +0x18 */
    char *in_buf_data;                  /* +0x1c */
    int in_buf_len;                     /* +0x20 */
    int in_buf_pos;                     /* +0x24 */
    int in_buf_cap;                     /* +0x28 */
    u8 out_buf[8];                      /* +0x2c */
    int out_pending;                    /* +0x34 */
    u8 _pad38[0x14];
    struct FdGpPeer *next;              /* +0x4c */
} FdGpPeer;

typedef struct FdGpConn {
    char error_str[0x100];              /* +0x000 */
    u32 info_caching;                   /* +0x100 */
    u32 _unk104;                        /* +0x104 */
    u32 _unk108;                        /* +0x108 */
    u32 firewall_flag;                  /* +0x10c */
    char nick[0x1f];                    /* +0x110 */
    char uniquenick[0x15];              /* +0x12f */
    char email[0x33];                   /* +0x144 */
    char password[0x21];                /* +0x177 */
    u32 sess_key;                       /* +0x198 */
    u32 user_id;                        /* +0x19c */
    u32 profile_id;                     /* +0x1a0 */
    u32 namespace_id;                   /* +0x1a4 */
    u8 _pad1a8[0x10];
    FdGpCallback cb_buddy_status;       /* +0x1b8 */
    FdGpCallback cb_buddy_msg;          /* +0x1c0 */
    FdGpCallback cb_buddy_utm;          /* +0x1c8 */
    u8 _pad1d0[0x24];
    u32 connect_state;                  /* +0x1f4 */
    u8 _pad1f8[0x18];
    char output_buf[0x20];              /* +0x210 */
    u16 peer_port;                      /* +0x230 */
    u8 _pad232[0x386];
    u32 error_code;                     /* +0x5b8 */
    u8 _pad5bc[0x14];
    u32 num_buddies;                    /* +0x5d0 */
    FdGpPeer *peer_list;                /* +0x5d4 */
    u8 _pad5d8[0x30];
    u32 product_id;                     /* +0x608 */
    u32 partner_id;                     /* +0x60c */
    char login_ticket[0x1c];            /* +0x610 */
    u32 quiet_mode_flags;               /* +0x62c */
} FdGpConn;

typedef struct FdGpInfoCache {
    char *nick;
    char *uniquenick;
    char *email;
    char *firstname;
    char *lastname;
    char *homepage;
    int icquin;
    char zipcode[11];
    char countrycode[3];
    u32 longitude;
    u32 latitude;
    char place[128];
    int birthday;
    int birthmonth;
    int birthyear;
    int sex;
    int publicmask;
    char *aimname;
    int pic;
    int ooc;
    int ind;
    int inc;
    int mar;
    int ch;
    int i1;
    int o1;
    int con;
} FdGpInfoCache;

/* Wave 3 function bridges */
#define FdGp_ProcessBuddyStatusInfo     FUN_020ca330
#define FdGp_SendLogin                  FUN_020cbee0
#define FdGp_ProcessConnect             FUN_020cc474
#define FdGp_ProcessGetInfo             FUN_020ccf44
#define FdGp_SetInfoString              FUN_020cd8cc
#define FdGp_ProcessPeer                FUN_020cecd0

/* Wave 3 CRT / GameSpy externs */
#define FdCrt_AssertFail                FUN_02000edc
#define FdCrt_MemSet                    FUN_02001540
#define FdCrt_MemCmp                    FUN_020015ac
#define FdCrt_StrLen                    FUN_02003c70
#define FdCrt_Atof                      FUN_02005340
#define FdCrt_Atoi                      FUN_02005898
#define FdCrt_DoubleToFloatBits         FUN_02008718
#define FdCrt_Sprintf                   FUN_02066274
#define FdGs_DArrayNew                  FUN_020c6da8
#define FdGs_Md5Digest                  FUN_020c7428
#define FdGs_CurrentTimeMs              FUN_020c7788
#define FdGs_StrDup                     FUN_020c77cc
#define FdGs_StrToLower                 FUN_020c77f0
#define FdGs_Malloc                     FUN_020c7bcc
#define FdGs_Free                       FUN_020c7bec
#define FdGp_UdpGetPeerState            FUN_020c83f4
#define FdGp_SendPeerMessage            FUN_020ca9a8
#define FdGp_PeerHandleGetKeys          FUN_020caa9c
#define FdGp_PeerHandleKeysResp         FUN_020caaf4
#define FdGp_AppendStr                  FUN_020cb184
#define FdGp_AppendInt                  FUN_020cb1a0
#define FdGp_PeerSendBuf                FUN_020cb574
#define FdGp_PeerReadMsg                FUN_020cb68c
#define FdGp_PeerClearInBuf             FUN_020cb744
#define FdGp_CallErrorCb                FUN_020cb778
#define FdGp_AddCallback                FUN_020cb81c
#define FdGp_GenChallenge               FUN_020cbafc
#define FdGp_SendNewUser                FUN_020cc280
#define FdGp_ParseBirthday              FUN_020cccd4
#define FdGp_CopyInfoToResp             FUN_020ccd44
#define FdGp_SetProfileInfoStr          FUN_020cd564
#define FdGp_SetUserInfoStr             FUN_020cd594
#define FdGp_SetInfoInt                 FUN_020cd5c4
#define FdGp_CacheInfo                  FUN_020cdfb8
#define FdGp_FreeExtendedKey            FUN_020ce0c0
#define FdGp_RemoveOperation            FUN_020ce7d0
#define FdGp_PeerConnect                FUN_020cec58
#define FdGp_AddProfile                 FUN_020cf714
#define FdGp_FindProfileById            FUN_020cf7a8
#define FdGp_RemoveProfileById          FUN_020cf87c
#define FdGp_FindProfileByNick          FUN_020cf8e8
#define FdGp_FreeLegacyStatus           FUN_020cf9a0
#define FdGp_ProcessTransferMsg         FUN_020d16c4
#define FdGp_StrCopyTrunc               FUN_020d183c
#define FdGp_CheckError                 FUN_020d1888
#define FdGp_ValueForKey                FUN_020d191c
#define FdGp_SetError                   FUN_020d1b58
#define FdGp_SetErrorString             FUN_020d1b74
#define FdGp_EncodePassword             FUN_020d1b84

#define FdGp_UpperTableDat              DAT_020eb9d8
#define FdGp_ErrMalformedStatusDat      DAT_020fd108
#define FdGp_ErrOomStatusDat            DAT_020fd144
#define FdGp_KeyProfileDat              DAT_020fd198
#define FdGp_KeyStateDat                DAT_020fd1a4
#define FdGp_KeyHostIpDat               DAT_020fd1ac
#define FdGp_KeyHostPortDat             DAT_020fd1b4
#define FdGp_KeyHostPrivIpDat           DAT_020fd1bc
#define FdGp_KeyQueryIpDat              DAT_020fd1c8
#define FdGp_KeyHostPrivPortDat         DAT_020fd1d4
#define FdGp_KeyQueryPortDat            DAT_020fd1dc
#define FdGp_KeyQuietFlagsDat           DAT_020fd1e4
#define FdGp_KeyRichStatusDat           DAT_020fd1f0
#define FdGp_KeyGameTypeDat             DAT_020fd1fc
#define FdGp_KeyGameVariantDat          DAT_020fd208
#define FdGp_KeyGameMapDat              DAT_020fd214
#define FdGp_KeySessionFlagsDat         DAT_020fd220
#define FdGp_KeyProductIdDat            DAT_020fd22c
#define FdGp_ErrOomConnectDat           DAT_020fd7a0
#define FdGp_FmtNsPrefixDat             DAT_020fd7b0
#define FdGp_EmptyStrDat                DAT_020fd7b4
#define FdGp_FmtUniqueIdentityDat       DAT_020fd7b8
#define FdGp_FmtNickEmailIdentityDat    DAT_020fd7c0
#define FdGp_FmtLoginProofDat           DAT_020fd7c8
#define FdGp_LoginSpacesDat             DAT_020fd7d8
#define FdGp_TagLoginDat                DAT_020fd80c
#define FdGp_TagChallengeDat            DAT_020fd814
#define FdGp_TagAuthTokenDat            DAT_020fd820
#define FdGp_TagUniqueNickDat           DAT_020fd82c
#define FdGp_TagUserDat                 DAT_020fd83c
#define FdGp_TagAtDat                   DAT_020fd844
#define FdGp_TagUserIdDat               DAT_020fd848
#define FdGp_TagProfileIdDat            DAT_020fd854
#define FdGp_TagNamespaceIdDat          DAT_020fd860
#define FdGp_TagResponseDat             DAT_020fd86c
#define FdGp_TagFirewallDat             DAT_020fd878
#define FdGp_TagPortDat                 DAT_020fd884
#define FdGp_TagProductIdDat            DAT_020fd88c
#define FdGp_TagGameNameDat             DAT_020fd898
#define FdGp_TagPartnerIdDat            DAT_020fd8a4
#define FdGp_TagSdkRevDat               DAT_020fd8b4
#define FdGp_TagQuietDat                DAT_020fd8c4
#define FdGp_TagId1Dat                  DAT_020fd8cc
#define FdGp_TagFinalDat                DAT_020fd8d4
#define FdGp_KeyPidErrDat               DAT_020fd914
#define FdGp_TagLc1Dat                  DAT_020fd91c
#define FdGp_ErrParseConnectDat         DAT_020fd924
#define FdGp_TagNurDat                  DAT_020fd954
#define FdGp_ErrParseRespDat            DAT_020fd95c
#define FdGp_TagLc2Dat                  DAT_020fd98c
#define FdGp_KeySessKeyDat              DAT_020fd994
#define FdGp_KeyLoginTicketDat          DAT_020fd9a0
#define FdGp_KeyProofDat                DAT_020fd9a8
#define FdGp_ErrProofMismatchDat        DAT_020fd9b0
#define FdGp_AssertFileInfoDat          DAT_020fda38
#define FdGp_AssertMsgInfoDat           DAT_020fda4c
#define FdGp_TagPiDat                   DAT_020fda80
#define FdGp_ErrParseInfoDat            DAT_020fda88
#define FdGp_KeyInfoPidDat              DAT_020fdab8
#define FdGp_AssertPidPosDat            DAT_020fdac4
#define FdGp_KeyNickDat                 DAT_020fdad4
#define FdGp_KeyUniqueNickDat           DAT_020fdadc
#define FdGp_KeyEmailDat                DAT_020fdaec
#define FdGp_KeyFirstNameDat            DAT_020fdaf4
#define FdGp_KeyLastNameDat             DAT_020fdb00
#define FdGp_KeyIcqUinDat               DAT_020fdb0c
#define FdGp_KeyHomepageDat             DAT_020fdb18
#define FdGp_KeyZipcodeDat              DAT_020fdb24
#define FdGp_KeyCountryDat              DAT_020fdb30
#define FdGp_KeyLonDat                  DAT_020fdb40
#define FdGp_KeyLatDat                  DAT_020fdb48
#define FdGp_KeyPlaceDat                DAT_020fdb50
#define FdGp_KeyBirthdayDat             DAT_020fdb58
#define FdGp_KeySexDat                  DAT_020fdb64
#define FdGp_KeyPublicMaskDat           DAT_020fdb6c
#define FdGp_KeyAimNameDat              DAT_020fdb74
#define FdGp_KeyPicDat                  DAT_020fdb7c
#define FdGp_KeyOocDat                  DAT_020fdb84
#define FdGp_KeyIndDat                  DAT_020fdb8c
#define FdGp_KeyIncDat                  DAT_020fdb94
#define FdGp_KeyMarDat                  DAT_020fdb9c
#define FdGp_KeyChDat                   DAT_020fdba4
#define FdGp_KeyI1Dat                   DAT_020fdbac
#define FdGp_KeyO1Dat                   DAT_020fdbb4
#define FdGp_KeyConDat                  DAT_020fdbbc
#define FdGp_KeySigDat                  DAT_020fdbc4
#define FdGp_ErrOomInfoDat              DAT_020fdbcc
#define FdGp_SexMaleStrDat              DAT_020fdc34
#define FdGp_SexFemaleStrDat            DAT_020fdc38
#define FdGp_SexPatStrDat               DAT_020fdc3c
#define FdGp_ErrBadInfoFieldDat         DAT_020fdccc
#define FdGp_ErrEmptyInfoValDat         DAT_020fdcdc
#define FdGp_KeyPasswordEncDat          DAT_020fdcec
#define FdGp_ErrBadCountryLenDat        DAT_020fdcfc
#define FdGp_KeyBirthMonthDat           DAT_020fdd14
#define FdGp_KeyBirthYearDat            DAT_020fdd28
#define FdGp_KeyLatLonStrDat            DAT_020fdd3c
#define FdGp_ErrOomPeerDat              UNK_020fdf1c
#define FdGp_PeerPongStrDat             UNK_020fdf2c
#define FdGp_GameNameBufDat             DAT_0211cfc8

extern const u8 DAT_020eb9d8[];
extern const char DAT_020fd108[], DAT_020fd144[], DAT_020fd198[], DAT_020fd1a4[];
extern const char DAT_020fd1ac[], DAT_020fd1b4[], DAT_020fd1bc[], DAT_020fd1c8[];
extern const char DAT_020fd1d4[], DAT_020fd1dc[], DAT_020fd1e4[], DAT_020fd1f0[];
extern const char DAT_020fd1fc[], DAT_020fd208[], DAT_020fd214[], DAT_020fd220[], DAT_020fd22c[];
extern const char DAT_020fd7a0[], DAT_020fd7b0[];
extern const u8 DAT_020fd7b4[];
extern const char DAT_020fd7b8[], DAT_020fd7c0[], DAT_020fd7c8[], DAT_020fd7d8[];
extern const char DAT_020fd80c[], DAT_020fd814[], DAT_020fd820[], DAT_020fd82c[];
extern const char DAT_020fd83c[], DAT_020fd844[], DAT_020fd848[], DAT_020fd854[];
extern const char DAT_020fd860[], DAT_020fd86c[], DAT_020fd878[], DAT_020fd884[];
extern const char DAT_020fd88c[], DAT_020fd898[], DAT_020fd8a4[], DAT_020fd8b4[];
extern const char DAT_020fd8c4[], DAT_020fd8cc[], DAT_020fd8d4[];
extern const char DAT_020fd914[], DAT_020fd91c[], DAT_020fd924[], DAT_020fd954[];
extern const char DAT_020fd95c[], DAT_020fd98c[], DAT_020fd994[], DAT_020fd9a0[];
extern const char DAT_020fd9a8[], DAT_020fd9b0[];
extern const char DAT_020fda38[], DAT_020fda4c[], DAT_020fda80[], DAT_020fda88[];
extern const char DAT_020fdab8[], DAT_020fdac4[], DAT_020fdad4[], DAT_020fdadc[];
extern const char DAT_020fdaec[], DAT_020fdaf4[], DAT_020fdb00[], DAT_020fdb0c[];
extern const char DAT_020fdb18[], DAT_020fdb24[], DAT_020fdb30[], DAT_020fdb40[];
extern const char DAT_020fdb48[], DAT_020fdb50[], DAT_020fdb58[], DAT_020fdb64[];
extern const char DAT_020fdb6c[], DAT_020fdb74[], DAT_020fdb7c[], DAT_020fdb84[];
extern const char DAT_020fdb8c[], DAT_020fdb94[], DAT_020fdb9c[], DAT_020fdba4[];
extern const char DAT_020fdbac[], DAT_020fdbb4[], DAT_020fdbbc[], DAT_020fdbc4[], DAT_020fdbcc[];
extern const u8 DAT_020fdc34[], DAT_020fdc38[], DAT_020fdc3c[];
extern const char DAT_020fdccc[], DAT_020fdcdc[], DAT_020fdcec[], DAT_020fdcfc[];
extern const char DAT_020fdd14[], DAT_020fdd28[], DAT_020fdd3c[];
extern char UNK_020fdf1c[], UNK_020fdf2c[];
extern const char DAT_0211cfc8[];

extern void FUN_02000edc(const char *expr, const char *msg, const char *file, int line);
extern void *FUN_02001540(void *dst, int val, u32 n);
extern int FUN_020015ac(const void *a, const void *b, u32 n);
extern u32 FUN_02003c70(const char *str);
extern u64 FUN_02005340(const char *str);
extern int FUN_02005898(const char *str);
extern u32 FUN_02008718(u64 dbl_bits);
extern int FUN_02066274(char *dst, const char *fmt, ...);
extern void *FUN_020c6da8(int elem_size, int init_cap, void (*free_fn)(void *));
extern u32 FUN_020c7428(const char *src, u32 len, char *digest_out);
extern u32 FUN_020c7788(u32 unused);
extern char *FUN_020c77cc(const char *src);
extern void FUN_020c77f0(char *str);
extern void *FUN_020c7bcc(u32 size);
extern void FUN_020c7bec(void *ptr);
extern int FUN_020c83f4(int ip, u16 port, int *state_out);
extern void FUN_020ca9a8(FdGpConn **conn, int profile_id, int type, char *msg, int a, int b);
extern int FUN_020caa9c(FdGpConn **conn, FdGpPeer *peer, char *msg);
extern int FUN_020caaf4(FdGpConn **conn, FdGpPeer *peer, char *msg);
extern int FUN_020cb184(FdGpConn **conn, char *buf, const char *str);
extern int FUN_020cb1a0(FdGpConn **conn, char *buf, u32 val);
extern int FUN_020cb574(FdGpConn **conn, int ip, u16 port, void *buf, int *closed_out, int flag);
extern int FUN_020cb68c(FdGpConn **conn, void *in_buf, char **msg_out, int *type_out, int *len_out);
extern void FUN_020cb744(FdGpConn **conn, void *in_buf);
extern void FUN_020cb778(FdGpConn **conn, int err_type, int fatal);
extern int FUN_020cb81c(FdGpConn **conn, FdGpCallback cb, void *arg, void *op, int type);
extern void FUN_020cbafc(char *buf, int len);
extern int FUN_020cbee0(FdGpConn **conn, FdGpConnectData *data);
extern int FUN_020cc280(FdGpConn **conn, FdGpConnectData *data);
extern int FUN_020cccd4(FdGpConn **conn, int packed_date, int *day, int *month, int *year);
extern void FUN_020ccd44(FdGpInfoCache *cache, void *resp_out);
extern int FUN_020cd564(FdGpConn **conn, const char *key, const char *val);
extern int FUN_020cd594(FdGpConn **conn, const char *key, const char *val);
extern int FUN_020cd5c4(FdGpConn **conn, u32 field, int val);
extern void FUN_020cdfb8(FdGpConn **conn, FdGpProfile *profile, FdGpInfoCache *cache);
extern void FUN_020ce0c0(void *elem);
extern void FUN_020ce7d0(FdGpConn **conn, FdGpOperation *op);
extern int FUN_020cec58(FdGpConn **conn, FdGpPeer *peer);
extern FdGpProfile *FUN_020cf714(FdGpConn **conn, int profile_id);
extern int FUN_020cf7a8(FdGpConn **conn, int profile_id, FdGpProfile **out_profile);
extern void FUN_020cf87c(FdGpConn **conn, u32 profile_id);
extern int FUN_020cf8e8(FdGpConn **conn, char *nick, char *email, FdGpProfile **out_profile);
extern void FUN_020cf9a0(FdGpLegacyStatus *status);
extern void FUN_020d16c4(FdGpConn **conn, FdGpPeer *peer, int kind, char *buf_data, char *msg, int len);
extern void FUN_020d183c(char *dst, const char *src, int max_len);
extern int FUN_020d1888(FdGpConn **conn, char *msg, int blocking);
extern int FUN_020d191c(char *msg, const char *key, char *val_out, int max_len);
extern void FUN_020d1b58(FdGpConn **conn, int code, const char *msg);
extern void FUN_020d1b74(FdGpConn **conn, const char *msg);
extern void FUN_020d1b84(char *src, char *dst);

#define FD_GP_OOM(conn, msg) do { FdGp_SetErrorString((conn), (msg)); return FD_GP_ERR_MEMORY; } while (0)
#define FD_GP_FATAL(conn, code, msg) do { \
    FdGp_SetError((conn), (code), (msg)); \
    FdGp_CallErrorCb((conn), FD_GP_ERR_NETWORK, 1); \
    return FD_GP_ERR_NETWORK; \
} while (0)
#define FD_GP_CHECK(expr) do { int _fd_st = (expr); if (_fd_st) return _fd_st; } while (0)
#define FD_GP_PARAM_ERR(conn, msg) do { FdGp_SetErrorString((conn), (msg)); return FD_GP_ERR_PARAM; } while (0)

/* =========================================================================
 * Wave 4: GameSpy GT2, NatNeg/Natify, QR2, and ServerBrowsing QueryEngine
 * ========================================================================= */
#define FD_HTONS(x) ((u16)((((u16)(x) >> 8) & 0xff) | (((u16)(x) << 8) & 0xff00)))
#define FD_NTOHS(x) ((u16)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))
#define FD_NTOHS_S32(x) ((u16)((u8)((int)(x) >> 8) | (((x) << 8) & 0xff00)))
#define FD_BSWAP32_U8(x) \
    ((((x) << 24) & 0xff000000u) | \
     ((((x) << 8) & 0x00ff0000u) | \
      (((u8)((x) >> 24)) | (((x) >> 8) & 0x0000ff00u))))
#define FD_BSWAP32_LR(x) \
    ((((x) >> 24) & 0x000000ffu) | (((x) >> 8) & 0x0000ff00u) | \
     (((x) << 8) & 0x00ff0000u) | (((x) << 24) & 0xff000000u))

typedef struct FdSockAddrIn {
    u8 sin_len;                         /* +0x00 */
    u8 sin_family;                      /* +0x01 */
    u16 sin_port;                       /* +0x02 */
    u32 sin_addr;                       /* +0x04 */
} FdSockAddrIn;

typedef struct FdHostEnt {
    char *h_name;                       /* +0x00 */
    char **h_aliases;                   /* +0x04 */
    u16 h_addrtype;                     /* +0x08 */
    u16 h_length;                       /* +0x0a */
    u32 **h_addr_list;                  /* +0x0c */
} FdHostEnt;

typedef struct FdKvCursorState {
    u8 _pad00[0x20];
    int toggle;                         /* +0x20 */
} FdKvCursorState;

/* GT2 structs */
typedef struct FdGt2QueueEntry {
    int buf_offset;                     /* +0x00 */
    int len;                            /* +0x04 */
    int msg_type;                       /* +0x08 */
    u16 seq;                            /* +0x0c */
    u16 _pad0e;
} FdGt2QueueEntry;

typedef struct FdGt2RingBuf {
    void *data;                         /* +0x00 */
    int size;                           /* +0x04 */
    int len;                            /* +0x08 */
} FdGt2RingBuf;

typedef struct FdGt2Socket {
    int sock;                           /* +0x00 */
    u32 local_ip;                       /* +0x04 */
    u16 local_port;                     /* +0x08 */
    u16 _pad0a;
    void *connections;                  /* +0x0c */
    void *closed_connections;           /* +0x10 */
    u8 _pad14[0x0c];
    void *connect_attempt_cb;           /* +0x20 */
    void *socket_error_cb;              /* +0x24 */
    void *send_dump_cb;                 /* +0x28 */
    void *recv_dump_cb;                 /* +0x2c */
    u8 _pad30[8];
    int in_buf_size;                    /* +0x38 */
    int out_buf_size;                   /* +0x3c */
    int protocol_type;                  /* +0x40 */
    int protocol_offset;                /* +0x44 */
    int _unk48;                         /* +0x48 */
} FdGt2Socket;

typedef struct FdGt2Conn {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;
    FdGt2Socket *socket;                /* +0x08 */
    int state;                          /* +0x0c */
    u8 _pad10[0x0c];
    u32 start_time;                     /* +0x1c */
    u8 _pad20[0x24];
    FdGt2RingBuf in_buf;                /* +0x44 (+0x4c = in_buf.len) */
    FdGt2RingBuf out_buf;               /* +0x50 */
    void *in_queue;                     /* +0x5c */
    void *out_queue;                    /* +0x60 */
    u16 next_out_seq;                   /* +0x64 */
    u16 expected_in_seq;                /* +0x66 */
    u8 _pad68[0x20];
    u32 last_send_time;                 /* +0x88 */
    u8 _pad8c[0x0c];
    void *send_filters;                 /* +0x98 */
    void *recv_filters;                 /* +0x9c */
} FdGt2Conn;

/* Natify / NatNeg structs */
typedef struct FdNatifyPkt {
    u8 magic[6];                        /* +0x00 */
    u8 version;                         /* +0x06 */
    u8 packet_type;                     /* +0x07 */
    u32 cookie;                         /* +0x08 */
    u8 port_type;                       /* +0x0c */
    u8 _fd;
    u8 _fe;
    u8 _ff;
    u32 pub_ip;                         /* +0x10 */
    u16 pub_port;                       /* +0x14 */
    u8 _extra[0x36];                    /* +0x16 */
} FdNatifyPkt;

typedef struct FdNatMapping {
    u32 priv_ip;                        /* +0x00 */
    u16 priv_port;                      /* +0x04 */
    u16 _pad06;
    u32 pub_ip;                         /* +0x08 */
    u16 pub_port;                       /* +0x0c */
    u16 _pad0e;
} FdNatMapping;

typedef struct FdNatInfo {
    u8 _pad00[0x80];
    int ip_restricted;                  /* +0x80 */
    int port_restricted;                /* +0x84 */
    u32 promiscuity;                    /* +0x88 */
    u32 nat_type;                       /* +0x8c */
    u32 mapping_scheme;                 /* +0x90 */
    FdNatMapping mappings[4];           /* +0x94..+0xd3 */
    u32 qr2_compatible;                 /* +0xd4 */
} FdNatInfo;

typedef struct FdNatNegInitPkt {
    u8 magic[6];                        /* +0x00 */
    u8 version;                         /* +0x06 */
    u8 packet_type;                     /* +0x07 */
    u32 cookie;                         /* +0x08 */
    u8 port_type;                       /* +0x0c */
    u8 client_index;                    /* +0x0d */
    u8 use_game_port;                   /* +0x0e */
    u8 local_ip[4];                     /* +0x0f */
    u8 local_port[2];                   /* +0x13 */
    char gamename[67];                  /* +0x15 */
} FdNatNegInitPkt;

typedef void (*FdNatNegDoneCb)(int, int, void *, int);

typedef struct FdNatNegClient {
    int neg_sock;                       /* +0x00 */
    int game_sock;                      /* +0x04 */
    int cookie;                         /* +0x08 */
    int client_index;                   /* +0x0c */
    int state;                          /* +0x10 */
    int init_ack_0;                     /* +0x14 */
    int init_ack_1;                     /* +0x18 */
    int init_ack_2;                     /* +0x1c */
    int init_ack_3;                     /* +0x20 */
    int retry_count;                    /* +0x24 */
    int max_retries;                    /* +0x28 */
    u32 retry_time;                     /* +0x2c */
    u32 peer_ip;                        /* +0x30 */
    u16 peer_port;                      /* +0x34 */
    u16 _pad36;
    u32 _unk38;                         /* +0x38 */
    FdNatNegDoneCb done_cb;             /* +0x3c */
    int user_data;                      /* +0x40 */
    int done_arg0;                      /* +0x44 */
    int done_arg1;                      /* +0x48 */
    u8 done_payload[4];                 /* +0x4c */
} FdNatNegClient;

/* QR2 structs */
typedef enum FdQr2KeyType {
    FD_QR2_KEY_SERVER = 0,
    FD_QR2_KEY_PLAYER = 1,
    FD_QR2_KEY_TEAM   = 2,
    FD_QR2_KEY_MAX    = 3
} FdQr2KeyType;

typedef struct FdQr2KeyList {
    u8 keys[256];
    int count;
} FdQr2KeyList;

typedef struct FdQr2Buffer {
    u8 buf[0x578];                      /* 1400 bytes */
    int len;
} FdQr2Buffer;

typedef struct FdQr2SplitState {
    FdQr2KeyType section;               /* +0x00 */
    int sequence;                       /* +0x04 */
    int key_idx;                        /* +0x08 */
    int num_rows;                       /* +0x0c */
    int cur_row;                        /* +0x10 */
    u8 keys[256];                       /* +0x14 */
    int key_count;                      /* +0x114 */
} FdQr2SplitState;

typedef void (*FdQr2ServerKeyCb)(int, void *, void *);
typedef void (*FdQr2RowKeyCb)(int, int, void *, void *);
typedef void (*FdQr2KeyListCb)(FdQr2KeyType, void *, void *);
typedef int (*FdQr2CountCb)(FdQr2KeyType, void *);
typedef void (*FdQr2AddErrorCb)(int, char *, void *);
typedef void (*FdQr2NatNegCb)(char *, int, void *);

typedef struct FdQr2Rec {
    int hb_sock;                        /* +0x000 */
    char gamename[0x40];                /* +0x004 */
    char secret_key[0x40];              /* +0x044 */
    s8 instance_key[4];                 /* +0x084 */
    FdQr2ServerKeyCb server_key_cb;     /* +0x088 */
    FdQr2RowKeyCb player_key_cb;        /* +0x08c */
    FdQr2RowKeyCb team_key_cb;          /* +0x090 */
    FdQr2KeyListCb key_list_cb;         /* +0x094 */
    FdQr2CountCb count_cb;              /* +0x098 */
    FdQr2AddErrorCb add_error_cb;       /* +0x09c */
    void *natneg_cb_reg;                /* +0x0a0 */
    void *client_msg_cb;                /* +0x0a4 */
    void *public_addr_cb;               /* +0x0a8 */
    u32 last_hb_time;                   /* +0x0ac */
    u32 last_ka_time;                   /* +0x0b0 */
    u32 user_state_changed;             /* +0x0b4 */
    int listed_state;                   /* +0x0b8 */
    int is_public;                      /* +0x0bc */
    int qport;                          /* +0x0c0 */
    int read_socket;                    /* +0x0c4 */
    int nat_negotiate;                  /* +0x0c8 */
    FdSockAddrIn hb_addr;               /* +0x0cc */
    FdQr2NatNegCb nn_internal_cb;       /* +0x0d4 */
    int client_msg_keys[10];            /* +0x0d8 */
    int cur_msg_key;                    /* +0x100 */
    u32 public_ip;                      /* +0x104 */
    u16 public_port;                    /* +0x108 */
    u16 _pad10a;
    void *udata;                        /* +0x10c */
    u8 backend_options;                 /* +0x110 */
    u8 _pad111[3];
    char client_msgs[0xc80];            /* +0x114 */
} FdQr2Rec;

/* ServerBrowsing QueryEngine structs */
typedef struct FdSbServer {
    u32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u16 _pad06;
    u32 private_ip;                     /* +0x08 */
    u16 private_port;                   /* +0x0c */
    u8 _pad0e[6];
    u8 flags;                           /* +0x14 */
    u8 flags2;                          /* +0x15 */
    u8 _pad16[6];
    u32 update_time;                    /* +0x1c */
    u32 challenge;                      /* +0x20 */
    u8 _pad24[4];
    u8 split_state;                     /* +0x28 */
} FdSbServer;

typedef struct FdSbQueryEngine FdSbQueryEngine;
typedef void (*FdSbQueryCb)(FdSbQueryEngine *, int, FdSbServer *, int);

struct FdSbQueryEngine {
    int query_version;                  /* +0x00 */
    u8 _pad04[4];
    u8 query_list[0x18];                /* +0x08 */
    int sock;                           /* +0x20 */
    u8 _pad24[4];
    u32 my_public_ip;                   /* +0x28 */
    u8 basic_fields[0x14];              /* +0x2c */
    int num_basic_fields;               /* +0x40 */
    FdSbQueryCb list_cb;                /* +0x44 */
    int cb_instance;                    /* +0x48 */
};

/* Wave 4 function bridges */
#define FdKv_ExtractValue               FUN_020d2110
#define FdGt2_InsertIncomingMessage     FUN_020d3cc8
#define FdGt2_DeliverQueuedMessages     FUN_020d3e34
#define FdGt2_HandleReceivedPacket      FUN_020d4174
#define FdGt2_ReceiveMessages           FUN_020d4430
#define FdGt2_CreateSocket              FUN_020d4be8
#define FdGt2_NewIncomingConnection     FUN_020d4da0
#define FdGt2_SocketSend                FUN_020d4f50
#define FdGt2_StringToAddress           FUN_020d51c0
#define FdNatify_ProcessPacket          FUN_020d5360
#define FdNatify_DetermineType          FUN_020d554c
#define FdNatNeg_SendInitPackets        FUN_020d5a28
#define FdNatNeg_ThinkClient            FUN_020d5e9c
#define FdQr2_InitInternal              FUN_020d6374
#define FdQr2_ProcessQueryKeys          FUN_020d6b08
#define FdQr2_BuildSplitPacket          FUN_020d6ce8
#define FdQr2_ParseQuery                FUN_020d7288
#define FdQr2_SendHeartbeat             FUN_020d7568
#define FdSb_SendServerQuery            FUN_020d7a50
#define FdSb_ParseQueryResponse         FUN_020d7ce8

/* Wave 4 externs & globals */
#define FdCrt_MemCopy                   FUN_020014d4
#define FdCrt_Rand                      FUN_02003a78
#define FdCrt_SRand                     FUN_02003aac
#define FdCrt_StrCpy                    FUN_02003c8c
#define FdCrt_StrCat                    FUN_02003da4
#define FdCrt_StrChr                    FUN_02003f6c
#define FdCrt_StrStr                    FUN_02003fa8
#define FdNet_GetHostByName             FUN_0202820c
#define FdNet_InetNtoa                  FUN_0202862c
#define FdCrt_SScanf                    FUN_0206bfa0
#define FdGs_DArrayFree                 FUN_020c6de0
#define FdGs_DArrayLength               FUN_020c6e0c
#define FdGs_DArrayNth                  FUN_020c6e10
#define FdGs_DArrayInsertSorted         FUN_020c6e84
#define FdGs_TableNew                   FUN_020c70b8
#define FdGs_TableFree                  FUN_020c718c
#define FdGs_TableEnter                 FUN_020c7228
#define FdGs_SocketCreate               FUN_020c7468
#define FdGs_SocketClose                FUN_020c7478
#define FdGs_SocketBind                 FUN_020c7498
#define FdGs_SocketRecvFrom             FUN_020c750c
#define FdGs_SocketSendTo               FUN_020c7540
#define FdGs_SocketGetSockName          FUN_020c7574
#define FdGs_InetAddr                   FUN_020c7590
#define FdGs_SocketLastError            FUN_020c75a8
#define FdGs_SocketCanRecv              FUN_020c7694
#define FdGs_SocketCanSend              FUN_020c76b0
#define FdGs_SocketStartup              FUN_020c781c
#define FdGs_CurrentTime                FUN_020c7824
#define FdGt2_AllocRingBuf              FUN_020d2a98
#define FdGt2_RingBufFreeSpace          FUN_020d2ab4
#define FdGt2_RingBufWrite              FUN_020d2b30
#define FdGt2_CallDumpCb                FUN_020d3030
#define FdGt2_CallUnrecognizedCb        FUN_020d30e0
#define FdGt2_AcceptIncoming            FUN_020d3190
#define FdGt2_SeqDiff                   FUN_020d37c8
#define FdGt2_HandleUnreliable          FUN_020d38ec
#define FdGt2_DeliverMessage            FUN_020d3c24
#define FdGt2_CompareQueueEntry         FUN_020d3cbc
#define FdGt2_RemoveQueuedEntry         FUN_020d3dd8
#define FdGt2_HandleAppMsg              FUN_020d3ea4
#define FdGt2_HandleCtrlMsg             FUN_020d4104
#define FdGt2_HandleConnReset           FUN_020d4340
#define FdGt2_HandleMsgSizeErr          FUN_020d43d0
#define FdGt2_SendNackRange             FUN_020d4a24
#define FdGt2_SendClosedToConn          FUN_020d4ab0
#define FdGt2_SendClosedToAddr          FUN_020d4ac0
#define FdGt2_ConnHashFn                FUN_020d4b84
#define FdGt2_ConnCmpFn                 FUN_020d4b98
#define FdGt2_ConnFreeFn                FUN_020d4bb4
#define FdGt2_FindConnection            FUN_020d4bc0
#define FdGt2_AllocConnStruct           FUN_020d4d94
#define FdGt2_SocketFatalError          FUN_020d5128
#define FdGt2_ApplySendOffset           FUN_020d52c8
#define FdNatify_GetLocalIp             FUN_020d52f8
#define FdNatify_GetLocalPort           FUN_020d5334
#define FdNatify_RecordMapping          FUN_020d535c
#define FdNatNeg_CancelClient           FUN_020d5808
#define FdNatNeg_SendPacket             FUN_020d5880
#define FdNatNeg_GetLocalIp             FUN_020d58b4
#define FdNatNeg_GetLocalPort           FUN_020d58f0
#define FdNatNeg_SendReport             FUN_020d5918
#define FdNatNeg_FinishClient           FUN_020d59c8
#define FdNatNeg_SendConnectPing        FUN_020d5bcc
#define FdNatNeg_PollNatify             FUN_020d5c90
#define FdNatNeg_RemoveByCookie         FUN_020d5e78
#define FdNatNeg_ProcessData            FUN_020d62b0
#define FdQr2_BufAddInt                 FUN_020d6750
#define FdQr2_BufAddStr                 FUN_020d6770
#define FdQr2_RegisterStdKeys           FUN_020d67b4
#define FdQr2_ResolveMasterAddr         FUN_020d67f4
#define FdQr2_BufInitHeader             FUN_020d6a10
#define FdQr2_SendChallengeResp         FUN_020d6a30
#define FdQr2_HandlePublicAddr          FUN_020d6a94
#define FdQr2_AppendKeySections         FUN_020d6cb0
#define FdQr2_ProcessV2Query            FUN_020d6ee4
#define FdQr2_ProcessClientMsg          FUN_020d6fdc
#define FdQr2_CheckDupMsgKey            FUN_020d7090
#define FdQr2_HandlePreQuery            FUN_020d70d4
#define FdQr2_ValidateChallenge         FUN_020d71f8
#define FdSb_IsKeyHidden                FUN_020d7790
#define FdSb_ListAppend                 FUN_020d79b4
#define FdSb_ListRemove                 FUN_020d7a08
#define FdSb_ServerAddKeyVal            FUN_020d810c
#define FdSb_ServerParseFullKeys        FUN_020d8364
#define FdSb_ServerParseSplitKeys       FUN_020d8494
#define FdSb_NextNullStrLen             FUN_020d915c

#define FdCrt_CtypeTableDat             DAT_020eba58
#define FdKv_BackslashDat               DAT_020fe704
#define FdGt2_MagicBytesDat             DAT_020feab4
#define FdGt2_AssertFileDat             DAT_020fead0
#define FdGt2_AssertHostLenDat          DAT_020feaf4
#define FdGt2_AssertMsgDat              DAT_020feb14
#define FdNatNeg_NatifySocksDat         DAT_020feb28
#define FdNatNeg_MagicBytesDat          DAT_020feb34
#define FdQr2_ActiveRecDat              DAT_020feb98
#define FdQr2_StaticRecDat              DAT_020feb9c
#define FdQr2_MasterHostFmtDat          DAT_020ff930
#define FdQr2_EmptyKeyNameDat           UNK_020ff9a8
#define FdQr2_EmptyValDat               UNK_020ff9b0
#define FdQr2_SplitPrefixDat            UNK_020ff9b4
#define FdQr2_BackendOptFmtDat          DAT_020ff9c0
#define FdQr2_LocalIpFmtDat             DAT_020ff9c8
#define FdQr2_LocalPortKeyDat           DAT_020ff9d4
#define FdQr2_NatNegKeyDat              DAT_020ff9e0
#define FdQr2_OneStrDat                 DAT_020ff9e8
#define FdQr2_ZeroStrDat                DAT_020ff9ec
#define FdQr2_StateChangedKeyDat        DAT_020ff9f0
#define FdQr2_GameNameKeyDat            DAT_020ffa00
#define FdQr2_PublicIpKeyDat            DAT_020ffa0c
#define FdQr2_PublicPortKeyDat          DAT_020ffa18
#define FdQr2_KeyNameTableDat           UNK_020ffb78
#define FdSb_KeyNameTableDat            DAT_020ffb78
#define FdSb_LegacyBasicQueryDat        DAT_020fff70
#define FdSb_LegacyFullQueryDat         DAT_020fff80
#define FdSb_SplitHeaderDat             DAT_020fff8c
#define FdKv_CursorStateDat             DAT_0211d094
#define FdKv_RingBufDat                 DAT_0211d0c4
#define FdNatify_ReceivedFlagsDat       DAT_0211d4f8
#define FdNatify_RecvBufDat             DAT_0211d544
#define FdNatNeg_GlobalsDat             DAT_0211d744
#define FdNatNeg_RecvBufDat             DAT_0211d848
#define FdQr2_LocalIpCountDat           DAT_0211da48
#define FdQr2_LocalIpListDat            DAT_0211da4c
#define FdQr2_CustomMasterHostDat       DAT_0211da60

extern u16 DAT_020eba58[];
extern char DAT_020fe704[];
extern const u8 DAT_020feab4[];
extern const char DAT_020fead0[], DAT_020feaf4[], DAT_020feb14[];
extern int DAT_020feb28[];
extern const u8 DAT_020feb34[];
extern FdQr2Rec *DAT_020feb98;
extern FdQr2Rec DAT_020feb9c;
extern const char DAT_020ff930[];
extern char UNK_020ff9a8[], UNK_020ff9b0[], UNK_020ff9b4[];
extern const char DAT_020ff9c0[], DAT_020ff9c8[], DAT_020ff9d4[], DAT_020ff9e0[];
extern const char DAT_020ff9e8[], DAT_020ff9ec[], DAT_020ff9f0[], DAT_020ffa00[];
extern const char DAT_020ffa0c[], DAT_020ffa18[];
extern char *UNK_020ffb78[];
extern const char *DAT_020ffb78[];
extern const u8 DAT_020fff70[13];
extern const u8 DAT_020fff80[8];
extern const char DAT_020fff8c[];
extern FdKvCursorState DAT_0211d094;
extern char DAT_0211d0c4[];
extern int DAT_0211d4f8[7];
extern u8 DAT_0211d544[0x200];
extern u32 DAT_0211d744[];
extern u8 DAT_0211d848[];
extern int DAT_0211da48;
extern u32 DAT_0211da4c[];
extern char DAT_0211da60[];

extern void *FUN_020014d4(void *dst, const void *src, u32 n);
extern int FUN_02003a78(void);
extern void FUN_02003aac(int seed);
extern char *FUN_02003c8c(char *dst, const char *src);
extern void FUN_02003da4(char *dst, const char *src);
extern char *FUN_02003f6c(const char *s, int ch);
extern char *FUN_02003fa8(const char *haystack, const char *needle);
extern FdHostEnt *FUN_0202820c(const char *name);
extern const char *FUN_0202862c(u32 ip);
extern int FUN_0206bfa0(const char *str, const char *fmt, ...);
extern void FUN_020c6de0(void *darray);
extern int FUN_020c6e0c(void *darray);
extern void *FUN_020c6e10(void *darray, int idx);
extern void FUN_020c6e84(void *darray, void *elem, void *cmp_fn);
extern void *FUN_020c70b8(int elem_size, int buckets, int grow, void *hash_fn, void *cmp_fn, void *free_fn);
extern void FUN_020c718c(void *table);
extern void FUN_020c7228(void *table, void *elem);
extern int FUN_020c7468(int domain, int type, int proto);
extern void FUN_020c7478(int sock);
extern int FUN_020c7498(int sock, const void *addr, int addr_len);
extern int FUN_020c750c(int sock, void *buf, int len, int flags, void *from, int *from_len);
extern int FUN_020c7540(int sock, const void *buf, int len, int flags, const void *to, int to_len);
extern void FUN_020c7574(int sock, void *addr, int *addr_len);
extern u32 FUN_020c7590(const char *ip_str);
extern int FUN_020c75a8(int sock);
extern int FUN_020c7694(int sock);
extern int FUN_020c76b0(int sock);
extern void FUN_020c781c(void);
extern u32 FUN_020c7824(void);
extern int FUN_020d2a98(FdGt2RingBuf *buf, int size);
extern int FUN_020d2ab4(FdGt2RingBuf *buf);
extern void FUN_020d2b30(FdGt2RingBuf *buf, void *data, int len);
extern int FUN_020d3030(FdGt2Socket *sock, FdGt2Conn *conn, u32 ip, u32 port, int flag, void *buf, int len, int is_send);
extern int FUN_020d30e0(FdGt2Socket *sock, u32 ip, u32 port, u8 *buf, int len, int *handled);
extern int FUN_020d3190(FdGt2Socket *sock, FdGt2Conn **conn_out, u32 ip, u32 port);
extern s16 FUN_020d37c8(int a, int b);
extern int FUN_020d38ec(FdGt2Conn *conn, u8 *buf, int len);
extern int FUN_020d3c24(FdGt2Conn *conn, int msg_type, u8 *data, int len);
extern void FUN_020d3cbc(void);
extern void FUN_020d3dd8(FdGt2Conn *conn, FdGt2QueueEntry *entry, int idx);
extern int FUN_020d3ea4(FdGt2Conn *conn, int msg_type, u8 *buf, int len);
extern int FUN_020d4104(FdGt2Conn *conn, int msg_type, u8 *buf, int len);
extern int FUN_020d4174(FdGt2Socket *sock, u8 *packet, int len, u32 ip, u32 port);
extern int FUN_020d4340(FdGt2Socket *sock, u32 ip, u32 port);
extern int FUN_020d43d0(FdGt2Socket *sock, u32 ip, u32 port, int is_send);
extern int FUN_020d4a24(FdGt2Conn *conn, u16 start_seq, u16 end_seq);
extern int FUN_020d4ab0(FdGt2Conn *conn);
extern int FUN_020d4ac0(FdGt2Socket *sock, u32 ip, u32 port);
extern void FUN_020d4b84(void);
extern void FUN_020d4b98(void);
extern void FUN_020d4bb4(void *elem);
extern FdGt2Conn *FUN_020d4bc0(FdGt2Socket *sock, u32 ip, u32 port);
extern FdGt2Conn *FUN_020d4d94(void);
extern void FUN_020d5128(FdGt2Socket *sock);
extern int FUN_020d51c0(const char *str, u32 *ip_out, u16 *port_out);
extern void FUN_020d52c8(void **buf_ptr, int *len_ptr);
extern u32 FUN_020d52f8(void);
extern int FUN_020d5334(int sock);
extern void FUN_020d535c(FdNatMapping *mapping);
extern void FUN_020d5808(FdNatNegClient *client);
extern int FUN_020d5880(int sock, u32 ip, int port, void *pkt, u32 len);
extern u32 FUN_020d58b4(void);
extern int FUN_020d58f0(int sock);
extern void FUN_020d5918(FdNatNegClient *client);
extern void FUN_020d59c8(FdNatNegClient *client, int result, int sock, void *addr);
extern void FUN_020d5a28(FdNatNegClient *client);
extern void FUN_020d5bcc(FdNatNegClient *client);
extern int FUN_020d5c90(int sock);
extern void FUN_020d5e78(int cookie);
extern void FUN_020d62b0(void *buf, int len, void *from_addr);
extern void FUN_020d6750(FdQr2Buffer *buf, int val);
extern int FUN_020d6770(FdQr2Buffer *buf, const char *str);
extern void FUN_020d67b4(void);
extern int FUN_020d67f4(const char *host, int port, FdSockAddrIn *out_addr, int unused);
extern void FUN_020d6a10(FdQr2Buffer *buf, s8 type, const s8 *request_key);
extern void FUN_020d6a30(FdQr2Rec *qrec, FdQr2Buffer *buf, char *body, int len);
extern void FUN_020d6a94(FdQr2Rec *qrec, char *body);
extern void FUN_020d6cb0(FdQr2Rec *qrec, FdQr2Buffer *buf, int a, void *b, int c, void *d, int e, void *f);
extern void FUN_020d6ee4(FdQr2Rec *qrec, FdQr2Buffer *buf, char *body, int len, void *sender);
extern void FUN_020d6fdc(FdQr2Rec *qrec, char *body, int len);
extern int FUN_020d7090(FdQr2Rec *qrec, int key);
extern int FUN_020d70d4(FdQr2Rec *qrec, FdQr2Buffer *buf, void *sender);
extern int FUN_020d71f8(FdQr2Rec *qrec, void *sender, u32 challenge);
extern int FUN_020d7790(const char *key_name);
extern void FUN_020d79b4(void *list, FdSbServer *server);
extern void FUN_020d7a08(void *list, FdSbServer *server);
extern void FUN_020d7a50(FdSbQueryEngine *qe, FdSbServer *server);
extern void FUN_020d810c(FdSbServer *server, const char *key, const char *val);
extern void FUN_020d8364(FdSbServer *server, const char *buf, int len);
extern void FUN_020d8494(FdSbServer *server, const char *buf, int len);
extern int FUN_020d915c(const char *buf, int max_len);

#define FD_ZERO_SOCKADDR(sa) do { u32 *_fd_sa = (u32 *)&(sa); _fd_sa[0] = 0; _fd_sa[1] = 0; } while (0)
#define FD_READ_U32(ptr) (*(u32 *)(ptr))

/* =========================================================================
 * Wave 5: ServerBrowsing List/Parse, DWC AC/WiFi Scan/Auth/NAS HTTP
 * ========================================================================= */
#define FD_READ_UNALIGNED_U16(dst_var, src_ptr) do { \
    u8 *_fd_d = (u8 *)&(dst_var); \
    const u8 *_fd_s = (const u8 *)(src_ptr); \
    _fd_d[0] = _fd_s[0]; \
    _fd_d[1] = _fd_s[1]; \
} while (0)
#define FD_READ_UNALIGNED_U32(dst_var, src_ptr) do { \
    u8 *_fd_d = (u8 *)&(dst_var); \
    const u8 *_fd_s = (const u8 *)(src_ptr); \
    _fd_d[0] = _fd_s[0]; \
    _fd_d[1] = _fd_s[1]; \
    _fd_d[2] = _fd_s[2]; \
    _fd_d[3] = _fd_s[3]; \
} while (0)
#define FD_WRITE_UNALIGNED_U16(dst_ptr, src_ptr) do { \
    u8 *_fd_d = (u8 *)(dst_ptr); \
    const u8 *_fd_s = (const u8 *)(src_ptr); \
    _fd_d[0] = _fd_s[0]; \
    _fd_d[1] = _fd_s[1]; \
} while (0)
#define FD_WRITE_UNALIGNED_U32(dst_ptr, src_ptr) do { \
    u8 *_fd_d = (u8 *)(dst_ptr); \
    const u8 *_fd_s = (const u8 *)(src_ptr); \
    _fd_d[0] = _fd_s[0]; \
    _fd_d[1] = _fd_s[1]; \
    _fd_d[2] = _fd_s[2]; \
    _fd_d[3] = _fd_s[3]; \
} while (0)
#define FD_READ_S8(ptr) (*(const s8 *)(ptr))
#define FD_ALIGN32(ptr) (((u32)(ptr) + 0x1fu) & ~0x1fu)

typedef struct FdSbServerFull {
    u32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u16 _pad06;
    u32 private_ip;                     /* +0x08 */
    u16 private_port;                   /* +0x0c */
    u16 _pad0e;
    u32 icmp_ip;                        /* +0x10 */
    u8 flags;                           /* +0x14 */
    u8 flags2;                          /* +0x15 */
    u8 _pad16[6];
    u32 update_time;                    /* +0x1c */
    u32 challenge;                      /* +0x20 */
    struct FdSbServerFull *next;        /* +0x24 */
    u8 split_state;                     /* +0x28 */
} FdSbServerFull;

typedef struct FdSbQueryEngineEx {
    int query_version;                  /* +0x00 */
    u8 _pad04[4];
    FdSbServerFull *query_list_head;    /* +0x08 */
    u8 _pad0c[0x14];
    int sock;                           /* +0x20 */
    u8 _pad24[4];
    u32 my_public_ip;                   /* +0x28 */
} FdSbQueryEngineEx;

typedef struct FdSbFieldDesc {
    const char *name;
    int kind;
} FdSbFieldDesc;

typedef struct FdSbServerList FdSbServerList;
typedef void (*FdSbListCb)(FdSbServerList *, int, void *, int);

struct FdSbServerList {
    int state;                          /* +0x000 */
    void *servers;                      /* +0x004 */
    void *key_list;                     /* +0x008 */
    char query_for_game[0x24];          /* +0x00c */
    char query_from_game[0x24];         /* +0x030 */
    char query_from_key[0x20];          /* +0x054 */
    u8 crypt_key[8];                    /* +0x074 */
    u8 *in_buf;                         /* +0x07c */
    int in_buf_len;                     /* +0x080 */
    const char *popular_values[255];    /* +0x084..+0x47f */
    int num_popular_values;             /* +0x480 */
    int expected_elements;              /* +0x484 */
    FdSbListCb list_cb;                 /* +0x488 */
    int map_loop;                       /* +0x48c */
    int _unk490;                        /* +0x490 */
    int cb_instance;                    /* +0x494 */
    char sort_key[0x104];               /* +0x498 */
    char last_error[0x108];             /* +0x59c */
    u32 my_public_ip;                   /* +0x6a4 */
    u32 src_ip;                         /* +0x6a8 */
    u16 default_port;                   /* +0x6ac */
    u16 _pad6ae;
    u32 _unk6b0;                        /* +0x6b0 */
    int sock;                           /* +0x6b4 */
    u32 _unk6b8;                        /* +0x6b8 */
    int query_from_ver;                 /* +0x6bc */
    u8 crypt_state[0x108];              /* +0x6c0 */
    u32 req_flags;                      /* +0x7c8 */
    int parse_stage;                    /* +0x7cc */
    u16 backend_options;                /* +0x7d0 */
    u16 _pad7d2;
    int max_updates;                    /* +0x7d4 */
};

typedef struct FdSbBrowser FdSbBrowser;
typedef void (*FdSbBrowserCb)(FdSbBrowser *, int, FdSbServerFull *, int);

struct FdSbBrowser {
    u8 _pad00[0x10];
    int query_list_active;              /* +0x010 */
    u8 _pad14[0x2c];
    int lan_browse;                     /* +0x040 */
    u8 _pad44[8];
    int nocleanup;                      /* +0x04c */
    u8 _pad50[0x6a0];
    u32 my_public_ip;                   /* +0x6f0 */
    u8 _pad6f4[0x134];
    int max_servers;                    /* +0x828 */
    int dont_update;                    /* +0x82c */
    u32 target_ip;                      /* +0x830 */
    u16 target_port;                    /* +0x834 */
    u16 _pad836;
    FdSbBrowserCb browser_cb;           /* +0x838 */
    int cb_instance;                    /* +0x83c */
};

typedef struct FdSbHostOverride {
    int _unk00;
    const char *host_override;
} FdSbHostOverride;

typedef struct FdSbEmptyStrByte {
    u8 ch;
} FdSbEmptyStrByte;

/* DWC AC (Auto-Connect) structs */
typedef void *(*FdDwcAllocFn)(int, int);
typedef void (*FdDwcFreeFn)(int, void *, int);
typedef void *(*FdDwcNamedAllocFn)(const char *, int);
typedef void (*FdDwcNamedFreeFn)(const char *, void *, int);

typedef struct FdDwcAcConfig {
    FdDwcAllocFn alloc_fn;              /* +0x00 */
    FdDwcFreeFn free_fn;                /* +0x04 */
    u8 option;                          /* +0x08 */
    u8 connect_type;                    /* +0x09 */
    u8 ap_type;                         /* +0x0a */
    u8 retry_mode;                      /* +0x0b */
} FdDwcAcConfig;

typedef struct FdDwcAcMemCtrl {
    FdDwcAllocFn alloc_fn;              /* +0x00 */
    FdDwcFreeFn free_fn;                /* +0x04 */
    u8 active;                          /* +0x08 */
    u8 flag9;                           /* +0x09 */
    u8 _pad0a[0x0c];
    u8 flag16;                          /* +0x16 */
    u8 _pad17[0x0d];
} FdDwcAcMemCtrl;

typedef struct FdDwcAcAllocWrap {
    FdDwcAllocFn alloc_fn;              /* +0x00 */
    FdDwcFreeFn free_fn;                /* +0x04 */
    int reserved;                       /* +0x08 */
} FdDwcAcAllocWrap;

typedef struct FdDwcAcApItem {
    u8 lo4 : 4;
    u8 hi4 : 4;
    u8 ap_id;                           /* +0x01 */
    u8 _unk02;                          /* +0x02 */
    u8 ssid_len;                        /* +0x03 */
    u8 ssid[0x20];                      /* +0x04 */
} FdDwcAcApItem;

typedef struct FdDwcAcScanEntry {
    u8 _pad00[0x0a];
    u16 ssid_len;                       /* +0x0a */
    u8 ssid_data[0xb4];                 /* +0x0c */
} FdDwcAcScanEntry;

typedef struct FdDwcAcWork {
    u8 _pad00[0x300];
    FdDwcAcApItem items[10];            /* +0x300..+0x467 */
    u8 _pad468[8];
    FdDwcAcScanEntry entries[11];       /* +0x470..+0xcaf */
    u8 _padcb0[0x5a];
    u8 option_cfg;                      /* +0xd0a */
    u8 connect_type : 2;                /* +0xd0b */
    u8 _bits_d0b : 6;
    u8 ap_type : 4;                     /* +0xd0c */
    u8 retry_mode : 2;
    u8 pending_multi : 2;
    u8 _padd0d[3];
    u8 item_count;                      /* +0xd10 */
    u8 _padd11[2];
    u8 cur_entry_idx;                   /* +0xd13 */
    u8 _padd14[4];
} FdDwcAcWork;

typedef struct FdDwcAcGlobals {
    void *wcm_buf;                      /* [0] */
    void *net_cfg;                      /* [1] */
    FdDwcAcAllocWrap *alloc_wrap;       /* [2] */
    FdDwcAcMemCtrl *mem_ctrl;           /* [3] */
    FdDwcAcWork *work;                  /* [4] */
} FdDwcAcGlobals;

/* DWC HotSpot / Nintendo Zone WiFi scan structs */
typedef struct FdWmBssDesc {
    u16 length;                         /* +0x00 */
    u16 rssi;                           /* +0x02 */
    u8 bssid_hi[2];                     /* +0x04 */
    u8 bssid_lo[4];                     /* +0x06 */
    u8 _pad0a[0x36];
    u16 game_info_len;                  /* +0x40 */
    u16 _pad42;
    u32 ggid;                           /* +0x44 */
    u16 tgid;                           /* +0x48 */
    u8 _pad4a[6];
    u8 beacon_payload[0x70];            /* +0x50 */
} FdWmBssDesc;

typedef struct FdWmScanEvent {
    u16 api_id;                         /* +0x00 */
    u16 err_code;                       /* +0x02 */
    u16 wl_cmd_id;                      /* +0x04 */
    u16 wl_result;                      /* +0x06 */
    u16 state;                          /* +0x08 */
    u16 channel;                        /* +0x0a */
    u16 _pad0c;
    u16 bss_count;                      /* +0x0e */
    FdWmBssDesc *bss_desc[16];          /* +0x10 */
} FdWmScanEvent;

typedef struct FdZoneBeaconRecord {
    u8 data[0x6e];                      /* +0x00 */
    u16 crc;                            /* +0x6e */
} FdZoneBeaconRecord;

typedef struct FdZoneScanWork {
    u8 _pad00[0xf00];
    u8 scan_buf[0x400];                 /* +0xf00 */
    u8 _pad1300[0x44];
    void (*callback)(FdWmScanEvent *);  /* +0x1344 */
    FdZoneBeaconRecord records[16];     /* +0x1348 */
    u16 signals[16];                    /* +0x1a48 */
    u16 tgids[16];                      /* +0x1a68 */
    u32 count;                          /* +0x1a88 */
    u32 write_idx;                      /* +0x1a8c */
    u32 status;                         /* +0x1a90 */
    u16 crc_state;                      /* +0x1a94 */
    u16 crc_table[256];                 /* +0x1a96 */
} FdZoneScanWork;

typedef struct FdZoneDiscRecord {
    u32 valid;                          /* +0x00 */
    u16 signal;                         /* +0x04 */
    u8 name1[0x20];                     /* +0x06 */
    u8 info[0x24];                      /* +0x26 */
    u8 name2[0x21];                     /* +0x4a */
    u8 tier;                            /* +0x6b */
    u8 flags;                           /* +0x6c */
    u8 _pad6d[0x0b];
} FdZoneDiscRecord;

typedef struct FdZoneDiscOut {
    u8 name1[0x20];                     /* +0x00 */
    u8 name2[0x20];                     /* +0x20 */
    u32 tier;                           /* +0x40 */
    u8 info[10];                        /* +0x44 */
} FdZoneDiscOut;

typedef struct FdZoneDiscState {
    FdZoneDiscOut *dst;                 /* +0x00 */
    u64 start_tick;                     /* +0x04 */
    FdZoneDiscRecord rec[16];           /* +0x0c */
    int best_idx;                       /* +0x78c */
} FdZoneDiscState;

typedef struct FdZoneDiscMgr {
    FdZoneDiscState *state;             /* +0x00 */
    void *workspace;                    /* +0x04 */
    u32 phase;                          /* +0x08 */
} FdZoneDiscMgr;

/* DWC Auth & HTTP structs */
typedef struct FdDwcHttpTable {
    void *entries;
    int capacity;
    int count;
} FdDwcHttpTable;

typedef struct FdDwcHttpCtx {
    u8 _pad000[0x1020];
    int http_state;                     /* +0x1020 */
    char url_buf[0x100];                /* +0x1024 */
    char *host_ptr;                     /* +0x1124 */
    char *path_ptr;                     /* +0x1128 */
    int content_len;                    /* +0x112c */
    int use_ssl;                        /* +0x1130 */
    u16 port;                           /* +0x1134 */
    u8 _pad1136[0x8d2];
    s8 *resp_buf;                       /* +0x1a08 */
    u8 _pad1a0c[0x2c];
    u8 header_entries[0x100];           /* +0x1a38 */
    u8 thread_obj[0x6c];                /* +0x1b38 */
    int thread_active;                  /* +0x1ba4 */
} FdDwcHttpCtx;

typedef struct FdDwcAuthWork {
    u8 _pad000[0x1008];
    int return_code;                    /* +0x1008 */
    u8 _pad100c[0x200];
    FdDwcNamedAllocFn alloc_fn;         /* +0x120c */
    FdDwcNamedFreeFn free_fn;           /* +0x1210 */
    u8 _pad1214[0x100];
    FdDwcHttpCtx *http_ctx;             /* +0x1314 */
} FdDwcAuthWork;

typedef struct FdDwcAuthGlobal {
    int state;                          /* +0x00 */
    int is_wfc;                         /* +0x04 */
    FdDwcAuthWork *work;                /* +0x08 */
} FdDwcAuthGlobal;

typedef struct FdDwcIdentity {
    u64 primary_id;                     /* +0x00 */
    u64 backup_id;                      /* +0x08 */
    u16 sub_id;                         /* +0x10 */
    u16 random_key;                     /* +0x12 */
} FdDwcIdentity;

typedef struct FdDwcNasWork {
    u8 _pad000[0x1004];
    int error_code;                     /* +0x1004 */
    u8 _pad1008[0x100];
    FdDwcNamedAllocFn alloc_fn;         /* +0x1108 */
    FdDwcNamedFreeFn free_fn;           /* +0x110c */
    u32 _unk1110;                       /* +0x1110 */
    char *redirect_resp;                /* +0x1114 */
    char *second_resp;                  /* +0x1118 */
} FdDwcNasWork;

typedef struct FdDwcNasGlobals {
    FdDwcNasWork *work;                 /* [0] */
    int redirected;                     /* [1] */
    int content_len;                    /* [2] */
    int ignore_portal;                  /* [3] */
    int _unk4;                          /* [4] */
    FdDwcHttpCtx *http;                 /* [5] */
    const char *req_url;                /* [6] */
    int req_method;                     /* [7] */
    int req_buf_size;                   /* [8] */
    FdDwcNamedAllocFn req_alloc;        /* [9] */
    FdDwcNamedFreeFn req_free;          /* [10] */
    int req_use_ssl;                    /* [11] */
    int req_timeout;                    /* [12] */
    u16 auth_param_lo;                  /* [13] */
    u16 auth_param_hi;
    int _pad14[15];
    FdDwcNamedAllocFn auth_alloc;       /* [0x1d] */
    FdDwcNamedFreeFn auth_free;         /* [0x1e] */
} FdDwcNasGlobals;

/* Wave 5 function bridges */
#define FdSb_ProcessIncomingQueries     FUN_020d7e90
#define FdSb_ParseFullKeyPacket         FUN_020d8364
#define FdSb_ParseSplitKeyPacket        FUN_020d8494
#define FdSb_BrowserListCallback        FUN_020d86f8
#define FdSb_ServerListInit             FUN_020d9178
#define FdSb_ServerListConnectMaster    FUN_020d933c
#define FdSb_ServerListSendRequest      FUN_020d95f4
#define FdSb_ServerListParseServer      FUN_020d9a88
#define FdSb_ServerListProcessStream    FUN_020d9d60
#define FdSb_ServerListProcessCryptMsg  FUN_020da3e8
#define FdDwcAc_Startup                 FUN_020da80c
#define FdDwcAc_MatchScanEntry          FUN_020db4e0
#define FdZone_OnScanComplete           FUN_020dca3c
#define FdZone_DiscoverTick             FUN_020dceb0
#define FdDwcAuth_ParseResponse         FUN_020ddec8
#define FdDwcAuth_BuildProfilePacket    FUN_020de318
#define FdDwcHttp_ParseUrl              FUN_020df080
#define FdDwcHttp_ParseResponse         FUN_020df248
#define FdDwcNas_WorkerThread           FUN_020df70c

/* Wave 5 externs & globals */
#define FdCrt_MemMove                   FUN_020014f4
#define FdCrt_StrCmp                    FUN_02003e24
#define FdCrt_StrNICmp                  FUN_020083e8
#define FdWcm_Startup                   FUN_0202d788
#define FdWcm_GetApMac                  FUN_0202fe58
#define FdWcm_GetApSsid                 FUN_0202fe9c
#define FdCrc_Update16                  FUN_0205fd98
#define FdCrc_Calc16                    FUN_0205fe7c
#define FdMi_CpuClearFast               FUN_02065510
#define FdOs_JoinThread                 FUN_02066998
#define FdOs_GetThreadPriority          FUN_02066c60
#define FdOs_Sleep                      FUN_02066c68
#define FdDc_InvalidateRange            FUN_020673d4
#define FdOs_GetTick                    FUN_02067e0c
#define FdOs_GetMacAddress              FUN_020684f4
#define FdOs_GetOwnerInfo               FUN_02068510
#define FdOs_InitTickOrRom              FUN_02068728
#define FdRtc_GetDateTime               FUN_02068c9c
#define FdRc4Word_Crypt                 FUN_020b9ad4
#define FdGs_DArrayAppend               FUN_020c6e28
#define FdGs_SocketConnect              FUN_020c74d0
#define FdGs_SocketSend                 FUN_020c7530
#define FdSb_CryptDecrypt               FUN_020d7994
#define FdSb_QueryEngineSetPublicIp     FUN_020d7c34
#define FdSb_QueryEngineQueueServer     FUN_020d7c70
#define FdSb_ParseLegacyResponse        FUN_020d7e24
#define FdSb_ParseIcmpResponse          FUN_020d7e8c
#define FdSb_RemoveServerFromQuery      FUN_020d8050
#define FdSb_ServerTableInit            FUN_020d8090
#define FdSb_ServerAddIntKey            FUN_020d8134
#define FdSb_ServerSetFlags2            FUN_020d86cc
#define FdSb_ServerSetPrivateAddr       FUN_020d86d0
#define FdSb_ServerSetIcmpIp            FUN_020d86d8
#define FdSb_ServerSetFlags             FUN_020d86dc
#define FdSb_ServerGetFlags             FUN_020d86e0
#define FdSb_RefTableInit               FUN_020d90ac
#define FdSb_RefTableAdd                FUN_020d90c8
#define FdSb_ServerListDisconnect       FUN_020d9280
#define FdSb_HashGameName               FUN_020d92fc
#define FdSb_WriteStr                   FUN_020d9408
#define FdSb_WriteByte                  FUN_020d943c
#define FdSb_WriteU32                   FUN_020d9450
#define FdSb_WriteU16                   FUN_020d947c
#define FdSb_WriteBytes                 FUN_020d94c8
#define FdSb_InitCryptChallenge         FUN_020d94e4
#define FdSb_ServerListClose            FUN_020d9840
#define FdSb_ServerListSetLimit         FUN_020d9840
#define FdSb_ServerListInitCrypt        FUN_020d98b4
#define FdSb_ServerListParseEntry       FUN_020d9c8c
#define FdSb_ServerListSetError         FUN_020d9d58
#define FdSb_HandlePushKey              FUN_020da05c
#define FdSb_HandleDeleteServer         FUN_020da0e4
#define FdSb_HandleKeepAlive            FUN_020da200
#define FdSb_HandlePushServer           FUN_020da2f4
#define FdSb_HandlePushMessage          FUN_020da348
#define FdDwcAc_GetApType               FUN_020da9f4
#define FdDwcAc_GetApMacString          FUN_020daa14
#define FdDwcAc_Alloc                   FUN_020dab60
#define FdDwcAc_Cleanup                 FUN_020dabc4
#define FdDwcAc_MatchWep32              FUN_020daf6c
#define FdDwcAc_MatchOpen8              FUN_020db9d4
#define FdZone_RssiToSignal             FUN_020dca24
#define FdZone_WmInit                   FUN_020dcc44
#define FdZone_WmEnd                    FUN_020dcca4
#define FdZone_WmStartScan              FUN_020dccd4
#define FdZone_WmEndScan                FUN_020dcd68
#define FdZone_GetRecords               FUN_020dce04
#define FdZone_IsRecordValid            FUN_020dd0fc
#define FdZone_CbInitDone               FUN_020dd118
#define FdZone_CbScanDone               FUN_020dd124
#define FdZone_CbEndScanDone            FUN_020dd130
#define FdZone_CbEndOkDone              FUN_020dd13c
#define FdZone_CbEndErrDone             FUN_020dd148
#define FdDwcAuth_Start                 FUN_020dd9c4
#define FdDwcAuth_Cleanup               FUN_020ddb54
#define FdDwcAuth_Join                  FUN_020ddb90
#define FdDwcAuth_GetState              FUN_020ddbb0
#define FdDwcAuth_GetError              FUN_020ddbe8
#define FdDwcAuth_ValidateResult        FUN_020ddfec
#define FdDwcAuth_BuildNasProfile       FUN_020de300
#define FdDwcHttp_AppendProfile         FUN_020de4e8
#define FdDwcHttp_Init                  FUN_020de748
#define FdDwcHttp_StartThread           FUN_020de820
#define FdDwcHttp_SetPriority           FUN_020de888
#define FdDwcHttp_Destroy               FUN_020decec
#define FdDwcHttp_AddPostParam          FUN_020dee90
#define FdDwcHttp_SetRawBody            FUN_020def48
#define FdDwcHttp_InsertHeader          FUN_020df174
#define FdDwcHttp_GetHeaderVal          FUN_020df414
#define FdDwcHttp_CopyHeaderVal         FUN_020df450
#define FdDwcNas_SetResult              FUN_020e0104
#define FdDwcCfg_InitWork               FUN_020e9e9c
#define FdDwcCfg_GetIdentity            FUN_020e9ebc
#define FdDwcCfg_ClearProfile           FUN_020eacb4
#define FdDwcCfg_SaveIdentity           FUN_020eace4
#define FdDwcCfg_DeleteIdentity         FUN_020ead1c

#define FdZone_Rc4KeyPrefixDat          DAT_020f6020
#define FdSb_IndexedKeyFmtDat           DAT_020fffec
#define FdSb_SplitHeaderPrefixDat       DAT_020ffff4
#define FdSb_AssertFileInitDat          DAT_02100038
#define FdSb_AssertFileCryptDat         DAT_0210004c
#define FdSb_AssertFileStreamDat        UNK_02100060
#define FdSb_AssertFileReqDat           DAT_02100074
#define FdSb_EmptyByteDat               DAT_02100090
#define FdSb_AssertMsgUnkDat            UNK_021000a0
#define FdSb_AssertMsgDat               DAT_021000a0
#define FdSb_AssertListNonNullDat       DAT_021000b0
#define FdSb_AssertCbNonNullDat         DAT_021000c0
#define FdSb_MasterHostFmtDat           DAT_021000d4
#define FdSb_AssertStateIdleDat         DAT_021000f0
#define FdSb_AssertStreamLeftDat        UNK_0210011c
#define FdSb_AssertCryptLeftDat         DAT_02100128
#define FdDwcNas_AuthUrlDat             DAT_02100214
#define FdDwcAuth_AllocTagDat           DAT_02100298
#define FdDwcAuth_FreeTagDat            DAT_021002a8
#define FdDwcAuth_FmtId13Dat            DAT_02100344
#define FdDwcAuth_FmtSubIdDat           DAT_0210034c
#define FdDwcAuth_FmtHex2Dat            DAT_02100354
#define FdDwcAuth_FmtBirthDat           DAT_0210035c
#define FdDwcAuth_FmtRtcDat             DAT_02100368
#define FdDwcAuth_FmtApTypeDat          DAT_02100384
#define FdDwcHttp_DoubleCrlfDat         DAT_021004b8
#define FdDwcHttp_CrlfDat               DAT_021004e8
#define FdDwcHttp_PrefixHttpDat         DAT_021005e4
#define FdDwcHttp_PrefixHttpsDat        DAT_021005ec
#define FdDwcHttp_ColonDat              DAT_021005f8
#define FdDwcHttp_SlashDat              DAT_021005fc
#define FdDwcHttp_SpaceDat              DAT_02100678
#define FdDwcHttp_StatusKeyDat          DAT_0210067c
#define FdDwcHttp_Status200Dat          DAT_02100688
#define FdDwcHttp_HeaderSepDat          DAT_0210068c
#define FdDwcHttp_BodyEqDat             DAT_02100690
#define FdDwcHttp_BodyAmpDat            DAT_02100694
#define FdDwcNas_PortalUrlDat           DAT_021006d0
#define FdDwcNas_FreeRedirTagDat        DAT_0210072c
#define FdDwcNas_FreeSecondTagDat       DAT_02100748
#define FdDwcNas_AllocRedirTagDat       DAT_0210077c
#define FdDwcNas_AllocPtr1TagDat        DAT_02100798
#define FdDwcNas_AllocPtr2TagDat        DAT_021007a4
#define FdDwcNas_AllocPtr3TagDat        DAT_021007b4
#define FdDwcNas_AllocSecondTagDat      DAT_021007c4
#define FdDwcNas_KeyStatusDat           DAT_021007e4
#define FdDwcNas_HttpsCheckDat          DAT_021007f0
#define FdDwcNas_KeyActionDat           DAT_02100810
#define FdDwcNas_ValConfirmDat          DAT_02100818
#define FdDwcNas_KeyResponseDat         DAT_02100820
#define FdDwcNas_ValSvclocDat           DAT_02100830
#define FdDwcNas_KeyPortalDat           DAT_02100838
#define FdDwcNas_KeyRetCodeDat          DAT_02100840
#define FdDwcNas_KeyUrlDat              DAT_0210084c
#define FdDwcNas_KeyBodyDat             DAT_02100850
#define FdDwcNas_KeyRetryAfterDat       DAT_02100858
#define FdDwcNas_FreePtr1TagDat         DAT_02100860
#define FdDwcNas_FreePtr2TagDat         DAT_0210086c
#define FdDwcNas_FreePtr3TagDat         DAT_02100878
#define FdCrt_ErrnoDat                  DAT_02101db0
#define FdOs_CurrentThreadDat           DAT_021181a0
#define FdGs_AvailableCheckDat          DAT_0211cf6c
#define FdSb_NullEventArgDat            UNK_0211dba4
#define FdSb_HostOverrideDat            DAT_0211dbac
#define FdDwcAc_GlobalsDat              DAT_0211dbb4
#define FdZone_ScanWorkDat              DAT_0211dbc8
#define FdZone_DiscMgrDat               DAT_0211dbcc
#define FdDwcAuth_GlobalDat             DAT_0211dbd8
#define FdDwcAuth_IdentityDat           DAT_0211dbe4
#define FdDwcNas_GlobalsDat             DAT_0211dbfc
#define FdDwcNas_HttpInitCfgDat         DAT_0211dc14
#define FdDwcNas_AuthCfgDat             DAT_0211dc30
#define FdDwcNas_AuthFlagBufDat         DAT_0211dc5c
#define FdRom_GameCodeDat               DAT_027ffe0c
#define FdRom_MakerCodeDat              DAT_027ffe10

extern const u8 DAT_020f6020[];
extern const char DAT_020fffec[], DAT_020ffff4[];
extern const char DAT_02100038[], DAT_0210004c[], DAT_02100074[];
extern char UNK_02100060[], UNK_021000a0[], UNK_0210011c[];
extern FdSbEmptyStrByte DAT_02100090;
extern const char DAT_021000a0[], DAT_021000b0[], DAT_021000c0[], DAT_021000d4[];
extern const char DAT_021000f0[], DAT_02100128[];
extern const char *DAT_02100214;
extern const char DAT_02100298[], DAT_021002a8[];
extern const char DAT_02100344[], DAT_0210034c[], DAT_02100354[], DAT_0210035c[], DAT_02100368[], DAT_02100384[];
extern const s8 DAT_021004b8[], DAT_021004e8[];
extern const char DAT_021005e4[], DAT_021005ec[], DAT_021005f8[], DAT_021005fc[];
extern const s8 DAT_02100678[], DAT_0210067c[], DAT_02100688[], DAT_0210068c[], DAT_02100690[], DAT_02100694[];
extern const char *DAT_021006d0;
extern const char DAT_0210072c[], DAT_02100748[], DAT_0210077c[], DAT_02100798[];
extern const char DAT_021007a4[], DAT_021007b4[], DAT_021007c4[], DAT_021007e4[];
extern const char DAT_021007f0[], DAT_02100810[], DAT_02100818[], DAT_02100820[];
extern const char DAT_02100830[], DAT_02100838[], DAT_02100840[], DAT_0210084c[];
extern const char DAT_02100850[], DAT_02100858[], DAT_02100860[], DAT_0210086c[], DAT_02100878[];
extern int DAT_02101db0;
extern int DAT_021181a0[];
extern int DAT_0211cf6c;
extern int UNK_0211dba4;
extern FdSbHostOverride DAT_0211dbac;
extern void *DAT_0211dbb4[];
#define FD_DWC_AC_WCM_BUF               (DAT_0211dbb4[0])
#define FD_DWC_AC_NET_CFG               (DAT_0211dbb4[1])
#define FD_DWC_AC_ALLOC_WRAP            (DAT_0211dbb4[2])
#define FD_DWC_AC_MEM_CTRL              (DAT_0211dbb4[3])
#define FD_DWC_AC_WORK                  (DAT_0211dbb4[4])
#define FD_DWC_AC_MEM_CTRL_PTR          ((FdDwcAcMemCtrl *)DAT_0211dbb4[3])
#define FD_DWC_AC_ALLOC_WRAP_PTR        ((FdDwcAcAllocWrap *)DAT_0211dbb4[2])
#define FD_DWC_AC_WORK_PTR              ((FdDwcAcWork *)DAT_0211dbb4[4])
extern FdZoneScanWork *DAT_0211dbc8;
extern FdZoneDiscMgr DAT_0211dbcc;
extern FdDwcAuthGlobal DAT_0211dbd8;
extern FdDwcIdentity DAT_0211dbe4;
extern FdDwcNasGlobals DAT_0211dbfc;
extern u8 DAT_0211dc14[];
extern u8 DAT_0211dc30[];
extern u8 DAT_0211dc5c[];
extern u8 DAT_027ffe0c[], DAT_027ffe10[];

extern void *FUN_020014f4(void *dst, const void *src, int n);
extern int FUN_02003e24(const char *a, const char *b);
extern int FUN_020083e8(const char *a, const char *b, int n);
extern int FUN_0202d788(void *buf, int size);
extern u8 *FUN_0202fe58(void);
extern u8 *FUN_0202fe9c(u16 *len_out);
extern void FUN_0205fd98(u16 *table, u16 *state, const void *data, u32 len);
extern u16 FUN_0205fe7c(u16 *table, const void *data, u32 len);
extern void FUN_02065510(u32 data, void *dst, u32 size);
extern int FUN_02066998(void *thread);
extern int FUN_02066c60(int thread);
extern void FUN_02066c68(int ms);
extern void FUN_020673d4(const void *addr, u32 size);
extern u64 FUN_02067e0c(void);
extern void FUN_020684f4(u8 *mac_out);
extern void FUN_02068510(u8 *owner_info_out);
extern void FUN_02068728(void);
extern int FUN_02068c9c(int *date_out, int *time_out);
extern void FUN_020b9ad4(FdRc4WordCtx *ctx, const void *src, u32 len, void *dst);
extern void FUN_020c6e28(void *darray, const void *elem);
extern int FUN_020c74d0(int sock, const void *addr, int addr_len);
extern int FUN_020c7530(int sock, const void *buf, u32 len, int flags);
extern void FUN_020d7994(void *crypt_state, u8 *data, int len);
extern void FUN_020d7c34(FdSbBrowser *browser, u32 ip);
extern void FUN_020d7c70(FdSbBrowser *browser, FdSbServerFull *server, int a, int b, int c);
extern void FUN_020d7ce8(FdSbQueryEngine *qe, FdSbServer *server, const char *buf, int len);
extern void FUN_020d7e24(void *qe, void *server, char *buf, int len);
extern int FUN_020d7e8c(void *qe, void *server, char *buf, int len);
extern void FUN_020d8050(FdSbBrowser *browser, FdSbServerFull *server);
extern void FUN_020d8090(FdSbServerList *list);
extern int FUN_020d8134(void *server, const char *key, int val);
extern void FUN_020d86cc(void *server, u8 flags2);
extern void FUN_020d86d0(void *server, u32 ip, u16 port);
extern void FUN_020d86d8(void *server, u32 ip);
extern void FUN_020d86dc(void *server, u8 flags);
extern u8 FUN_020d86e0(void *server);
extern void FUN_020d90ac(FdSbServerList *list);
extern const char *FUN_020d90c8(FdSbServerList *list, const u8 *str);
extern void FUN_020d9280(FdSbServerList *list);
extern int FUN_020d92fc(const char *gamename, int mod);
extern int FUN_020d933c(FdSbServerList *list);
extern void FUN_020d9408(u8 **cursor, const char *str, u32 *count);
extern void FUN_020d943c(u8 **cursor, u32 val, u32 *count);
extern void FUN_020d9450(u8 **cursor, u32 val, u32 *count);
extern void FUN_020d947c(u8 **cursor, u32 val, u32 *count);
extern void FUN_020d94c8(u8 **cursor, const u8 *bytes, u32 len, u32 *count);
extern void FUN_020d94e4(FdSbServerList *list);
extern void FUN_020d9840(FdSbServerList *list, ...);
extern void FUN_020d98b4(FdSbServerList *list, const u8 *key, int len);
extern int FUN_020d9c8c(FdSbServerList *list, u8 *data, int left);
extern void FUN_020d9d58(FdSbServerList *list, const void *err_str);
extern int FUN_020da05c(FdSbServerList *list, u8 *data, int len);
extern int FUN_020da0e4(FdSbServerList *list, u8 *data, int len);
extern int FUN_020da200(FdSbServerList *list, u8 *data, int len);
extern int FUN_020da2f4(FdSbServerList *list, u8 *data, int len);
extern int FUN_020da348(FdSbServerList *list, u8 *data, int len);
extern u32 FUN_020da9f4(void);
extern int FUN_020daa14(u8 *out);
extern void *FUN_020dab60(int tag, int size);
extern void FUN_020dabc4(void);
extern int FUN_020daf6c(FdDwcAcScanEntry *entry);
extern int FUN_020db9d4(FdDwcAcScanEntry *entry);
extern u32 FUN_020dca24(u32 rssi);
extern int FUN_020dcc44(void *workspace, void (*cb)(void), int mode);
extern int FUN_020dcca4(void (*cb)(void));
extern int FUN_020dccd4(void (*cb)(void));
extern int FUN_020dcd68(void (*cb)(void));
extern int FUN_020dce04(FdZoneDiscRecord *recs);
extern int FUN_020dd0fc(const void *info);
extern void FUN_020dd118(void);
extern void FUN_020dd124(void);
extern void FUN_020dd130(void);
extern void FUN_020dd13c(void);
extern void FUN_020dd148(void);
extern int FUN_020dd9c4(void *cfg, FdDwcHttpCtx *http);
extern void FUN_020ddb54(void);
extern void FUN_020ddb90(void);
extern int FUN_020ddbb0(void);
extern int FUN_020ddbe8(int *err_out);
extern int FUN_020ddfec(void);
extern int FUN_020de300(u8 *buf);
extern int FUN_020de4e8(FdDwcHttpCtx *http, void *profile, int flag);
extern int FUN_020de748(FdDwcHttpCtx *http, void *cfg);
extern int FUN_020de820(FdDwcHttpCtx *http);
extern void FUN_020de888(FdDwcHttpCtx *http, int prio);
extern void FUN_020decec(FdDwcHttpCtx *http);
extern int FUN_020dee90(FdDwcHttpCtx *http, const char *key, const void *val, int len);
extern int FUN_020def48(FdDwcHttpCtx *http, const char *body);
extern int FUN_020df174(FdDwcHttpCtx *http, FdDwcHttpTable *table, const s8 *key, const s8 *val);
extern int FUN_020df248(FdDwcHttpCtx *http, int mode);
extern const char *FUN_020df414(FdDwcHttpCtx *http, const char *key);
extern int FUN_020df450(FdDwcHttpCtx *http, const char *key, void *dst, int max_len);
extern void FUN_020e0104(int result);
extern u32 FUN_020e9e9c(u32 work_addr);
extern int FUN_020e9ebc(void *id_out);
extern void FUN_020eacb4(u32 buf_addr);
extern int FUN_020eace4(FdDwcIdentity *id, u32 buf_addr);
extern int FUN_020ead1c(FdDwcIdentity *id);

/* =========================================================================
 * Wave 6: DWC Time/Inet/Main/Login/Friends/Match Control (0x020e0134..0x020e59d8)
 * ========================================================================= */
#define FD_TICKS_TO_MS(now, start) ((((now) - (start)) << 6) / 33514ULL)
extern void FUN_020654b4(u32 data, void *dst, u32 size);
static inline void fd_clr32(void *dst, u32 sz) { FUN_02065510(0, dst, sz); }
static inline void fd_clr16(void *dst, u32 sz) { FUN_020654b4(0, dst, sz); }
#define FD_CLR32(dst, sz) fd_clr32((dst), (sz))
#define FD_CLR16(dst, sz) fd_clr16((dst), (sz))
#define FD_LCG_MULT                     0x5d588b656c078965ULL
#define FD_LCG_INC                      0x269ec3ULL
#define FD_SB_TIMEOUT_TICKS             0xefb5f7LL
#define FD_CMD_TRACKED_OFFSET           0xf8
#define FD_ZERO_U64_WORDS(ref) do { u32 *_fd_w = (u32 *)&(ref); _fd_w[0] = 0; _fd_w[1] = 0; } while (0)
#define FD_ZERO_GT2_WAIT_TICK(cnt) do { \
    *(u32 *)((u8 *)(cnt) + 0x18c) = 0; \
    *(u32 *)((u8 *)(cnt) + 0x190) = 0; \
} while (0)

typedef struct FdDwcRtcDate {
    int year;                           /* +0x00 */
    u32 month;                          /* +0x04 */
    int day;                            /* +0x08 */
    int weekday;                        /* +0x0c */
} FdDwcRtcDate;

typedef struct FdDwcRtcTime {
    int hour;                           /* +0x00 */
    u32 minute;                         /* +0x04 */
    int second;                         /* +0x08 */
} FdDwcRtcTime;

typedef struct FdDwcTimeOffset {
    int valid;                          /* +0x00 */
    s64 rtc_sec;                        /* +0x04 */
    s64 offset_sec;                     /* +0x0c */
} FdDwcTimeOffset;

typedef struct FdDwcInetWork {
    int retry_count;                    /* +0x00 */
    u16 state;                          /* +0x04 */
    u16 connected_flag;                 /* +0x06 */
    u16 port_cfg;                       /* +0x08 */
    u16 _pad0a;
    u8 tried_zone;                      /* +0x0c */
    u8 _pad0d[3];
    int zone_phase;                     /* +0x10 */
    u8 zone_buf[4];                     /* +0x14 */
} FdDwcInetWork;

typedef struct FdDwcInetGlobal {
    int last_err;                       /* +0x00 */
    FdDwcInetWork *work;                /* +0x04 */
} FdDwcInetGlobal;

typedef void (*FdDwcMatchedCb)(int, int, int, int, int, int);
typedef void (*FdDwcCloseCb)(int, int, int, u8, int, void *);

typedef struct FdDwcGt2ConnInfo {
    u8 index;                           /* +0x00 */
    u8 aid;                             /* +0x01 */
    u16 _pad02;
    u32 _pad04;
} FdDwcGt2ConnInfo;

typedef struct FdDwcUserData {
    u8 _pad00[0x04];
    u8 pseudo_id[0x0c];                 /* +0x04 */
    u8 auth_id[0x0c];                   /* +0x10 */
    int profile_id;                     /* +0x1c */
    u32 _unk20;                         /* +0x20 */
    u32 gamecode;                       /* +0x24 */
} FdDwcUserData;

typedef struct FdDwcFriendsMatchCnt {
    void *gt2_sock;                     /* +0x000 */
    void *gt2_cb_connected;             /* +0x004 */
    void *gt2_cb_received;              /* +0x008 */
    void *gt2_cb_closed;                /* +0x00c */
    void *gt2_cb_ping;                  /* +0x010 */
    u32 gt2_send_buf_size;              /* +0x014 */
    u32 gt2_recv_buf_size;              /* +0x018 */
    void *gp_conn;                      /* +0x01c */
    FdDwcUserData *user_data;           /* +0x020 */
    int state;                          /* +0x024 */
    int last_state;                     /* +0x028 */
    u8 aid_bitmap_idx;                  /* +0x02c */
    u8 is_host;                         /* +0x02d */
    u8 profile_id_buf[0x36];            /* +0x02e..+0x063 */
    u32 _unk64;                         /* +0x064 */
    char *game_name;                    /* +0x068 */
    char *secret_key;                   /* +0x06c */
    u32 cb_login;                       /* +0x070 */
    u32 cb_login_param;                 /* +0x074 */
    u32 cb_update_servers;              /* +0x078 */
    u32 cb_update_servers_param;        /* +0x07c */
    u32 cb_friend_status;               /* +0x080 */
    u32 cb_friend_status_param;         /* +0x084 */
    FdDwcMatchedCb matched_cb;          /* +0x088 */
    int matched_cb_param;               /* +0x08c */
    FdDwcCloseCb close_cb;              /* +0x090 */
    void *close_cb_param;               /* +0x094 */
    u8 login_cnt[8];                    /* +0x098 */
    u32 product_id;                     /* +0x0a0 */
    u8 _pad_a4[0x274];
    u8 friend_cnt[0x60];                /* +0x318 */
    u8 match_cnt[0x0d];                 /* +0x378 */
    u8 connected_peers;                 /* +0x385 */
    u8 _pad386[2];
    void *qr2_rec;                      /* +0x388 */
    FdVu8 qr2_num_entry;                /* +0x38c */
    FdVu8 match_type;                   /* +0x38d */
    u8 qr2_max_entry;                   /* +0x38e */
    u8 _pad38f;
    u8 qr2_shutdown_flag;               /* +0x390 */
    u8 _pad391[0xcb];
    void *sb_handle;                    /* +0x45c */
    u8 _pad460[0x0c];
    int match_profile_ids[0x77];        /* +0x46c */
    u8 match_aids[0x20];                /* +0x648 */
    u32 aid_bitmap;                     /* +0x668 */
    u8 _pad66c[0x190];
    u8 transport_cnt[4];                /* +0x7fc */
} FdDwcFriendsMatchCnt;

typedef struct FdDwcGpBuddyStatus {
    int profile_id;                     /* +0x00 */
    int status;                         /* +0x04 */
    char location_str[0x20c];           /* +0x08 */
} FdDwcGpBuddyStatus;

typedef struct FdDwcLoginMsg {
    int result;                         /* +0x00 */
    int profile_id;                     /* +0x04 */
    int w2, w3, w4, w5, w6, w7;
} FdDwcLoginMsg;

typedef struct FdDwcAuthVec12 {
    int a, b, c;
} FdDwcAuthVec12;

typedef struct FdDwcLoginCnt {
    void *gp_conn;                      /* +0x000 */
    int state;                          /* +0x004 */
    int _unk08;                         /* +0x008 */
    int product_id;                     /* +0x00c */
    void *player_name;                  /* +0x010 */
    void (*cb)(int, int, int);          /* +0x014 */
    int cb_arg;                         /* +0x018 */
    FdDwcUserData *user_data;           /* +0x01c */
    u32 _unk20;                         /* +0x020 */
    FdDwcHttpCtx *http_ctx;             /* +0x024 */
    u64 start_tick;                     /* +0x028 */
    int login_busy;                     /* +0x030 */
    u8 _pad34[8];
    FdDwcAuthVec12 temp_id;             /* +0x03c */
    char auth_token[0x100];             /* +0x048 */
    char partner_challenge[0x100];      /* +0x148 */
    char login_id_str[9];               /* +0x248 */
    char login_pw_str[0x0f];            /* +0x251 */
    FdDwcLoginMsg last_msg;             /* +0x260 */
} FdDwcLoginCnt;

typedef struct FdDwcLoginGlobal {
    int cb_param;                       /* +0x00 */
    FdDwcLoginCnt *cnt;                 /* +0x04 */
    void (*auth_cb)(char *, char *, int); /* +0x08 */
} FdDwcLoginGlobal;

typedef struct FdDwcAuthResultBuf {
    int err_code;                       /* +0x00 */
    char _pad04[0x46];
    char auth_token[0x12d];             /* +0x4a */
    char partner_challenge[0x4d];       /* +0x177 */
} FdDwcAuthResultBuf;

typedef struct FdDwcAuthParamBuf {
    char player_name[0x34];             /* +0x00 */
    char login_pw[0x0c];                /* +0x34 */
    void *(*alloc_fn)(int, int);        /* +0x40 */
    void (*free_fn)(int, void *, int);  /* +0x44 */
} FdDwcAuthParamBuf;

typedef struct FdDwcGpInfoMsg {
    int result;                         /* +0x00 */
    int profile_id;                     /* +0x04 */
    char _pad08[0x86];
    char lastname[9];                   /* +0x8e */
    char extra[9];                      /* +0x97 */
} FdDwcGpInfoMsg;

typedef struct FdDwcFriendKey {
    u8 data[12];
} FdDwcFriendKey;

typedef struct FdDwcGpProfileMatch {
    int profile_id;                     /* +0x00 */
    u8 _pad04[0xa8];
} FdDwcGpProfileMatch;

typedef struct FdDwcGpProfileSearchArg {
    int result;                         /* +0x00 */
    int num_matches;                    /* +0x04 */
    int more_flag;                      /* +0x08 */
    FdDwcGpProfileMatch *matches;       /* +0x0c */
} FdDwcGpProfileSearchArg;

typedef struct FdDwcFriendCnt {
    u32 state;                          /* +0x00 */
    u32 *gp_conn;                       /* +0x04 */
    u32 gp_ticks;                       /* +0x08 */
    u32 timer[2];                       /* +0x0c */
    int friend_count;                   /* +0x14 */
    FdDwcFriendKey *friend_list;        /* +0x18 */
    u8 sync_index;                      /* +0x1c */
    u8 list_changed;                    /* +0x1d */
    u8 sync_phase;                      /* +0x1e */
    u8 buddy_sync_rounds;               /* +0x1f */
    u8 _pad20[60];
    u32 *batch_ids;                     /* +0x5c */
} FdDwcFriendCnt;

typedef struct FdDwcFriendGlobal {
    u32 deferred;                       /* +0x00 */
    u32 running;                        /* +0x04 */
    u32 _unused;                        /* +0x08 */
    FdDwcFriendCnt *cnt;                /* +0x0c */
} FdDwcFriendGlobal;

typedef struct FdDwcSuspendCtrl {
    u8 active;                          /* +0x00 */
    u8 expected_peers;                  /* +0x01 */
    u8 attempts;                        /* +0x02 */
    u8 _pad03;                          /* +0x03 */
    u32 delay_ms;                       /* +0x04 */
    u32 ack_mask;                       /* +0x08 */
    u32 desired_mask;                   /* +0x0c */
    u64 start_tick;                     /* +0x10 */
    u64 sent_tick;                      /* +0x18 */
} FdDwcSuspendCtrl;

typedef struct FdDwcMatchAuxGlobal {
    FdDwcSuspendCtrl *suspend_ctrl;     /* +0x00 */
    int _unk04;                         /* +0x04 */
    char *filter_str;                   /* +0x08 */
    u32 nn_cancel_flag;                 /* +0x0c */
    u32 nn_in_think;                    /* +0x10 */
    u32 sb_free_flag;                   /* +0x14 */
    u32 sb_in_think;                    /* +0x18 */
    u8 opt_flag_1c;                     /* +0x1c */
    u8 opt_flag_1d;                     /* +0x1d */
    u16 opt_val_1e;                     /* +0x1e */
} FdDwcMatchAuxGlobal;

typedef struct FdDwcCustomKeyEntry {
    u8 key_id;                          /* +0x00 */
    u8 _pad01[11];
} FdDwcCustomKeyEntry;

typedef struct FdDwcMatchCnt {
    void *gp_conn;                      /* +0x000 */
    void **gt2_sock_ptr;                /* +0x004 */
    void *gt2_callbacks;                /* +0x008 */
    u8 retry_cnt;                       /* +0x00c */
    u8 connected_count;                 /* +0x00d */
    u8 max_peers;                       /* +0x00e */
    u8 req_aid_idx;                     /* +0x00f */
    void *qr2_rec;                      /* +0x010 */
    u8 cur_peer_slot;                   /* +0x014 */
    u8 match_type;                      /* +0x015 */
    u8 peer_limit;                      /* +0x016 */
    u8 closed_flag;                     /* +0x017 */
    u8 qr2_num_entry;                   /* +0x018 */
    u8 qr2_is_net_err;                  /* +0x019 */
    u16 qr2_port;                       /* +0x01a */
    int qr2_retry;                      /* +0x01c */
    int qr2_match_flag;                 /* +0x020 */
    u32 sb_ips[32];                     /* +0x024 */
    u16 sb_ports[32];                   /* +0x0a4 */
    void *sb_handle;                    /* +0x0e4 */
    int sb_update_flag;                 /* +0x0e8 */
    u64 sb_update_tick;                 /* +0x0ec */
    u32 peer_profile_ids[32];           /* +0x0f4 */
    u64 sb_timeout_tick;                /* +0x174 */
    u8 nn_retry_cnt;                    /* +0x17c */
    u8 _pad17d;
    u16 nn_cookie_rand;                 /* +0x17e */
    u32 nn_last_cookie;                 /* +0x180 */
    u64 nn_start_tick;                  /* +0x184 */
    u64 gt2_wait_tick;                  /* +0x18c */
    u8 nn_is_client;                    /* +0x194 */
    u8 nn_port_flag;                    /* +0x195 */
    u16 nn_port;                        /* +0x196 */
    u32 nn_ip;                          /* +0x198 */
    u32 nn_cookie;                      /* +0x19c */
    u32 state;                          /* +0x1a0 */
    u8 cmd_state;                       /* +0x1a4 */
    u8 syn_ack_flag;                    /* +0x1a5 */
    u8 suspend_flag;                    /* +0x1a6 */
    u8 flag1a7;                         /* +0x1a7 */
    u8 flag1a8;                         /* +0x1a8 */
    u8 close_lock;                      /* +0x1a9 */
    u8 resv_retry_cnt;                  /* +0x1aa */
    u8 flag1ab;                         /* +0x1ab */
    u8 flag1ac;                         /* +0x1ac */
    u8 syn_retry_cnt;                   /* +0x1ad */
    u8 matched_cb_pending;              /* +0x1ae */
    u8 qr2_state;                       /* +0x1af */
    u16 rtt_half;                       /* +0x1b0 */
    u16 field1b2;                       /* +0x1b2 */
    u16 field1b4;                       /* +0x1b4 */
    u16 qr2_err;                        /* +0x1b6 */
    u32 field1b8;                       /* +0x1b8 */
    u32 resv_wait_flag;                 /* +0x1bc */
    u64 resv_wait_tick;                 /* +0x1c0 */
    u32 resv_delay_ms;                  /* +0x1c8 */
    u64 resv_delay_tick;                /* +0x1cc */
    u32 syn_ack_bitmap;                 /* +0x1d4 */
    u32 close_ack_bitmap;               /* +0x1d8 */
    u32 peer_ready_bitmap;              /* +0x1dc */
    u64 syn_timeout_tick;               /* +0x1e0 */
    u64 close_send_tick;                /* +0x1e8 */
    u64 close_wait_tick;                /* +0x1f0 */
    u64 syn_send_tick;                  /* +0x1f8 */
    u32 my_profile_id;                  /* +0x200 */
    u32 search_profile_id;              /* +0x204 */
    u32 host_profile_id;                /* +0x208 */
    u32 match_opt_flag;                 /* +0x20c */
    u32 peer_ips[32];                   /* +0x210 */
    u16 peer_ports[32];                 /* +0x290 */
    u8 peer_aids[32];                   /* +0x2d0 */
    u32 field2f0;                       /* +0x2f0 */
    const char *game_name;              /* +0x2f4 */
    const char *secret_key;             /* +0x2f8 */
    void *friend_list;                  /* +0x2fc */
    int friend_list_len;                /* +0x300 */
    u8 keys_buf[0x40];                  /* +0x304 */
    int field344;                       /* +0x344 */
    u8 match_info_buf[0x84];            /* +0x348 */
    u8 cmd_id;                          /* +0x3cc */
    u8 cmd_retry_cnt;                   /* +0x3cd */
    u16 cmd_port;                       /* +0x3ce */
    u32 cmd_ip;                         /* +0x3d0 */
    u32 cmd_data[32];                   /* +0x3d4 */
    u32 cmd_profile_id;                 /* +0x454 */
    int cmd_len;                        /* +0x458 */
    u64 cmd_send_tick;                  /* +0x45c */
    int matched_cb;                     /* +0x464 */
    int matched_cb_param;               /* +0x468 */
    int eval_cb;                        /* +0x46c */
    int eval_cb_param;                  /* +0x470 */
    int new_client_cb;                  /* +0x474 */
    int new_client_cb_param;            /* +0x478 */
    void (*suspend_cb)(u32);            /* +0x47c */
    u32 suspend_cb_param;               /* +0x480 */
} FdDwcMatchCnt;

/* Wave 6 function bridges */
#define FdDwcTime_SyncFromHttpDate      FUN_020e0134
#define FdDwcInet_Process               FUN_020e088c
#define FdDwcMain_InitFriendsMatch      FUN_020e0c50
#define FdDwcMain_ShutdownFriendsMatch  FUN_020e0df4
#define FdDwcMain_ProcessFriendsMatch   FUN_020e0ee4
#define FdDwcMain_ConnectToFriend       FUN_020e1268
#define FdDwcMain_OnGt2Closed           FUN_020e1b00
#define FdDwcLogin_OnGpConnect          FUN_020e1f90
#define FdDwcLogin_StartAuth            FUN_020e20c8
#define FdDwcLogin_PollAuth             FUN_020e21ec
#define FdDwcLogin_OnGpGetInfo          FUN_020e234c
#define FdDwcFriend_Process             FUN_020e2740
#define FdDwcFriend_SyncBuddyList       FUN_020e2bfc
#define FdDwcFriend_OnProfileSearch     FUN_020e2ff0
#define FdDwcFriend_OnBuddyRequestInfo  FUN_020e316c
#define FdDwcMatch_Init                 FUN_020e379c
#define FdDwcMatch_InitQr2              FUN_020e38f0
#define FdDwcMatch_StartAnybodyMatch    FUN_020e3a14
#define FdDwcMatch_Process              FUN_020e3d84
#define FdDwcMatch_OnGt2ConnectAttempt  FUN_020e4640
#define FdDwcMatch_OnGt2Connected       FUN_020e4800
#define FdDwcMatch_HandleSynAck         FUN_020e4ae4
#define FdDwcMatch_ResetState           FUN_020e5138
#define FdDwcMatch_UpdateServerList     FUN_020e5564
#define FdDwcMatch_StartNatNegOrDirect  FUN_020e5714
#define FdDwcMatch_SendCommand          FUN_020e59d8

/* Wave 6 externs & globals */
#define FdCrt_StrToUL                   FUN_02005738
#define FdNet_GetLocalIp                FUN_02028360
#define FdNet_GetLinkLevel              FUN_02028ac4
#define FdMi_CpuClear16                 FUN_020654b4
#define FdRtc_DateTimeToSeconds         FUN_020693d0
#define FdGs_CheckAvailable             FUN_020c7d98
#define FdGp_Initialize                 FUN_020c8878
#define FdGp_Destroy                    FUN_020c8898
#define FdGp_Disconnect                 FUN_020c88ac
#define FdGp_SetCallback                FUN_020c88d4
#define FdGp_DisconnectForRetry         FUN_020c89b4
#define FdGp_ProfileSearch              FUN_020c89d8
#define FdGp_GetInfo                    FUN_020c8a4c
#define FdGp_SetInfo                    FUN_020c8ae0
#define FdGp_AuthBuddyRequest           FUN_020c8c44
#define FdGp_DenyBuddyRequest           FUN_020c8c80
#define FdGp_GetNumBuddies              FUN_020c8d00
#define FdGp_GetBuddyStatus             FUN_020c8d2c
#define FdGp_GetBuddyIndex              FUN_020c8e5c
#define FdGp_IsBuddy                    FUN_020c8ec8
#define FdGp_DeleteBuddy                FUN_020c8f20
#define FdGp_GetReverseBuddiesList      FUN_020c9190
#define FdGhttp_Cleanup                 FUN_020d1fb0
#define FdGhttp_HasActiveReqs           FUN_020d1ff8
#define FdGhttp_Think                   FUN_020d2010
#define FdGt2_CloseSocket               FUN_020d34c4
#define FdGt2_Think                     FUN_020d34d4
#define FdGt2_Accept                    FUN_020d34fc
#define FdGt2_Reject                    FUN_020d3504
#define FdGt2_Connect                   FUN_020d350c
#define FdGt2_GetLocalPort              FUN_020d373c
#define FdGt2_GetLocalIp                FUN_020d374c
#define FdGt2_SetConnData               FUN_020d3754
#define FdGt2_GetConnData               FUN_020d377c
#define FdGt2_AddressToString           FUN_020d514c
#define FdNatNeg_CancelAll              FUN_020d5848
#define FdNatNeg_Think                  FUN_020d6054
#define FdQr2_RegisterNatNegCb          FUN_020d64e0
#define FdQr2_RegisterClientMsgCb       FUN_020d64f4
#define FdQr2_RegisterPublicAddrCb      FUN_020d6508
#define FdQr2_Think                     FUN_020d651c
#define FdQr2_SendStateChanged          FUN_020d6674
#define FdQr2_Shutdown                  FUN_020d66bc
#define FdSb_ServerGetPublicIp          FUN_020d8244
#define FdSb_ServerGetPublicPort        FUN_020d8248
#define FdSb_ServerHasPrivateAddr       FUN_020d8264
#define FdSb_ServerGetPrivateIp         FUN_020d8278
#define FdSb_ServerGetPrivatePort       FUN_020d827c
#define FdSb_New                        FUN_020d88d8
#define FdSb_Free                       FUN_020d8960
#define FdSb_LimitUpdate                FUN_020d8a2c
#define FdSb_Think                      FUN_020d8ad0
#define FdSb_Clear                      FUN_020d8af8
#define FdSb_GetState                   FUN_020d8b0c
#define FdSb_GetMyPublicIp              FUN_020d8b84
#define FdDwcAc_GetState                FUN_020da9a8
#define FdZone_StartDiscover            FUN_020dce70
#define FdDwcAcc_GenerateLoginId        FUN_020dd224
#define FdDwcAcc_IsValidFriend          FUN_020dd270
#define FdDwcAcc_IsEmptyFriend          FUN_020dd2b0
#define FdDwcAcc_GetFriendType          FUN_020dd2c8
#define FdDwcAcc_SetFriendFlag          FUN_020dd2fc
#define FdDwcAcc_SetFriendSync          FUN_020dd334
#define FdDwcAcc_SetFriendPending       FUN_020dd37c
#define FdDwcAcc_FormatLoginStr         FUN_020dd528
#define FdDwcAcc_InitTempId             FUN_020dd5e0
#define FdDwcAcc_HasPseudoId            FUN_020dd654
#define FdDwcAcc_HasTempId              FUN_020dd6a4
#define FdDwcAcc_IsAuthentic            FUN_020dd6b8
#define FdDwcAcc_CommitAuthId           FUN_020dd788
#define FdDwcAcc_GetFriendProfileId     FUN_020dd83c
#define FdDwcAcc_SetFriendProfileId     FUN_020dd8f0
#define FdDwcAcc_FormatFriendKey        FUN_020dd910
#define FdDwcErr_Clear                  FUN_020e0544
#define FdDwcErr_IsError                FUN_020e0558
#define FdDwcErr_Set                    FUN_020e056c
#define FdDwcMem_Alloc                  FUN_020e05ac
#define FdDwcMem_AllocAlign             FUN_020e05b8
#define FdDwcMem_Free                   FUN_020e05d8
#define FdDwcInet_InitZone              FUN_020e068c
#define FdDwcInet_EndZone               FUN_020e07e0
#define FdDwcInet_StopAc                FUN_020e098c
#define FdDwcInet_CheckLink             FUN_020e0a28
#define FdDwcMain_ExtractKeyVal         FUN_020e0abc
#define FdDwcUtil_Rand                  FUN_020e0b68
#define FdDwcUtil_WcsLen                FUN_020e0c38
#define FdDwcMain_GetState              FUN_020e1534
#define FdDwcMain_CheckBuddyReady       FUN_020e1548
#define FdDwcMain_FindFreeConnIdx       FUN_020e1624
#define FdDwcMain_ClearConns            FUN_020e1640
#define FdDwcMain_GetConnSlot           FUN_020e1664
#define FdDwcMain_GetConnInfo           FUN_020e16c0
#define FdDwcMain_ClearAllConns         FUN_020e16f8
#define FdDwcMain_OnLinkDown            FUN_020e1708
#define FdDwcMain_SetState              FUN_020e170c
#define FdDwcMain_GetAidProfileId       FUN_020e1720
#define FdDwcMain_HandleGpErr           FUN_020e1778
#define FdDwcMain_OnLoginDone           FUN_020e18a4
#define FdDwcMain_OnMatchDone           FUN_020e1908
#define FdDwcMain_OnGpError             FUN_020e1a08
#define FdDwcMain_OnGpRecvBuddyMsg      FUN_020e1a34
#define FdDwcMain_OnGt2Received         FUN_020e1af8
#define FdDwcMain_OnGt2Ping             FUN_020e1d6c
#define FdDwcLogin_Init                 FUN_020e1d9c
#define FdDwcLogin_Start                FUN_020e1de4
#define FdDwcLogin_Process              FUN_020e1e08
#define FdDwcLogin_GetUserData          FUN_020e1ea8
#define FdDwcLogin_SetError             FUN_020e1ebc
#define FdDwcLogin_Shutdown             FUN_020e1eec
#define FdDwcLogin_HandleGpResult       FUN_020e1f3c
#define FdDwcLogin_OnAuthRetryDone      FUN_020e204c
#define FdDwcLogin_ConnectGp            FUN_020e205c
#define FdDwcFriend_Init                FUN_020e26b0
#define FdDwcFriend_SetError            FUN_020e2940
#define FdDwcFriend_OnBuddyRequest      FUN_020e2990
#define FdDwcFriend_OnBuddyStatus       FUN_020e29bc
#define FdDwcFriend_OnBuddyAuth         FUN_020e29d8
#define FdDwcFriend_GetProfileId        FUN_020e2a24
#define FdDwcFriend_GetIndex            FUN_020e2a58
#define FdDwcFriend_SetStatusString     FUN_020e2ab8
#define FdDwcFriend_NotifySynced        FUN_020e2b28
#define FdDwcFriend_Shutdown            FUN_020e2b78
#define FdDwcFriend_ProcessGp           FUN_020e2b84
#define FdDwcFriend_FinishSync          FUN_020e2d90
#define FdDwcFriend_IsDuplicate         FUN_020e2de4
#define FdDwcFriend_SendBuddyRequest    FUN_020e2f04
#define FdDwcFriend_HandleGpResult      FUN_020e2f9c
#define FdDwcFriend_IsGhttpBusy         FUN_020e33c0
#define FdDwcFriend_CleanupGhttp        FUN_020e33cc
#define FdDwcFriend_CleanupMisc         FUN_020e33d8
#define FdDwcFriend_OnReverseBuddies    FUN_020e33e4
#define FdDwcMatch_Shutdown             FUN_020e34e0
#define FdDwcMatch_ConnectPeer          FUN_020e3bfc
#define FdDwcMatch_ThinkQr2             FUN_020e3d04
#define FdDwcMatch_ResetCmd             FUN_020e4a0c
#define FdDwcMatch_SetError             FUN_020e4a2c
#define FdDwcMatch_ClearState           FUN_020e4abc
#define FdDwcMatch_CheckCloseErr        FUN_020e4c30
#define FdDwcMatch_NotifyClose          FUN_020e4d5c
#define FdDwcMatch_ShiftPeerList        FUN_020e4db8
#define FdDwcMatch_NotifyAllConnected   FUN_020e5050
#define FdDwcMatch_CleanupAll           FUN_020e50dc
#define FdDwcMatch_IsShuttingDown       FUN_020e5124
#define FdDwcMatch_SetupParams          FUN_020e546c
#define FdDwcMatch_BuildFilter          FUN_020e56d0
#define FdDwcMatch_BeginNatNeg          FUN_020e5964
#define FdDwcMatch_SendQr2Cmd           FUN_020e5b38
#define FdDwcMatch_SendGpCmd            FUN_020e5be0
#define FdDwcMatch_HandleCmdResult      FUN_020e6b74
#define FdDwcMatch_SendResvCmd          FUN_020e6b94
#define FdDwcMatch_StartResvNext        FUN_020e6f24
#define FdDwcMatch_CancelPeer           FUN_020e7000
#define FdDwcMatch_FailConnect          FUN_020e7194
#define FdDwcMatch_OnStepDone           FUN_020e72d0
#define FdDwcMatch_CloseAllPeers        FUN_020e7b3c
#define FdDwcMatch_FinishCloseWait      FUN_020e7b60
#define FdDwcMatch_SendSynAck           FUN_020e7d48
#define FdDwcMatch_ProcessCmdQueue      FUN_020e7df0
#define FdDwcMatch_ProcessNatNeg        FUN_020e81c0
#define FdDwcMatch_InitCustomKeys       FUN_020e8374
#define FdDwcMatch_GetPeerBitmap        FUN_020e852c
#define FdDwcMatch_ResetSbRetry         FUN_020e859c
#define FdDwcMatch_ProcessClosing       FUN_020e85dc
#define FdDwcMatch_HandleSbErr          FUN_020e88f8
#define FdDwcMatch_HandleQr2Err         FUN_020e8960
#define FdDwcMatch_OnGt2MemErr          FUN_020e8a78
#define FdDwcMatch_OnSbCallback         FUN_020e8ae4
#define FdDwcMatch_Qr2ServerKeyCb       FUN_020e9058
#define FdDwcMatch_Qr2PlayerKeyCb       FUN_020e9138
#define FdDwcMatch_Qr2TeamKeyCb         FUN_020e913c
#define FdDwcMatch_Qr2KeyListCb         FUN_020e9140
#define FdDwcMatch_Qr2CountCb           FUN_020e91a8
#define FdDwcMatch_Qr2AddErrCb          FUN_020e91ac
#define FdDwcMatch_Qr2PublicAddrCb      FUN_020e91b4
#define FdDwcMatch_Qr2NatNegCb          FUN_020e91c8
#define FdDwcMatch_Qr2ClientMsgCb       FUN_020e9260
#define FdDwcMatch_OnNatNegResult       FUN_020e92f8
#define FdDwcMatch_SetCnt               FUN_020e9610
#define FdDwcMatch_GetCnt               FUN_020e961c
#define FdDwcMatch_SetState             FUN_020e9628
#define FdDwcTrans_Init                 FUN_020e99e4
#define FdDwcTrans_Process              FUN_020e9a64
#define FdDwcTrans_RemovePeer           FUN_020e9b78
#define FdDwcTrans_Shutdown             FUN_020e9bc0

#define FdDwcTime_MonthNamesDat         DAT_021008b4
#define FdDwcTime_SampleDateDat         DAT_021008e4
#define FdDwcMain_KeyMaxEntryDat        DAT_0210170c
#define FdDwcMain_KeyNumEntryDat        DAT_02101710
#define FdDwcMain_StatusOnlineDat       DAT_02101714
#define FdDwcLogin_StatusOnlineDat      DAT_02101724
#define FdDwcFriend_FmtGameCodeDat      DAT_02101734
#define FdDwcMatch_FilterJoinDat        DAT_02101740
#define FdDwcMatch_StatusMatchDat       DAT_02101748
#define FdDwcMatch_FmtIntDat            DAT_0210174c
#define FdDwcMatch_RejectStateDat       DAT_0210175c
#define FdDwcMatch_RejectFullDat        DAT_02101768
#define FdDwcMatch_RejectAuthDat        DAT_02101774
#define FdDwcMatch_KeyPidDat            DAT_02101794
#define FdDwcMatch_FmtAndFilterDat      DAT_021017cc
#define FdDwcMatch_FmtPidFilterDat      DAT_021017d8
#define FdDwcMatch_FmtNextIntDat        DAT_02101838
#define FdDwcMain_GameNameBufUnk        UNK_0211d2c4
#define FdDwcMain_SecretKeyBufUnk       UNK_0211d3c4
#define FdDwcTime_OffsetDat             DAT_0211dc78
#define FdDwcInet_GlobalDat             DAT_0211dc9c
#define FdDwcMain_CntUnk                UNK_0211dcbc
#define FdDwcMain_CntDat                DAT_0211dcbc
#define FdDwcMain_CntPtr                PTR_0211dcbc
#define FdDwcMain_ConnTableDat          DAT_0211dcc4
#define FdDwcLogin_GlobalDat            DAT_0211de44
#define FdDwcFriend_GlobalDat           DAT_0211de50
#define FdDwcMatch_AuxGlobalDat         DAT_0211de64
#define FdDwcMatch_AuxGlobalUnk         UNK_0211de64
#define FdDwcMatch_CustomKeysDat        DAT_0211de84

extern const char *DAT_021008b4[];
extern const char DAT_021008e4[];
extern const char DAT_0210170c[], DAT_02101710[], DAT_02101714[], DAT_02101724[];
extern const char DAT_02101734[], DAT_02101740[], DAT_02101748[], DAT_0210174c[];
extern const char DAT_0210175c[], DAT_02101768[], DAT_02101774[], DAT_02101794[];
extern const char DAT_021017cc[], DAT_021017d8[], DAT_02101838[];
extern char UNK_0211d2c4[], UNK_0211d3c4[];
extern FdDwcTimeOffset DAT_0211dc78;
extern FdDwcInetGlobal DAT_0211dc9c;
extern FdDwcFriendsMatchCnt *UNK_0211dcbc;
extern FdDwcFriendsMatchCnt *DAT_0211dcbc;
extern FdDwcFriendsMatchCnt *PTR_0211dcbc;
extern void *DAT_0211dcc4[];
extern FdDwcLoginGlobal DAT_0211de44;
extern FdDwcFriendGlobal DAT_0211de50;
extern FdDwcMatchAuxGlobal DAT_0211de64;
extern FdDwcMatchAuxGlobal UNK_0211de64;
extern const FdDwcCustomKeyEntry DAT_0211de84[];

extern unsigned long FUN_02005738(const char *str, char **endptr, int base);
extern u32 FUN_02028360(void);
extern int FUN_02028ac4(void);
extern void FUN_020654b4(u32 data, void *dst, u32 size);
extern s64 FUN_020693d0(FdDwcRtcDate *date, FdDwcRtcTime *time);
extern int FUN_020c7d98(void);
extern int FUN_020c8878(void *gp_conn, u32 product_id, u32 namespace_id, u32 partner_id);
extern void FUN_020c8898(void *gp_conn);
extern void FUN_020c88ac(void *gp_conn);
extern int FUN_020c88d4(void *gp_conn, int cb_type, void *cb_fn, int param);
extern void FUN_020c89b4(void *gp_conn);
extern void FUN_020c89d8(void *gp_conn, int a, int b, int c, int d, void *key, int e, int f, void *cb, int param);
extern int FUN_020c8a4c(void *gp_conn, int profile_id, int check_cache, int blocking, void *cb, int param);
extern int FUN_020c8ae0(void *gp_conn, int field_id, const char *val);
extern void FUN_020c8c44(void *gp_conn, int profile_id);
extern void FUN_020c8c80(void *gp_conn, int profile_id);
extern int FUN_020c8d00(void *gp_conn, int *num_out);
extern int FUN_020c8d2c(void *gp_conn, int idx, void *status_out);
extern int FUN_020c8e5c(void *gp_conn, int profile_id, int *idx_out);
extern int FUN_020c8ec8(void *gp_conn, int profile_id);
extern int FUN_020c8f20(void *gp_conn, int profile_id);
extern int FUN_020c9190(void *gp_conn, u32 *ids, int count, int blocking, void (*cb)(void *, void *, u32), u32 param);
extern void FUN_020d1fb0(void);
extern int FUN_020d1ff8(void);
extern int FUN_020d2010(void);
extern void FUN_020d34c4(void *gt2_sock);
extern void FUN_020d34d4(void *gt2_sock);
extern int FUN_020d34fc(u32 conn, void *cbs);
extern void FUN_020d3504(u32 conn, const char *reason, int len, ...);
extern int FUN_020d350c(void *gt2_sock, void *conn_out, char *remote_addr, char *msg, int len, int timeout, void *cbs, int blocking);
extern u32 FUN_020d373c(void *gt2_sock);
extern u32 FUN_020d374c(void *gt2_sock);
extern void FUN_020d3754(u32 conn, void *data);
extern FdDwcGt2ConnInfo *FUN_020d377c(void *conn);
extern char *FUN_020d514c(u32 ip, u32 port, void *buf);
extern void FUN_020d5848(void);
extern void FUN_020d6054(void);
extern void FUN_020d64e0(void *qrec, void *cb);
extern void FUN_020d64f4(void *qrec, void *cb);
extern void FUN_020d6508(void *qrec, void *cb);
extern void FUN_020d651c(void *qrec);
extern void FUN_020d6674(void *qrec);
extern void FUN_020d66bc(void *qrec);
extern u32 FUN_020d8244(void *srv);
extern u16 FUN_020d8248(void *srv);
extern int FUN_020d8264(void *srv);
extern u32 FUN_020d8278(void *srv);
extern u32 FUN_020d827c(void *srv);
extern void *FUN_020d88d8(const char *for_game, const char *from_game, const char *key, int ver, int max_conc, int qr_ver, int lan, void (*cb)(void), int inst);
extern void FUN_020d8960(void *sb);
extern int FUN_020d8a2c(void *sb, int async, int nocleanup, char *keys, int num_keys, char *filter, int max_servers);
extern void FUN_020d8ad0(void *sb);
extern void FUN_020d8af8(void *sb);
extern int FUN_020d8b0c(void *sb);
extern u32 FUN_020d8b84(void *sb);
extern int FUN_020da9a8(void);
extern void FUN_020dce70(void *zone_buf);
extern void FUN_020dd224(void *temp_id, u32 seed);
extern int FUN_020dd270(FdDwcFriendKey *key);
extern int FUN_020dd2b0(FdDwcFriendKey *key);
extern int FUN_020dd2c8(FdDwcFriendKey *key);
extern void FUN_020dd2fc(FdDwcFriendKey *key);
extern void FUN_020dd334(FdDwcFriendKey *key, int flag);
extern void FUN_020dd37c(FdDwcFriendKey *key, int flag);
extern void FUN_020dd528(void *id_src, int product_id, char *out_str);
extern void FUN_020dd5e0(void *temp_id);
extern int FUN_020dd654(void *pseudo_id);
extern int FUN_020dd6a4(void *temp_id);
extern int FUN_020dd6b8(FdDwcUserData *user_data);
extern void FUN_020dd788(FdDwcUserData *user_data, void *temp_id, int profile_id);
extern int FUN_020dd83c(FdDwcUserData *user_data, FdDwcFriendKey *key);
extern void FUN_020dd8f0(FdDwcFriendKey *key, int profile_id);
extern void FUN_020dd910(FdDwcUserData *user_data, FdDwcFriendKey *key, char *out_str);
extern void FUN_020e0544(void);
extern int FUN_020e0558(void);
extern void FUN_020e056c(int err_type, int err_code);
extern void *FUN_020e05ac(int tag, u32 size);
extern void *FUN_020e05b8(int tag, u32 size, int align);
extern void FUN_020e05d8(int tag, void *ptr, int unused);
extern void FUN_020e068c(FdDwcInetWork *work, u16 port, int mode, u16 link_level);
extern void FUN_020e07e0(void);
extern void FUN_020e098c(void);
extern int FUN_020e0a28(void);
extern int FUN_020e0abc(const char *key, char *val_out, const char *src, int delim);
extern u32 FUN_020e0b68(u32 max_val);
extern int FUN_020e0c38(const void *wstr);
extern int FUN_020e1534(void);
extern int FUN_020e1548(void);
extern int FUN_020e1624(void);
extern void FUN_020e1640(void);
extern u32 *FUN_020e1664(int idx);
extern FdDwcGt2ConnInfo *FUN_020e16c0(int idx);
extern void FUN_020e16f8(void);
extern void FUN_020e1708(void);
extern void FUN_020e170c(u32 state);
extern int FUN_020e1720(u8 aid);
extern int FUN_020e1778(int gp_result);
extern void FUN_020e18a4(void);
extern void FUN_020e1908(void);
extern void FUN_020e1a08(void);
extern void FUN_020e1a34(void);
extern void FUN_020e1af8(void);
extern void FUN_020e1b00(void *conn, int reason);
extern void FUN_020e1d6c(void);
extern void FUN_020e1d9c(void *login_cnt, void *user_data, void *gp_conn, u32 product_id, u32 gamecode, void *pid_buf, void *cb, u32 param);
extern void FUN_020e1de4(void);
extern void FUN_020e1e08(void);
extern FdDwcUserData *FUN_020e1ea8(void);
extern void FUN_020e1ebc(int err_type, int err_code);
extern void FUN_020e1eec(void);
extern int FUN_020e1f3c(int gp_result);
extern void FUN_020e1f90(void *gp_conn, const FdDwcLoginMsg *msg, int unused_arg);
extern void FUN_020e204c(void);
extern void FUN_020e205c(char *token, char *challenge, void *cb, int state);
extern void FUN_020e20c8(void *cb, int cb_param);
extern void FUN_020e234c(void *gp_conn, FdDwcGpInfoMsg *info);
extern void FUN_020e26b0(void *friend_cnt, void *gp_conn, void *pid_buf, void *friend_list, int count);
extern void FUN_020e2740(void);
extern void FUN_020e2940(int err_type, int err_code);
extern void FUN_020e2990(void);
extern void FUN_020e29bc(void);
extern void FUN_020e29d8(void);
extern int FUN_020e2a24(int friend_idx);
extern int FUN_020e2a58(int profile_id);
extern int FUN_020e2ab8(int status, const char *str, int flag);
extern void FUN_020e2b28(int friend_idx);
extern void FUN_020e2b78(void);
extern int FUN_020e2b84(void);
extern void FUN_020e2bfc(FdDwcFriendKey *list, int count);
extern void FUN_020e2d90(void);
extern int FUN_020e2de4(FdDwcFriendKey *list, int idx, int profile_id);
extern void FUN_020e2f04(int profile_id);
extern int FUN_020e2f9c(int gp_result);
extern void FUN_020e2ff0(void *gp_conn, FdDwcGpProfileSearchArg *arg, int idx);
extern int FUN_020e33c0(void);
extern void FUN_020e33cc(void);
extern void FUN_020e33d8(void);
extern void FUN_020e33e4(void *gp_conn, void *arg, u32 param);
extern void FUN_020e34e0(void);
extern void FUN_020e379c(void *match_cnt, void *gp_conn, void *gt2_sock_ptr, void *gt2_cbs, char *game_name, char *secret_key, void *friend_list, int count);
extern int FUN_020e38f0(int profile_id);
extern void FUN_020e3bfc(int profile_id, void (*cb)(void), int a, int b, int c);
extern void FUN_020e3d04(void *qrec);
extern void FUN_020e3d84(int active);
extern void FUN_020e4800(u32 conn, int status, u32 unused2, u32 unused3);
extern void FUN_020e4a0c(void);
extern void FUN_020e4a2c(int err_type, int err_code);
extern void FUN_020e4abc(void);
extern int FUN_020e4c30(int dwc_err, int err_code, int profile_id);
extern void FUN_020e4d5c(int profile_id);
extern int FUN_020e4db8(int dst_idx, int src_idx);
extern void FUN_020e5050(void);
extern void FUN_020e50dc(void);
extern int FUN_020e5124(void);
extern void FUN_020e5138(int mode);
extern void FUN_020e546c(int mode, int max_peers, int eval_cb, int eval_param);
extern int FUN_020e5564(int target_pid);
extern int FUN_020e56d0(char *buf, int pid, int max_peers, int match_type);
extern int FUN_020e5964(void *nn_info);
extern int FUN_020e59d8(int cmd, u32 profile_id, u32 ip, u16 port, const u32 *data, int len);
extern int FUN_020e5b38(int cmd, u32 ip, u16 port, const u32 *data, int len);
extern int FUN_020e5be0(void *gp_conn, int cmd, u32 profile_id, const char *str);
extern int FUN_020e6b74(u32 res);
extern int FUN_020e6b94(u32 profile_id, int flag);
extern int FUN_020e6f24(int flag);
extern int FUN_020e7000(u32 profile_id);
extern int FUN_020e7194(u32 profile_id);
extern void FUN_020e72d0(u32 step);
extern void FUN_020e7b3c(void);
extern int FUN_020e7b60(void);
extern void FUN_020e7d48(int aid, int cmd);
extern int FUN_020e7df0(void);
extern int FUN_020e81c0(void);
extern void FUN_020e8374(void);
extern int FUN_020e852c(int flag);
extern void FUN_020e859c(int flag);
extern void FUN_020e85dc(void);
extern int FUN_020e88f8(int sb_err);
extern void FUN_020e8960(int qr2_err);
#ifdef __cplusplus
extern void FUN_020e8a78(int code);
#else
extern void FUN_020e8a78();
#endif
extern void FUN_020e8ae4(void);
extern void FUN_020e9058(void);
extern void FUN_020e9138(void);
extern void FUN_020e913c(void);
extern void FUN_020e9140(void);
extern void FUN_020e91a8(void);
extern void FUN_020e91ac(void);
extern void FUN_020e91b4(void);
extern void FUN_020e91c8(void);
extern void FUN_020e9260(void);
extern void FUN_020e92f8(int result, u32 unused, void *address, void *request);
extern void FUN_020e9610(void *cnt);
extern FdDwcMatchCnt *FUN_020e961c(void);
extern void FUN_020e9628(u32 state);
extern void FUN_020e99e4(void *trans_cnt);
extern void FUN_020e9a64(void);
extern void FUN_020e9b78(u8 aid);
extern void FUN_020e9bc0(void);

/* =========================================================================
 * Wave 7: DWC match/transport/NVRAM/auth/descriptors (0x020e5cc8..0x020eaebc)
 * ========================================================================= */

typedef struct FdDwcQr2StateView {
    u8 _pad00[0xb4];
    int state_changed;                  /* +0xb4 */
} FdDwcQr2StateView;

typedef struct FdDwcSockAddr {
    u8 unused[2];                       /* +0x00 */
    u16 port;                           /* +0x02 */
    u32 address;                        /* +0x04 */
} FdDwcSockAddr;

typedef struct FdDwcNatNegReq {
    u8 is_client;                       /* +0x00 */
    u8 retry_count;                     /* +0x01 */
    u16 port;                           /* +0x02 */
    u32 ip;                             /* +0x04 */
    u32 cookie;                         /* +0x08 */
} FdDwcNatNegReq;

typedef struct FdDwcTransPeerRec {
    u8 *send_buf;                       /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 _unk08;                         /* +0x08 */
    u32 send_offset;                    /* +0x0c */
    u32 _unk10;                         /* +0x10 */
    u32 send_size;                      /* +0x14 */
    u32 _unk18;                         /* +0x18 */
    u8 send_state;                      /* +0x1c */
    u8 _pad1d[7];
    u64 last_recv_tick;                 /* +0x24 */
    u32 recv_timeout_ms;                /* +0x2c */
} FdDwcTransPeerRec;

typedef void (*FdDwcTransTimeoutCb)(u32);
typedef void (*FdDwcTransDoneCb)(u32, u32);

typedef struct FdDwcTransCnt {
    u8 _pad00[0x600];
    FdDwcTransDoneCb send_done_cb;      /* +0x600 */
    u32 _unk604;                        /* +0x604 */
    FdDwcTransTimeoutCb recv_timeout_cb; /* +0x608 */
    u32 _unk60c;                        /* +0x60c */
    u16 send_chunk_max;                 /* +0x610 */
} FdDwcTransCnt;

typedef struct FdNvramIpcState {
    volatile u16 error;                 /* +0x00 */
    u16 _pad02;
    volatile u32 ack;                   /* +0x04 */
} FdNvramIpcState;

typedef struct FdDwcSavePage {
    u8 data[0xef];                      /* +0x00 */
    u8 flags;                           /* +0xef */
    u8 id[0xe];                         /* +0xf0 */
    u16 crc;                            /* +0xfe */
} FdDwcSavePage;

typedef struct FdDwcSaveBuf {
    FdDwcSavePage pages[4];             /* +0x000 */
    u8 _pad400[0x100];                  /* +0x400 */
    u16 crc_table[0x100];               /* +0x500 */
} FdDwcSaveBuf;

typedef struct FdDwcAuthIdSeed {
    u64 auth_id;                        /* +0x00 */
    u64 pseudo_id;                      /* +0x08 */
    u16 check_digit;                    /* +0x10 */
    u16 random_key;                     /* +0x12 */
} FdDwcAuthIdSeed;

typedef int (*FdDwcMatchEvalFn)(int, int);

enum FdDwcResvOwner {
    FD_RESV_SELF_CLOSED = 0,
    FD_RESV_OTHER_PEER = 1
};

#define FD_QR2_STATE_CHANGED(rec)       (((FdDwcQr2StateView *)(rec))->state_changed)
#define FD_CALL_MATCHED_CB(c,a,b,d,e,f,p) (((FdDwcMatchedCb)((c)->matched_cb))((a),(b),(d),(e),(f),(p)))
#define FD_CALL_EVAL_CB(c, idx, p)      (((FdDwcMatchEvalFn)((c)->eval_cb))((idx), (p)))
#define FD_CALL_NEW_CLIENT_CB(c,idx,p)  (((FdDwcMatchEvalFn)((c)->new_client_cb))((idx), (p)))
#define FD_MATCH_PID_AT_OFF(c, off4)    (*(u32 *)((u8 *)(c) + (off4) + 0xf4))
#define FD_MATCH_SBIP_AT_OFF(c, off4)   (*(u32 *)((u8 *)(c) + (off4) + 0x24))
#define FD_MATCH_AID_AT_IDX(idx, c)     (*(u8 *)((u32)(idx) + (u32)(c) + 0x2d0))
#define FD_MATCH_FRIEND_KEY(c, idx)     (&((FdDwcFriendKey *)((c)->friend_list))[(idx)])
#define FD_HTONS_S32(x)                 ((u16)((((int)(x) >> 8) & 0xff) | (((int)(x) << 8) & 0xff00)))
typedef struct FdDwcNnTickView {
    u8 _pad00[0x184];
    u32 nn_lo;                          /* +0x184 */
    u32 nn_hi;                          /* +0x188 */
    u32 gt2_lo;                         /* +0x18c */
    u32 gt2_hi;                         /* +0x190 */
} FdDwcNnTickView;

#define FD_AS_SOCKADDR(p)               ((FdDwcSockAddr *)(p))
#define FD_AS_NNREQ(p)                  ((FdDwcNatNegReq *)(p))
#define FD_ZERO_NN_START_TICK(cnt)      do { ((FdDwcNnTickView *)(cnt))->nn_lo = 0; ((FdDwcNnTickView *)(cnt))->nn_hi = 0; } while (0)
#define FD_SET_NN_START_TICK(cnt, t)    do { ((FdDwcNnTickView *)(cnt))->nn_lo = (u32)(t); ((FdDwcNnTickView *)(cnt))->nn_hi = (u32)((t) >> 32); } while (0)
#define FD_SET_GT2_WAIT_TICK(cnt, t)    do { ((FdDwcNnTickView *)(cnt))->gt2_lo = (u32)(t); ((FdDwcNnTickView *)(cnt))->gt2_hi = (u32)((t) >> 32); } while (0)
#define FD_TICKS_TO_MS_U32(now, t)      ((u32)((((now) - (t)) * 64) / 33514))
#define FD_TICKS_TO_MS_SHIFT(now, t)    ((((now) - (t)) << 6) / 33514u)
#define FD_TICKS_TO_MS_SIGNED(x)        ((long long)((int)(x) * 6000))
#define FD_NVRAM_STATUS_BYTE            (*(volatile u8 *)DAT_0211e620)
#define FD_PTR_U32(p)                   ((u32)(p))
#define FD_FN_ADDR_U32(fn)              ((u32)(fn))
#define FD_LCG_STEP(s)                  ((s) * 0x5d588b65u + 0x269ec3u)
#define FD_MAC_OUI_NINTENDO             0x0009bfu
#define FD_SAVE_BUF_SIZE                0x700u
#define FD_SAVE_PAGE_CRC_LEN            0xfeu
#define FD_SAVE_PAGE_SIZE               0x100u
#define FD_SAVE_CRC16_POLY              0xa001u
#define FD_EVAL_SCORE_MAX               0x7fffff
#define FD_NVRAM_PXI_CHANNEL            4
#define FD_NVRAM_CMD_STATUS_0           0x02002200u
#define FD_NVRAM_CMD_STATUS_1           0x00010000u
#define FD_NVRAM_CMD_STATUS_2           0x01020000u
#define FD_NVRAM_CMD_WRITE_0            0x02002500u
#define FD_NVRAM_CMD_WRITE_1            0x00020000u
#define FD_NVRAM_CMD_WRITE_2            0x00030000u
#define FD_NVRAM_CMD_WRITE_3            0x01040000u
#define FD_NVRAM_CMD_READ_0             0x02002300u
#define FD_NVRAM_CMD_READ_2             0x00030000u
#define FD_NVRAM_CMD_READ_4             0x01050000u
#define FD_NVRAM_CMD_WREN               0x03002000u
#define FD_NVRAM_CMD_WRDI               0x03002d00u
#define FD_NVRAM_CMD_RDP                0x03002100u
#define FD_NVRAM_SPIN_DELAY             0x4000u
#define FD_SVC_WAIT_BY_LOOP             FUN_020004fa
#define FD_RT_LL_MUL                    FUN_0200a380

/* Wave 7 function bridges */
#define FdDwcMatch_HandleCommand        FUN_020e5cc8
#define FdDwcMatch_EvalResvRequest      FUN_020e67b4
#define FdDwcMatch_AcceptResvPeer       FUN_020e69ec
#define FdDwcMatch_FindNextFriend       FUN_020e6cf4
#define FdDwcMatch_CancelMatch          FUN_020e7818
#define FdDwcMatch_HandleCloseCmd       FUN_020e8028
#define FdDwcMatch_SortServerList       FUN_020e8dd4
#define FdDwcNvram_ExecuteOp            FUN_020ea20c
#define FdDwcSave_LoadAndRepair         FUN_020ea6cc
#define FdDwcAuth_GeneratePseudoId      FUN_020eab5c
#define FdDwcAuth_RegeneratePseudoId    FUN_020ead1c
#define FdDesc_InitAllTables            FUN_020eaebc

/* Wave 7 externs & globals */
#define FdDesc_RegisterEntry            FUN_02034abc
#define FdCrc_InitTable16               FUN_0205fd54
#define FdOs_IsTickAvailable            FUN_02067d94
#define FdPxi_SendWordByFifo            FUN_020688c0
#define FdRtc_Init                      FUN_02068a60
#define FdRtc_GetDate                   FUN_02068b3c
#define FdRtc_GetTime                   FUN_02068be8
#define FdGt2_CloseAllConns             FUN_020d36ec
#define FdSb_ServerGetIntValue          FUN_020d81b0
#define FdSb_RemoveServer               FUN_020d8ab0
#define FdSb_GetServer                  FUN_020d8b30
#define FdSb_GetServerCount             FUN_020d8b3c
#define FdSb_SortServers                FUN_020d8b48
#define FdDwcAcc_IsValidAuth            FUN_020dd6d8
#define FdDwcMain_SetAidDead            FUN_020e143c
#define FdDwcMain_GetMyAid              FUN_020e14b4
#define FdDwcMain_GetAidList            FUN_020e14cc
#define FdDwcMain_IsValidAid            FUN_020e1508
#define FdDwcMatch_CleanupSb            FUN_020e54f8
#define FdDwcMatch_AddResvPeer          FUN_020e6b38
#define FdDwcMatch_SendCancelCmd        FUN_020e6fc4
#define FdDwcMatch_SendResvOk           FUN_020e7224
#define FdDwcMatch_CheckFriendList      FUN_020e77b0
#define FdDwcMatch_FinishCancel         FUN_020e7960
#define FdDwcMatch_SendCancelToPeers    FUN_020e79fc
#define FdDwcMatch_NotifyMatchDone      FUN_020e7a8c
#define FdDwcMatch_InitCloseWait        FUN_020e7be8
#define FdDwcMatch_ForceCloseAll        FUN_020e7c40
#define FdDwcMatch_DisconnectUnacked    FUN_020e7c68
#define FdDwcMatch_SendCloseCmd         FUN_020e7fd0
#define FdDwcMatch_AllocAid             FUN_020e83a8
#define FdDwcMatch_IsAllowedFriend      FUN_020e83f0
#define FdDwcMatch_FindAidByPid         FUN_020e84e4
#define FdDwcMatch_ResetCmdRetry        FUN_020e8574
#define FdDwcMatch_CheckSbState         FUN_020e88a4
#define FdDwcMatch_HandleNatNegErr      FUN_020e8a00
#define FdDwcMatch_ClassifyNatNegErr    FUN_020e8a40
#define FdDwcMatch_RetryOrNextPeer      FUN_020e95c0
#define FdDwcTrans_Think                FUN_020e969c
#define FdDwcTrans_GetPeerRec           FUN_020e9bd4
#define FdDwcTrans_GetSendState         FUN_020e9be4
#define FdDwcTrans_SendChunk            FUN_020e9c0c
#define FdDwcTrans_GetSendBufFree       FUN_020e9e80
#define FdDwcAuth_ClearSeed             FUN_020e9ebc
#define FdDwcSave_CheckNvram            FUN_020e9ffc
#define FdDwcSave_ReadPages             FUN_020ea028
#define FdDwcSave_WritePages            FUN_020ea0b8
#define FdDwcSave_InitRandomSeed        FUN_020ea130
#define FdDwcSave_ValidatePage          FUN_020ea918
#define FdDwcSave_FormatAll             FUN_020ea9cc
#define FdDwcSave_ClearPage             FUN_020eaa24
#define FdDwcAuth_BuildPseudoId         FUN_020eaa40

#define FdDwcMatch_KeyMaxEntryDat       DAT_02101750
#define FdDwcMatch_KeyNumEntryDat       DAT_02101754
#define FdDwcMatch_KeyMatchTypeDat      DAT_02101758
#define FdDwcMatch_KeyEvalScoreDat      DAT_021017c0
#define FdDwcTrans_CntDat               DAT_0211e5e4
#define FdNvram_IpcStateDat             DAT_0211e5e8
#define FdNvram_StatusBufDat            DAT_0211e620

/* Descriptor table / slot globals for FUN_020eaebc */
#define FdDesc_Def00 UNK_020ecc68
#define FdDesc_Def01 UNK_020ec890
#define FdDesc_Def02 UNK_020ec8a0
#define FdDesc_Def03 UNK_020ec8b0
#define FdDesc_Def04 UNK_020ec660
#define FdDesc_Def05 UNK_020ecac8
#define FdDesc_Def06 UNK_020ec8c8
#define FdDesc_Def07 UNK_020ec910
#define FdDesc_Def08 UNK_020ec928
#define FdDesc_Def09 UNK_020ec600
#define FdDesc_Def10 UNK_020ecb08
#define FdDesc_Def11 UNK_020ecd50
#define FdDesc_Def12 UNK_020ece40
#define FdDesc_Def13 UNK_020ec750
#define FdDesc_Def14 UNK_020ecdb0
#define FdDesc_Def15 UNK_020ec790
#define FdDesc_Def16 UNK_020eccd8
#define FdDesc_Def17 UNK_020ecc48
#define FdDesc_Def18 UNK_020ecd00
#define FdDesc_Def19 UNK_020ecd28
#define FdDesc_Def20 UNK_020ecaa8
#define FdDesc_Def21 UNK_020ecc88
#define FdDesc_Def22 UNK_020ec940
#define FdDesc_Def23 UNK_020ecb48
#define FdDesc_Def24 UNK_020ec9b8
#define FdDesc_Def25 UNK_020ec760
#define FdDesc_Def26 UNK_020ec780
#define FdDesc_Def27 UNK_020ec570
#define FdDesc_Def28 UNK_020eca18
#define FdDesc_Def29 UNK_020ec810
#define FdDesc_Def30 UNK_020ece7c
#define FdDesc_Def31 UNK_020eccb0
#define FdDesc_Def32 UNK_020ecde0
#define FdDesc_Def33 UNK_020ecd80
#define FdDesc_Def34 UNK_020ec7a0
#define FdDesc_Def35 UNK_020ec5b8
#define FdDesc_Def36 UNK_020ec9d0
#define FdDesc_Def37 UNK_020ec730
#define FdDesc_Def38 UNK_020ec5e8
#define FdDesc_Slot00 UNK_020f6f2c
#define FdDesc_Slot01 UNK_020f6f34
#define FdDesc_Slot02 UNK_020f6f3c
#define FdDesc_Slot03 UNK_020f6e34
#define FdDesc_Slot04 UNK_020f6e7c
#define FdDesc_Slot05 UNK_020f6ec4
#define FdDesc_Slot06 UNK_020f6e14
#define FdDesc_Slot07 UNK_020f6e1c
#define FdDesc_Slot08 UNK_020f6f1c
#define FdDesc_Slot09 UNK_020f6e2c
#define FdDesc_Slot10 UNK_020f6e44
#define FdDesc_Slot11 UNK_020f6e54
#define FdDesc_Slot12 UNK_020f6e8c
#define FdDesc_Slot13 UNK_020f6e9c
#define FdDesc_Slot14 UNK_020f6f24
#define FdDesc_Slot15 UNK_020f6ecc
#define FdDesc_Slot16 UNK_020f6edc
#define FdDesc_Slot17 UNK_020f6eec
#define FdDesc_Slot18 UNK_020f6f14
#define FdDesc_Slot19 UNK_020f6e4c
#define FdDesc_Slot20 UNK_020f6e74
#define FdDesc_Slot21 UNK_020f6e24
#define FdDesc_Slot22 UNK_020f6e3c
#define FdDesc_Slot23 UNK_020f6e5c
#define FdDesc_Slot24 UNK_020f6e0c
#define FdDesc_Slot25 UNK_020f6eac
#define FdDesc_Slot26 UNK_020f6ebc
#define FdDesc_Slot27 UNK_020f6f0c
#define FdDesc_Slot28 UNK_020f6ee4
#define FdDesc_Slot29 UNK_020f6ef4
#define FdDesc_Slot30 UNK_020f6e6c
#define FdDesc_Slot31 UNK_020f6e64
#define FdDesc_Slot32 UNK_020f6efc
#define FdDesc_Slot33 UNK_020f6e94
#define FdDesc_Slot34 UNK_020f6ed4
#define FdDesc_Slot35 UNK_020f6f04
#define FdDesc_Slot36 UNK_020f6ea4
#define FdDesc_Slot37 UNK_020f6eb4
#define FdDesc_Slot38 UNK_020f6e84

extern const char DAT_02101750[], DAT_02101754[], DAT_02101758[], DAT_021017c0[];
extern FdDwcTransCnt *DAT_0211e5e4;
extern FdNvramIpcState DAT_0211e5e8;
extern u8 DAT_0211e620[];
extern char UNK_020ec570[], UNK_020ec5b8[], UNK_020ec5e8[], UNK_020ec600[], UNK_020ec660[];
extern char UNK_020ec730[], UNK_020ec750[], UNK_020ec760[], UNK_020ec780[], UNK_020ec790[];
extern char UNK_020ec7a0[], UNK_020ec810[], UNK_020ec890[], UNK_020ec8a0[], UNK_020ec8b0[];
extern char UNK_020ec8c8[], UNK_020ec910[], UNK_020ec928[], UNK_020ec940[], UNK_020ec9b8[];
extern char UNK_020ec9d0[], UNK_020eca18[], UNK_020ecaa8[], UNK_020ecac8[], UNK_020ecb08[];
extern char UNK_020ecb48[], UNK_020ecc48[], UNK_020ecc68[], UNK_020ecc88[], UNK_020eccb0[];
extern char UNK_020eccd8[], UNK_020ecd00[], UNK_020ecd28[], UNK_020ecd50[], UNK_020ecd80[];
extern char UNK_020ecdb0[], UNK_020ecde0[], UNK_020ece40[], UNK_020ece7c[];
extern char UNK_020f6e0c[], UNK_020f6e14[], UNK_020f6e1c[], UNK_020f6e24[], UNK_020f6e2c[];
extern char UNK_020f6e34[], UNK_020f6e3c[], UNK_020f6e44[], UNK_020f6e4c[], UNK_020f6e54[];
extern char UNK_020f6e5c[], UNK_020f6e64[], UNK_020f6e6c[], UNK_020f6e74[], UNK_020f6e7c[];
extern char UNK_020f6e84[], UNK_020f6e8c[], UNK_020f6e94[], UNK_020f6e9c[], UNK_020f6ea4[];
extern char UNK_020f6eac[], UNK_020f6eb4[], UNK_020f6ebc[], UNK_020f6ec4[], UNK_020f6ecc[];
extern char UNK_020f6ed4[], UNK_020f6edc[], UNK_020f6ee4[], UNK_020f6eec[], UNK_020f6ef4[];
extern char UNK_020f6efc[], UNK_020f6f04[], UNK_020f6f0c[], UNK_020f6f14[], UNK_020f6f1c[];
extern char UNK_020f6f24[], UNK_020f6f2c[], UNK_020f6f34[], UNK_020f6f3c[];

extern void FUN_020004fa(u32 loops);
extern u64 FUN_0200a380(u64 a, u64 b);
extern void *FUN_02034abc(void *slot, void *def, u32 a, u32 b, s8 c, u8 d);
extern void FUN_0205fd54(u16 *table, u32 poly);
extern int FUN_02067d94(void);
extern int FUN_020688c0(int channel, u32 data, int flag);
extern void FUN_02068a60(void);
extern int FUN_02068b3c(void *date_out);
extern int FUN_02068be8(void *time_out);
extern void FUN_020d36ec(void *gt2_sock);
extern int FUN_020d81b0(void *srv, const char *key, int def_val);
extern void FUN_020d8ab0(void *sb, void *srv);
extern void *FUN_020d8b30(void *sb, int idx);
extern int FUN_020d8b3c(void *sb);
extern void FUN_020d8b48(void *sb, int ascending, const char *key, int mode);
extern int FUN_020dd6d8(void *friend_key);
extern void FUN_020e143c(int aid);
extern u32 FUN_020e14b4(void);
extern int FUN_020e14cc(u8 **list_out);
extern u32 FUN_020e1508(u32 aid);
extern void FUN_020e54f8(void);
extern u8 FUN_020e67b4(int profile_id, u32 ip, u16 port, u32 req_type, int force);
extern int FUN_020e69ec(u32 profile_id, u32 ip, u16 port);
extern void FUN_020e6b38(u32 profile_id, const u32 *data);
extern int FUN_020e6cf4(int flag, int include_current, int preferred);
extern int FUN_020e6fc4(u32 profile_id);
extern int FUN_020e7224(void);
extern int FUN_020e77b0(const u32 *ids, int count);
extern void FUN_020e7960(void);
extern int FUN_020e79fc(void);
extern void FUN_020e7a8c(int reason);
extern void FUN_020e7be8(int profile_id);
extern void FUN_020e7c40(void);
extern int FUN_020e7c68(u32 ack_mask);
extern int FUN_020e7fd0(u32 profile_id, int cmd);
extern int FUN_020e8028(u32 profile_id, int cmd, int payload);
extern u8 FUN_020e83a8(void);
extern int FUN_020e83f0(int profile_id);
extern u8 FUN_020e84e4(u32 profile_id, int flag);
extern void FUN_020e8574(void);
extern int FUN_020e88a4(void);
extern int FUN_020e8a00(int err);
extern int FUN_020e8a40(int result);
extern int FUN_020e95c0(int flag);
extern int FUN_020e969c(void);
extern FdDwcTransPeerRec *FUN_020e9bd4(u32 aid);
extern u32 FUN_020e9be4(u32 aid);
extern void FUN_020e9c0c(u32 aid, void *buf, int len, int reliable);
extern u32 FUN_020e9e80(u32 aid);
extern int FUN_020e9ffc(void *buf);
extern int FUN_020ea028(void *buf);
extern int FUN_020ea0b8(void *buf);
extern void FUN_020ea130(void *id_bytes);
extern int FUN_020ea918(void *page);
extern int FUN_020ea9cc(void *buf);
extern u32 FUN_020eaa24(void *buf, u32 page_idx);
extern u64 FUN_020eaa40(u16 key, u32 mac_lo, u8 oui_flag, u32 reserved);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ARM9_FINAL_D_H */
