/* Clean-room structs, domain constants, codegen-neutral helpers, and symbol
 * bridges for Phantasy Star Zero Batch 21B (final ARM9 sweep
 * 0x02030000..0x0206cfff, Thumb + ARM).
 */
#ifndef PSZ_ARM9_FINAL_B_H
#define PSZ_ARM9_FINAL_B_H

#define FUN_0200d16c _fb_orig_FUN_0200d16c
#define FUN_0200c938 _fb_orig_FUN_0200c938
#define FUN_02035408 _fb_orig_FUN_02035408
#define FUN_020bc508 _fb_orig_FUN_020bc508
#define FUN_02057d30 _fb_orig_FUN_02057d30
#define FUN_02057d80 _fb_orig_FUN_02057d80
#define FUN_02057ed4 _fb_orig_FUN_02057ed4
#define FUN_02059cd4 _fb_orig_FUN_02059cd4
#define FUN_02059ffc _fb_orig_FUN_02059ffc
#define FUN_0205a150 _fb_orig_FUN_0205a150
#define FUN_0205a160 _fb_orig_FUN_0205a160
#define FUN_0205aa80 _fb_orig_FUN_0205aa80
#define FUN_0205ab90 _fb_orig_FUN_0205ab90
#define FUN_0205aed0 _fb_orig_FUN_0205aed0
#define FUN_0205b0f0 _fb_orig_FUN_0205b0f0
#define FUN_0205b16c _fb_orig_FUN_0205b16c
#define FUN_0205b1c8 _fb_orig_FUN_0205b1c8
#define FUN_0205b274 _fb_orig_FUN_0205b274
#define FUN_0205b68c _fb_orig_FUN_0205b68c
#define FUN_0205b960 _fb_orig_FUN_0205b960
#define FUN_0205c7e8 _fb_orig_FUN_0205c7e8
#define FUN_0205c8cc _fb_orig_FUN_0205c8cc
#define FUN_0206132c _fb_orig_FUN_0206132c
#define FUN_020654b4 _fb_orig_FUN_020654b4
#define FUN_020654dc _fb_orig_FUN_020654dc
#define FUN_02065510 _fb_orig_FUN_02065510
#define FUN_0206557c _fb_orig_FUN_0206557c
#define FUN_0206564c _fb_orig_FUN_0206564c
#define FUN_020656b8 _fb_orig_FUN_020656b8
#define FUN_02065774 _fb_orig_FUN_02065774
#define FUN_0206740c _fb_orig_FUN_0206740c
#define FUN_020683d4 _fb_orig_FUN_020683d4
#define FUN_020683e8 _fb_orig_FUN_020683e8
#define FUN_02068444 _fb_orig_FUN_02068444
#include <psz_core.h>
#undef FUN_0200d16c
#undef FUN_0200c938
#undef FUN_02035408
#undef FUN_020bc508
#undef FUN_02057d30
#undef FUN_02057d80
#undef FUN_02057ed4
#undef FUN_02059cd4
#undef FUN_02059ffc
#undef FUN_0205a150
#undef FUN_0205a160
#undef FUN_0205aa80
#undef FUN_0205ab90
#undef FUN_0205aed0
#undef FUN_0205b0f0
#undef FUN_0205b16c
#undef FUN_0205b1c8
#undef FUN_0205b274
#undef FUN_0205b68c
#undef FUN_0205b960
#undef FUN_0205c7e8
#undef FUN_0205c8cc
#undef FUN_0206132c
#undef FUN_020654b4
#undef FUN_020654dc
#undef FUN_02065510
#undef FUN_0206557c
#undef FUN_0206564c
#undef FUN_020656b8
#undef FUN_02065774
#undef FUN_0206740c
#undef FUN_020683d4
#undef FUN_020683e8
#undef FUN_02068444

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */

typedef volatile u8  FbVu8;
typedef volatile u16 FbVu16;
typedef volatile u32 FbVu32;
typedef volatile s32 FbVs32;

enum FbBoolEnum {
    FB_BOOL_FALSE = 0,
    FB_BOOL_TRUE  = 1
};

enum FbBoolIntEnum {
    FB_IBOOL_FALSE = 0,
    FB_IBOOL_TRUE  = 1,
    FB_IBOOL_FORCE_INT = 0x10000
};

#define FB_SELECT_BOOL(cond)            ((cond) ? 1 : 0)
#define FB_ENUM_BOOL(cond)              ((cond) ? FB_BOOL_TRUE : FB_BOOL_FALSE)
#define FB_IENUM_BOOL(cond)             ((cond) ? FB_IBOOL_TRUE : FB_IBOOL_FALSE)
#define FB_IS_ZERO(v)                   ((v) == 0)
#define FB_NOT_ZERO(v)                  ((v) != 0)

#define FB_S8(v)                        ((s8)(v))
#define FB_U8(v)                        ((u8)(v))
#define FB_S16(v)                       ((s16)(v))
#define FB_U16(v)                       ((u16)(v))
#define FB_S32(v)                       ((s32)(v))
#define FB_U32(v)                       ((u32)(v))
#define FB_S64(v)                       ((s64)(v))
#define FB_U64(v)                       ((u64)(v))
#define FB_INT(v)                       ((int)(v))
#define FB_UINT(v)                      ((unsigned int)(v))
#define FB_PTR(v)                       ((void *)(v))
#define FB_CPTR(v)                      ((const void *)(v))
#define FB_CHAR_PTR(v)                  ((char *)(v))
#define FB_CCHAR_PTR(v)                 ((const char *)(v))
#define FB_U8_PTR(v)                    ((u8 *)(v))
#define FB_CU8_PTR(v)                   ((const u8 *)(v))
#define FB_S16_PTR(v)                   ((s16 *)(v))
#define FB_U16_PTR(v)                   ((u16 *)(v))
#define FB_S32_PTR(v)                   ((s32 *)(v))
#define FB_U32_PTR(v)                   ((u32 *)(v))
#define FB_INT_PTR(v)                   ((int *)(v))
#define FB_PTR_PTR(v)                   ((void **)(v))
#define FB_FN_PTR(fn)                   ((void *)(fn))
#define FB_ADD_BYTES(p, off)            ((void *)((char *)(p) + (off)))
#define FB_SUB_BYTES(a, b)              ((int)((const char *)(a) - (const char *)(b)))

#define FB_U8_AT(p, off)                (*(u8 *)((char *)(p) + (off)))
#define FB_S8_AT(p, off)                (*(s8 *)((char *)(p) + (off)))
#define FB_U16_AT(p, off)               (*(u16 *)((char *)(p) + (off)))
#define FB_S16_AT(p, off)               (*(s16 *)((char *)(p) + (off)))
#define FB_U32_AT(p, off)               (*(u32 *)((char *)(p) + (off)))
#define FB_S32_AT(p, off)               (*(s32 *)((char *)(p) + (off)))
#define FB_INT_AT(p, off)               (*(int *)((char *)(p) + (off)))
#define FB_PTR_AT(p, off)               (*(void **)((char *)(p) + (off)))

#define FB_VOL_U8(lval)                 (*(volatile u8 *)&(lval))
#define FB_VOL_U16(lval)                (*(volatile u16 *)&(lval))
#define FB_VOL_U32(lval)                (*(volatile u32 *)&(lval))
#define FB_VOL_S32(lval)                (*(volatile s32 *)&(lval))
#define FB_VOL_INT(v)                   ((volatile int)(v))
#define FB_FX_MUL_ROUND(a, b)           ((int)(((long long)(int)(a) * (int)(b) + 2048) >> 12))
#define FB_FX_MUL_ROUND_LL(a, b)        ((int)(((long long)(a) * (long long)(b) + 2048) >> 12))
#define FB_ROUND_MUL_SCALE(v, k)        ((int)(((long long)(v) * (k) + 2048) >> 12))

/* =========================================================================
 * Wave 1 (0x02030b6c .. 0x0203bcc4): Spawn, Enemy, Player Core & Status
 * ========================================================================= */

#ifdef FB_USE_INLINE_BLOCK_PRAGMAS
#pragma always_inline on
#pragma block_assign on
#endif
#ifdef FB_USE_ALWAYS_INLINE
#pragma always_inline on
#endif

/* --- FUN_02030b6c: SpawnList_CreateObjects --- */
#define SpawnList_CreateObjects         FUN_02030b6c
#define FbStageCfg_LookupZone           FUN_02032ca0
#define FbRng_Init                      FUN_020c14b8
#define FbRng_Destroy                   FUN_020c14dc
#define FbRng_NextRange                 FUN_02030d20
#define FbHeap_AllocBytes               FUN_020ba8a0
#define FbSpawnFactory_Lookup           FUN_02030acc
#define g_FbStageCfgPtr                 DAT_02108c64
#define g_FbSpawnWeights                DAT_020ec270

typedef struct FbSpawnWeights {
    u32 weights[4];
} FbSpawnWeights;

typedef struct FbSpawnSelection {
    u8 selected[3];
    u8 count;
    u32 active;
#ifdef __cplusplus
    inline int Contains(u32 idx) {
        int j;
        for (j = 0; j < count; j++) {
            if (idx == selected[j])
                return 1;
        }
        return 0;
    }
#endif
} FbSpawnSelection;

typedef struct FbSpawnEntry {
    u8 payload[20];           /* +0x00 */
    u8 factory_id;            /* +0x14 */
    u8 pad_15;                /* +0x15 */
    u8 counter_slot;          /* +0x16 */
    u8 pad_17;                /* +0x17 */
} FbSpawnEntry;               /* 0x18 (24) bytes */

typedef struct FbSpawnRecordList {
    u32 count;                /* +0x00 */
    FbSpawnEntry *entries;    /* +0x04 */
} FbSpawnRecordList;

typedef struct FbStageZoneCfg {
    u8 pad_00[20];            /* +0x00 */
    u32 seed;                 /* +0x14 */
    u8 pad_18[2];             /* +0x18 */
} FbStageZoneCfg;

typedef struct FbStageCfgHead {
    u8 pad_00[22];            /* +0x00 */
    s8 zone_index;            /* +0x16 */
    u8 pad_17;                /* +0x17 */
} FbStageCfgHead;

typedef struct FbRngState {
    u64 state[3];
} FbRngState;

extern FbStageCfgHead *DAT_02108c64;
#ifdef __cplusplus
struct FbSpawnObj {
    virtual void Reset();
    virtual void OnSpawn();
};
typedef FbSpawnObj *(*FbSpawnFactoryFn)(void *);
struct FbSpawnOutput {
    FbSpawnObj **items;
    u32 count;
};
extern const FbSpawnWeights DAT_020ec270;
extern FbStageZoneCfg *FUN_02032ca0(void *, int);
extern void *FUN_020c14b8(void *, unsigned long long);
extern void *FUN_020ba8a0(unsigned int);
extern void FUN_020c14dc(void *);
extern unsigned int FUN_02030d20(void *, unsigned int);
extern FbSpawnFactoryFn *FUN_02030acc(int);
#define FB_ALLOC_SPAWN_ITEMS(n)         ((FbSpawnObj **)FUN_020ba8a0((n) * 4))
#endif

/* --- FUN_02035598: Enemy_InitStatsAndSubObj --- */
#define Enemy_InitStatsAndSubObj        FUN_02035598
#define g_FbDifficultyState             DAT_0211a3c4
#define FbGameMode_GetState             FUN_0200d16c
#define FbEnemyScaleMgr_Get             FUN_02031a74
#define FbEnemyScaleMgr_GetMulti        FUN_020320c8
#define FbEnemy_InitVisuals             FUN_02074dbc
#define FbEnemy_InitBehavior            FUN_02036c94

typedef struct FbEnemyStatRec {
    s16 stats[12];            /* +0x00 */
    s32 exp_reward;           /* +0x18 */
} FbEnemyStatRec;

typedef struct FbGameModeState {
    u32 pad_00[3];            /* +0x00 */
    s32 is_multiplayer;       /* +0x0c */
} FbGameModeState;

extern s8 DAT_0211a3c4[];
extern FbGameModeState *FUN_0200d16c(void);
extern void *FUN_02031a74(void);
extern void FUN_02074dbc(void *);
extern void FUN_02036c94(void *);

#ifdef __cplusplus
extern unsigned short *FUN_020320c8(void *, bool);
struct FbEnemySubObj {
    virtual void v0();
    virtual void v1();
    virtual void AttachOwner(void *);
};
struct FbEnemyInfo {
    char pad_00[0x30];
    FbEnemyStatRec *stat_table;
};
struct FbEnemyObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual FbEnemySubObj *CreateSubObj();
    int pad_04[3];
    FbEnemySubObj *sub_obj;
    FbEnemyInfo *info;
    s16 stats[12];
    s32 exp_reward;
    s32 hp_copy;
    char pad_38[0x90 - 0x38];
    s32 enemy_kind;
    u32 status_flags;

    int IsBoss() { return enemy_kind == 3; }
    int IsBoosted() { return (status_flags & 0x10) != 0; }
};
#define FB_BOOL_ARG(cond)               ((cond) ? true : false)
#endif

/* --- FUN_02035960: Enemy_BuildAttackDesc --- */
#define Enemy_BuildAttackDesc           FUN_02035960
#define g_FbTechAttackTable             DAT_020ed070
#define FbEnemy_GetAttackRow            FUN_02036888
#define FbTechTable_Lookup              FUN_02084778
#define FbAttack_RandomRange            FUN_02035b60
#define FbBuffMgr_GetMultiplier         FUN_0207f8dc
#define FbTechData_Copy6                FUN_02035b9c

typedef struct FbTechMetaEntry {
    s8 tech_group;            /* +0x00 */
    s8 alt_flag;              /* +0x01 */
    s8 element_type;          /* +0x02 */
    s8 status_kind;           /* +0x03 */
} FbTechMetaEntry;

typedef struct FbAttackIndexEntry {
    u8 pad_00;                /* +0x00 */
    s8 row_id;                /* +0x01 */
    u8 pad_02[6];             /* +0x02 */
} FbAttackIndexEntry;

typedef struct FbAttackRow {
    u32 base_power;           /* +0x00 */
    u32 secondary_power;      /* +0x04 */
    u8 pad_08[2];             /* +0x08 */
    s8 attack_mode;           /* +0x0a */
    s8 element_type;          /* +0x0b */
    s8 tech_meta_idx;         /* +0x0c */
    s8 tech_level;            /* +0x0d */
    s8 status_kind;           /* +0x0e */
    s8 status_rate;           /* +0x0f */
    s8 knockback_a;           /* +0x10 */
    s8 knockback_b;           /* +0x11 */
    s8 hit_flag;              /* +0x12 */
    s8 status_level;          /* +0x13 */
} FbAttackRow;

typedef struct FbAttackInfoTable {
    u8 pad_00[0x18];          /* +0x00 */
    FbAttackIndexEntry *entries; /* +0x18 */
} FbAttackInfoTable;

typedef struct FbAttackStatBlock {
    s16 hp;                   /* +0x00 */
    s16 atp_max;              /* +0x02 */
    s16 atp_min;              /* +0x04 */
    s16 dfp;                  /* +0x06 */
    s16 mst_max;              /* +0x08 */
    s16 mst_min;              /* +0x0a */
    s16 ata;                  /* +0x0c */
    s16 evp;                  /* +0x0e */
    s16 unk_10;               /* +0x10 */
    s16 crit_rate;            /* +0x12 */
} FbAttackStatBlock;

typedef struct FbAttackDesc {
    s32 header_flag;          /* +0x00 */
    s32 attack_kind;          /* +0x04 */
    s32 element_type;         /* +0x08 */
    u8 pad_0c[0x18];          /* +0x0c */
    s32 hit_flag;             /* +0x24 */
    u8 pad_28[0x14];          /* +0x28 */
    s32 status_kind;          /* +0x3c */
    s32 status_level;         /* +0x40 */
    s32 status_rate;          /* +0x44 */
    u8 pad_48[0x38];          /* +0x48 */
    s32 knockback_a;          /* +0x80 */
    s32 knockback_b;          /* +0x84 */
    u8 pad_88[0x30];          /* +0x88 */
    u32 rolled_stat;          /* +0xb8 */
    u8 pad_bc[0x0c];          /* +0xbc */
    u32 power;                /* +0xc8 */
    s32 accuracy;             /* +0xcc */
    u8 pad_d0[0x08];          /* +0xd0 */
    u32 secondary_power;      /* +0xd8 */
    s32 crit_rate;            /* +0xdc */
    u8 pad_e0[0x08];          /* +0xe0 */
    u32 owner_id;             /* +0xe8 */
} FbAttackDesc;

extern s8 DAT_020ed070[];
extern FbAttackRow *FUN_02036888(void *, int);
extern u8 *FUN_02084778(int, int);
extern u32 FUN_02035b60(u32);
extern int FUN_0207f8dc(void *, int);
extern void *FUN_02035b9c(void *, void *);

#ifdef __cplusplus
struct FbAttackActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void OnAttackBuilt(void *, int);
    u32 pad_04[4];            /* +0x04 */
    FbAttackInfoTable *info;  /* +0x14 */
    FbAttackStatBlock stats;  /* +0x18 */
    u8 pad_2c[0x08];          /* +0x2c */
    u32 owner_id;             /* +0x34 */
    u8 pad_38[0x2c];          /* +0x38 */
    u8 buff_mgr[4];           /* +0x64 */
};
#define FB_TECH_META_AT(idx)            ((FbTechMetaEntry *)(DAT_020ed070 + 4 * (idx)))
#define FB_TECH_ALT_SLICE(rec)          ((rec) + 6)
#endif

/* --- FUN_02035d10: Enemy_DispatchDamageEvent --- */
#define Enemy_DispatchDamageEvent       FUN_02035d10
#define FbNetReq_InitSmall              FUN_0203606c
#define FbNetMsg_InitHeader             FUN_02036094
#define FbNetMsg_SetKind                FUN_020360a4
#define FbNetCtx_Init                   FUN_020360b8
#define FbNetCtx_Copy                   FUN_02036100
#define FbNetDmg_Init                   FUN_020360cc
#define FbNet_SendPacket                FUN_020bce3c
#define FbEnemy_ApplyLocalDmgMsg        FUN_02036148
#define FbEnemy_RecordDamageHit         FUN_02037610
#define FbEntity_IsLocalPlayer          FUN_0208555c
#define FbEntity_IsRemoteControlled     FUN_020781b0
#define FbMath_AbsInt                   FUN_02000ec4

typedef struct FbDamagePayload {
    s16 values[5];            /* +0x00 (values[0]=amount, values[4]=flags) */
    s8 hit_meta[5];           /* +0x0a */
    u8 attr_bytes[4];         /* +0x0f */
    s8 elem_meta[5];          /* +0x13 */
} FbDamagePayload;

typedef struct FbDamageContext {
    u32 words[3];             /* +0x00 (words[0]=attacker_id) */
} FbDamageContext;

typedef struct FbDamageSmallReq {
    u32 header;               /* +0x00 */
    u32 target_id;            /* +0x04 */
    u8 req_kind;              /* +0x08 */
    u8 ctx_tag;               /* +0x09 */
    u8 pad_0a[2];             /* +0x0a */
} FbDamageSmallReq;

typedef struct FbDamagePackedMsg {
    u32 header;               /* +0x00 */
    u32 target_id;            /* +0x04 */
    u32 packed_bits;          /* +0x08 */
    u32 ctx_words[3];         /* +0x0c */
} FbDamagePackedMsg;

typedef struct FbDamageFullMsg {
    u32 header;               /* +0x00 */
    u32 target_id;            /* +0x04 */
    FbDamagePayload payload;  /* +0x08 (24 bytes = 6 words) */
    u32 ctx_words[3];         /* +0x20 */
} FbDamageFullMsg;

#define FB_COPY_DAMAGE(dst, src) do { \
    (dst)->values[0] = (src)->values[0]; (dst)->values[1] = (src)->values[1]; \
    (dst)->values[2] = (src)->values[2]; (dst)->values[3] = (src)->values[3]; \
    (dst)->values[4] = (src)->values[4]; \
    (dst)->hit_meta[0] = (src)->hit_meta[0]; (dst)->hit_meta[1] = (src)->hit_meta[1]; \
    (dst)->hit_meta[2] = (src)->hit_meta[2]; (dst)->hit_meta[3] = (src)->hit_meta[3]; \
    (dst)->hit_meta[4] = (src)->hit_meta[4]; \
    (dst)->attr_bytes[0] = (src)->attr_bytes[0]; (dst)->attr_bytes[1] = (src)->attr_bytes[1]; \
    (dst)->attr_bytes[2] = (src)->attr_bytes[2]; (dst)->attr_bytes[3] = (src)->attr_bytes[3]; \
    (dst)->elem_meta[0] = (src)->elem_meta[0]; (dst)->elem_meta[1] = (src)->elem_meta[1]; \
    (dst)->elem_meta[2] = (src)->elem_meta[2]; (dst)->elem_meta[3] = (src)->elem_meta[3]; \
    (dst)->elem_meta[4] = (src)->elem_meta[4]; \
} while (0)

#define FB_CTX_S8_AT(ctx_ref, off)      (((s8 *)&(ctx_ref))[(off)])
#define FB_STAGE_LOCAL_ID()             (((s8 *)DAT_02108c64)[21])

extern void FUN_0203606c(void *);
extern void FUN_02036094(void *);
extern void FUN_020360a4(void *, int, int, int);
extern void FUN_020360b8(void *);
extern void FUN_02036100(void *, void *);
extern void FUN_020360cc(void *);
extern void FUN_020bce3c(void *);
extern void FUN_02036148(void *, void *);
extern void FUN_02037610(void *, unsigned int, int, int, int);
#if defined(FB_SELF_0204A9CC) || defined(FB_SELF_0204F560)
extern u8 *FUN_0208555c(u32);
#else
extern int FUN_0208555c(u32);
#endif
extern int FUN_020781b0(unsigned int);

#if defined(FB_SELF_02035D10) || defined(FB_SELF_02042A4C)
#pragma thumb off
extern int FUN_02000ec4(int);
#pragma thumb on
#else
extern int FUN_02000ec4(int);
#endif

#ifdef __cplusplus
struct FbDamageActor {
    virtual void v00(void); virtual void v01(void); virtual void v02(void); virtual void v03(void);
    virtual void v04(void); virtual void v05(void); virtual void v06(void); virtual void v07(void);
    virtual void v08(void); virtual void v09(void); virtual void v10(void); virtual void v11(void);
    virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
    virtual void v16(void); virtual void v17(void); virtual void v18(void); virtual void v19(void);
    virtual void ApplyDamage(FbDamagePayload *, FbDamageContext *);
    u32 pad_04[2];            /* +0x04 */
    u32 entity_id;            /* +0x0c */
    u32 pad_10[2];            /* +0x10 */
    s16 max_hp;               /* +0x18 */
    u8 pad_1a[0x1a];          /* +0x1a */
    u32 cur_hp;               /* +0x34 */
};
#endif

/* --- FUN_020387bc / FUN_02038b28: PlayerBase_InitA / PlayerBase_InitB --- */
#define PlayerBase_InitA                FUN_020387bc
#define PlayerBase_InitB                FUN_02038b28
#define g_FbPlayerBaseVtblMain          DAT_020f7088
#define g_FbPlayerBaseVtblSub           DAT_020f70a4
#define g_FbPlayerBaseTypeTag           DAT_020f7024
#define g_FbPlayerMgrPtr                DAT_02108c84
#define g_FbPlayerWorldPtr              DAT_02108d08
#define FbTaskBase_Init                 FUN_020b9cb0
#define FbPlayerSub_Init                FUN_02038a0c
#define FbPlayerModel_InitSlot          FUN_02038a84
#define FbPlayerModel_BindSource        FUN_020381f4
#define FbWorld_GetAppearanceEntry      FUN_0203e910
#define FbPlayerBase_SyncAppearance     FUN_020380d4
#define FbWorld_LoadModelSync           FUN_0203eb5c
#define FbWorld_LoadModelAsync          FUN_0203ec54
#define FbWorld_LookupVoiceId           FUN_0203eb3c
#define FbPlayerBase_ApplyScale         FUN_02038700

typedef struct FbAppearanceEntry {
    u16 primary_id;           /* +0x00 */
    u16 secondary_id;         /* +0x02 */
} FbAppearanceEntry;

typedef struct FbPlayerBase {
    u32 vtable_main;          /* +0x00 */
    u32 pad_04[2];            /* +0x04 */
    u32 type_tag;             /* +0x0c */
    u32 pad_10[4];            /* +0x10 */
    u32 vtable_sub;           /* +0x20 */
    u8 model_slot[0x21];      /* +0x24 */
    s8 body_class;            /* +0x45 (69) */
    u8 pad_46[0x46];          /* +0x46 */
    u32 model_obj;            /* +0x8c (140) */
    FbAppearanceEntry *appear_entry; /* +0x90 (144) */
    u16 appear_primary;       /* +0x94 (148) */
    u16 appear_secondary;     /* +0x96 (150) */
    u8 slot_index;            /* +0x98 (152) */
    u8 pad_99[3];             /* +0x99 */
    u32 pos_x;                /* +0x9c (156) */
    u32 pos_y;                /* +0xa0 (160) */
    u32 pos_z;                /* +0xa4 (164) */
    u32 prev_x;               /* +0xa8 (168) */
    u32 prev_y;               /* +0xac (172) */
    u32 prev_z;               /* +0xb0 (176) */
    u32 render_x;             /* +0xb4 (180) */
    u32 render_y;             /* +0xb8 (184) */
    u32 render_z;             /* +0xbc (188) */
    u16 rot_yaw;              /* +0xc0 (192) */
    u16 rot_move;             /* +0xc2 (194) */
    u32 anim_index;           /* +0xc4 (196) */
    u32 anim_bank;            /* +0xc8 (200) */
    u32 anim_combo_id;        /* +0xcc (204) */
    u32 anim_phase;           /* +0xd0 (208) */
    u32 scale_x;              /* +0xd4 (212) */
    u32 scale_y;              /* +0xd8 (216) */
    u32 scale_z;              /* +0xdc (220) */
    u32 shadow_obj;           /* +0xe0 (224) */
    u32 unk_e4;               /* +0xe4 (228) */
    u32 load_state;           /* +0xe8 (232) */
    u16 voice_id;             /* +0xec (236) */
    u16 pad_ee;               /* +0xee */
} FbPlayerBase;

extern int DAT_020f7088[];
extern int DAT_020f70a4[];
extern u32 DAT_020f7024;
extern void *DAT_02108c84;
extern void *DAT_02108d08;
extern void FUN_020b9cb0(void *, void *);
extern void FUN_02038a0c(void *, void *, u32);
extern void FUN_02038a84(void *);
extern void FUN_020381f4(void *, void *);
extern FbAppearanceEntry *FUN_0203e910(void *, u32);
extern void FUN_020380d4(void *);
extern void FUN_0203eb5c(void *, void *, u32, u32);
extern void FUN_0203ec54(void *, void *, u32, u32);
extern u32 FUN_0203eb3c(void *, int);
extern void FUN_02038700(void *, u32, int);

/* --- FUN_02039230: PlayerObj_Init --- */
#define PlayerObj_Init                  FUN_02039230
#define g_FbPlayerObjVtblMain           DAT_020f988c
#define g_FbPlayerObjVtblSub            DAT_020f98a8
#define g_FbPlayerObjVtblIface          DAT_020f997c
#define g_FbEntityRegistry              DAT_02108cf4
#define FbPlayerBase_Construct          FUN_020387bc
#define FbCombatIface_Init              FUN_0206e760
#define FbBuffMgr_Init                  FUN_0207f4ec
#define FbMem_ZeroBytes                 FUN_0200c938
#define FbPlayerStats_LoadVitals        FUN_0208652c
#define FbEquipKey_Copy                 FUN_02039534
#define FbEquipKey_Clear                FUN_0203955c
#define FbEntityRegistry_Register       FUN_0203526c

typedef struct FbPlayerSourceCfg {
    u8 pad_00[0x38];          /* +0x00 */
    u16 max_hp;               /* +0x38 (56) */
    u16 max_pp;               /* +0x3a (58) */
    u8 pad_3c[0x0c];          /* +0x3c */
    u8 level_val;             /* +0x48 (72) */
    u8 pad_49[3];             /* +0x49 */
} FbPlayerSourceCfg;

typedef struct FbEquipKeyHeader {
    u8 kind;                  /* +0x00 */
    u8 anim_index;            /* +0x01 */
    u8 pad_02[2];             /* +0x02 */
    u32 flags;                /* +0x04 */
} FbEquipKeyHeader;

typedef struct FbPlayerObj {
    u32 vtable_main;          /* +0x000 */
    u8 pad_004[0x1c];         /* +0x004 */
    u32 vtable_sub;           /* +0x020 */
    u8 pad_024[0xcc];         /* +0x024 */
    u32 vtable_iface;         /* +0x0f0 */
    u32 combat_flags;         /* +0x0f4 */
    u32 state_flags;          /* +0x0f8 */
    u32 entity_id;            /* +0x0fc */
    u32 move_speed;           /* +0x100 */
    u32 last_speed;           /* +0x104 */
    u32 walk_speed;           /* +0x108 */
    u32 run_accel;            /* +0x10c */
    u32 vel_x;                /* +0x110 */
    u32 vel_y;                /* +0x114 */
    u32 vel_z;                /* +0x118 */
    u32 last_vel_x;           /* +0x11c */
    u32 last_vel_y;           /* +0x120 */
    u32 last_vel_z;           /* +0x124 */
    u32 safe_pos_x;           /* +0x128 */
    u32 safe_pos_y;           /* +0x12c */
    u32 safe_pos_z;           /* +0x130 */
    u16 turn_speed;           /* +0x134 */
    u16 pad_136;              /* +0x136 */
    u16 target_yaw;           /* +0x138 */
    u16 cur_yaw;              /* +0x13a */
    u16 pitch_angle;          /* +0x13c */
    u16 roll_angle;           /* +0x13e */
    u8 action_step;           /* +0x140 */
    s8 combo_index;           /* +0x141 */
    u8 pad_142;               /* +0x142 */
    u8 chain_count;           /* +0x143 */
    s32 target_handle;        /* +0x144 */
    u8 guard_state;           /* +0x148 */
    u8 dodge_state;           /* +0x149 */
    u8 warp_flag;             /* +0x14a */
    u8 foot_state;            /* +0x14b */
    u16 base_tint_angle;      /* +0x14c */
    u16 cur_hp;               /* +0x14e */
    u16 cur_pp;               /* +0x150 */
    u16 pad_152;              /* +0x152 */
    u16 vital_dirty;          /* +0x154 */
    u16 pad_156;              /* +0x156 */
    u8 buff_mgr[0x24];        /* +0x158 */
    u8 prev_buff_state[4];    /* +0x17c */
    u8 cur_weapon_key[0x10];  /* +0x180 */
    u8 next_weapon_key[0x10]; /* +0x190 */
    u8 alt_weapon_key[0x10];  /* +0x1a0 */
    u32 weapon_model;         /* +0x1b0 */
    u32 shield_model;         /* +0x1b4 */
    u32 attached_fx[3];       /* +0x1b8 */
    u32 status_fx_a;          /* +0x1c4 */
    u32 status_fx_b;          /* +0x1c8 */
    u32 pad_1cc;              /* +0x1cc */
    u32 warp_fx_obj;          /* +0x1d0 */
    s32 palette_slots[4];     /* +0x1d4 */
    u8 palette_flags[4];      /* +0x1e4 */
    u8 palette_timers[4];     /* +0x1e8 */
    u32 char_level;           /* +0x1ec */
    u32 pb_gauge;             /* +0x1f0 */
    u16 pb_timer;             /* +0x1f4 */
    u16 pb_sub;               /* +0x1f6 */
    u32 pb_flags;             /* +0x1f8 */
    u8 hit_flash;             /* +0x1fc */
    u8 blink_flag;            /* +0x1fd */
    u8 sound_flag;            /* +0x1fe */
    s8 invuln_timer;          /* +0x1ff */
    u8 hide_countdown;        /* +0x200 */
    u8 step_counter;          /* +0x201 */
    u8 frame_age;             /* +0x202 */
    u8 anim_flag;             /* +0x203 */
    u8 idle_flag;             /* +0x204 */
    u8 pad_205;               /* +0x205 */
    u16 idle_timer;           /* +0x206 */
    u32 net_sync_active;      /* +0x208 */
    u32 net_sync_mode;        /* +0x20c */
    u32 net_sync_scale;       /* +0x210 */
    u32 net_sync_ticks;       /* +0x214 */
    u32 trail_slots[8];       /* +0x218 */
    u32 ai_state;             /* +0x238 */
    s32 ai_target_id;         /* +0x23c */
    u32 action_state;         /* +0x240 */
    u8 ext_flag_a;            /* +0x244 */
    u8 ext_flag_b;            /* +0x245 */
    u8 ext_flag_c;            /* +0x246 */
    u8 ext_flag_d;            /* +0x247 */
    s32 camera_dist_sq;       /* +0x248 */
} FbPlayerObj;

extern int DAT_020f988c[];
extern int DAT_020f98a8[];
extern int DAT_020f997c[];
extern void *DAT_02108cf4;
#ifndef FB_SELF_020387BC
extern void FUN_020387bc(void *, void *, int, int, int, int, int);
#endif
extern void FUN_0206e760(void *);
extern void FUN_0207f4ec(void *, int);
#if defined(FB_SELF_0203C3C0) || defined(FB_SELF_0203D55C)
#pragma thumb off
extern void FUN_0200c938(void *, u32);
#pragma thumb on
#else
extern void FUN_0200c938(void *, u32);
#endif
extern void FUN_0208652c(void *, int);
extern void FUN_02039534(void *, void *);
extern void FUN_0203955c(void *);
extern void FUN_0203526c(void *, int, void *);
#define FB_CLEAR_STATUS_FX_A(p)         (*(u32 *)(((u32)(p) + 0x1c4) & 0xFFFFFFFFFFFFFFFFULL) = 0)

/* --- FUN_020397d4: PlayerObj_Update --- */
#define PlayerObj_Update                FUN_020397d4
#define g_FbSinCosTable                 DAT_020ed83c
#define FbPlayer_UpdateStatusEffects    FUN_0203a258
#define FbPlayer_UpdateActions          FUN_0203a594
#define FbPlayer_IsVisible              FUN_0203aecc
#define FbWeaponModel_SetVisible        FUN_0204fbec
#define FbStage_ReadInfo                FUN_02032dfc
#define FbStageInfo_IsLobby             FUN_0206d36c
#define FbWeaponKey_IsCategory          FUN_0203a1a8
#define FbPlayer_StepMotion             FUN_0203af64
#define FbPlayer_IsRooted               FUN_0203b41c
#define FbVec3_CopyInto                 FUN_02034680
#define FbPlayer_ApplyCollision         FUN_0203b10c
#define FbPlayer_UpdateCombo            FUN_0203b06c
#define FbPlayer_EquipWeapon            FUN_0203a6f8
#define FbModel_IsAnimFinished          FUN_02042418
#define FbPlayer_GetLocalPlayer         FUN_02085640
#define FbVec2_LengthSq                 FUN_0203a1bc
#define FbSound_PlaySfxB                FUN_020c1d7c
#define FbPlayer_ResolveAnimId          FUN_0203b7e0
#define FbWeaponKey_IsEmpty             FUN_0203a1fc
#define FbPlayer_ResetIdle              FUN_020946a0
#define FbPlayer_RequestAnim            FUN_02038404
#define FbPlayer_NotifyDead             FUN_0206f93c
#define FbPlayer_IsAnimPlaying          FUN_02038774
#define FbModel_HideForWarp             FUN_020426b8
#define FbWeaponMgr_Get                 FUN_0204f3b8
#define FbWeaponMgr_Release             FUN_0204f458
#define FbPlayer_ClearSubWeapon         FUN_0203a9a4
#define FbFx_Release                    FUN_020472bc
#define FbPlayer_SpawnPosFx             FUN_0203b8a0
#define FbSound_PlaySfxA                FUN_020c193c
#define FbFx_SetCallback                FUN_0204b3ac
#define FbColMgr_Get                    FUN_0204a580
#define FbColMgr_Unregister             FUN_0204a670
#define FbPlayer_DetachModel            FUN_02038154
#define FbPlayer_ClearAttach            FUN_0203819c
#define FbWorld_UnloadSlot              FUN_0203eee4
#define FbWarpFx_Create                 FUN_020b0990
#define FbWorld_IsSlotReady             FUN_0203ef54
#define FbPlayer_IsLoading              FUN_020387ac
#define FbPlayer_EquipShield            FUN_0203a850
#define FbModel_ShowAfterWarp           FUN_0204267c
#define FbWarpFx_IsComplete             FUN_020b0ed0
#define FbWarpFx_Destroy                FUN_020b0a44
#define FbPlayer_ReloadModel            FUN_02038320
#define FbPlayer_IsLocalEntity          FUN_02085880
#define FbCamera_UpdateFocus            FUN_020a4304
#define FbWeaponModel_Update            FUN_0204faf8
#define FbField_QueryTile               FUN_02034b8c
#define FbPlayer_UpdateBase             FUN_02038e40
#define FbPlayer_FinishNetSync          FUN_0203c17c

typedef struct FbVec3U32 {
    u32 x;
    u32 y;
    u32 z;
} FbVec3U32;

typedef struct FbWeaponKey4 {
    u8 bytes[4];
} FbWeaponKey4;

typedef struct FbModelObj {
    u8 pad_00[0x18];          /* +0x00 */
    u32 vis_flags;            /* +0x18 */
    u8 pad_1c[0xd0];          /* +0x1c */
    s32 model_state;          /* +0xec (236) */
    u8 pad_f0[0x0c];          /* +0xf0 */
    s32 render_ready;         /* +0xfc (252) */
} FbModelObj;

typedef struct FbShadowObj {
    u8 pad_00[0xe4];          /* +0x00 */
    u32 flags;                /* +0xe4 (228) */
} FbShadowObj;

typedef struct FbFieldTile {
    u32 flags;                /* +0x00 */
} FbFieldTile;

typedef struct FbPlayerFull {
    u8 pad_000[0x45];         /* +0x000 */
    s8 body_class;            /* +0x045 (69) */
    u8 pad_046[0x46];         /* +0x046 */
    FbModelObj *model;        /* +0x08c (140) */
    u8 pad_090[0x08];         /* +0x090 */
    u8 slot_index;            /* +0x098 (152) */
    u8 pad_099[3];            /* +0x099 */
    FbVec3U32 pos;            /* +0x09c (156) */
    FbVec3U32 prev_pos;       /* +0x0a8 (168) */
    FbVec3U32 render_pos;     /* +0x0b4 (180) */
    u16 rot_yaw;              /* +0x0c0 (192) */
    u16 rot_move;             /* +0x0c2 (194) */
    u8 pad_0c4[0x08];         /* +0x0c4 */
    s32 anim_combo_id;        /* +0x0cc (204) */
    s32 anim_phase;           /* +0x0d0 (208) */
    s32 scale_x;              /* +0x0d4 (212) */
    s32 scale_y;              /* +0x0d8 (216) */
    s32 scale_z;              /* +0x0dc (220) */
    FbShadowObj *shadow;      /* +0x0e0 (224) */
    u32 pad_0e4;              /* +0x0e4 */
    s32 load_state;           /* +0x0e8 (232) */
    u8 pad_0ec[0x0c];         /* +0x0ec */
    u32 state_flags;          /* +0x0f8 (248) */
    void *entity_id_ptr;      /* +0x0fc (252) */
    u32 move_speed;           /* +0x100 (256) */
    u32 last_speed;           /* +0x104 (260) */
    u8 pad_108[0x08];         /* +0x108 */
    FbVec3U32 velocity;       /* +0x110 (272) */
    FbVec3U32 last_velocity;  /* +0x11c (284) */
    FbVec3U32 safe_pos;       /* +0x128 (296) */
    u8 pad_134[0x16];         /* +0x134 */
    s8 warp_flag;             /* +0x14a (330) */
    u8 pad_14b[3];            /* +0x14b */
    u16 cur_hp;               /* +0x14e (334) */
    u8 pad_150[0x30];         /* +0x150 */
    u8 cur_weapon_key[0x10];  /* +0x180 (384) */
    u8 next_weapon_key[0x10]; /* +0x190 (400) */
    u8 alt_weapon_key[0x10];  /* +0x1a0 (416) */
    void *weapon_model;       /* +0x1b0 (432) */
    void *shield_model;       /* +0x1b4 (436) */
    void *attached_fx[3];     /* +0x1b8 (440) */
    void *status_fx_a;        /* +0x1c4 (452) */
    void *status_fx_b;        /* +0x1c8 (456) */
    u32 pad_1cc;              /* +0x1cc */
    void *warp_fx_obj;        /* +0x1d0 (464) */
    s32 palette_slots[4];     /* +0x1d4 (468) */
    u8 palette_flags[4];      /* +0x1e4 (484) */
    u8 pad_1e8[0x18];         /* +0x1e8 */
    s8 hide_countdown;        /* +0x200 (512) */
    u8 pad_201;               /* +0x201 */
    u8 frame_age;             /* +0x202 (514) */
    u8 pad_203[5];            /* +0x203 */
    s32 net_sync_active;      /* +0x208 (520) */
    s32 net_sync_mode;        /* +0x20c (524) */
    u32 pad_210;              /* +0x210 */
    u32 net_sync_ticks;       /* +0x214 (532) */
    u8 pad_218[0x28];         /* +0x218 */
    s32 action_state;         /* +0x240 (576) */
    u32 pad_244;              /* +0x244 */
    s32 camera_dist_sq;       /* +0x248 (584) */
} FbPlayerFull;

extern s16 DAT_020ed83c[];
#ifndef FB_SELF_0203A258
extern void FUN_0203a258(void *);
#endif
extern void FUN_0203a594(void *);
extern void FUN_0203af64(void *);
extern void FUN_0203b10c(void *);
extern void FUN_0203b06c(void *);
extern void FUN_020946a0(void *);
extern void FUN_020426b8(void *);
extern void FUN_02038154(void *);
extern void FUN_0203819c(void *);
extern void FUN_0204267c(void *);
extern void FUN_0204faf8(void *);
extern void FUN_02038e40(void *);
extern void FUN_0203c17c(void *);
extern void FUN_020b0a44(void *);
extern void FUN_020472bc(void *);
extern int FUN_0203aecc(void *);
extern int FUN_0203b41c(void *);
extern int FUN_0203b7e0(void *);
extern int FUN_02038774(void *);
extern int FUN_020387ac(void *);
extern int FUN_0203a1fc(void *);
extern int FUN_020b0ed0(void *);
extern int FUN_02085880(void *);
extern int FUN_020a4304(void *);
extern int FUN_0206d36c(void *, int);
extern int FUN_0203a1a8(void *, int);
extern int FUN_02042418(void *, int);
extern int FUN_02038404(void *, int);
extern int FUN_0203ef54(void *, int);
extern u32 FUN_0203a1bc(int *);
extern void *FUN_02085640(void);
extern void *FUN_0204f3b8(void);
extern void *FUN_0204a580(void);
extern void *FUN_02034b8c(void *, int);
extern void *FUN_020b0990(void *, int, int, int, void *, u16);
extern void FUN_0204fbec(void *, int);
extern void FUN_02032dfc(void *, void *);
extern void FUN_0203a6f8(void *, void *);
extern void FUN_0204f458(void *, void *);
extern void FUN_0203a9a4(void *, int);
extern void FUN_0204a670(void *, void *);
extern void FUN_0203eee4(void *, int);
extern void FUN_02038320(void *, int);
#ifdef FB_SELF_0203CC8C
extern void FUN_02034680(FbVec3U32 *, const FbVec3U32 &);
extern FbVec3U32 FUN_02035408(u32, u32, u32);
#else
extern void *FUN_02034680(void *, void *);
extern void FUN_02035408(void *, u32, u32, u32);
#endif
extern void FUN_0206f93c(void *, int, int);
extern void FUN_0203a850(void *, void *, int);
extern void FUN_0203b8a0(void *, int, void *, int);
extern void FUN_0204b3ac(void *, int, int, int);
extern void FUN_020c193c(int, int, int, int, int);
extern void FUN_020c1d7c(int, int, int, int, int);

#ifdef __cplusplus
static inline int fb_player_has_flag(FbPlayerFull *player, u32 mask) {
    if (player->state_flags & mask) return 1;
    return 0;
}
static inline int fb_model_is_state(FbModelObj *model, int st) {
    if (model->model_state == st) return 1;
    return 0;
}
static inline int fb_tile_has_flag(FbFieldTile *tile, u32 mask) {
    if (tile->flags & mask) return 1;
    return 0;
}
#define FB_VEC3_COPY_LOCAL(p)           (*(FbVec3U32 *)((char *)(p) + 156))
#define FB_WEAPON_KEY4_LOAD(p)          (*(FbWeaponKey4 *)((p)->cur_weapon_key))
#define FB_AS_TILE(p)                   ((FbFieldTile *)(p))
#define FB_SET_POS_VEC(dst, x, y, z)    FUN_02035408((VecFx32 *)(dst), (fx32)(x), (fx32)(y), (fx32)(z))
#define FB_VEC3_COPY_RAW(dst, src)      FUN_020345f0((VecFx32 *)(dst), (const VecFx32 *)(src))
#endif

/* --- FUN_0203a258: PlayerObj_UpdateStatusEffects --- */
#define PlayerObj_UpdateStatusEffects   FUN_0203a258
#define g_FbStatusFlagBits              DAT_020ed154
#define g_FbNetSessionPtr               DAT_0211a51c
#define g_FbStatusFxCallback            FUN_0203bc80
#define g_FbStatusFxIds                 DAT_020ed16c
#define g_FbStatusTintAngles            DAT_020ed148
#define FbBuffMgr_Tick                  FUN_0207f690
#define FbBuffMgr_GetLevel              FUN_0207f79c
#define FbNetSession_IsActive           FUN_02084bf8
#define FbPlayer_ClearStatusFx          FUN_0203b92c
#define FbPlayer_SpawnStatusFx          FUN_0203b8ec
#define FbWorld_HasStatusFx             FUN_0203eb14
#define FbModel_GetNodeTransform        FUN_0204260c
#define FbModel_SetScale                FUN_020424fc
#define FbPlayer_SetTintAngle           FUN_0203ad60

typedef struct FbTransform43 {
    u32 w[12];
} FbTransform43;

typedef struct FbMat33U32 {
    u32 w[9];
} FbMat33U32;

typedef struct FbStatusFxObj {
    u8 pad_00[0x48];          /* +0x00 */
    u32 lifetime_fx;          /* +0x48 */
    u8 pad_4c[0x10];          /* +0x4c */
    FbVec3U32 pos;            /* +0x5c */
} FbStatusFxObj;

extern const int DAT_020ed154[];
extern u8 DAT_0211a51c[];
extern void FUN_0203bc80(void);
extern const u32 DAT_020ed16c[];
extern const u16 DAT_020ed148[];
extern void FUN_0207f690(void *);
extern int FUN_0207f79c(void *, int);
extern int FUN_02084bf8(void *);
extern void FUN_0203b92c(void *);
extern FbStatusFxObj *FUN_0203b8ec(void *, u32, int);
extern int FUN_0203eb14(u32);
extern int FUN_0204260c(void *, u32, void *, void *);
extern void FUN_020424fc(void *, int, u32);
extern void FUN_0203ad60(void *, u32);

#ifdef __cplusplus
struct FbStatusPlayer {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual int GetMode(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void OnPoisonStatus(); virtual void v51(); virtual int GetActiveStatus();

    inline int IsMode(int m) {
        if (GetMode() == m) return 1;
        return 0;
    }
    inline int HasFlagBit(int bit) {
        if (*(u32 *)((char *)this + 0xf8) & ((u32)(volatile u32)1 << bit)) return 1;
        return 0;
    }
};
static inline int fb_model_is_visible(FbModelObj *m) {
    if (m->vis_flags & 1) return 1;
    return 0;
}
#define FB_STATUS_MODEL(s)              (*(FbModelObj **)((char *)(s) + 0x8c))
#define FB_STATUS_SLOT(s)               (*(u8 *)((char *)(s) + 0x98))
#define FB_STATUS_SCALE_X(s)            (*(u32 *)((char *)(s) + 0xd4))
#define FB_STATUS_SCALE_X_S32(s)        (*(s32 *)((char *)(s) + 0xd4))
#define FB_STATUS_SCALE_Y(s)            (*(u32 *)((char *)(s) + 0xd8))
#define FB_STATUS_SCALE_Y_S32(s)        (*(s32 *)((char *)(s) + 0xd8))
#define FB_STATUS_FLAGS(s)              (*(u32 *)((char *)(s) + 0xf8))
#define FB_STATUS_FLAGS_VOL(s)          (*(volatile u32 *)((char *)(s) + 0xf8))
#define FB_STATUS_ENTITY_ID(s)          (*(u32 *)((char *)(s) + 0xfc))
#define FB_STATUS_BASE_TINT(s)          (*(u16 *)((char *)(s) + 0x14c))
#define FB_STATUS_BUFF_MGR(s)           ((char *)(s) + 0x158)
#define FB_STATUS_PREV_A_S8(s)          (*(s8 *)((char *)(s) + 0x17c))
#define FB_STATUS_PREV_B_S8(s)          (*(s8 *)((char *)(s) + 0x17d))
#define FB_STATUS_PREV_A_U8(s)          (*(u8 *)((char *)(s) + 0x17c))
#define FB_STATUS_PREV_B_U8(s)          (*(u8 *)((char *)(s) + 0x17d))
#define FB_STATUS_FX_A(s)               (*(FbStatusFxObj **)((char *)(s) + 0x1c4))
#define FB_STATUS_FX_B(s)               (*(FbStatusFxObj **)((char *)(s) + 0x1c8))
#define FB_STATUS_BIT_VOL(idx)          (*(const volatile int *)&DAT_020ed154[(idx)])
#define FB_STATUS_BIT_ARR_VOL(idx)      (((const int *volatile)DAT_020ed154)[(idx)])
#define FB_STATUS_FX_ID_VOL(idx)        (*(const volatile u32 *)&DAT_020ed16c[(idx)])
#define FB_IS_LOCAL_U32(id)             FUN_02085880((void *)(id))
#define FB_FX_SET_CB_VOID(fx, cb, ctx, arg) FUN_0204b3ac((fx), (int)(cb), (int)(ctx), (arg))
#endif

/* --- FUN_0203bcc4: PlayerObj_TryGuardHit --- */
#define PlayerObj_TryGuardHit           FUN_0203bcc4
#define g_FbEntityRegistryData          data_02108cf4
#define g_FbGuardCosTable               data_020ee83c
#define g_FbSinCosTableData             data_020ed83c
#define FbWeaponKey_HasSubType          FUN_0203a820
#define FbEntity_IsValidAttacker        FUN_02078198
#define FbPlayer_CanConsumePp           FUN_0203b694
#define FbPlayer_ConsumePp              FUN_020700d4
#define FbEntityRegistry_Find           FUN_020352a4
#define FbEntity_GetActorBody           FUN_020352c0
#define FbMath_InvSqrtFx                FUN_020bc638

typedef struct FbGuardEquipValue {
    u8 bytes[16];
} FbGuardEquipValue;

typedef struct FbGuardTargetPos {
    s32 x;                    /* +0x00 */
    s32 y;                    /* +0x04 */
    s32 z;                    /* +0x08 */
} FbGuardTargetPos;

typedef struct FbGuardTarget {
    u8 pad_00[0x38];          /* +0x00 */
    FbGuardTargetPos pos;     /* +0x38 (56) */
} FbGuardTarget;

extern void *data_02108cf4;
extern s16 data_020ee83c[];
extern s16 data_020ed83c[];
extern int FUN_0203a820(void *, int);
extern int FUN_02078198(int);
extern int FUN_0203b694(void *);
extern int FUN_020700d4(void *, int);
extern void *FUN_020352a4(void *, int);
#ifdef FB_SELF_020514DC
extern void *FUN_020352c0(void *);
#else
extern FbGuardTarget *FUN_020352c0(void *);
#endif
extern void FUN_020bc638(u32 *, u32 *);

#ifdef __cplusplus
struct FbGuardSub {
    virtual void v0(); virtual void v1();
    virtual void GetEquippedWeapon(FbGuardEquipValue *);
};
struct FbGuardPlayer {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48();
    virtual int IsGuarding();
};
#define FB_GUARD_SUB(p)                 ((FbGuardSub *)((char *)(p) + 32))
#define FB_GUARD_SELF(p)                ((FbGuardPlayer *)(p))
#define FB_GUARD_KEY_FROM(val)          (*(FbWeaponKey4 *)&(val))
#define FB_GUARD_CUR_PP(p)              (*(u16 *)((char *)(p) + 336))
#define FB_GUARD_YAW(p)                 (*(u16 *)((char *)(p) + 192))
#define FB_GUARD_POS_X(p)               (*(s32 *)((char *)(p) + 156))
#define FB_GUARD_POS_Z(p)               (*(s32 *)((char *)(p) + 164))
#endif

/* =========================================================================
 * Wave 2 (0x0203c3c0 .. 0x02042a4c): LocalPlayer, Camera, HUD, Anim, Combat
 * ========================================================================= */

#ifdef FB_SELF_02042A4C
#pragma always_inline on
#pragma opt_propagation off
#endif

/* --- FUN_0203c3c0: LocalPlayer_Init --- */
#define LocalPlayer_Init                FUN_0203c3c0
#define g_FbLocalPlrVtblMain            DAT_020f70d0
#define g_FbLocalPlrVtblSub             DAT_020f70ec
#define g_FbLocalPlrVtblIface           DAT_020f71c0
#define g_FbLocalPlrVtblCtrl            DAT_020f71e4
#define g_FbLocalPlrFlag                DAT_0211a1f4
#define FbPlayerObj_Construct           FUN_02039230
#define FbInputCtrl_Init                FUN_0208dea8
#define FbFxDesc_Init                   FUN_0203666c
#define FbLocalPlr_InitPalette          FUN_020ab6a4
#define FbLocalPlr_NotifyCreated        FUN_0206e7a0
#define FbLocalPlr_BindWorldSrc         FUN_0203c5e8

extern char DAT_020f70d0[], DAT_020f70ec[], DAT_020f71c0[], DAT_020f71e4[];
extern u32 DAT_0211a1f4;
#ifndef FB_SELF_02039230
extern void FUN_02039230(void *, int, int, void *, int);
#endif
extern void FUN_0208dea8(void *);
extern void FUN_0203666c(void *);
extern void FUN_020ab6a4(void *);
extern void FUN_0206e7a0(int);
extern void FUN_0203c5e8(void *, void *);

typedef struct FbWorldHolder {
    u8 pad_000[0x4c0];        /* +0x000 */
    void *source_data;        /* +0x4c0 */
} FbWorldHolder;

#define FB_LP_U32(p, off)               (*(u32 *)((char *)(p) + (off)))
#define FB_LP_U16(p, off)               (*(u16 *)((char *)(p) + (off)))
#define FB_LP_U8(p, off)                (*(u8 *)((char *)(p) + (off)))
#define FB_LP_PTR(p, off)               (*(void **)((char *)(p) + (off)))
#define FB_LP_ARRAY4_U32(p, k)          (*(u32 *)(((char *)(p) + 4 * (k)) + 0x298))
#define FB_LP_GRID_U32(p, i, j)         (*(u32 *)((((char *)(p) + 12 * (i)) + 4 * (j)) + 0xad8))
#define FB_LP_GRID_U16(p, i, j)         (*(u16 *)((((char *)(p) + 6 * (i)) + 2 * (j)) + 0x270))
#define FB_LP_INV_SLOT(p, i)            ((char *)(p) + 0x2b8 + 16 * (i))
#define FB_LP_WORLD_SRC(w)              (((FbWorldHolder *)(w))->source_data)

/* --- FUN_0203caa8: LocalPlayer_UpdateRegenAndAlerts --- */
#define LocalPlayer_UpdateRegenAndAlerts FUN_0203caa8
#define FbPlayer_IsInCombat             FUN_0203ae60
#define FbEquip_GetRegenBonus           FUN_020b7358
#define FbPlayer_IsInLobby              FUN_0203b6c4
#define FbPlayer_RecoverHp              FUN_0203c34c
#define FbPlayer_RecoverPp              FUN_0203c38c
#define FbPlayer_TriggerAction          FUN_0203d200
#define FbStatusIcon_SetVisible         FUN_02049138

extern int FUN_0203ae60(void *);
extern int FUN_020b7358(void *, int);
extern int FUN_0203b6c4(void *);
extern int FUN_0203c34c(void *, int);
extern int FUN_0203c38c(void *, int);
extern void FUN_0203d200(void *, int);
extern void FUN_02049138(void *, int);

#ifdef __cplusplus
struct FbRegenPlayer {
    virtual int v0();  virtual int v1();  virtual int v2();  virtual int v3();
    virtual int v4();  virtual int v5();  virtual int v6();  virtual int v7();
    virtual int v8();  virtual int v9();  virtual int v10(); virtual int v11();
    virtual int v12(); virtual int v13(); virtual int v14(); virtual int v15();
    virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19();
    virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23();
    virtual int v24(); virtual int v25(); virtual int v26(); virtual int v27();
    virtual int v28(); virtual int v29(); virtual int v30(); virtual int v31();
    virtual int v32(); virtual int v33(); virtual int v34(); virtual int v35();
    virtual int v36(); virtual int v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43();
    virtual int v44(); virtual int v45(); virtual int v46();
    virtual int CanAutoRevive();
};
static inline int fb_not_gt60(u8 v) {
    return !(v > 60);
}
#define FB_LOW_HP_ALERT(cur_hp, max_hp) ((double)(cur_hp) <= 0.1 * (double)(max_hp))
#define FB_REGEN_ROUND_MUL(max_val, rate) ((int)(((long long)(max_val) * (rate) + 2048) >> 12))
#define FB_REGEN_SELF(p)                ((FbRegenPlayer *)(p))
#define FB_REGEN_RACE(p)                (*(s8 *)((char *)(p) + 68))
#define FB_REGEN_MAX_HP(p)              (*(u16 *)((char *)(p) + 92))
#define FB_REGEN_MAX_PP(p)              (*(u16 *)((char *)(p) + 94))
#define FB_REGEN_TICK(p)                (*(u16 *)((char *)(p) + 308))
#define FB_REGEN_IDLE_TICK(p)           (*(u16 *)((char *)(p) + 310))
#define FB_REGEN_DEAD_TIMER(p)          (*(u8 *)((char *)(p) + 331))
#define FB_REGEN_CUR_HP(p)              (*(u16 *)((char *)(p) + 334))
#define FB_REGEN_ACTION(p)              (*(u32 *)((char *)(p) + 576))
#define FB_REGEN_BEEP_TIMER(p)          (*(u8 *)((char *)(p) + 659))
#define FB_REGEN_ICON_PTR(p)            (*(void **)((char *)(p) + 660))
#endif

/* --- FUN_0203cc8c: LocalPlayer_UpdateCameraTarget --- */
#define LocalPlayer_UpdateCameraTarget  FUN_0203cc8c
#define FbModel_HasRootMotion           FUN_0204243c
#define FbPlayer_CanSnapCamera          FUN_0203d2a4
#define FbInput_IsPressed               FUN_020bbfa8
#define FbPlayer_FindLockTarget         FUN_0203d364
#define FbPlayer_ShouldLockCamMode      FUN_0203ab7c
#define FbPlayer_GetAnimPart            FUN_020384a4
#define FbPlayer_FacePosition           FUN_02070810

extern int FUN_0204243c(void *, int);
extern int FUN_0203d2a4(void *);
extern int FUN_020bbfa8(u32);
extern int FUN_0203d364(void *, FbVec3U32 *);
extern int FUN_0203ab7c(void *);
extern char *FUN_020384a4(void *, u32);
#ifdef FB_SELF_0203CC8C
extern void FUN_02070810(void *, const FbVec3U32 &);
#else
extern void FUN_02070810(void *, const void *);
#endif

#ifdef __cplusplus
struct FbCameraObj {
    virtual void v00(void);
    virtual void v01(void);
    virtual void v02(void);
    virtual void v03(void);
    virtual void v04(void);
    virtual void v05(void);
    virtual void SnapYaw(u32);
    virtual void SetAimYaw(u32);
    virtual void v08(void);
    virtual void SetTargetPos(u32, u32, u32);
    virtual FbVec3U32 GetTargetPos(void);
    virtual void SetFollowYaw(u32);
    virtual void v12(void);
    virtual void v13(void);
    virtual void EnableLockMode(void);
    virtual void DisableLockMode(void);
};
struct FbCamPlayer {
    virtual void v00(void); virtual void v01(void); virtual void v02(void); virtual void v03(void);
    virtual void v04(void); virtual void v05(void); virtual void v06(void); virtual void v07(void);
    virtual void v08(void); virtual void v09(void); virtual void v10(void); virtual void v11(void);
    virtual void v12(void); virtual void v13(void); virtual void v14(void); virtual void v15(void);
    virtual void v16(void); virtual void v17(void); virtual void v18(void); virtual void v19(void);
    virtual void v20(void); virtual void v21(void); virtual void v22(void); virtual void v23(void);
    virtual void v24(void); virtual void v25(void); virtual void v26(void); virtual void v27(void);
    virtual void v28(void); virtual void v29(void); virtual void v30(void); virtual void v31(void);
    virtual void v32(void); virtual void v33(void); virtual void v34(void); virtual void v35(void);
    virtual void v36(void); virtual void v37(void); virtual void v38(void); virtual void v39(void);
    virtual void v40(void); virtual void v41(void); virtual void v42(void); virtual void v43(void);
    virtual void v44(void); virtual void v45(void); virtual void v46(void); virtual void v47(void);
    virtual void v48(void);
    virtual int IsAiming(void);
};
#define FB_CAM_ACTIVE(mgr)              (*(FbCameraObj **)((char *)(mgr) + 64 + 4 * (*(u32 *)((char *)(mgr) + 100))))
#define FB_CAM_FLAGS(cam)               (*(u32 *)((char *)(cam) + 120))
#define FB_CAM_WARP_STATE(p)            (*(u32 *)((char *)(p) + 112))
#define FB_CAM_WARP_POS(p)              (*(FbVec3U32 *)((char *)(p) + 76))
#define FB_CAM_PART_FLAG_A(p)           (*(u32 *)((char *)(p) + 32))
#define FB_CAM_PART_FLAG_B(p)           (*(u32 *)((char *)(p) + 40))
#define FB_MAKE_VEC3_RET(x, y, z)       FUN_02035408((x), (y), (z))
#endif

/* --- FUN_0203d55c: LocalPlayer_UpdateHudAndChat --- */
#define LocalPlayer_UpdateHudAndChat    FUN_0203d55c
#define FbBuffMgr_GetPrimaryStatus      FUN_0207f770
#define FbHudMgr_Get                    FUN_02077930
#define FbRadarMgr_Get                  FUN_02129ed4
#define FbHudMgr_UpdatePlayerStatus     FUN_0207797c
#define FbRadarMgr_SetPlayerMarker      FUN_0212a010
#define FbUiMgr_GetPanel                FUN_020ac3b4
#define FbTargetMgr_Lookup              FUN_02033620
#define FbWeaponMgr_IsBusy              FUN_0204f464
#define FbCutscene_IsPlaying            FUN_020b491c
#define FbChat_IsOpen                   FUN_020a4354
#define FbHudMgr_HideActionPrompt       FUN_02077bcc
#define FbHudMgr_ShowActionPrompt       FUN_02077bec
#define FbInputCtrl_SendEvent           FUN_0208d7e4

typedef struct FbHudStatusPacket {
    u8 portrait_kind;         /* +0x00 */
    u8 charge_percent;        /* +0x01 */
    u16 pad_02;               /* +0x02 */
    s32 max_hp;               /* +0x04 */
    s32 cur_hp;               /* +0x08 */
    s32 max_pp;               /* +0x0c */
    s32 cur_pp;               /* +0x10 */
    s32 slot_index;           /* +0x14 */
    s32 status_icon;          /* +0x18 */
    s32 buff_levels[2];       /* +0x1c */
} FbHudStatusPacket;

extern int FUN_0207f770(void *);
extern void *FUN_02077930(void);
extern void *FUN_02129ed4(void);
extern void FUN_0207797c(void *, FbHudStatusPacket *);
extern void FUN_0212a010(void *, int, int, u32, int);
extern char *FUN_020ac3b4(void *, int);
extern char *FUN_02033620(int);
extern int FUN_0204f464(void *);
extern int FUN_020b491c(void);
extern int FUN_020a4354(void);
extern void FUN_02077bcc(void *);
extern void FUN_02077bec(void *);
extern void FUN_0208d7e4(void *, int, int, int, int);

#ifdef __cplusplus
struct FbHudPlayer {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();  virtual void v4();
    virtual void v5();  virtual void v6();  virtual void v7();  virtual void v8();  virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void OnChatOpenReset(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void OnChatOpenStop();
};
static inline int fb_hud_has_flag(FbHudPlayer *self, u32 bit) {
    if (*(int *)((char *)self + 0xf8) & bit) return 1;
    return 0;
}
#define FB_HUD_I32(p, off)              (*(int *)((char *)(p) + (off)))
#define FB_HUD_U16(p, off)              (*(u16 *)((char *)(p) + (off)))
#define FB_HUD_S16(p, off)              (*(s16 *)((char *)(p) + (off)))
#define FB_HUD_U8(p, off)               (*(u8 *)((char *)(p) + (off)))
#define FB_HUD_S8(p, off)               (*(s8 *)((char *)(p) + (off)))
#define FB_HUD_VOL_SLOT(v)              ((int)(volatile int)(v))
#endif

/* --- FUN_0203dbcc: LocalPlayer_OnSpawnReady --- */
#define LocalPlayer_OnSpawnReady        FUN_0203dbcc
#define g_FbShadowMgrPtr                DAT_0210e234
#define g_FbDeadCamParam                DAT_020ed3bc
#define FbPlayer_ApplyParts             FUN_0203acc0
#define FbInputCtrl_BindPos             FUN_0208d638
#define FbPlayer_InitCombatState        FUN_0203ae04
#define FbPlayer_InitActionBar          FUN_020aad48
#define FbPlayer_InitTechLinks          FUN_020ab5d8
#define FbPlayer_ApplyVisualScale       FUN_020391f8
#define FbStatusIcon_Create             FUN_02048f5c
#define FbEffect_Spawn                  FUN_02046d94
#define FbCamMgr_SetPreset              FUN_02034534
#define FbBgmMgr_Get                    FUN_02072af0
#define FbBgmMgr_SwitchTrack            FUN_02072c20
#define FbPlayer_SyncLobbyEquip         FUN_0203bc28
#define FbPlayer_InitLobbyPos           FUN_0203e43c
#define FbCamMgr_SetDeadCam             FUN_02034528

#ifdef FB_SELF_0204A9CC
typedef struct FbHitMgr {
    u8 pad_00[0x10];
    u32 cur_ids[10];          /* +0x10 */
    u32 prev_ids[10];         /* +0x38 */
} FbHitMgr;
typedef struct FbHitGlobalState {
    FbHitMgr *ptr;
    s32 boost_val;
} FbHitGlobalState;
extern FbHitGlobalState DAT_0210e234;
#else
extern void *DAT_0210e234;
#endif
extern char DAT_020ed3bc[];
extern void FUN_0203acc0(void *);
extern void FUN_0208d638(void *, int, void *, u32, u32);
extern void FUN_0203ae04(void *);
extern void FUN_020aad48(void *);
extern void FUN_020ab5d8(void *);
extern void FUN_020391f8(void *, u32, int);
extern void *FUN_02048f5c(void *);
#ifndef FB_SELF_02046D94
extern void *FUN_02046d94(void *, int, int);
#endif
extern void FUN_02034534(void *, int, int);
extern void *FUN_02072af0(void);
extern int FUN_02072c20(void *, int, int);
extern void FUN_0203bc28(void *);
extern void FUN_0203e43c(void *);
extern void FUN_02034528(void *, int, void *, int);

#ifdef __cplusplus
typedef struct FbVec3Union {
    union {
        struct { u32 x, y, z; };
        u32 w[3];
    };
} FbVec3Union;
#define FB_FX_VEC3_AT(arr, word_idx)    (*(FbVec3Union *)((arr) + (word_idx)))
#define FB_VOL_FLAGS_AT(p, off)         (*(volatile u32 *)((char *)(p) + (off)))
#endif

/* --- FUN_0203fb70: EnemyAssetPack_LoadResources --- */
#define EnemyAssetPack_LoadResources    FUN_0203fb70
#define FbArchive_GetEntryByIdx         FUN_020bc508
#define FbAssetHeader_Parse             FUN_020ba440
#define FbResMgr_LoadModel              FUN_02037adc
#define FbResMgr_LoadTexture            FUN_02037bd0
#define FbResMgr_LoadAnim               FUN_02037c88
#define FbResMgr_BindTexture            FUN_02033f30
#define FbArray_NewWithCtor             FUN_0200c2dc
#define FbSubModel_Load                 FUN_02045e90
#define FbTexDesc_Init                  FUN_0203fd88
#define FbTexDesc_LoadById              FUN_020456bc
#define FbSubModel_Ctor                 FUN_0203fda4

extern u32 FUN_020bc508(void *, int);
extern char *FUN_020ba440(u32);
extern u32 FUN_02037adc(void *, u32, int);
extern u32 FUN_02037bd0(void *, u32);
extern u32 FUN_02037c88(void *, u32, int, int);
extern void FUN_02033f30(void *, u32, u32);
#if defined(FB_SELF_0203FB70) || defined(FB_SELF_02043A90)
#pragma thumb off
extern void *FUN_0200c2dc(u32, u32, u32, void (*)(void *), u32);
#pragma thumb reset
#else
extern void *FUN_0200c2dc(u32, u32, u32, void (*)(void *), u32);
#endif
extern void FUN_02045e90(void *, u32 *, int);
extern void FUN_0203fd88(void *);
extern void FUN_020456bc(void *, int);
extern void FUN_0203fda4(void *);

typedef struct FbPackGroupTable {
    char *records;            /* +0x00 */
    s32 count;                /* +0x04 */
} FbPackGroupTable;

typedef struct FbPackHeader {
    u32 pad_00;               /* +0x00 */
    FbPackGroupTable *groups; /* +0x04 */
    u8 pad_08[0x18];          /* +0x08 */
    char *sub_specs;          /* +0x20 (32) */
    s32 sub_count;            /* +0x24 (36) */
} FbPackHeader;

typedef struct FbPackHandlePair {
    u16 primary_handle;       /* +0x00 */
    u16 secondary_handle;     /* +0x02 */
} FbPackHandlePair;

typedef struct FbPackSubEntry {
    u16 model_handle;         /* +0x00 */
    u16 tex_handle;           /* +0x02 */
    u8 pad_04[12];            /* +0x04 */
    s32 has_custom_tex;       /* +0x10 (16) */
} FbPackSubEntry;             /* 20 bytes */

typedef struct FbAssetPack {
    void *archive;            /* +0x00 */
    u32 pad_04;               /* +0x04 */
    FbPackHeader *header;     /* +0x08 */
    u32 pad_0c[2];            /* +0x0c */
    FbPackHandlePair *groups[7]; /* +0x14 (20) */
    FbPackSubEntry *sub_entries; /* +0x30 (48) */
} FbAssetPack;

#define FB_PACK_HEADER(p)               ((FbPackHeader *)(p))
#define FB_PACK_SPEC_AT(hdr, i)         ((s8 *)((hdr)->sub_specs + 8 * (i)))
#define FB_PACK_GROUP_SLOT(pack, g)     (*(FbPackHandlePair **)((char *)(pack) + 20 + 4 * (g)))

/* --- FUN_02040e5c: EnemyAnim_StepSequence --- */
#define EnemyAnim_StepSequence          FUN_02040e5c
#define g_FbAnimBankMgr                 DAT_02108d5c
#define g_FbZeroVec3                    DAT_020fc958
#define FbModel_GetAnimFrame            FUN_020424b4
#define FbEnemy_GetAnimSpeedAlt         FUN_02036c34
#define FbEnemy_GetAnimSpeedBase        FUN_02036c64
#define FbModel_GetAnimLength           FUN_020424d8
#define FbAnimBank_Lookup               FUN_0203ffa8
#define FbModel_ResetBlend              FUN_02042580
#define FbResMgr_BindAnim               FUN_02033dec
#define FbModel_DetachAnimChannel       FUN_02042358
#define FbModel_StartBlend              FUN_020425a8
#define FbModel_ClearBlend              FUN_020425d8
#define FbModel_SetAnimFrame            FUN_0204248c
#define FbModel_PauseAnim               FUN_02042560
#define FbEnemyAnim_OnSequenceEnd       FUN_02040b8c
#define FbEnemyAnim_ResetState          FUN_02040ac4
#define FbModel_GetRootOffset           FUN_02042668
#define FbEnemy_SetPosition             FUN_02036384

typedef struct FbVec3S32 {
    s32 x;
    s32 y;
    s32 z;
} FbVec3S32;

typedef struct FbAnimChannelSlot {
    u16 anim_id;              /* +0x00 */
    s16 flags;                /* +0x02 */
    u32 speed;                /* +0x04 */
} FbAnimChannelSlot;          /* 8 bytes */

typedef struct FbModelSlot {
    FbModelObj *model;        /* +0x00 */
    u8 pad_04[0x42];          /* +0x04 */
    s16 slot_flags;           /* +0x46 */
    FbAnimChannelSlot channels[5]; /* +0x48 */
} FbModelSlot;                /* 0x70 bytes */

typedef struct FbAnimRecord {
    s8 channel_ids[5];        /* +0x00 */
    u8 pad_05;                /* +0x05 */
    s16 flags;                /* +0x06 */
    u32 start_frame;          /* +0x08 */
    s32 max_frame;            /* +0x0c */
    s32 speed;                /* +0x10 */
} FbAnimRecord;               /* 0x14 bytes */

typedef struct FbAnimSequence {
    FbAnimRecord *records;    /* +0x00 */
    s32 count;                /* +0x04 */
} FbAnimSequence;

typedef struct FbAnimState {
    u32 pad_00[2];            /* +0x00 */
    s32 slot_index;           /* +0x08 */
    s32 rec_index;            /* +0x0c */
    s32 end_frame;            /* +0x10 */
    s32 prev_rec_index;       /* +0x14 */
    s32 prev_frame;           /* +0x18 */
    s32 step_speed;           /* +0x1c */
    s32 loop_mode;            /* +0x20 */
    s32 root_motion_active;   /* +0x24 */
    FbVec3S32 root_pos;       /* +0x28 */
    u8 pad_34[0xc8];          /* +0x34 */
    s32 last_rec_index;       /* +0xfc */
    s32 last_frame;           /* +0x100 */
    s32 speed_scale;          /* +0x104 */
    s32 blend_frames;         /* +0x108 */
    s32 root_scale;           /* +0x10c */
    u32 pad_110;              /* +0x110 */
    u32 state_flags;          /* +0x114 */
} FbAnimState;

typedef struct FbAnimActorInfo {
    s8 *bank_id_ptr;          /* +0x00 */
} FbAnimActorInfo;

typedef struct FbAnimActor {
    u32 pad_00[2];            /* +0x00 */
    s32 is_paused;            /* +0x08 */
    u32 pad_0c[2];            /* +0x0c */
    FbAnimActorInfo *info;    /* +0x14 */
    u8 pad_18[0x20];          /* +0x18 */
    FbVec3S32 pos;            /* +0x38 */
    u8 pad_44[0x54];          /* +0x44 */
    FbModelSlot *slots;       /* +0x98 */
} FbAnimActor;

extern void *DAT_02108d5c;
extern FbVec3S32 DAT_020fc958;
extern int FUN_020424b4(void *, int);
extern int FUN_02036c34(void *);
extern int FUN_02036c64(void *);
extern int FUN_020424d8(void *, int);
extern u32 FUN_0203ffa8(void *, int, int, int);
extern int FUN_02042580(void *, int);
extern void FUN_02033dec(void *, void *, u32);
extern void FUN_02042358(void *, int);
extern void FUN_020425a8(void *, int);
extern void FUN_020425d8(void *);
extern void FUN_0204248c(void *, int, u32);
extern void FUN_02042560(void *, int);
extern void FUN_02040b8c(void *, void *);
extern void FUN_02040ac4(void *);
extern void FUN_02042668(void *, void *);
extern void FUN_02036384(void *, void *);

#define FB_BIT_TEST_BOOL(val, mask)     ((((val) & (mask)) ? 1 : 0) != 0)
#define FB_BIT_TEST_ZERO(val, mask)     ((((val) & (mask)) ? 1 : 0) == 0)
#define FB_FLAG_NZ_NEZ(val, mask)       ((!(((val) & (mask)) == 0)) != 0)
#define FB_FLAG_NZ_EQZ(val, mask)       ((!(((val) & (mask)) == 0)) == 0)
#define FB_NEQ_FFFF_NEZ(val)            ((!((val) == 0xffff)) != 0)
#define FB_FX_PROD_LL(a, b)             ((long long)(a) * (b))
#define FB_FX_ROUND_LL_SHIFT(p)         ((int)(((p) + 0x800) >> 12))

/* --- FUN_0204123c: EnemyAnim_DispatchTimelineEvents --- */
#define EnemyAnim_DispatchTimelineEvents FUN_0204123c
#define g_FbTimelineActionTable         DAT_020f8c64
#define g_FbTimelineNoopAction          DAT_020ebb98
#define FbTimelineSlot_Reset            FUN_02040b30

extern void FUN_02040b30(void *);

#ifdef __cplusplus
struct FbSeqActor {
    u8 pad_00[0x98];          /* +0x00 */
    u8 *model_slots;          /* +0x98 */
};
typedef void (FbSeqActor::*FbSeqActionFn)(void *, void *);
struct FbSeqActionEntry {
    FbSeqActionFn one_shot;
    FbSeqActionFn start;
    FbSeqActionFn tick;
    FbSeqActionFn end;
};
struct FbSeqRecord {
    s8 start_key;             /* +0x00 */
    s8 end_key;               /* +0x01 */
    s8 action_type;           /* +0x02 */
    s8 is_ranged;             /* +0x03 */
    s32 start_frame;          /* +0x04 */
    s32 end_frame;            /* +0x08 */
    s8 *payload;              /* +0x0c */
};
struct FbSeqDescriptor {
    s32 unk_00;               /* +0x00 */
    s32 unk_04;               /* +0x04 */
    FbSeqRecord *records;     /* +0x08 */
    s32 count;                /* +0x0c */
};
struct FbSeqSlot {
    s32 state;                /* +0x00 */
    s32 pad_04[4];            /* +0x04 */
};
struct FbSeqState {
    s32 unk_00;               /* +0x00 */
    s32 unk_04;               /* +0x04 */
    s32 slot_index;           /* +0x08 */
    s32 cur_key;              /* +0x0c */
    s32 end_frame;            /* +0x10 */
    s32 prev_key;             /* +0x14 */
    s32 prev_frame;           /* +0x18 */
    s32 step_speed;           /* +0x1c */
    s32 loop_mode;            /* +0x20 */
    s32 pad_24[4];            /* +0x24 */
    FbSeqSlot slots[1];       /* +0x34 */
};
extern FbSeqActionEntry DAT_020f8c64[];
extern FbSeqActionFn DAT_020ebb98;
#define FB_SEQ_MODEL_AT(actor, idx)     (*(void **)((actor)->model_slots + 0x70 * (idx)))
#define FB_SEQ_EVENT_MASK(seq)          (*(u32 *)((char *)(seq) + 0x110))
#define FB_IS_EQ_ONE(v)                 (!((v) != 1))
#endif

/* --- FUN_02041f0c: RenderModel_DrawAndSampleNodes --- */
#define RenderModel_DrawAndSampleNodes  FUN_02041f0c
#define g_FbG3dCurMtxPtr                DAT_021057d8
#define g_FbG3dState                    DAT_0210579c
#define FbMtx33_Identity                FUN_0205aa80
#define FbG3d_SetTranslate              FUN_020197fc
#define FbMtx33_Copy                    FUN_0206564c
#define FbG3d_DrawRenderObj             FUN_0201a178
#define FbG3d_SetScale                  FUN_0201982c
#define FbG3d_FlushPosition             FUN_02019784
#define FbG3d_GetNodeMtx                FUN_0201cb44
#define FbMtx43_Scale                   FUN_0205b274
#define FbMtx43_Identity                FUN_0205b16c
#define FbMtx43_Concat                  FUN_0205b68c
#define FbMtx43_RotY                    FUN_0205b2c8

typedef struct FbGfxState {
    char pad_00[0x7c];        /* +0x00 */
    u32 flags;                /* +0x7c */
} FbGfxState;

typedef struct FbMat33S32 {
    s32 m[9];
} FbMat33S32;

typedef struct FbMat43S32 {
    s32 m[12];
} FbMat43S32;

typedef struct FbRenderModel {
    u8 pad_00[0x18];          /* +0x00 */
    s32 render_flags;         /* +0x18 (24) */
    s32 is_loaded;            /* +0x1c (28) */
    u32 pad_20;               /* +0x20 */
    s32 render_obj_flags;     /* +0x24 (36) */
    u8 render_obj_body[0x44]; /* +0x28 */
    FbVec3S32 translation;    /* +0x6c (108) */
    FbVec3S32 scale;          /* +0x78 (120) */
    u8 pad_84[0x0c];          /* +0x84 */
    s32 rot_cos;              /* +0x90 (144) */
    u8 pad_94[0x14];          /* +0x94 */
    s32 rot_sin;              /* +0xa8 (168) */
    u8 pad_ac[0x0c];          /* +0xac */
    void (*pre_draw_cb)(void *);  /* +0xb8 (184) */
    void (*post_draw_cb)(void *); /* +0xbc (188) */
    void *pre_draw_ctx;       /* +0xc0 (192) */
    void *post_draw_ctx;      /* +0xc4 (196) */
    u8 pad_c8[0x1d];          /* +0xc8 */
    u8 node_count;            /* +0xe5 (229) */
    u8 pad_e6[6];             /* +0xe6 */
    s32 model_state;          /* +0xec (236) */
    u32 pad_f0;               /* +0xf0 */
    FbMat43S32 *node_mtx43;   /* +0xf4 (244) */
    FbMat33S32 *node_mtx33;   /* +0xf8 (248) */
    s32 nodes_valid;          /* +0xfc (252) */
    FbVec3S32 root_offset;    /* +0x100 (256) */
    s32 extra_rot_cos;        /* +0x10c (268) */
    u32 pad_110;              /* +0x110 */
    s32 extra_rot_sin;        /* +0x114 (276) */
} FbRenderModel;

extern u8 DAT_021057d8[];
extern FbGfxState DAT_0210579c;
#if defined(FB_SELF_02041F0C) || defined(FB_SELF_02043A90) || defined(FB_SELF_02047CAC) || defined(FB_SELF_02048950) || defined(FB_SELF_0204D280)
#pragma thumb off
extern void FUN_0205aa80(void *);
extern void FUN_020197fc(void *);
extern void FUN_0206564c(void *, void *);
extern void FUN_0201a178(void *);
extern void FUN_0201982c(void *);
extern u32 FUN_02019784(void);
extern int FUN_0201cb44(void *, void *, void *, u32);
extern void FUN_0205b274(void *, void *, int, int, int);
extern void FUN_0205b16c(void *);
extern void FUN_0205b68c(void *, void *, void *);
#pragma thumb on
#else
extern void FUN_0205aa80(void *);
extern void FUN_020197fc(void *);
extern void FUN_0206564c(void *, void *);
extern void FUN_0201a178(void *);
extern void FUN_0201982c(void *);
extern u32 FUN_02019784(void);
extern int FUN_0201cb44(void *, void *, void *, u32);
extern void FUN_0205b274(void *, void *, int, int, int);
extern void FUN_0205b16c(void *);
extern void FUN_0205b68c(void *, void *, void *);
#endif
extern void FUN_0205b2c8(void *, int, int);

#define FB_RM_ULL(a, b)                 ((int)(((unsigned long long)((long long)(a) * (long long)(b)) + 2048) >> 12))

/* --- FUN_02042a4c: Combat_ResolveAttackDamage --- */
#define Combat_ResolveAttackDamage      FUN_02042a4c
#define g_FbTechRandMinA                DAT_020f8e18
#define g_FbTechRandMaxB                DAT_020f8e1c
#define g_FbTechRandMinB                DAT_020f8e20
#define g_FbTechRandMaxA                DAT_020f8e24
#define g_FbTechLevelScale              DAT_020f8e28
#define g_FbSpecialBonusScale           DAT_020ed4a8
#define g_FbLifeCostScale               DAT_020ed480
#define g_FbElemSubtypeTable            DAT_020ed4bc
#define g_FbDrainTable                  DAT_020ed4d0
#define FbMath_AbsIntAlt                FUN_02000ed0
#define FbRng_RollPercent               FUN_02086d8c
#define FbFx_ToInt                      FUN_020bc620
#define FbRng_RangeFx                   FUN_02086d60
#define FbFx_MulOut                     FUN_020bc5cc
#define FbFx_MulAssign                  FUN_020bc5e8
#define FbDefense_GetBuffScale          FUN_0207f774
#define FbSpecial_GetPpCost             FUN_02043a24
#define FbSpecial_GetHpRecoilRatio      FUN_02043a40

extern int DAT_020f8e18[];
extern int DAT_020f8e1c[];
extern int DAT_020f8e20[];
extern int DAT_020f8e24[];
extern int DAT_020f8e28[];
extern int DAT_020ed4a8[];
extern int DAT_020ed480[];
extern int DAT_020ed4bc[];
extern int DAT_020ed4d0[][5];

#ifdef FB_SELF_02042A4C
#pragma thumb off
extern int FUN_02000ed0(int);
#pragma thumb on
#else
extern int FUN_02000ed0(int);
#endif
extern int FUN_02086d8c(int);
extern int FUN_020bc620(const int *);
extern void FUN_02086d60(int *, const int *, const int *);
extern void FUN_020bc5cc(int *, const int *, const int *);
extern int *FUN_020bc5e8(int *, const int *);
extern int FUN_0207f774(int, int);
extern int FUN_02043a24(u32);
extern int FUN_02043a40(u32);

typedef struct FbDmgBuffSpec {
    s32 amount;
    s32 chance;
    s32 pad;
    s32 forced;
} FbDmgBuffSpec;

typedef struct FbDmgAttack {
    s32 header;               /* +0x00 */
    s32 kind;                 /* +0x04 */
    s32 elem;                 /* +0x08 */
    s32 attr[4];              /* +0x0c */
    s32 hit_type;             /* +0x1c */
    s32 hit_sub;              /* +0x20 */
    u32 attack_flags;         /* +0x24 */
    u32 special_flags;        /* +0x28 */
    s32 hit_tag;              /* +0x2c */
    s32 fixed_ratio;          /* +0x30 */
    s32 optimal_range;        /* +0x34 */
    s32 hit_fx_kind;          /* +0x38 */
    s32 status_id;            /* +0x3c */
    s32 status_level;         /* +0x40 */
    s32 status_chance;        /* +0x44 */
    s32 status_extra;         /* +0x48 */
    s32 status_forced;        /* +0x4c */
    FbDmgBuffSpec buff[2];    /* +0x50 */
    s32 drain_id;             /* +0x70 */
    s32 drain_level;          /* +0x74 */
    s32 drain_chance;         /* +0x78 */
    s32 drain_forced;         /* +0x7c */
    s32 ik_disabled;          /* +0x80 */
    s32 ik_chance;            /* +0x84 */
    s32 ik_forced;            /* +0x88 */
    s32 weapon_element;       /* +0x8c */
    s32 weapon_elem_level;    /* +0x90 */
    s32 weapon_elem_chance;   /* +0x94 */
    s32 tech_rand_mode;       /* +0x98 */
    s32 tech_base_power;      /* +0x9c */
    s32 tech_flat_bonus;      /* +0xa0 */
    s32 tech_tier;            /* +0xa4 */
    s32 pad_a8;               /* +0xa8 */
    s32 pad_ac;               /* +0xac */
    s32 pad_b0;               /* +0xb0 */
    s32 pad_b4;               /* +0xb4 */
    s32 base_power;           /* +0xb8 */
    s32 bonus_power;          /* +0xbc */
    s32 weapon_atp;           /* +0xc0 */
    s32 power_mult;           /* +0xc4 */
    s32 combo_mult;           /* +0xc8 */
    s32 pad_cc;               /* +0xcc */
    s32 pad_d0;               /* +0xd0 */
    s32 pad_d4;               /* +0xd4 */
    s32 pad_d8;               /* +0xd8 */
    s32 crit_base;            /* +0xdc */
    s32 crit_weapon;          /* +0xe0 */
    s32 crit_bonus;           /* +0xe4 */
    s32 attacker_max_hp;      /* +0xe8 */
} FbDmgAttack;

typedef struct FbDmgDefense {
    s32 header;               /* +0x00 */
    s32 base_dfp;             /* +0x04 */
    s32 armor_dfp;            /* +0x08 */
    s32 bonus_dfp;            /* +0x0c */
    s32 melee_resist;         /* +0x10 */
    s32 ranged_resist;        /* +0x14 */
    s32 elem_resist[5];       /* +0x18 */
    s32 dmg_scale;            /* +0x2c */
    u32 status_immune_mask;   /* +0x30 */
    u32 debuff_immune_mask;   /* +0x34 */
    u32 ik_immune_mask;       /* +0x38 */
    u32 drain_immune_mask;    /* +0x3c */
    s32 pad_40;               /* +0x40 */
    s32 pad_44;               /* +0x44 */
    s32 pad_48;               /* +0x48 */
    s32 resist_a;             /* +0x4c */
    s32 resist_b;             /* +0x50 */
    s32 resist_c;             /* +0x54 */
    s32 race_attr_idx;        /* +0x58 */
    s32 pad_5c;               /* +0x5c */
    u32 tech_guard_mask;      /* +0x60 */
    s32 max_hp;               /* +0x64 */
    s32 pad_68;               /* +0x68 */
    s32 buff_arg_a;           /* +0x6c */
    s32 buff_arg_b;           /* +0x70 */
} FbDmgDefense;

typedef struct FbDmgResult {
    s16 hp_delta;             /* +0x00 */
    s16 pp_delta;             /* +0x02 */
    s16 sp_delta;             /* +0x04 */
    s16 pb_delta;             /* +0x06 */
    s16 flags;                /* +0x08 */
    s8 hit_type;              /* +0x0a (10) */
    s8 hit_tag;               /* +0x0b (11) */
    s8 status_id;             /* +0x0c (12) */
    s8 status_level;          /* +0x0d (13) */
    s8 status_extra;          /* +0x0e (14) */
    s8 buff_deltas[2];        /* +0x0f (15..16) */
    s8 pad_11[2];             /* +0x11 */
    s8 hit_fx_kind;           /* +0x13 (19) */
    s8 subtype;               /* +0x14 (20) */
    s8 hit_sub;               /* +0x15 (21) */
} FbDmgResult;

#define FB_UADD(a, b)                   ((int)((u32)(a) + (u32)(b)))
#define FB_USUB(a, b)                   ((int)((u32)(a) - (u32)(b)))
#define FB_UNEG(a)                      ((int)(0u - (u32)(a)))
#define FB_FIX_FROM_INT(out, value) do { \
    int _v = (int)(value); \
    float _f; \
    if (_v > 0) _f = 0.5f + (float)(int)((u32)_v << 12); \
    else _f = (float)(int)((u32)_v << 12) - 0.5f; \
    (out) = (int)_f; \
} while (0)
#define FB_CALC_RESIST(out, def) do { \
    int _z; \
    FB_FIX_FROM_INT(_z, FB_USUB(100, FB_UADD((def)->resist_c, FB_UADD((def)->resist_a, (def)->resist_b)))); \
    (out) = _z / 100; \
} while (0)

#ifdef FB_SELF_02042A4C
static inline int fb_has_bit(u32 v, int b) {
    return (v & (1u << b)) ? 1 : 0;
}
static inline int fb_has_mask(u32 v, u32 m) {
    return (v & m) ? 1 : 0;
}
static inline int fb_has_hmask(s16 v, int m) {
    return (v & m) ? 1 : 0;
}
static inline int fb_is_eq(int a, int b) {
    return (a == b) ? 1 : 0;
}
static inline int fb_is_phys(int is_tech, int kind) {
    if (!is_tech && !fb_is_eq(kind, 2)) return 1;
    return 0;
}
static inline int fb_calc_subtype(FbDmgAttack *attack) {
    int kind = attack->kind;
    int has_16 = fb_has_mask(attack->special_flags, 16);
    int has_64 = fb_has_mask(attack->special_flags, 64);
    int elem = attack->elem;
    int subtype = 1;
    int has_32 = fb_has_mask(attack->special_flags, 32);
    if (has_32) return has_16 ? 5 : 2;
    else if (has_64) return 6;
    else if (kind == 0) return has_16 ? 3 : 0;
    else if (kind == 1) return has_16 ? 4 : 1;
    else if (kind == 2 && elem != -1) return DAT_020ed4bc[elem];
    return subtype;
}
static inline int fb_try_ik_tail(int enabled, int chance, int forced, FbDmgResult *defend_out, int *defend_changed, FbDmgDefense *defense) {
    if (enabled && !fb_has_bit(defense->ik_immune_mask, 0)) {
        int ratio, value;
        FB_CALC_RESIST(ratio, defense);
        value = FB_FX_MUL_ROUND(chance, ratio);
        if (forced || FUN_02086d8c(value)) {
            *defend_changed = 1;
            defend_out->flags |= 1;
            return 1;
        }
    }
    return 0;
}
#endif

/* =========================================================================
 * Wave 3 (0x020437d8 .. 0x02049b4c): Combat Dispatch, Parts, Hitboxes, FX
 * ========================================================================= */

/* --- FUN_020437d8: Combat_ExecuteHit --- */
#define Combat_ExecuteHit               FUN_020437d8
#define FbEntity_IsValidPlayer          FUN_02078188
#define FbCombat_CalcDistance           FUN_020867a4
#define FbCombat_CheckAccuracy          FUN_02042964
#define FbEntity_GetCombatIface         FUN_0206e748
#define FbAttack_Init                   FUN_02043680
#define FbDefense_Init                  FUN_02043780
#define FbAttack_Finalize               FUN_020428d0
#define FbEntity_OnRemoteHit            FUN_0203354c
#define FbCombat_RecordDamageLog        FUN_020a10c8
#define FbCombat_ResolveSupport         FUN_02043584

typedef struct FbCombatDamage {
    s16 values[5];
    s8 bytes[14];
} FbCombatDamage;

typedef struct FbCombatContext {
    s32 attacker;
    s32 defender;
    u8 attack_index;
    u8 defense_index;
    u8 side;
    u8 kind;
} FbCombatContext;

extern int FUN_02078188(int);
extern int FUN_020867a4(int *, int, int);
extern int FUN_02042964(void *, void *, int);
extern void FUN_02043680(void *);
extern void FUN_02043780(void *);
extern void FUN_020428d0(void *);
extern void FUN_0203354c(int);
extern void FUN_020a10c8(int, int, int);
#ifndef FB_SELF_02042A4C
extern void FUN_02042a4c(void *, int *, void *, void *, int *, void *, int);
#endif
extern void FUN_02043584(void *, int *, void *, void *, int *, void *);

#ifdef __cplusplus
struct FbICombat {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void FillAttack(void *, int) = 0;
    virtual void FillDefense(void *, int) = 0;
    virtual void Apply(FbCombatDamage *, FbCombatContext *) = 0;
};
extern FbICombat *FUN_0206e748(void *);
static inline int fb_is_bit0(int v) { return (v & 1) ? 1 : 0; }
#endif

/* --- FUN_02043a90: Enemy_InitModelParts --- */
#define Enemy_InitModelParts            FUN_02043a90
#define FbModelPart_Ctor                FUN_02043c58
#define FbAnimBank_LookupPart           FUN_0203ff7c
#define FbResMgr_CreateAttachedModel    FUN_02033ce0
#define FbResMgr_CreateWorldModel       FUN_02033d60
#define FbModel_AttachToParentNode      FUN_02044ec4
#define FbModel_SetScaleVec             FUN_020426d8
#define FbEnemy_SetPartVisible          FUN_02043ea4

extern void FUN_02043c58(void *);
extern u32 FUN_0203ff7c(void *, int, int);
extern void *FUN_02033ce0(void *, u32, int, u32);
extern void *FUN_02033d60(void *, u32, int, u32);
extern void FUN_02044ec4(void *, void *, int);
extern void FUN_020426d8(void *, void *);
extern void FUN_02043ea4(void *, int, int);

typedef struct FbPartSpec {
    s8 model_idx;             /* +0x00 */
    s8 flags;                 /* +0x01 */
    s8 attach_mode;           /* +0x02 */
    s8 parent_part;           /* +0x03 */
    s8 parent_node;           /* +0x04 */
    u8 pad_05;                /* +0x05 */
    u16 yaw;                  /* +0x06 */
    u32 offset_x;             /* +0x08 */
    u32 offset_y;             /* +0x0c */
    u32 offset_z;             /* +0x10 */
} FbPartSpec;                 /* 20 bytes */

typedef struct FbEnemyPartData {
    s8 *header_bytes;         /* +0x00 (scale at +24) */
    u32 pad_04;               /* +0x04 */
    FbPartSpec *specs;        /* +0x08 */
    u32 part_count;           /* +0x0c */
} FbEnemyPartData;

typedef struct FbPartAnimSlot {
    u16 anim_id;              /* +0x00 */
    s16 flags;                /* +0x02 */
    s32 speed;                /* +0x04 */
} FbPartAnimSlot;

typedef struct FbModelPart {
    void *model;              /* +0x00 */
    s32 attach_mode;          /* +0x04 */
    s32 parent_part;          /* +0x08 */
    s32 parent_node;          /* +0x0c */
    FbVec3U32 offset;         /* +0x10 (16) */
    FbMat33U32 custom_rot;    /* +0x1c (28) */
    u16 rot_x;                /* +0x40 (64) */
    u16 rot_y;                /* +0x42 (66) */
    u16 rot_z;                /* +0x44 (68) */
    s16 part_flags;           /* +0x46 (70) */
    FbPartAnimSlot channels[5]; /* +0x48 (72) */
} FbModelPart;                /* 112 bytes */

#define FB_ENUM_BOOL_NEZ(cond)          (((cond) ? FB_BOOL_TRUE : FB_BOOL_FALSE) != FB_BOOL_FALSE)
#define FB_PART_DATA_SCALE(d)           (*(u32 *)((char *)(d)->header_bytes + 24))
#define FB_ZERO_VEC3_U32                (*(FbVec3U32 *)&DAT_020fc958)

/* --- FUN_02043ca8: Enemy_UpdateModelTransforms --- */
#define Enemy_UpdateModelTransforms     FUN_02043ca8
#define FbModel_SetPosition             FUN_02043e94
#define FbModel_SetYaw                  FUN_020380a8
#define FbMtx33_RotX                    FUN_0205ab90
#define FbMtx33_RotY                    FUN_0205abac
#define FbMtx33_RotZ                    FUN_0205abc8
#define FbMtx33_Concat                  FUN_0205aed0

extern void FUN_02043e94(void *, void *);
extern void FUN_020380a8(void *, u16);
extern void FUN_0205ab90(void *, int, int);
extern void FUN_0205abac(void *, int, int);
extern void FUN_0205abc8(void *, int, int);
#if defined(FB_SELF_02043CA8) || defined(FB_SELF_02047CAC) || defined(FB_SELF_02048950)
#pragma thumb off
extern void FUN_0205aed0(void *, void *, void *);
#pragma thumb reset
#else
extern void FUN_0205aed0(void *, void *, void *);
#endif

#define FB_MAT33_ROT_AXIS(fn, mat, angle) \
    fn(&(mat), DAT_020ed83c[2 * ((angle) >> 4)], DAT_020ed83c[2 * ((angle) >> 4) + 1])
#define FB_BIT_INV_NEZ(val, mask)       ((((val) & (mask)) ? 0 : 1) != 0)
#define FB_MODEL_ROT_MTX(obj)           (*(FbMat33U32 *)((char *)(obj) + 144))

/* --- FUN_0204429c: Enemy_UpdateHitboxes --- */
#define Enemy_UpdateHitboxes            FUN_0204429c
#define g_FbHitboxDefaultsData          data_020ed540
#define g_FbHitboxForwardAxisData       data_020ed54c
#define FbColDesc_Init                  FUN_020c0488
#define FbColDesc_SetType               FUN_020c0484
#define FbColSys_Get                    FUN_020be450
#define FbColSys_Register               FUN_020beccc
#define FbMtx43_MultVec                 FUN_0205b960
#define FbMtx33_MultVec                 FUN_0205b0f0
#define FbVec_Normalize                 FUN_0205c8cc
#define FbVec_CrossProduct              FUN_0205c7e8
#define FbMath_AcosIdx                  FUN_0205cc08
#define FbColShape_InitCircle           FUN_020bf680
#define FbColShape_InitBox              FUN_020bf6e0
#define FbColSys_UpdateShape            FUN_020be5d4

extern FbVec3S32 data_020ed540, data_020ed54c;
extern void FUN_020c0488(void *);
extern void FUN_020c0484(void *, int);
extern void *FUN_020be450(void);
extern int FUN_020beccc(void *, void *, int, void *, void *);
extern void FUN_0205b960(void *, void *, void *);
extern void FUN_0205b0f0(void *, void *, void *);
extern void FUN_0205c8cc(void *, void *);
extern void FUN_0205c7e8(void *, void *, void *);
extern u16 FUN_0205cc08(int);
extern void FUN_020bf680(void *, void *, int);
extern void FUN_020bf6e0(void *, void *, int, int, u16);
extern void FUN_020be5d4(void *, int, int, void *);

typedef struct FbHitboxEntry {
    s32 col_handle;           /* +0x00 */
    s32 col_group;            /* +0x04 */
    s32 attach_mode;          /* +0x08 */
    s32 part_index;           /* +0x0c */
    s32 node_index;           /* +0x10 */
    s32 offset_x;             /* +0x14 */
    s32 offset_z;             /* +0x18 */
    s32 col_height;           /* +0x1c */
    s16 flags;                /* +0x20 (32) */
    u16 pad_22;               /* +0x22 */
    s32 shape_kind;           /* +0x24 (36) */
    s32 shape_arg_a;          /* +0x28 (40) */
    s32 shape_arg_b;          /* +0x2c (44) */
    u16 shape_yaw;            /* +0x30 (48) */
    u16 pad_32;               /* +0x32 */
} FbHitboxEntry;              /* 52 bytes */

#define FB_VOL_S32_BIT(p, off, m)       ((*(volatile s32 *)((char *)(p) + (off)) & (m)) != 0)
#define FB_VOL_S16_BIT_ZERO(p, off, m)  ((*(volatile s16 *)((char *)(p) + (off)) & (m)) == 0)
#define FB_VOL_S16_BIT_NZ(p, off, m)    ((*(volatile s16 *)((char *)(p) + (off)) & (m)) != 0)
#define FB_ROTATE_XZ_FX(dx, dz, ang) do { \
    s64 _lls = data_020ed83c[2 * ((ang) >> 4)]; \
    s64 _llz = (dz); \
    s64 _llc = data_020ed83c[2 * ((ang) >> 4) + 1]; \
    s64 _llx = (dx); \
    (dx) = (int)((_llx * _llc + 2048LL) >> 12) + (int)((_llz * _lls + 2048LL) >> 12); \
    (dz) = (int)((_llz * _llc + 2048LL) >> 12) - (int)((_llx * _lls + 2048LL) >> 12); \
} while (0)

/* --- FUN_02046d94: Effect_SpawnById --- */
#define Effect_SpawnById                FUN_02046d94
#define g_FbLocalPlayerObj              DAT_02108d04
#define FbFxDesc_Copy                   FUN_02046d00
#define FbFxDesc_ApplyPreset            FUN_020472cc
#define FbFx_SpawnBasic                 FUN_02047314
#define FbFx_SpawnTrail                 FUN_020475ec
#define FbFx_SpawnBillboard             FUN_02047b10
#define FbFx_SpawnAura                  FUN_02048008
#define FbFx_SpawnAttachedBeam          FUN_0204886c
#define FbFx_SpawnCompound              FUN_02048e2c
#define FbFx_SpawnLaserA                FUN_020495e0
#define FbFx_SpawnLaserB                FUN_02049f0c
#define FbFx_SpawnOrb                   FUN_0204a000
#define FbFx_SpawnWarpRing              FUN_0204a2f0
#define FbFx_SpawnShadow                FUN_0204a3c4
#define FbFx_SpawnTechFoie              FUN_0207a670
#define FbFx_SpawnTechRafoie            FUN_0207a954
#define FbFx_SpawnTechBarta             FUN_0207ae64
#define FbFx_SpawnTechRabarta           FUN_0207b168
#define FbFx_SpawnTechZonde             FUN_0207b484
#define FbFx_SpawnTechRazonde           FUN_0207bf08
#define FbFx_SpawnTechGrants            FUN_0207c764
#define FbFx_SpawnTechMegid             FUN_0207cbf4
#define FbFx_SpawnTechResta             FUN_0207cf24
#define FbFx_SpawnTechAnti              FUN_0207d2ac
#define FbFx_SpawnTechShifta            FUN_0207d76c
#define FbFx_SpawnTechDeband            FUN_0207d8dc
#define FbFx_SpawnTechJellen            FUN_0207da00
#define FbFx_SpawnTechZalure            FUN_0207dd58
#define FbFx_SpawnTechZalureAlt         FUN_0207e084
#define FbFx_SpawnTechReverser          FUN_0207e444
#define FbFx_SpawnTechGimegid           FUN_0207e61c
#define FbFx_SpawnTechField             FUN_0207e858
#define FbFx_SpawnTechBeam              FUN_0207edbc
#define FbFx_SpawnHitNumber             FUN_020877fc
#define FbFx_SpawnPbA                   FUN_020af5d8
#define FbFx_SpawnPbB                   FUN_020af794

#ifndef FB_SELF_020514DC
extern char *DAT_02108d04;
#endif
extern void FUN_02046d00(void *, void *);
extern void FUN_020472cc(void *, int);
extern char *FUN_02047314(void *, int);
extern char *FUN_020475ec(void *, int);
extern char *FUN_02047b10(void *, int);
extern char *FUN_02048008(void *, int);
extern char *FUN_0204886c(void *, int, int, int);
extern char *FUN_02048e2c(void *, void *);
extern char *FUN_020495e0(void *, int);
extern char *FUN_02049f0c(void *, int);
extern char *FUN_0204a000(void *);
extern char *FUN_0204a2f0(void *);
extern char *FUN_0204a3c4(void *, void *, int);
extern char *FUN_0207a670(void *, int);
extern char *FUN_0207a954(void *, int, int);
extern char *FUN_0207ae64(void *, int);
extern char *FUN_0207b168(void *, int);
extern char *FUN_0207b484(void *, int, int);
extern char *FUN_0207bf08(void *, int, int);
extern char *FUN_0207c764(void *, int);
extern char *FUN_0207cbf4(void *, int);
extern char *FUN_0207cf24(void *, int);
extern char *FUN_0207d2ac(void *, int);
extern char *FUN_0207d76c(void *, int);
extern char *FUN_0207d8dc(void *, int, int);
extern char *FUN_0207da00(void *, int, int);
extern char *FUN_0207dd58(void *, int);
extern char *FUN_0207e084(void *, int);
extern char *FUN_0207e444(void *, int);
extern char *FUN_0207e61c(void *, int);
extern char *FUN_0207e858(void *, int, int);
extern char *FUN_0207edbc(void *, int, void *, void *);
extern char *FUN_020877fc(void *, int, int);
extern char *FUN_020af5d8(void *, int);
extern char *FUN_020af794(void *);

#define FB_FX_DESC_VEC3(arr)            (*(FbVec3U32 *)((arr) + 8))
#define FB_FX_DESC_ANGLE(arr)           (*(u16 *)((char *)(arr) + 58))

/* --- FUN_02047cac: Effect_UpdateNodeBillboard --- */
#define Effect_UpdateNodeBillboard      FUN_02047cac
#define g_FbTrigTable90                 DAT_020ee83c
#define g_FbTrigTable180                DAT_020ef83c
#define g_FbTrigTable270                DAT_020f083c
#define g_FbTrigTableMisc               DAT_020f10fc
#define FbEntity_LookupById             FUN_0204daa8
#define FbG3d_ApplyMat33                FUN_02047fec

extern s16 DAT_020ee83c[];
extern s16 DAT_020ef83c[];
extern s16 DAT_020f083c[];
extern s16 DAT_020f10fc[];
extern char *FUN_0204daa8(u32);
extern void FUN_02047fec(void *);

#define FB_G3D_CUR_MTX33                (*(FbMat33U32 *)DAT_021057d8)
#define FB_FX_MAT33_AT(p, off)          (*(FbMat33U32 *)((char *)(p) + (off)))
#define FB_FX_VEC3_OFF(p, off)          (*(FbVec3U32 *)((char *)(p) + (off)))

/* --- FUN_02048950: EffectBeam_InitAttached --- */
#define EffectBeam_InitAttached         FUN_02048950
#define FbFxBase_Init                   FUN_020473e8
#define FbFx_ComputeAttachedPos         FUN_0204a8fc
#define FbFx_SetColorPreset             FUN_02046390
#define FbColShape_Copy                 FUN_02047798

extern void FUN_020473e8(void *, void *, int);
extern void FUN_0204a8fc(void *, void *, void *, void *);
extern void FUN_02046390(void *, u32);
extern void *FUN_02047798(void *, void *);

static inline void fb_copy_mat33(FbMat33U32 *dst, const FbMat33U32 *src) {
    *dst = *src;
}

/* --- FUN_0204972c: EffectLaser_Init --- */
#define EffectLaser_Init                FUN_0204972c
#define g_FbLaserGroupDefaults          DAT_020ed624
#define FbStageInfo_IsSafeZone          FUN_0206d45c
#define FbEntity_IsLocalOwner           FUN_0204dab0
#define FbEntity_IsPartyOwner           FUN_0204dac4
#define FbColSys_SetEnabled             FUN_020be4f8

extern const FbVec3U32 DAT_020ed624;
extern int FUN_0206d45c(void *);
extern int FUN_0204dab0(int);
extern int FUN_0204dac4(int);
extern void FUN_020be4f8(void *, u32, int);

/* --- FUN_02049958: EffectLaser_Update --- */
#define EffectLaser_Update              FUN_02049958
#define g_FbLaserTexKey                 DAT_020ed648
#define FbLaser_DrawCallback            FUN_02049b40
#define FbFxBase_Tick                   FUN_02047440
#define FbFxBase_IsActive               FUN_0204770c
#define FbFxBase_IsVisible              FUN_0204771c
#define FbFxNode_SetDrawCb              FUN_0206e730
#define FbFxNode_SetUserData            FUN_0206e740
#define FbTexRes_LookupHandle           FUN_020464d4
#define FbMath_DivSigned                FUN_0200a3a0
#define FbHitReq_Init                   FUN_02047ae8
#define FbHitReq_Dispatch               FUN_0204a9cc

typedef struct FbLaserTexKey {
    u32 a, b, c, d;
} FbLaserTexKey;

extern FbLaserTexKey DAT_020ed648;
extern void FUN_02049b40(void);
extern int FUN_02047440(void *);
extern int FUN_0204770c(void *);
extern int FUN_0204771c(void *);
extern void FUN_0206e730(void *, void *);
extern void FUN_0206e740(void *, void *);
extern int FUN_020464d4(void *, void *, int, void *, int);
#ifdef FB_SELF_02049958
#pragma thumb off
extern int FUN_0200a3a0(int, int);
#pragma thumb on
#else
extern int FUN_0200a3a0(int, int);
#endif
extern void FUN_02047ae8(void *);
#ifndef FB_SELF_0204A9CC
extern int FUN_0204a9cc(void *);
#endif

#define FB_VOL_CHAR_PTR_AT(p, off)      (*(char *volatile *)((char *)(p) + (off)))

/* --- FUN_02049b4c: EffectLaser_Draw --- */
#define EffectLaser_Draw                FUN_02049b4c
#define FbSceneMgr_SetDrawPass          FUN_02034478
#define FbG3_ResetState                 FUN_0205e6b0
#define FbMtx43_Trans                   FUN_0205b1c8
#define FbG3_SubmitVtx16                FUN_02049ef0
#define FbMath_Atan2Idx                 FUN_0205c9e4

extern void FUN_02034478(void *, int);
extern void FUN_0205e6b0(void);
#ifdef FB_SELF_0204D280
#pragma thumb off
extern void FUN_0205b1c8(void *, void *, int, int, int);
extern u32 FUN_0205c9e4(u32, u32);
#pragma thumb reset
#else
extern void FUN_0205b1c8(void *, void *, int, int, int);
extern u32 FUN_0205c9e4(u32, u32);
#endif
extern void FUN_02049ef0(int, int, int);

#define FB_G3_REG(addr)                 (*(volatile u32 *)(addr))
#define FB_G3_DISP3DCNT                 (*(volatile u16 *)0x04000060)

static inline void fb_g3_translate(u32 x, u32 y, u32 z) {
    FB_G3_REG(0x04000470) = x;
    FB_G3_REG(0x04000470) = y;
    FB_G3_REG(0x04000470) = z;
}
static inline void fb_g3_scale(u32 x, u32 y, u32 z) {
    FB_G3_REG(0x0400046c) = x;
    FB_G3_REG(0x0400046c) = y;
    FB_G3_REG(0x0400046c) = z;
}
static inline void fb_g3_tex_image_param(u32 addr) {
    FB_G3_REG(0x040004a8) = (addr & 0x1fffffffu) | 0x74900000u;
}
static inline void fb_g3_mat_diff_amb(u16 diff, u16 amb) {
    FB_G3_REG(0x040004c0) = diff | ((u32)amb << 16) | 0x8000u;
}
static inline void fb_g3_vtx(s16 x, s16 y, s16 z) {
    FUN_02049ef0(x, y, z);
}

/* =========================================================================
 * Wave 4 (0x0204a9cc .. 0x020514dc): Hit Dispatch, FX Lifecycle, Mag, Kills
 * ========================================================================= */

/* --- FUN_0204a9cc: Hitbox_DispatchOverlaps --- */
#define Hitbox_DispatchOverlaps         FUN_0204a9cc
#define g_FbHitGlobalState              DAT_0210e234
#define g_FbHitSpecialBoost             DAT_020f91ac
#define FbColSys_GetOverlapHead         FUN_020be5ec
#define FbPlayer_IsChainLocked          FUN_0203c154
#define FbCombat_CanChainTarget         FUN_02086464
#define FbAttack_IsBoostEligible        FUN_0203c19c
#define FbEntity_GetChainGroup          FUN_020863d0
#define FbPlayer_StartChain             FUN_0203c15c
#define FbPlayer_ConfirmChainHit        FUN_0203c170
#define FbCombat_RecordChainHit         FUN_02086180
#define FbColShape_GetCenter            FUN_020bf818
#define FbFxDesc_SetHitSfx              FUN_0204ac1c

typedef struct FbHitFxDesc {
    u32 pad_00[8];
    FbVec3S32 pos;
    u32 pad_2c[10];
    s32 effect_id;
    u32 pad_58[3];
} FbHitFxDesc;

typedef void (*FbHitCallbackFn)(u32, u32, u32);
#define FB_CALL_HIT_CB(fn, a, b, c)     (((FbHitCallbackFn)(fn))((a), (b), (c)))

extern int DAT_020f91ac;
extern u8 *FUN_020be5ec(void *, u32);
extern int FUN_0203c154(void *);
extern int FUN_02086464(u32, u32);
extern int FUN_0203c19c(u32);
extern int FUN_020863d0(u32);
extern void FUN_0203c15c(void *, int, int);
extern void FUN_0203c170(void *);
#ifndef FB_SELF_020437D8
extern void FUN_020437d8(u32, u32, u32, u32, int *);
#endif
extern void FUN_02086180(u32, u32, int, u32);
extern void FUN_020bf818(void *, u32 *);
extern void FUN_0204ac1c(void *, u32, u32, int);

/* --- FUN_0204b748: EffectNode_UpdateLifecycle --- */
#define EffectNode_UpdateLifecycle      FUN_0204b748
#define FbFx_IsCulledByCamera           FUN_0204bb8c
#define FbModel_GetAnimPartObj          FUN_0204225c
#define FbModel_SetTranslation3         FUN_0203807c
#define FbModel_SetScale3               FUN_0204bb08
#define FbFx_ApplyAlpha                 FUN_0204bb2c
#define FbAnimPart_Start                FUN_02046be0
#define FbAnimPart_SetSpeed             FUN_02046bdc
#define FbFx_PlayTriggerSfx             FUN_0204c11c
#define FbFx_AdvancePhase               FUN_0204b3c0

extern int FUN_0204bb8c(void *);
extern void *FUN_0204225c(void *, int);
extern void FUN_0203807c(void *, u32, u32, u32);
extern void FUN_0204bb08(void *, u32, u32, u32);
extern void FUN_0204bb2c(void *);
extern void FUN_02046be0(void *);
extern void FUN_02046bdc(void *, u32);
extern void FUN_0204c11c(void *);
extern void FUN_0204b3c0(void *, int);

#define FB_VOL_VOID_PTR_AT(p, off)      (*(void *volatile *)((char *)(p) + (off)))
#define FB_LP_U16_ARR(p, base, idx)     (*(u16 *)((char *)(p) + (base) + 2 * (idx)))

/* --- FUN_0204bd58: EffectNode_CreateModel --- */
#define EffectNode_CreateModel          FUN_0204bd58
#define FbFxModel_PreDrawCb             FUN_0204c048
#define FbResMgr_CreateCustomModel      FUN_02033d30
#define FbFxNode_SetPreDrawCb           FUN_0206e728
#define FbFxNode_SetPreDrawCtx          FUN_0206e738
#define FbResMgr_SetAnimOnce            FUN_02033e0c
#define FbAnimPart_Pause                FUN_02046bec

typedef struct FbEffectModelObj {
    u8 pad_00[0x30];          /* +0x00 */
    void *model;              /* +0x30 */
    u16 model_res_id;         /* +0x34 */
    u16 pad_36;               /* +0x36 */
    u16 anim_ids[5];          /* +0x38 */
    u16 pad_42;               /* +0x42 */
    s32 start_delay;          /* +0x44 */
    u32 pad_48[2];            /* +0x48 */
    u32 scale_x, scale_y, scale_z; /* +0x50 */
    u32 pos_x, pos_y, pos_z;  /* +0x5c */
    u32 pad_68[2];            /* +0x68 */
    FbMat33U32 rot_mtx;       /* +0x70 */
    u32 pad_94;               /* +0x94 */
    u32 attach_node;          /* +0x98 */
    u32 pad_9c[4];            /* +0x9c */
    s32 create_mode;          /* +0xac */
    u8 pad_b0[0x20];          /* +0xb0 */
    FbWeaponKey4 equip_key;   /* +0xd0 */
    u8 pad_d4[0x10];          /* +0xd4 */
    u32 fx_flags;             /* +0xe4 */
    s32 owner_id;             /* +0xe8 */
    u8 pad_ec[0x10];          /* +0xec */
    s8 draw_layer;            /* +0xfc */
} FbEffectModelObj;

extern void FUN_0204c048(void *);
extern void *FUN_02033d30(void *, u32, void *, void *, int);
extern void FUN_0206e728(void *, void *);
extern void FUN_0206e738(void *, void *);
extern void FUN_02033e0c(void *, void *, u32, u32);
extern void FUN_02046bec(void *);

/* --- FUN_0204ca60: WeaponFx_Update --- */
#define WeaponFx_Update                 FUN_0204ca60
#define FbWeaponFx_DrawHook             FUN_0204cc5c
#define FbFxNode_TickBase               FUN_0204b5cc
#define FbWeapon_HasActiveAnim          FUN_020465c4
#define FbAnimPart_SetFrame             FUN_02046b94
#define FbG3d_SetRenderAttr             FUN_0201d1a0
#define FbWeapon_BindTexSetA            FUN_02045b84
#define FbWeapon_BindTexSetB            FUN_02045970
#define FbSlicer_CreateSub              FUN_0204d68c
#define FbAnimPart_GetLength            FUN_02046bc8
#define FbWeaponFx_OnCooldownDone       FUN_0204c75c

extern void FUN_0204cc5c(void);
extern int FUN_0204b5cc(void *);
extern int FUN_020465c4(int, int, void *);
extern void FUN_02046b94(void *, u32);
#ifdef FB_SELF_0204CA60
#pragma thumb off
extern void FUN_0201d1a0(void *, int, int);
#pragma thumb on
#else
extern void FUN_0201d1a0(void *, int, int);
#endif
extern void FUN_02045b84(int, void *, int);
extern void FUN_02045970(int, void *);
extern void *FUN_0204d68c(void *, void *);
extern u32 FUN_02046bc8(void *);
extern void FUN_0204c75c(void *);

/* --- FUN_0204cfc0: SlicerProj_Update --- */
#define SlicerProj_Update               FUN_0204cfc0
#define FbSlicer_CalcArcPos             FUN_0204d280
#define FbSlicer_CalcSpinOffset         FUN_0204d4c4
#define FbSlicer_AdvanceTarget          FUN_0204d668
#define FbWeaponCtrl_OnSlicerReturn     FUN_0204c594

typedef struct FbSlicerObj {
    u32 state_word;           /* +0x00 */
    s32 owner_id;             /* +0x04 */
    char *model_obj;          /* +0x08 */
    u32 unk_0c;               /* +0x0c */
    u32 unk_10;               /* +0x10 */
    u32 outbound_mode;        /* +0x14 */
    FbVec3U32 origin_pos;     /* +0x18 */
    FbVec3U32 cur_pos;        /* +0x24 */
    s32 total_steps;          /* +0x30 */
    s32 cur_step;             /* +0x34 */
    u32 flip_arc;             /* +0x38 */
    u32 pad_3c[5];            /* +0x3c */
    s32 target_ids[4];        /* +0x50 */
    s32 target_idx;           /* +0x60 */
    s32 col_radius;           /* +0x64 */
    u32 col_shape[22];        /* +0x68 */
    u32 col_handle;           /* +0xc0 */
    u32 hit_resolved;         /* +0xc4 */
    u32 attack_kind;          /* +0xc8 */
    u32 draw_mode;            /* +0xcc */
    u32 left_bounds;          /* +0xd0 */
    u32 wall_blocked;         /* +0xd4 */
} FbSlicerObj;

#ifndef FB_SELF_0204D280
extern void FUN_0204d280(void *, void *);
#endif
extern void FUN_0204d4c4(void *, void *, void *);
extern void FUN_0204d668(void *);
extern void FUN_0204c594(void *);

/* --- FUN_0204d280: SlicerProj_CalcArcPos --- */
#define SlicerProj_CalcArcPos           FUN_0204d280
#define FbVec2_LengthFx                 FUN_0204d480
#define FbMtx43_RotZ                    FUN_0205b2e4

typedef struct FbSlicerPoint2 {
    s32 x;
    s32 z;
} FbSlicerPoint2;

typedef struct FbSlicerArcState {
    s32 header;               /* +0x00 */
    s32 owner_id;             /* +0x04 */
    s32 unk_08, unk_0c, unk_10;
    s32 mode;                 /* +0x14 */
    s32 x, y, z;              /* +0x18 */
    s32 cur_x, cur_y, cur_z;  /* +0x24 */
    s32 steps;                /* +0x30 */
    s32 step;                 /* +0x34 */
    s32 flip;                 /* +0x38 */
    u16 heading;              /* +0x3c */
    u16 pad_3e;               /* +0x3e */
    FbSlicerPoint2 pts[2];    /* +0x40 */
    s32 target_flags[4];      /* +0x50 */
    s32 target_idx;           /* +0x60 */
    u8 pad_64[0x68];          /* +0x64 */
    s32 arc_kind;             /* +0xcc */
} FbSlicerArcState;

extern int FUN_0204d480(int *);
extern void FUN_0205b2e4(void *, int, int);
#define FB_MAT43_ROT_AXIS(fn, mat, ang) \
    fn(&(mat), DAT_020ed83c[((ang) >> 4) * 2], DAT_020ed83c[((ang) >> 4) * 2 + 1])

/* --- FUN_0204d870: MagFx_SpawnChargeOrbs --- */
#define MagFx_SpawnChargeOrbs           FUN_0204d870
#define FbItemKey_IsCategory            FUN_0204ca4c
#define FbMagFx_OnOrbDone               FUN_0204da3c

typedef struct FbMagFxHolder {
    s32 header;               /* +0x00 */
    char *owner;              /* +0x04 */
    char *effects[2];         /* +0x08 */
} FbMagFxHolder;

extern int FUN_0204ca4c(FbWeaponKey4 *, int);
extern void FUN_0204da3c(void *, u32);
#define FB_FX_SET_DONE_CB(fx, cb)       (*(void (**)(void *, u32))((char *)(fx) + 240) = (cb))

/* --- FUN_0204f560: NetPacket_HandleMagEquip --- */
#define NetPacket_HandleMagEquip        FUN_0204f560
#define FbPartyMgr_Get                  FUN_02073198
#define FbPartyMgr_GetLocalSlot         FUN_020854f8
#define FbMagKey_HasType                FUN_0204db98
#define FbMagKey_HasCategory            FUN_0204dbc4
#define FbPlayerCache_StoreMag          FUN_02085128

extern void *FUN_02073198(void);
extern int FUN_020854f8(void *);
extern int FUN_0204db98(void *, int);
extern int FUN_0204dbc4(void *, int);
extern void FUN_02085128(int, void *);

/* --- FUN_020514dc: EnemyWave_HandleKillPacket --- */
#define EnemyWave_HandleKillPacket      FUN_020514dc
#define FbWaveMgr_FindEntry             FUN_020511f4
#define FbWaveEntry_IsAlive             FUN_020510dc
#define FbWaveGroup_IsAlive             FUN_020514ac
#define FbWaveMgr_OnParentMaskChanged   FUN_0205120c
#define FbBuffMgr_ClearAll              FUN_0207f4fc
#define FbNetSession_GetLocalOwnerId    FUN_02084cc0
#define FbEnemy_OnHitFootstepOrKillFx   FUN_020368b0
#define FbEnemy_OnInstantKill           FUN_020366e4
#define FbEnemy_ShowFloatingNumber      FUN_020369c8
#define FbPlayer_GetPartyRole           FUN_020855bc
#define FbQuest_RecordEnemyKill         FUN_020a1158

typedef struct FbWaveParent {
    s16 first_group;          /* +0x00 */
    s8 group_count;           /* +0x02 */
    s8 pad_03;                /* +0x03 */
    s8 clear_flag;            /* +0x04 */
    s8 complete_flag;         /* +0x05 */
    s8 part_mask;             /* +0x06 */
    s8 pad_07;                /* +0x07 */
} FbWaveParent;

typedef struct FbWaveGroup {
    s8 parent_idx;            /* +0x00 */
    s8 entry_count;           /* +0x01 */
    s16 first_entry;          /* +0x02 */
    s8 pad_04;                /* +0x04 */
    s8 clear_flag;            /* +0x05 */
    s8 pad_06;                /* +0x06 */
    s8 pad_07;                /* +0x07 */
    s8 part_idx;              /* +0x08 */
    s8 pad_09[3];             /* +0x09 */
} FbWaveGroup;

typedef struct FbWaveEntry {
    s8 pad_00[2];             /* +0x00 */
    s8 flags;                 /* +0x02 */
    s8 pad_03;                /* +0x03 */
    s16 group_idx;            /* +0x04 */
    s8 pad_06[2];             /* +0x06 */
} FbWaveEntry;

typedef struct FbWaveManager {
    FbWaveParent *parents;    /* +0x00 */
    void *unk_04;             /* +0x04 */
    FbWaveGroup *groups;      /* +0x08 */
    void *unk_0c;             /* +0x0c */
    FbWaveEntry *entries;     /* +0x10 */
    void *unk_14;             /* +0x14 */
    u32 *epoch_ptr;           /* +0x18 */
} FbWaveManager;

typedef struct FbKillPayload {
    u32 owner;                /* +0x00 */
    u8 pad_04[5];             /* +0x04 */
    s8 hit_part;              /* +0x09 */
    u8 pad_0a[2];             /* +0x0a */
} FbKillPayload;

typedef struct FbKillPacket {
    u32 header;               /* +0x00 */
    u32 entity_key;           /* +0x04 */
    u32 amount : 14;
    u32 epoch  : 8;
    u32 kind   : 4;
    u32 mode   : 4;
    u32 is_ik  : 1;
    u32 no_num : 1;
    FbKillPayload payload;    /* +0x0c */
} FbKillPacket;

typedef struct FbKillChild {
    void **vtable;            /* +0x00 */
    u8 pad_04[0x28];          /* +0x04 */
    u32 flags;                /* +0x2c */
} FbKillChild;

typedef struct FbKillStats {
    u8 pad_00[0x14];          /* +0x00 */
    s16 exp_val;              /* +0x14 */
} FbKillStats;

typedef struct FbKillEntity {
    u8 pad_00[8];             /* +0x00 */
    u32 flags;                /* +0x08 */
    u8 pad_0c[4];             /* +0x0c */
    FbKillChild *child;       /* +0x10 */
    s8 **species_ptr;         /* +0x14 */
    FbKillStats stats;        /* +0x18 */
    u8 pad_2e[0x36];          /* +0x2e */
    u8 buff_mgr[4];           /* +0x64 */
} FbKillEntity;

extern FbWaveEntry *FUN_020511f4(FbWaveManager *, u32);
extern int FUN_020510dc(FbWaveEntry *);
extern int FUN_020514ac(FbWaveGroup *);
extern void FUN_0205120c(FbWaveManager *, u32, int);
extern void FUN_0207f4fc(void *);
extern u32 FUN_02084cc0(void *);
extern void FUN_020368b0(FbKillEntity *, int, u32, u32, int);
extern void FUN_020366e4(FbKillEntity *);
extern void FUN_020369c8(FbKillEntity *, int, int, int);
extern u32 FUN_020855bc(u32);
extern void FUN_020a1158(int);

#ifdef FB_SELF_020514DC
struct FbKillPlayer {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual void AddExp(s16);
    u8 pad_04[0x76];
    u8 level;
};
extern FbKillPlayer *DAT_02108d04;
static inline int fb_kill_is_bit(u32 v, u32 m) { return (v & m) ? 1 : 0; }
static inline int fb_kill_to_bool(u32 v) { return v ? 1 : 0; }
#define FB_AS_KILL_ENTITY(p)            ((FbKillEntity *)(p))
#define FB_KILL_CHILD_ON_DEAD(c, p)     (((void (*)(FbKillChild *, FbKillPayload *))(c)->vtable[5])((c), (p)))
#define FB_EXP_SHARE_SCALE(exp)         ((int)(((long long)(exp) * 0xccd + 0x800) >> 12))
#endif

/* =========================================================================
 * Wave 5 (ARM 0x02053078 .. 0x02060dd0): WM, CARD, MATH, FS, GX, MB
 * ========================================================================= */

#ifdef FB_SELF_020605C4
#pragma opt_common_subs off
#endif
#ifdef FB_SELF_02056990
#pragma optimize_for_size on
#endif

/* --- FUN_02053078: WM_OnFifoRecv --- */
#define WM_OnFifoRecv                   FUN_02053078
#define g_FbWmWorkBuf                   UNK_02110b00
#define g_FbWmPortEventBuf              UNK_02110b50
#define g_FbWmPortMacBuf                UNK_02110b64
#define g_FbWmPortPayloadBuf            UNK_02110b74
#define FbDC_InvalidateRange            FUN_020673d4
#define FbDC_FlushRange                 FUN_020673f0
#define FbOs_Terminate                  FUN_02068728
#define FbWm_FinishEnd                  FUN_02052d74
#define FbWm_ReleaseFifoBuf             FUN_02053424
#define FbMi_CpuFill8                   FUN_020656b8
#define FbMi_CpuCopy8                   FUN_02065774
#define FbMi_CpuCopy16                  FUN_020654dc
#define FbMi_CpuFill16                  FUN_020654b4

typedef void (*FbWmCallbackFn)(void *);

typedef struct FbWmState {
    u8 pad_00[4];
    void *status;               /* +0x04 */
    u8 pad_08[8];
    void *fifo7to9;             /* +0x10 */
    u16 pad_14;
    u16 pwr_mgt_mode;           /* +0x16 */
    FbWmCallbackFn cb_table[44];/* +0x18 */
    FbWmCallbackFn ind_cb;      /* +0xc8 */
    FbWmCallbackFn port_cb[16]; /* +0xcc */
    void *port_cb_arg[16];      /* +0x10c */
    u32 connected_aid_bitmap;   /* +0x14c */
    u16 my_aid;                 /* +0x150 */
} FbWmState;

extern u8 UNK_02110b00[];
extern u8 UNK_02110b50[];
extern u8 UNK_02110b64[];
extern u8 UNK_02110b74[];
extern void FUN_020673d4(void *, int);
extern void FUN_020673f0(void *, int);
extern void FUN_02068728(void);
extern void FUN_02052d74(void);
extern void FUN_02053424(void);
extern void FUN_020656b8(void *, int, u32);
extern void FUN_02065774(const void *, void *, u32);
extern void FUN_020654dc(const void *, void *, u32);
extern void FUN_020654b4(int, void *, int);

#define FB_WM_STATE_PTR()               ((FbWmState *)(*(u32 *)(UNK_02110b00 + 4)))
#define FB_WM_CALL_CB(fn, arg)          (((FbWmCallbackFn)(fn))((arg)))

/* --- FUN_02054c94: WM_StepDataSharing --- */
#define WM_StepDataSharing              FUN_02054c94
#define FbWm_CheckState                 FUN_02052fe4
#define FbWm_SetMPDataToPort            FUN_02054680
#define FbWm_GetAid                     FUN_02053464
#define FbWm_GetConnectedBitmap         FUN_02053494
#define FbWm_OnDsSendDone               FUN_02054fdc
#define FbWm_DsUpdateRecv               FUN_020553a0
#define FbWm_DsStoreSend                FUN_020552d4

typedef struct FbWmDataSharingInfo {
    u8 ds[4][512];
    u16 seq_num[4];
    u16 write_index;
    u16 send_index;
    u16 read_index;
    u16 aid_bitmap;
    u16 data_length;
    u16 station_number;
    u16 data_set_length;
    u16 port;
    u16 double_mode;
    u16 current_seq_num;
    u16 state;
} FbWmDataSharingInfo;

extern int FUN_02052fe4(int, ...);
extern int FUN_02054680(void (*)(void *), void *, void *, u32, u16, u16, u16);
extern u32 FUN_02053464(void);
extern u32 FUN_02053494(void);
extern void FUN_02054fdc(void *);
extern void FUN_020553a0(void *, int);
extern void FUN_020552d4(void *, int, const void *);

/* --- FUN_02055c78: CARD_IdentifyBackupCore --- */
#define CARD_IdentifyBackupCore         FUN_02055c78
#define g_FbCardCommonPtr               UNK_021116a0
extern u32 *UNK_021116a0;

/* --- FUN_02056990: CARD_ReadRomAsyncCore --- */
#define CARD_ReadRomAsyncCore           FUN_02056990
#define g_FbCardRomWork                 DAT_021116a0
#define g_FbCardRomDmaState             DAT_02111ce0
#define g_FbCardRomOffset               DAT_02111cc0
#define g_FbOsThreadInfo                DAT_021181a0
#define FbCard_InitCheck                FUN_02055b28
#define FbOs_DisableInterrupts          FUN_020683d4
#define FbOs_SleepThread                FUN_020669dc
#define FbOs_RestoreInterrupts          FUN_020683e8
#define FbMi_WaitDma                    FUN_02065078
#define FbCard_TryFastDmaRead           FUN_02056620
#define FbCard_WaitRomAsync             FUN_02056aec
#define FbCard_SetTask                  FUN_020558bc
#define FbCard_RomReadTask              FUN_020568f8

typedef struct FbCardRomWork {
    s32 pad_00[7];
    s32 src_offset;             /* +0x1c */
    s32 dst_addr;               /* +0x20 */
    s32 length;                 /* +0x24 */
    u32 dma_channel;            /* +0x28 */
    s32 pad_2c[3];
    s32 callback;               /* +0x38 */
    s32 callback_arg;           /* +0x3c */
    s32 pad_40[49];
    s32 cur_thread;             /* +0x104 */
    s32 pad_108;                /* +0x108 */
    s32 thread_queue;           /* +0x10c */
    s32 pad_110;                /* +0x110 */
    volatile s32 flags;         /* +0x114 */
} FbCardRomWork;

typedef struct FbOsThreadState {
    s32 unk_00;
    s32 current;
} FbOsThreadState;

extern char DAT_02111ce0[];
extern FbCardRomWork DAT_021116a0;
extern s32 DAT_02111cc0;
extern FbOsThreadState DAT_021181a0;
extern void FUN_02055b28(void);
#ifdef FB_SELF_0206B994
extern u32 FUN_020683d4(void);
extern void FUN_020669dc(void *);
extern void FUN_020683e8(u32);
#else
extern int FUN_020683d4(void);
extern void FUN_020669dc(void *);
extern void FUN_020683e8(int);
#endif
extern void FUN_02065078(u32);
extern int FUN_02056620(void *);
extern void FUN_02056aec(void);
extern void FUN_020558bc(void (*)(void *));
extern void FUN_020568f8(void *);

/* --- FUN_020580d0: MATH_CalcHMACSHA1 --- */
#define MATH_CalcHMACSHA1               FUN_020580d0
#define FbSha1_Init                     FUN_02057d30
#define FbSha1_Update                   FUN_02057d80
#define FbSha1_GetHash                  FUN_02057ed4
#define FbMath_CalcHmacCore             FUN_02058164

typedef struct FbHmacCtx {
    s32 digest_len;
    s32 block_len;
    void *hash_ctx_buf;
    void *digest_buf;
    void *init_fn;
    void *update_fn;
    void *finish_fn;
} FbHmacCtx;

extern void FUN_02057d30(void);
extern void FUN_02057d80(void);
extern void FUN_02057ed4(void);
extern int FUN_02058164(int, int, int, int, int, FbHmacCtx *);

/* --- FUN_02058afc / FUN_02058ce0: FS_SeekDirPath / FS_GetPathNameCore --- */
#define FS_SeekDirPath                  FUN_02058afc
#define FS_GetPathNameCore              FUN_02058ce0
#define g_FbFsColonSlash                DAT_020f96d0
#define FbFs_InitFile                   FUN_02059cd4
#define FbFs_SendCommand                FUN_0205860c
#define FbFs_SeekDirById                FUN_020588ac
#define FbFs_CompareName                FUN_0205879c

typedef struct FbFsArchive {
    u32 pack;
} FbFsArchive;

typedef struct FbFsDirPos {
    FbFsArchive *arc;
    u16 own_id;
    u16 index;
    u32 pos;
} FbFsDirPos;

typedef struct FbFsFileID {
    FbFsArchive *arc;
    u32 file_id;
} FbFsFileID;

typedef struct FbFsDirEntry {
    union {
        FbFsFileID file_id;
        FbFsDirPos dir_id;
    };
    u32 is_directory;
    u32 name_len;
    u8 name[128];
} FbFsDirEntry;

typedef struct FbFsFile {
    void *prev;
    void *next;
    FbFsArchive *arc;
    volatile u32 stat;
    u32 command;
    u32 error;
    u8 pad_18[8];
    union {
        struct {
            u32 own_id;
            u32 top;
            u32 bottom;
            u32 pos;
        } file;
        struct {
            FbFsDirPos pos;
            u32 parent;
        } dir;
    } prop;
    union {
        struct {
            FbFsDirEntry *p_entry;
            u32 skip_string;
        } readdirentry;
        struct {
            u8 *buf;
            u32 buf_len;
            u16 total_len;
            u16 dir_id;
        } getpath;
        struct {
            FbFsDirPos pos;
            const u8 *path;
            s32 find_directory;
            union {
                FbFsFileID *file;
                FbFsDirPos *dir;
            } result;
        } findpath;
    } arg;
} FbFsFile;

extern const char DAT_020f96d0[];
extern void FUN_02059cd4(void *);
extern int FUN_0205860c(void *, int);
extern int FUN_020588ac(void *, u32);
extern int FUN_0205879c(const u8 *, const u8 *, u32);

static inline int fb_is_not_path_sep(int c) {
    int ok = 0;
    if (c != 0 && c != '/' && c != '\\')
        ok = 1;
    return ok;
}
static inline int fb_fs_is_dir(const FbFsFile *file) {
    int is_dir = (file->stat & 0x20) ? 1 : 0;
    return is_dir;
}
static inline u32 fb_fs_archive_name_len(const FbFsArchive *arc) {
    u32 pack = arc->pack;
    if (pack <= 0xff)
        return 1;
    else if (pack <= 0xff00)
        return 2;
    else
        return 3;
}

/* --- FUN_0205da14 / FUN_0205dae0: GX_SetBankForSubBG / GX_SetBankForSubBGExtPltt --- */
#define GX_SetBankForSubBG              FUN_0205da14
#define GX_SetBankForSubBGExtPltt       FUN_0205dae0
#define g_FbVramBankState               DAT_0211259c
#define FbGx_CommitVramBanks            FUN_0205cfdc

extern u16 DAT_0211259c[];
extern void FUN_0205cfdc(u16);

#define FB_REG_VRAMCNT_C                (*(volatile u8 *)0x04000242)
#define FB_REG_VRAMCNT_D                (*(volatile u8 *)0x04000243)
#define FB_REG_VRAMCNT_H                (*(volatile u8 *)0x04000248)
#define FB_REG_VRAMCNT_I                (*(volatile u8 *)0x04000249)

/* --- FUN_02060124 / FUN_020605c4 / FUN_02060dd0: MB Parent State & Block Send --- */
#define MB_OnWmEvent                    FUN_02060124
#define MB_HandleChildPacket            FUN_020605c4
#define MB_SendNextBlock                FUN_02060dd0
#define g_FbMbWorkPtr                   DAT_021180ac
#define g_FbMbReadyMask                 DAT_021125f4
#define FbMb_NotifyState                FUN_020600b0
#define FbMb_ResetChildBuf              FUN_02064a84
#define FbMb_HandleChildReq             FUN_02060aa8
#define FbMb_OnBeaconTimeout            FUN_0206106c
#define FbMb_UpdateBeaconEntries        FUN_020621a4
#define FbMb_GetSendParamA              FUN_020644b4
#define FbMb_GetSendParamB              FUN_020644c8
#define FbMb_GetSendParamC              FUN_020644dc
#define FbMb_SendBeaconFrame            FUN_020622d0
#define FbMb_SetError                   FUN_02061294
#define FbMi_CpuFill32                  FUN_0206557c
#define FbMb_DecodeChildHeader          FUN_02064b4c
#define FbMb_UpdateBlockAck             FUN_02061268
#define FbMb_PrepareSlot                FUN_020611ec
#define FbMb_CalcNextSegment            FUN_02061d64
#define FbMb_EncodeBlockHeader          FUN_02064ac8
#define FbMb_ReadCacheBlock             FUN_02064610
#define FbMb_IsTaskBusy                 FUN_02064870
#define FbMb_CacheLoadTask              FUN_02060d2c
#define FbMb_ScheduleTask               FUN_02064888
#define FbMb_SendMpBlock                FUN_02061f90

typedef struct FbMbPeerInfo {
    u8 lo : 4;
    u8 hi : 4;
    u8 rest[21];
} FbMbPeerInfo;

typedef struct FbMbEventData {
    u16 api_id;
    u16 err_code;
    u8 pad_04[12];
    u16 aid;
} FbMbEventData;

typedef struct FbMbChildPayload {
    u32 game_id;
    u8 user_info[22];
    u16 req_param;
    u8 file_no;
} FbMbChildPayload;

typedef struct FbMbDecodedHdr {
    u8 cmd;
    u8 pad_01;
    u16 ack_index;
    u32 rest[4];
} FbMbDecodedHdr;

typedef struct FbMbCacheRec {
    u32 offset;
    s32 size;
    u32 dst;
    u32 state;
} FbMbCacheRec;

typedef struct FbMbCacheOwner {
    u32 count;
    u32 pad_04[11];
    FbMbCacheRec recs[4];
} FbMbCacheOwner;

typedef struct FbMbTask {
    u32 pad_00[4];
    FbMbCacheRec *rec;
    FbMbCacheOwner *owner;
} FbMbTask;

typedef struct FbMbGroupSlot {
    u8 buf[0x4d4];            /* +0x000 */
    u8 *resource;             /* +0x4d4 */
    u32 pad_4d8;              /* +0x4d8 */
    u16 poll_counter;         /* +0x4dc */
    u16 ack_cursor;           /* +0x4de */
    u16 ready_mask;           /* +0x4e0 */
    u16 member_mask;          /* +0x4e2 */
    u16 dirty_mask;           /* +0x4e4 */
    u8 active_legacy;         /* +0x4e6 */
    u8 pad_4e7[0xbd];         /* +0x4e7..+0x5a3 */
    u32 seg_base[7];          /* +0x5a4 */
    u16 cur_block;            /* +0x5c0 */
    u16 field_4a;             /* +0x5c2 */
    u16 send_mask;            /* +0x5c4 */
    u16 pad_5c6;              /* +0x5c6 */
    u16 pad_5c8;              /* +0x5c8 */
    u8 slot_active;           /* +0x5ca */
    u8 pad_5cb;               /* +0x5cb */
    FbMbCacheOwner *owner;    /* +0x5cc */
    u32 *seg_addr;            /* +0x5d0 */
} FbMbGroupSlot;              /* 0x5d4 bytes */

typedef struct FbMbSegResult {
    u32 start;
    u32 length;
    u32 position;
    u8 segment;
} FbMbSegResult;

typedef struct FbMbBlockHeader {
    u8 kind;
    u8 unused_pad;
    u16 slot;
    u16 index;
} FbMbBlockHeader;

#ifdef FB_SELF_02060DD0
typedef struct FbMbSendSlot {
    u8 pad_00[0x5a4];
    u32 seg_base[7];
    u16 cur_block;
    u16 field_4a;
    u16 send_mask;
    u16 pad_4e;
    u16 pad_50;
    u8 active;
    u8 pad_53;
    FbMbCacheOwner *owner;
    u32 *seg_addr;
} FbMbSendSlot;
typedef struct FbMbSendState {
    u8 pad_00[0x1524];
    u8 enabled;
    u8 cur;
    u8 pad_1526[0x262];
    FbMbSendSlot slots[16];
    u8 pad_tail[0x7ce0 - 0x1788 - 16 * 0x5d4];
    FbMbTask task;
} FbMbSendState;
extern FbMbSendState *DAT_021180ac;
#define FB_MB_CONST_STATE()             ((const FbMbSendState *)DAT_021180ac)
#elif defined(FB_SELF_0206181C)
typedef struct FbMbPoolSlot {
    u8 record[0xe4];          /* +0x000 */
    u8 beacon_buf[0x4b3];     /* +0x0e4 */
    u8 serial;                /* +0x597 */
    u8 pad_598;               /* +0x598 */
    u8 slot_id;               /* +0x599 */
    u8 pad_59a[10];           /* +0x59a */
    u8 seg_table[0x14];       /* +0x5a4 */
    u8 *resource;             /* +0x5b8 */
    u8 *settings;             /* +0x5bc */
    u8 pad_5c0[6];            /* +0x5c0 */
    u16 init_mask;            /* +0x5c6 */
    u8 pad_5c8[2];            /* +0x5c8 */
    u8 active;                /* +0x5ca */
    u8 pad_5cb;               /* +0x5cb */
    u8 *cache_info;           /* +0x5cc */
    u8 *seg_addrs;            /* +0x5d0 */
} FbMbPoolSlot;
typedef struct FbMbPool {
    u8 pad_00[0x1300];
    u8 parent_info[0x224];    /* +0x1300 */
    u8 count;                 /* +0x1524 */
    u8 pad_1525[0x263];
    FbMbPoolSlot slots[16];   /* +0x1788 */
    u8 pad_74c8[0x18];
    u8 cache_buf[0x800];      /* +0x74e0 */
    u8 task_work[0x100];      /* +0x7ce0 */
} FbMbPool;
extern FbMbPool *DAT_021180ac;
#else
typedef struct FbMbWork {
    u8 pad_00[0x1340];
    FbMbPeerInfo peers[15];   /* +0x1340 */
    u16 peer_param[15];       /* +0x148a */
    u32 peer_game_id[15];     /* +0x14a8 */
    void (*callback)(u32, u32, void *); /* +0x14e4 */
    u32 peer_phase[15];       /* +0x14e8 */
    u8 pad_1524[2];
    s8 peer_group[15];        /* +0x1526 */
    u8 active_count;          /* +0x1535 */
    u16 active_mask;          /* +0x1536 */
    u8 pad_1538[0x21c];
    u16 peer_cmd[15];         /* +0x1754 */
    u8 pad_1772[0xfa];
    struct {
        u8 buf[0x4d4];
        u8 *resource;
        u32 pad_4d8;
        u16 poll_counter;
        u16 ack_cursor;
        u16 ready_mask;
        u16 member_mask;
        u16 dirty_mask;
        u8 active;
        u8 pad[0xed];
    } groups[16];             /* +0x186c */
} FbMbWork;
extern FbMbWork *DAT_021180ac;
#define FB_MB_GROUP_U16_AT(off, field_off) (*(u16 *)((u8 *)DAT_021180ac + (off) + (field_off)))
#endif

extern u32 DAT_021125f4;
extern void FUN_020600b0(u32, u32, void *);
extern u32 FUN_02064a84(u32);
extern void FUN_02060aa8(void *);
extern void FUN_0206106c(void);
extern void FUN_020621a4(void *, void *, u32, u32);
extern u32 FUN_020644b4(void);
extern u32 FUN_020644c8(void);
extern u32 FUN_020644dc(void);
extern void FUN_020622d0(u32, u32, u32);
extern void FUN_02061294(u32, u32);
extern void FUN_0206557c(u32, void *, u32);
extern u8 *FUN_02064b4c(u8 *, void *, u16);
extern u32 FUN_02061268(u16, u16);
extern void FUN_020611ec(u32);
extern int FUN_02061d64(FbMbSegResult *, u32 *, u32, void *);
extern u8 *FUN_02064ac8(FbMbBlockHeader *, void *);
extern int FUN_02064610(FbMbCacheOwner *, u32, u8 *, u32);
extern int FUN_02064870(FbMbTask *);
extern u32 FUN_02060d2c(FbMbTask *);
extern void FUN_02064888(FbMbTask *, u32 (*)(FbMbTask *), int, u32);
extern u32 FUN_02061f90(u32, u32, void *);

/* =========================================================================
 * Wave 6 (ARM 0x0206132c .. 0x0206c83c): MB, OS, RTC, TP, PM, STD
 * ========================================================================= */

#ifdef FB_SELF_0206327C
#pragma opt_common_subs off
#pragma opt_propagation off
#endif

/* --- FUN_0206132c: MB_ReadSegment --- */
#define MB_ReadSegment                  FUN_0206132c
#define g_FbMbRomArcName                DAT_020f96f0
#define g_FbMbRelocPatchTable           DAT_020f96ec
#define g_FbMbArm9StubAddr              DAT_02000aac
#define FbFs_ReadFile                   FUN_0205a150
#define FbFs_SeekFile                   FUN_0205a160
#define FbFs_FindArchive                FUN_020596a4
#define FbFs_OpenFileDirect             FUN_02059efc
#define FbFs_CloseFile                  FUN_02059ffc
#define FbMb_InitCache                  FUN_02064594
#define FbMb_RegisterCacheRange         FUN_020645a8
#define FbMb_PatchRelocRange            FUN_020617a4
#define FbDC_FlushRangeAlt              FUN_0206740c

typedef struct FbMbFsFile {
    u32 pad_00[2];
    const s8 *arc_name;       /* +0x08 */
    u32 pad_0c[6];
    u32 top;                  /* +0x24 */
    u32 pad_28;               /* +0x28 */
    u32 pos;                  /* +0x2c */
    u32 pad_30[6];            /* +0x30..0x48 */
} FbMbFsFile;

typedef struct FbMbRelocInfo {
    u32 base;
    s32 dst;
    s32 src;
    u32 size;
} FbMbRelocInfo;

typedef struct FbMbRomHeader {
    u32 pad_00[8];
    u32 main_rom_offset;      /* +0x20 */
    u32 main_entry;           /* +0x24 */
    u32 main_ram_address;     /* +0x28 */
    u32 main_size;            /* +0x2c */
    u32 sub_rom_offset;       /* +0x30 */
    u32 sub_entry;            /* +0x34 */
    u32 sub_ram_address;      /* +0x38 */
    u32 sub_size;             /* +0x3c */
    u32 pad_40[8];
    u32 flags_60;             /* +0x60 */
    u32 pad_64[7];
    u32 rom_size;             /* +0x80 */
} FbMbRomHeader;

typedef struct FbMbSegInfo {
    u32 pad_00[4];
    u8 name[4];               /* +0x10 */
    s32 name_len;             /* +0x14 */
    const s8 *arc;            /* +0x18 */
    u32 pad_1c[11];
    u32 buf_48;               /* +0x48 */
} FbMbSegInfo;

extern u8 DAT_020f96f0[];
extern const u32 *DAT_020f96ec;
extern u8 DAT_02000aac[];
extern int FUN_0205a150(void *, void *, u32);
extern int FUN_0205a160(void *, u32, int);
extern void *FUN_020596a4(const void *, int);
extern int FUN_02059efc(void *, void *, u32, u32, u32);
extern int FUN_02059ffc(void *);
extern void FUN_02064594(void *);
extern void FUN_020645a8(void *, u32, u32, void *, int);
extern void FUN_020617a4(FbMbRelocInfo *, u32, u32, int);
extern void FUN_0206740c(void *, u32);

#define FB_MB_OWN_ROM_HDR()             ((const FbMbRomHeader *)0x027ffe00)
#define FB_AS_MB_ROM_HDR(p)             ((FbMbRomHeader *)(p))
#define FB_AS_MB_SEG_INFO(p)            ((FbMbSegInfo *)(p))
#define FB_MB_CERT_SIZE                 0x88
#define FB_MB_CACHE_PAGE_SIZE           0x4400
#define FB_MB_CACHE_PAGE2_SIZE          0x8800
#define FB_MB_RES_KEY_OFF               0x1c
#define FB_MB_REC_KEY_OFF               0xc4
#define FB_MB_CACHE_INFO_OFF            0x1e8
#define FB_MB_SEG_ADDRS_OFF             0x258

/* --- FUN_0206181c: MB_RegisterFile --- */
#define MB_RegisterFile                 FUN_0206181c
#define g_FbMbFileSerial                DAT_021125f8
#define FbMb_IsParentActive             FUN_0206453c
#define FbMb_IsTaskThreadRunning        FUN_02064840
#define FbMb_BuildDownloadHeader        FUN_02061aac
#define FbMb_BuildSegTable              FUN_02061c98
#define FbMb_InitBeaconBuf              FUN_02062014
#define FbMb_FinalizeBeacon             FUN_0206223c
#define FbMb_StartTaskThread            FUN_0206485c
#define FbMb_InitCachePool              FUN_020647c0

extern u8 DAT_021125f8;
extern int FUN_0206453c(void);
extern int FUN_02064840(void);
extern void FUN_02061aac(void *, void *);
extern int FUN_02061c98(void *, void *);
extern void FUN_02062014(void *, void *, void *);
extern void FUN_0206223c(void *);
extern void FUN_0206485c(void *);
extern void FUN_020647c0(void *, u32);

/* --- FUN_020629b4 / FUN_0206327c: MB_ParentWmCallback / MB_ChildWmCallback --- */
#define MB_ParentWmCallback             FUN_020629b4
#define MB_ChildWmCallback              FUN_0206327c
#define g_FbMbGlobals                   DAT_021180a0
#define g_FbMbWmParams                  DAT_020f96f4
#define FbMb_OnParentInitDone           FUN_02062920
#define FbMb_OnWmEndDone                FUN_02062970
#define FbMb_CheckWmResult              FUN_0206455c
#define FbOs_SpinWait                   FUN_02068444
#define FbWm_SetParentParameter         FUN_02053dfc
#define FbWm_SetLifeTime                FUN_02055748
#define FbWm_StartParent                FUN_02053f28
#define FbMb_IsMpReady                  FUN_020628c0
#define FbWm_End                        FUN_02053dbc
#define FbWm_SetIndCallback             FUN_02053508
#define FbWm_SetPortCallback            FUN_020534c4
#define FbWm_StartMPEx                  FUN_02054574
#define FbMi_DmaCopy32                  FUN_02064e48
#define FbMb_ResetScanChannel           FUN_0206411c
#define FbMb_ChildIndCallback           FUN_0206320c
#define FbWm_SetBeaconIndication        FUN_02055798
#define FbWm_StartScan                  FUN_02053fd4
#define FbMb_AdvanceScanChannel         FUN_02062850
#define FbWm_StartConnectEx             FUN_02054250

typedef struct FbMbCopy128 {
    u32 w[32];
} FbMbCopy128;

typedef struct FbMbScanParam {
    u8 *scan_buf;
    u16 channel;
    u16 max_channel_time;
    u8 bssid[6];
    u16 pad_0e;
} FbMbScanParam;

typedef struct FbMbParentWork {
    u8 pad_00[0x131c];
    u32 mp_starting;          /* +0x131c */
    u32 reset_flag;           /* +0x1320 */
    u8 pad_1324[0x14e8 - 0x1324];
    u32 child_states[15];     /* +0x14e8 */
    u8 pad_1524[0x74c8 - 0x14e8 - 60];
    u32 single_wait_flag;     /* +0x74c8 */
} FbMbParentWork;

typedef struct FbMbScanRecord {
    u8 pad_00[0xc0];
    u8 info[0xa];
    u8 bssid[6];
    u8 pad_d0[0x26];
    u16 game_info_len;        /* +0xf6 */
    FbMbCopy128 game_info;    /* +0xf8 */
    u8 pad_178[8];
} FbMbScanRecord;

typedef struct FbMbChildState {
    u8 pad_00[0x40];
    u8 mp_buf[0x400];         /* +0x040 */
    u8 scan_buf[0xc0];        /* +0x440 */
    u32 unk_500;              /* +0x500 */
    u32 mp_recv_buf;          /* +0x504 */
    u32 unk_508;              /* +0x508 */
    u8 mp_busy;               /* +0x50c */
    u8 pad_50d[0xb];
    u16 send_size;            /* +0x518 */
    u16 recv_size;            /* +0x51a */
    void (*cb)(int, void *);  /* +0x51c */
    void *connect_target;     /* +0x520 */
    u16 pad_524;
    u16 ending_flag;          /* +0x526 */
    u16 mp_started;           /* +0x528 */
    u16 connected_mask;       /* +0x52a */
    u16 mp_freq;              /* +0x52c */
    u8 pad_52e[0xb2];
    u16 count;                /* +0x5e0 */
    u16 aid;                  /* +0x5e2 */
    u32 scanning;             /* +0x5e4 */
    u32 auto_chan;            /* +0x5e8 */
    s32 last_idx;             /* +0x5ec */
    u8 pad_5f0[0x10];
    FbMbScanRecord records[16]; /* +0x600 */
} FbMbChildState;

#ifdef FB_SELF_0206327C
typedef struct FbMbGlobals {
    u16 dma_no;
    u16 pad_02;
    u32 pad_04;
    u8 *state;
    u8 *work;
    u32 pad_10[4];
    FbMbScanParam scan;
} FbMbGlobals;
extern FbMbGlobals DAT_021180a0;
extern u16 DAT_020f96f4[];
#define FB_MB_CHILD_STATE()             ((FbMbChildState *)DAT_021180a0.state)
#define FB_MB_VOL_CONNECT_TARGET(s)     (*(void *volatile *)&(s)->connect_target)
#define FB_MB_COPY128_AT(p, off)        (*(FbMbCopy128 *)((p) + (off)))
#else
typedef struct FbMbGlobals {
    s32 a;
    s32 b;
    char *state;
    FbMbParentWork *work;
} FbMbGlobals;
extern FbMbGlobals DAT_021180a0;
extern char DAT_020f96f4[];
#define FB_MB_PARENT_CB(s, ev, p)       (((void (*)(int, void *))(*(u32 *)((s) + 0x51c)))((ev), (void *)(p)))
#define FB_MB_VOL_PARENT_STATE()        (((volatile FbMbGlobals *)&DAT_021180a0)->state)
#endif

extern void FUN_02062920(void);
extern void FUN_02062970(void *);
extern void FUN_0206455c(int, int);
extern void FUN_02068444(u32);
extern int FUN_02053dfc(void *, void *);
extern int FUN_02055748(void *, int);
extern int FUN_02053f28(void *, u32);
extern int FUN_020628c0(void);
extern int FUN_02053dbc(void *);
extern int FUN_02053508(int, void *, int);
extern int FUN_020534c4(void *);
extern int FUN_02054574(void *, u32, u32, void *, u32, u16, int, int, int, int, int);
extern void FUN_02064e48(u32, void *, void *, u32);
extern void FUN_0206411c(void);
extern void FUN_0206320c(void);
extern int FUN_02055798(void *, int, int, int, int);
extern int FUN_02053fd4(void *, void *);
extern int FUN_02062850(void *);
extern int FUN_02054250(void *, void *, int, int, int);

#ifdef FB_SELF_0206327C
static inline void fb_mb_child_update_scan(FbMbChildState *state, u8 *packet, FbMbScanRecord *recs) {
    int slot_idx;

    for (slot_idx = 0; slot_idx < state->count; slot_idx++) {
        int m1, m2, m3, m4, m5;
        m5 = 0;
        m1 = 0;
        m4 = 0;
        m3 = 0;
        m2 = 0;

        if (packet[10] == recs[slot_idx].bssid[0] && packet[11] == recs[slot_idx].bssid[1])
            m1 = 1;
        if (m1 && packet[12] == recs[slot_idx].bssid[2])
            m2 = 1;
        if (m2 && packet[13] == recs[slot_idx].bssid[3])
            m3 = 1;
        if (m3 && packet[14] == recs[slot_idx].bssid[4])
            m4 = 1;
        if (m4 && packet[15] == recs[slot_idx].bssid[5])
            m5 = 1;
        if (m5) {
            recs[slot_idx].game_info_len = FB_U16_AT(packet, 0x36);
            recs[slot_idx].game_info = FB_MB_COPY128_AT(packet, 0x38);
            FbDC_InvalidateRange(&state->records[slot_idx], 0xc0);
            FbMi_DmaCopy32(g_FbMbGlobals.dma_no, state->scan_buf, &state->records[slot_idx], 0xc0);
            state->last_idx = slot_idx;
            return;
        }
    }
    if (slot_idx < 16) {
        state->count = FB_U16(slot_idx + 1);
        FbMi_CpuCopy16(packet, &recs[slot_idx].info, 0xb8);
        FbDC_InvalidateRange(&state->records[slot_idx], 0xc0);
        FbMi_DmaCopy32(g_FbMbGlobals.dma_no, state->scan_buf, &state->records[slot_idx], 0xc0);
        state->last_idx = slot_idx;
    }
}
#endif

/* --- FUN_02066300: OSi_InsertThreadToList --- */
#define OSi_InsertThreadToList          FUN_02066300
typedef struct FbThreadQueue {
    u32 head;
    u32 tail;
} FbThreadQueue;
#define FB_THREAD_PRIO(node)            (*(u32 *)((node) + 0x70))
#define FB_THREAD_PREV(node)            (*(u32 *)((node) + 0x7c))
#define FB_THREAD_NEXT(node)            (*(u32 *)((node) + 0x80))

/* --- FUN_02068cd4: RTCi_PxiCallback --- */
#define RTCi_PxiCallback                FUN_02068cd4
#define g_FbRtcWork                     UNK_021185a4
#define FbRtc_BcdToBin                  FUN_02069224
#define FbRtc_CalcDayOfWeek             FUN_02069434
#define FbRtc_WriteStatus2Async         FUN_020692ec

typedef void (*FbRtcCallbackFn)(s32 result, void *arg);
typedef void (*FbRtcInterruptFn)(void);

typedef struct FbRtcWork {
    u32 init;
    u32 pad_04;
    u32 pad_08;
    u32 lock;
    FbRtcCallbackFn callback;
    void *buffer[2];
    void *callback_arg;
    u32 sequence;
    u32 index;
    FbRtcInterruptFn interrupt;
} FbRtcWork;

typedef struct FbRtcRawDate {
    u32 year : 8;
    u32 month : 5;
    u32 dummy0 : 3;
    u32 day : 6;
    u32 dummy1 : 2;
    u32 week : 3;
    u32 dummy2 : 5;
} FbRtcRawDate;

typedef struct FbRtcRawTime {
    u32 hour : 6;
    u32 dummy0 : 2;
    u32 minute : 7;
    u32 dummy1 : 1;
    u32 second : 7;
    u32 dummy2 : 9;
} FbRtcRawTime;

typedef struct FbRtcRawStatus2 {
    u16 int1_mode : 4;
    u16 dummy0 : 2;
    u16 int2_mode : 1;
    u16 test : 1;
    u16 dummy1 : 8;
} FbRtcRawStatus2;

typedef struct FbRtcRawAlarm {
    u32 week : 3;
    u32 dummy0 : 4;
    u32 we : 1;
    u32 hour : 6;
    u32 dummy1 : 1;
    u32 he : 1;
    u32 minute : 7;
    u32 me : 1;
    u32 dummy2 : 8;
} FbRtcRawAlarm;

typedef union FbRtcRawData {
    struct {
        FbRtcRawDate date;
        FbRtcRawTime time;
    } a;
    struct {
        u16 status1;
        FbRtcRawStatus2 status2;
        FbRtcRawAlarm alarm;
    } b;
} FbRtcRawData;

typedef struct FbRtcDate {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} FbRtcDate;

typedef struct FbRtcTime {
    u32 hour;
    u32 minute;
    u32 second;
} FbRtcTime;

typedef struct FbRtcAlarmParam {
    u32 week;
    u32 hour;
    u32 minute;
    u32 enable;
} FbRtcAlarmParam;

extern FbRtcWork UNK_021185a4;
extern u32 FUN_02069224(u32);
extern u32 FUN_02069434(FbRtcDate *);
extern int FUN_020692ec(void);

#define FB_RTC_RAW                      ((FbRtcRawData *)0x027ffde8)
#define FB_RTC_RAW_DATE_YEAR_BYTE()     ((*(u32 *)&FB_RTC_RAW->a.date) & 0xff)
#define FB_AS_RTC_DATE(p)               ((FbRtcDate *)(p))
#define FB_AS_RTC_TIME(p)               ((FbRtcTime *)(p))
#define FB_AS_RTC_ALARM(p)              ((FbRtcAlarmParam *)(p))

/* --- FUN_0206a718: TPi_PxiCallback --- */
#define TPi_PxiCallback                 FUN_0206a718
#define g_FbTpWork                      DAT_0211a144

typedef struct FbTpData {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} FbTpData;

typedef union FbTpPackedData {
    struct {
        u32 x : 12;
        u32 y : 12;
        u32 touch : 1;
        u32 validity : 2;
        u32 dummy : 5;
    } e;
    u32 raw;
    u16 halfs[2];
} FbTpPackedData;

typedef void (*FbTpRecvCallbackFn)(u32 command, u32 result, u8 index);

typedef struct FbTpWork {
    u32 dummy0;
    FbTpRecvCallbackFn callback;
    FbTpData buf;
    u16 index;
    u16 pad_12;
    FbTpData *sampling_bufs;
    u16 buf_size;
    u8 pad_1a[0x1c];
    u16 state;
    u16 err_flg;
    u16 command_flg;
} FbTpWork;

extern FbTpWork DAT_0211a144;

static inline void fb_tp_copy_from_syswork(FbTpData *dst) {
    FbTpPackedData tmp;
    tmp.halfs[0] = ((volatile u16 *)0x027fffaa)[0];
    tmp.halfs[1] = ((volatile u16 *)0x027fffaa)[1];
    dst->x = tmp.e.x;
    dst->y = tmp.e.y;
    dst->touch = (u8)tmp.e.touch;
    dst->validity = (u8)tmp.e.validity;
}

/* --- FUN_0206b994: PM_GoSleepMode --- */
#define PM_GoSleepMode                  FUN_0206b994
#define g_FbPmSleepCallbacks            UNK_0211a180
#define FbPm_RunCallbackList            FUN_0206be90
#define FbPm_GetLedState                FUN_0206b90c
#define FbPm_SetLcdPowerMode            FUN_0206b7e4
#define FbOs_HaltCpu                    FUN_02068738
#define FbPm_RestoreLcdFull             FUN_0206bbd4
#define FbPm_RestoreLcdBasic            FUN_0206b740
#define FbPm_ForcePowerOff              FUN_0206b8b8
#define FbOs_DisableIrqMask             FUN_02065e30
#define FbOs_SetIrqMask                 FUN_02065dd4
#define FbOs_IsCardIrqEnabled           FUN_02067d94
#define FbCard_IsCartridgePresent       FUN_02057034
#define FbPm_GetLcdPowerState           FUN_0206bcec
#define FbPm_SendSleepCmd               FUN_0206b4dc

extern u8 UNK_0211a180[];
extern void FUN_0206be90(void *);
extern void FUN_0206b90c(int *, int *);
extern void FUN_0206b7e4(int, int);
extern void FUN_02068738(void);
extern void FUN_0206bbd4(int, int, int, int);
extern void FUN_0206b740(int);
extern void FUN_0206b8b8(void);
extern u32 FUN_02065e30(u32);
extern u32 FUN_02065dd4(u32);
extern int FUN_02067d94(void);
extern int FUN_02057034(void);
extern int FUN_0206bcec(void);
extern int FUN_0206b4dc(u16, u16);

#define FB_PM_V16(addr)                 (*(volatile u16 *)(addr))
#define FB_PM_V32(addr)                 (*(volatile u32 *)(addr))
#define FB_PM_DISCARD_IME()             ((void)(*(volatile u16 *)0x04000208))
#define FB_PM_REG_IME                   FB_PM_V16(0x04000208)
#define FB_PM_REG_DISPCNT               FB_PM_V32(0x04000000)
#define FB_PM_REG_SUB_DISPCNT           FB_PM_V32(0x04001000)
#define FB_PM_REG_IF                    FB_PM_V32(0x04000214)
#define FB_PM_SYS_BOOT_TYPE             FB_PM_V16(0x027ffc40)
#define FB_PM_SYS_VBLANK_COUNT          FB_PM_V32(0x027ffc3c)
#define FB_PM_PRE_SLEEP_LIST()          (*(void **)(UNK_0211a180 + 12))
#define FB_PM_POST_SLEEP_LIST()         (*(void **)(UNK_0211a180 + 24))

/* --- FUN_0206c044: STD_TVSScanf --- */
#define STD_TVSScanf                    FUN_0206c044
#define FbStd_IsSpace                   FUN_0206bfc8
#define FbMi_CpuFill32Fast              FUN_02065510
#define FbStd_SetCharsetRange           FUN_0206bff0

extern int FUN_0206bfc8(int);
extern void FUN_02065510(u32, void *, u32);
extern void FUN_0206bff0(u32 *, u32, u32);

#define FB_VA_ARG_4(vl, type)           (*(type *)(((vl) += 4) - 4))
#define FB_SCAN_SET_BIT(bits, ch)       ((bits)[((u32)(ch)) >> 5] |= (1u << (((u32)(ch)) & 31)))
#define FB_SCAN_BIT_AT(bits, uc)        ((int)(((bits)[(uc) >> 5] >> ((uc) & 31)) & 1))
#define FB_IS_SJIS_LEAD(c)              ((((u32)(u8)(c) ^ 0x20) - 0xa1) < 0x3cu)
#define FB_U64_FROM_PTRDIFF(a, b)       ((u64)(long long)((a) - (b)))
#define FB_NEG_U64(v)                   ((u64)-(long long)(v))

/* --- FUN_0206c83c: STD_TVSNPrintf --- */
#define STD_TVSNPrintf                  FUN_0206c83c
#define FbFmt_PutChar                   FUN_0206c760
#define FbFmt_PutRepeat                 FUN_0206c790
#define FbFmt_PutStr                    FUN_0206c7e4

typedef struct FbFmtOutput {
    u32 remaining;
    s8 *cursor;
    s8 *base;
} FbFmtOutput;

extern void FUN_0206c760(FbFmtOutput *, s8);
extern void FUN_0206c790(FbFmtOutput *, s8, int);
extern void FUN_0206c7e4(FbFmtOutput *, const s8 *, int);

#define FB_VA_ARG_ALIGNED(ap, T)        (*(T *)(((ap) += ((sizeof(T) + 3) & ~3)) - ((sizeof(T) + 3) & ~3)))
#define FB_VOL_READ_S8(ptr)             (*(const volatile s8 *)(ptr))
#define FB_U64_SEXT(val)                ((u64)(long long)(val))
#define FB_FMT_HEX_PREFIX_DELTA         0x21

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ARM9_FINAL_B_H */
