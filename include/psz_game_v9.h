/* Clean-room structs, domain constants, helper macros, and symbol bridges for
 * Phantasy Star Zero Batch 20B (ARM9 Thumb 0x02030000..0x0208ffff, 100 funcs).
 */
#ifndef PSZ_GAME_V9_H
#define PSZ_GAME_V9_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Codegen-Neutral Helper Macros (keeps .c bodies free of E1/E2/E4/W7/W9)
 * ========================================================================= */
enum G9BoolEnum {
    G9_BOOL_FALSE = 0,
    G9_BOOL_TRUE  = 1
};

#define G9_SELECT_BOOL(cond)             ((cond) ? 1 : 0)
#define G9_SELECT_NZ(cond)               (((cond) ? 1 : 0) != 0)
#define G9_ENUM_BOOL(cond)               ((cond) ? G9_BOOL_TRUE : G9_BOOL_FALSE)
#define G9_ENUM_BOOL_NZ(expr)            (((expr) != 0) ? G9_BOOL_TRUE : G9_BOOL_FALSE)
#define G9_AS_U8(v)                      ((u8)(v))
#define G9_AS_S8(v)                      ((s8)(v))
#define G9_AS_U16(v)                     ((u16)(v))
#define G9_AS_S16(v)                     ((s16)(v))
#define G9_AS_U32(v)                     ((u32)(v))
#define G9_AS_S32(v)                     ((s32)(v))
#define G9_AS_VOID_PTR(v)                ((void *)(v))
#define G9_AS_U8_PTR(v)                  ((u8 *)(v))
#define G9_AS_S8_PTR(v)                  ((s8 *)(v))
#define G9_AS_CHAR_PTR(v)                ((char *)(v))
#define G9_AS_U16_PTR(v)                 ((u16 *)(v))
#define G9_AS_U32_PTR(v)                 ((u32 *)(v))
#define G9_VOL_LOAD_U8(ref)              (*(volatile u8 *)&(ref))
#define G9_VOL_LOAD_S8(ref)              (*(volatile s8 *)&(ref))
#define G9_VOL_LOAD_U16(ref)             (*(volatile u16 *)&(ref))
#define G9_VOL_LOAD_S32(ref)             (*(volatile s32 *)&(ref))
#define G9_VOL_LOAD_U32(ref)             (*(volatile u32 *)&(ref))
#define G9_VOL_LOAD_PTR(ref)             (*(void *volatile *)&(ref))
#define G9_BYTE_AT(base, off)            ((u8 *)(base) + (off))
#define G9_DEREF_U32(ptr)                (*(u32 *)(ptr))

/* Optional per-file ARM-mode SDK redeclarations (matching twin #pragma thumb off) */
#ifdef G9_USE_ARM_CRT_CLEAR
#pragma thumb off
extern u8 *FUN_0200c938(u8 *dst, int n);
#pragma thumb on
#endif

#ifdef G9_USE_ARM_SNPRINTF
#pragma thumb off
extern int FUN_020038ec(char *dst, u32 size, const char *fmt, ...);
#pragma thumb on
#endif

#ifdef G9_USE_ARM_MTX33
#pragma thumb off
extern void FUN_0205aa80(MtxFx33 *dst);
extern void FUN_0205aed0(const MtxFx33 *a, const MtxFx33 *b, MtxFx33 *ab);
#pragma thumb reset
#elif defined(G9_USE_ARM_MTX_FULL)
#pragma thumb off
extern s32 FUN_0205abe0(const MtxFx33 *src, MtxFx33 *dst);
extern void FUN_0205aa80(MtxFx33 *dst);
extern void FUN_0205aed0(const MtxFx33 *a, const MtxFx33 *b, MtxFx33 *ab);
extern void FUN_0205aaa4(const MtxFx33 *src, void *dst);
extern void FUN_0205b16c(MtxFx43 *dst);
extern void FUN_0205b1c8(const MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z);
extern void FUN_0205b68c(const MtxFx43 *a, const MtxFx43 *b, MtxFx43 *ab);
#pragma thumb reset
#else
extern void FUN_0205aa80(MtxFx33 *dst);
#endif

/* =========================================================================
 * Wave 1: Player Actions, Stats/Level-Up, Models/Textures, Buffs & Effects
 * ========================================================================= */

/* Shared global singletons & tables */
extern void *DAT_02108c84;
extern void *DAT_02108d08;
extern s8 *DAT_02108d04;
extern void *DAT_02108c64;
extern void *DAT_02108cf4;
extern void *DAT_02108d5c;
extern s16 DAT_020ef83c[];
extern s32 DAT_021057d8[];
extern s32 DAT_0210579c[];
extern u8 DAT_0206f055[];

#define g_G9ModelMgr                DAT_02108c84
#define g_G9CharResMgr              DAT_02108d08
#define g_G9LocalPlayer             DAT_02108d04
#define g_G9PartyConfigWords        ((u32 *)DAT_02108c64)
#define g_G9EnemyLookupMgr          DAT_02108cf4
#define g_G9TextTableMgr            DAT_02108d5c
#define g_G9EffectRotSinCos         DAT_020ef83c
#define g_G9G3dBaseMtx              DAT_021057d8
#define g_G9G3dStateWords           DAT_0210579c
#define g_G9HeavyAttackHookAddr     DAT_0206f055

/* Shared game externs (Wave 1) */
extern void *FUN_0208555c(u32 actor_id);
extern s32 FUN_020855bc(u32 actor_id);
extern s32 FUN_02085880(u32 actor_id);
extern void *FUN_0204f3b8(void);
extern void FUN_020b5b10(void *mgr, u32 actor_id, u32 scaled_val);
extern s32 FUN_020390f4(void *actor);
extern void FUN_0206eb28(void *actor, u32 yaw, void *ctx);
extern void FUN_0206eca0(void *actor, u32 yaw, u32 arg);
extern void FUN_0206edc4(void *actor, u32 yaw, u32 arg);
extern void FUN_0206eef0(void *actor, u32 yaw, void *ctx);
#ifdef __cplusplus
struct G9PlayerComboActorU32;
extern void FUN_0203d8c4(struct G9PlayerComboActorU32 *actor);
extern void FUN_0203d99c(struct G9PlayerComboActorU32 *actor);
#else
extern void FUN_0203d8c4(void *actor);
extern void FUN_0203d99c(void *actor);
#endif
extern void FUN_02070870(void *actor, void *target_pos);
extern void *FUN_020384a4(void *actor, u32 weapon_slot);
extern void FUN_02039038(void *actor, u32 part_idx, void *callback);
extern s32 FUN_02039108(void *actor, s32 anim_id, u32 chain_param, s32 blend_mode);
extern void FUN_020ac408(void);
extern s32 FUN_0204c5ec(void *weapon_state);
extern s32 FUN_020b70e8(void *inv, void *item_desc);
extern s32 FUN_0204ea84(void *item_desc, s32 consume_count);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *save_mgr);
extern void FUN_0203e43c(void *actor);
#ifndef G9_SELF_0208D7E4
extern void FUN_0208d7e4(void *net_ctx, u32 actor_id, u32 level, u32 reserved, u32 event_type);
#endif
extern void FUN_02001540(void *dst, s32 fill_byte, u32 size);
extern void *FUN_020352a4(void *mgr, u32 entry_id);
extern void *FUN_020352c0(void *handle);
extern s8 *FUN_02040340(void *text_mgr, u32 text_id);
extern s32 FUN_02044820(void *enemy_obj, u32 selector);
extern s32 FUN_0207f770(void *resist_ctx);
extern s32 FUN_0207f79c(void *resist_ctx, s32 idx);
extern void *FUN_0201d764(void *resource);
extern void *FUN_0201d774(void *resource);
extern u32 FUN_02018984(void *tag, void *mdl_data);
extern void FUN_0207f934(void *status_ctx, void *out_rec);
extern void FUN_0207f960(void *status_ctx, void *in_rec);
extern void *FUN_0203666c(void *effect);
extern void *FUN_02046d94(void *effect, s32 param_a, s32 param_b);
extern void FUN_0207f528(void *status_ctx, s32 slot_type);
extern s32 FUN_02047440(void *effect);
extern s32 FUN_0204771c(void *effect);
extern void FUN_02047cac(void *effect);
extern void FUN_0206e728(void *render_node, void (*cb)(void *));
extern void FUN_0206e738(void *render_node, void *user_ctx);
extern void *FUN_0204daa8(u32 owner_id);
extern s32 FUN_0204260c(void *model, u32 bone_idx, void *out_m43, void *out_m33);
extern void FUN_0204b3c0(void *effect, s32 state);
extern void FUN_0201d3bc(s32 g3d_obj, s32 frame_idx);
extern void FUN_02019784(void);
extern void FUN_02034680(void *dst, void *src);
extern void FUN_0204a8fc(void *out_vec, void *m43, void *m33, void *local_off);
extern void FUN_020197fc(void *pos_vec);
extern void *FUN_0203fd88(void *desc);
extern void FUN_020456bc(u16 *desc, s32 index);
extern void *FUN_02033c9c(void *mgr, u32 slot_id);
extern s32 FUN_0201d5fc(void *dict, void *key);
extern void *FUN_020465a8(void *dict, s32 entry_idx);
extern void FUN_0203e934(void *res_mgr, u32 slot_idx);
extern void FUN_0203e72c(void *res_mgr, void *char_data, u32 slot_idx);
extern void *FUN_0203e910(void *res_mgr, u32 slot_idx);
extern void *FUN_02033d60(void *model_mgr, u32 model_id, s32 flags, u32 mask);
extern u32 FUN_02038464(void *char_data);
extern void FUN_02042710(void *model, u32 sx, u32 sy, u32 sz);
extern void FUN_02033f30(void *model_mgr, u32 model_id, u32 tex_id);
extern void FUN_0203ec54(void *res_mgr, void *char_data, u32 slot_idx, u32 equip_param);
extern void *FUN_02050018(u32 event_id, void *handler, u32 source_id, u32 target_id);
extern s32 FUN_0206d36c(void *desc, s32 *opt_out);
extern u32 FUN_0204f24c(u32 target_id, u32 source_id);
extern void FUN_0204e410(void);
extern void *FUN_02084778(s32 table_id, s32 entry_id);
extern s32 FUN_0204e738(s32 source_id, s32 party_idx, u32 radius);
extern void *FUN_0204e5f4(void *out_state, void *actor_stats);
extern s32 FUN_0203ae60(void *actor);
extern void FUN_0204e608(s32 source_id, s32 target_idx, s32 tech_id, s32 effect_id);
extern void FUN_0204e438(s32 source_id, s32 target_idx, s32 tech_id);

#define G9Actor_FindById            FUN_0208555c
#define G9Actor_GetKind             FUN_020855bc
#define G9Actor_IsVisible           FUN_02085880
#define G9DamageNumMgr_GetInstance  FUN_0204f3b8
#define G9DamageNumMgr_SpawnPopup   FUN_020b5b10
#define G9Player_IsActionBlocked    FUN_020390f4
#define G9FieldUnit_BeginAttack     FUN_0206eb28
#define G9FieldUnit_BeginComboA     FUN_0206eca0
#define G9FieldUnit_BeginComboB     FUN_0206edc4
#define G9FieldUnit_BeginEvade      FUN_0206eef0
#define G9Player_BindComboAHitboxes FUN_0203d8c4
#define G9Player_BindComboBHitboxes FUN_0203d99c
#define G9FieldUnit_FaceTargetPos   FUN_02070870
#define G9Player_GetWeaponPartData  FUN_020384a4
#define G9Player_AttachPartHook     FUN_02039038
#define G9Player_PlayActionAnim     FUN_02039108
#define G9WeaponTrail_DefaultHook   FUN_020ac408
#define G9WeaponEquip_IsLocked      FUN_0204c5ec
#define G9Inventory_ContainsItem    FUN_020b70e8
#define G9Item_Consume              FUN_0204ea84
#define G9SaveMgr_GetInstance       FUN_02086e3c
#define G9SaveMgr_GetActiveSlot     FUN_020870c4
#define G9Player_SyncMaxHp          FUN_0203e43c
#define G9NetSync_SendLevelUp       FUN_0208d7e4
#define G9Mem_Set                   FUN_02001540
#define G9EnemyMgr_LookupHandle     FUN_020352a4
#define G9EnemyHandle_Deref         FUN_020352c0
#define G9TextMgr_GetString         FUN_02040340
#define G9Enemy_ResolveTextSlot     FUN_02044820
#define G9EnemyResist_GetBase       FUN_0207f770
#define G9EnemyResist_GetElem       FUN_0207f79c
#define G9G3dRes_GetMdlSet          FUN_0201d764
#define G9G3dRes_GetTexData         FUN_0201d774
#define G9G3dMdl_CountByTag         FUN_02018984
#define G9StatusBuf_Read            FUN_0207f934
#define G9StatusBuf_Write           FUN_0207f960
#define G9EffectParam_Init          FUN_0203666c
#define G9Effect_Spawn              FUN_02046d94
#define G9StatusBuf_ClearSlot       FUN_0207f528
#define G9Effect_UpdateBase         FUN_02047440
#define G9Effect_IsActive           FUN_0204771c
#define G9Effect_RenderCallback     FUN_02047cac
#define G9RenderNode_SetCallback    FUN_0206e728
#define G9RenderNode_SetUserData    FUN_0206e738
#define G9Actor_GetEntityById       FUN_0204daa8
#define G9Model_GetBoneMatrix       FUN_0204260c
#define G9Effect_SetState           FUN_0204b3c0
#define G9G3dObj_SetFrame           FUN_0201d3bc
#define G9G3d_FlushTransform        FUN_02019784
#define G9Vec3_Copy                 FUN_02034680
#define G9Mtx_TransformOffset       FUN_0204a8fc
#define G9G3d_SetTranslate          FUN_020197fc
#define G9ResDesc_Init              FUN_0203fd88
#define G9ResDesc_LoadByIndex       FUN_020456bc
#define G9ModelMgr_GetSlotRecord    FUN_02033c9c
#define G9Dict_FindIndex            FUN_0201d5fc
#define G9Dict_GetEntry             FUN_020465a8
#define G9CharRes_ReloadSlot        FUN_0203e934
#define G9CharRes_LoadAppearance    FUN_0203e72c
#define G9CharRes_GetSlotPair       FUN_0203e910
#define G9ModelMgr_BindModel        FUN_02033d60
#define G9CharData_ComputeScale     FUN_02038464
#define G9Model_SetScale            FUN_02042710
#define G9ModelMgr_BindTexture      FUN_02033f30
#define G9CharRes_ApplyEquipment    FUN_0203ec54
#define G9NetEvent_Dispatch         FUN_02050018
#define G9PartyRule_CheckMask       FUN_0206d36c
#define G9Effect_ResolveFacing      FUN_0204f24c
#define G9TechEvent_OnBuffCast      FUN_0204e410
#define G9ParamTable_GetEntry       FUN_02084778
#define G9Party_IsMemberInRange     FUN_0204e738
#define G9ActorStats_Snapshot       FUN_0204e5f4
#define G9Actor_HasActiveBuff       FUN_0203ae60
#define G9Tech_ApplyBuffedPulse     FUN_0204e608
#define G9Tech_ApplyBasePulse       FUN_0204e438

/* ---- Wave 1 Structs, Constants & Function Bridges ---- */

/* FUN_02037610: combat action dispatch & popup duration */
#define G9_COMBAT_MODE_CRIT         3u
#define G9_DURATION_FX_SHIFT        12

typedef struct G9CombatSource {
    u8 pad_00[0x90];          /* +0x00..+0x8f */
    u32 combat_mode;          /* +0x90 (144) */
} G9CombatSource;

#ifdef __cplusplus
struct G9CombatTargetActor {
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
    virtual void v52(); virtual void v53();
    virtual void ApplyCombatAmount(s32 amount, s32 kind, s32 is_crit); /* slot 54 */

    u8 pad_04[0xe0];          /* +0x04..+0xe3 */
    u32 neg_amount_word;      /* +0xe4 (228) */
    u8 pad_e8[0x14];          /* +0xe8..+0xfb */
    u32 actor_id;             /* +0xfc (252) */
};
#endif

#define G9_AS_COMBAT_TARGET(p)      ((G9CombatTargetActor *)(p))
#define CombatAction_DispatchHit    FUN_02037610

/* FUN_0203d7b8 / d868 / d8c4 / d940 / d99c / da94 / db2c: player combat actor */
#define G9_ACTION_STATE_COMBO_A     9
#define G9_ACTION_STATE_COMBO_B     10
#define G9_WEAPON_CAT_RANGE_MIN     8
#define G9_WEAPON_CAT_RANGE_MAX     13
#define G9_WEAPON_CAT_SPECIAL       10
#define G9_WEAPON_PART_SLOTS        8u
#define G9_WEAPON_PART_NONE         255u
#define G9_ACTION_FLAG_CHAIN_BLEND  128u
#define G9_EVADE_ANIM_ID            21
#define G9_BLEND_CHAIN              9
#define G9_BLEND_NONE               0

typedef struct G9WeaponPartTable {
    u8 header[8];             /* +0x00..+0x07 */
    u8 part_ids[8];           /* +0x08..+0x0f */
} G9WeaponPartTable;

typedef struct G9WeaponEquipHolder {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    void *weapon_state;       /* +0x14 (20) */
} G9WeaponEquipHolder;

#ifdef __cplusplus
struct G9PlayerComboActorU32 {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual s32 QueryLockTargetPos(void *out_pos, u32 arg); /* slot 29 */
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47();
    virtual void BeginHeavyAttack(u32 yaw, u32 arg);        /* slot 48 */
    virtual s32 IsAutoAimDisabled();                        /* slot 49 */

    u8 pad_04[0xbc];          /* +0x04..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
    u16 prev_facing_yaw;      /* +0xc2 (194) */
    u8 pad_c4[0x0c];          /* +0xc4..+0xcf */
    u32 weapon_slot;          /* +0xd0 (208) */
    u32 chain_param;          /* +0xd4 (212) */
    u8 pad_d8[0x20];          /* +0xd8..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x81];         /* +0x100..+0x180 */
    u8 weapon_category;       /* +0x181 (385) */
    u8 pad_182[0x2e];         /* +0x182..+0x1af */
    G9WeaponEquipHolder *equip_holder; /* +0x1b0 (432) */
    u8 pad_1b4[0x4d];         /* +0x1b4..+0x200 */
    s8 combo_pending;         /* +0x201 (513) */
    u8 pad_202[0x3e];         /* +0x202..+0x23f */
    s32 action_state;         /* +0x240 (576) */
};

struct G9PlayerComboActorPtr {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual s32 QueryLockTargetPos(void *out_pos, void *ctx); /* slot 29 */
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48();
    virtual s32 IsAutoAimDisabled();                          /* slot 49 */

    u8 pad_04[0xbc];          /* +0x04..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
    u16 prev_facing_yaw;      /* +0xc2 (194) */
    u8 pad_c4[0x0c];          /* +0xc4..+0xcf */
    u32 weapon_slot;          /* +0xd0 (208) */
    u32 chain_param;          /* +0xd4 (212) */
    u8 pad_d8[0x20];          /* +0xd8..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x81];         /* +0x100..+0x180 */
    u8 weapon_category;       /* +0x181 (385) */
    u8 pad_182[0x7f];         /* +0x182..+0x200 */
    s8 combo_pending;         /* +0x201 (513) */
    u8 pad_202[0x3e];         /* +0x202..+0x23f */
    s32 action_state;         /* +0x240 (576) */
};

struct G9PlayerStatActor {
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
    virtual void v64();
    virtual void RecalcStats();                             /* slot 65 */

    u8 pad_04[0x1c];          /* +0x04..+0x1f */
    u8 inventory_ctx[0xdc];   /* +0x20..+0xfb */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x4e];         /* +0x100..+0x14d */
    u16 current_hp;           /* +0x14e (334) */
    u16 current_pp;           /* +0x150 (336) */
    u8 pad_152[0xfa];         /* +0x152..+0x24b */
    u8 net_sync_ctx[4];       /* +0x24c (588) */
};
#endif

#define G9_AS_PART_TABLE(p)         ((G9WeaponPartTable *)(p))
#define G9_SAVE_STAT_RECORD(slot)   ((G9SaveStatRecord *)((u8 *)(slot) + 44))
#define G9_MATERIAL_RESET_CAT       8u
#define G9_MATERIAL_SLOT_COUNT      8
#define G9_MAX_TOTAL_EXP            0x60f90au
#define G9_MAX_PLAYER_LEVEL         100u
#define G9_NET_EVENT_LEVEL_UP       16u

typedef struct G9MaterialDesc {
    u8 header[2];             /* +0x00..+0x01 */
    u8 category;              /* +0x02 */
} G9MaterialDesc;

typedef struct G9SaveStatRecord {
    u32 total_exp;            /* +0x00 */
    u32 next_level_exp;       /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    u16 max_hp;               /* +0x0c (12) */
    u16 max_pp;               /* +0x0e (14) */
    u8 pad_10[0x12];          /* +0x10..+0x21 */
    u8 material_counts[8];    /* +0x22..+0x29 (34..41) */
    u8 level;                 /* +0x2a (42) */
} G9SaveStatRecord;

#define Player_TriggerComboA        FUN_0203d868
#define Player_TriggerComboB        FUN_0203d940
#define Player_SetupComboAHitboxes  FUN_0203d8c4
#define Player_SetupComboBHitboxes  FUN_0203d99c
#define Player_TriggerEvade         FUN_0203da94
#define Player_TriggerHeavyAttack   FUN_0203db2c
#define Player_TriggerNormalAttack  FUN_0203d7b8
#define Player_UseMaterialItem      FUN_0203d0d0
#define Player_AwardExperience      FUN_0203e228

/* FUN_02051aa4: enemy status/name query */
#define G9_ENEMY_NAME_MAX_CHARS     19
#define G9_ENEMY_NAME_CLEAR_SIZE    20u
#define G9_ENEMY_ELEM_COUNT         2

typedef struct G9EnemyInfoOut {
    s8 name[20];              /* +0x00..+0x13 */
    s32 race_id;              /* +0x14 (20) */
    s32 attr_id;              /* +0x18 (24) */
    s32 base_resist;          /* +0x1c (28) */
    s32 elem_resists[2];      /* +0x20..+0x27 (32, 36) */
} G9EnemyInfoOut;

#ifdef __cplusplus
struct G9EnemyQueryObj {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual u32 GetNameTextId(s32 slot); /* slot 6 */

    u8 pad_04[0x10];          /* +0x04..+0x13 */
    s8 **meta_table;          /* +0x14 (20) */
    u8 pad_18[0x4c];          /* +0x18..+0x63 */
    u8 resist_ctx[4];         /* +0x64 (100) */
};
#endif

#define G9_AS_ENEMY_QUERY_OBJ(p)    ((G9EnemyQueryObj *)(p))
#define EnemyInfo_QuerySummary      FUN_02051aa4

/* FUN_02033984: NNS G3D model set bind */
#define G9_MDL_INDEX_MAX            255u
#define G9_MDL_FLAG_READY           1u

typedef struct G9G3dDictEntry {
    u16 size_unit;            /* +0x00 */
    u16 ofs_name;             /* +0x02 */
    u8 data[4];               /* +0x04 */
} G9G3dDictEntry;

typedef struct G9G3dDict {
    u8 revision;              /* +0x00 */
    u8 num_entry;             /* +0x01 */
    u16 size_dict_blk;        /* +0x02 */
    u16 dummy;                /* +0x04 */
    u16 ofs_entry;            /* +0x06 */
} G9G3dDict;

typedef struct G9G3dMdlSet {
    u32 header[2];            /* +0x00..+0x07 */
    G9G3dDict dict;           /* +0x08..+0x0f */
} G9G3dMdlSet;

typedef struct G9ModelHolder {
    u8 pad_00[0x08];          /* +0x00..+0x07 */
    void *resource;           /* +0x08 */
    void *model_data;         /* +0x0c */
    void *tex_data;           /* +0x10 */
    u16 max_node_count;       /* +0x14 (20) */
    u8 pad_16;                /* +0x16 */
    s8 model_index;           /* +0x17 (23) */
    u16 state_flags;          /* +0x18 (24) */
} G9ModelHolder;

#define G9_AS_MDLSET(p)             ((G9G3dMdlSet *)(p))
#define G9_DICT_ENTRY_PTR(dict, ofs) ((G9G3dDictEntry *)((u8 *)(dict) + (ofs)))
#define G9_MDL_OFFSET_PTR(base, ent) ((u8 *)(base) + *(u32 *)(ent))
#define ModelHolder_BindResource    FUN_02033984

/* FUN_0203b9b0: player status buff slot setter */
#define G9_BUFF_SLOT_COUNT          2
#define G9_BUFF_LEVEL_MAX           5
#define G9_EFFECT_KIND_BUFF_AURA    29

typedef struct G9StatusSlotEntry {
    u8 level;                 /* +0x00 */
    u8 pad_01[3];             /* +0x01..+0x03 */
    s32 duration;             /* +0x04 */
} G9StatusSlotEntry;

typedef struct G9StatusRecord {
    u32 unk_00;               /* +0x00 */
    u32 unk_04;               /* +0x04 */
    G9StatusSlotEntry slots[2]; /* +0x08..+0x17 */
} G9StatusRecord;

typedef struct G9EffectSpawnDesc {
    u32 words_00[4];          /* +0x00..+0x0f (0..3) */
    u32 facing_param;         /* +0x10 (4) */
    u32 words_14[2];          /* +0x14..+0x1b (5..6) */
    u32 flags;                /* +0x1c (7) */
    VecFx32 pos;              /* +0x20..+0x2b (8..10) */
    u32 words_2c[3];          /* +0x2c..+0x37 (11..13) */
    u16 pad_38;               /* +0x38 */
    u16 yaw;                  /* +0x3a */
    u32 words_3c;             /* +0x3c (15) */
    u32 sub_id;               /* +0x40 (16) */
    u32 param_a;              /* +0x44 (17) */
    u32 param_b;              /* +0x48 (18) */
    u32 param_c;              /* +0x4c (19) */
    u32 words_50;             /* +0x50 (20) */
    u32 effect_kind;          /* +0x54 (21) */
    u32 owner_id;             /* +0x58 (22) */
    u32 words_5c[2];          /* +0x5c..+0x63 (23..24) */
} G9EffectSpawnDesc;          /* 0x64 (100) bytes = 25 u32 words */

typedef struct G9BuffOwnerActor {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c (156) */
    u8 pad_a8[0x18];          /* +0xa8..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
    u8 pad_c2[0x3a];          /* +0xc2..+0xfb */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x58];         /* +0x100..+0x157 */
    u8 status_ctx[4];         /* +0x158 (344) */
} G9BuffOwnerActor;

#define Player_SetBuffSlot          FUN_0203b9b0

/* FUN_02047bdc & FUN_0204c048: effect bone attachment & transform update */
#define G9_ATTACH_FLAG_ROT_X        1u
#define G9_ATTACH_FLAG_BONE_5       2u
#define G9_ATTACH_FLAG_BONE_11      4u
#define G9_ATTACH_BONE_ALT_A        5u
#define G9_ATTACH_BONE_DEFAULT      8u
#define G9_ATTACH_BONE_ALT_B        11u
#define G9_EFFECT_STATE_ATTACHED    4
#define G9_EFFECT_FLAG_COPY_MTX     0x100000
#define G9_EFFECT_FLAG_FOLLOW_OWNER 0x02000000
#define G9_G3D_STATE_FLAG_IDX       0x1f
#define G9_G3D_STATE_CLEAR_MASK     0xa4

typedef struct G9EntityModelOwner {
    u8 pad_00[0x8c];          /* +0x00..+0x8b */
    void *model_obj;          /* +0x8c (140) */
    u8 pad_90[0x0c];          /* +0x90..+0x9b */
    VecFx32 pos;              /* +0x9c (156) */
} G9EntityModelOwner;

typedef struct G9RenderNodeG3d {
    u8 pad_00[0x1c];          /* +0x00..+0x1b */
    s32 g3d_handle;           /* +0x1c (28) */
} G9RenderNodeG3d;

typedef struct G9AttachedEffect {
    u8 pad_00[0x30];          /* +0x00..+0x2f */
    G9RenderNodeG3d *render_node; /* +0x30 (48) */
    u8 pad_34[0x28];          /* +0x34..+0x5b */
    VecFx32 local_offset;     /* +0x5c..+0x67 (92..103) */
    u8 pad_68[0x08];          /* +0x68..+0x6f */
    u8 rot_mtx_buf[36];       /* +0x70 (112) */
    u8 pad_94[0x04];          /* +0x94..+0x97 */
    s32 attach_bone;          /* +0x98 (152) */
    u8 pad_9c[0x0c];          /* +0x9c..+0xa7 */
    s32 anim_frame;           /* +0xa8 (168) */
    u8 pad_ac[0x38];          /* +0xac..+0xe3 */
    s32 effect_flags;         /* +0xe4 (228) */
    u32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[0x1c];          /* +0xec..+0x107 */
    s32 attached;             /* +0x108 (264) */
    u32 attach_flags;         /* +0x10c (268) */
} G9AttachedEffect;

#define G9_AS_ENTITY_MODEL_OWNER(p) ((G9EntityModelOwner *)(p))
#define Effect_AttachToOwnerBone    FUN_02047bdc
#define Effect_UpdateRenderTransform FUN_0204c048

/* FUN_020464d4: texture/palette VRAM offset lookup */
#define G9_VRAM_ADDR_MASK           0x1fffffffu
#define G9_TEX_ALT_BANK_BIT         0x80000000u
#define G9_TEX_HAS_PALETTE_BIT      1u

typedef struct G9ModelSlotEntry {
    u8 pad_00[0x08];          /* +0x00..+0x07 */
    void *tex_record;         /* +0x08 */
} G9ModelSlotEntry;

typedef struct G9TexDictRecord {
    u8 pad_00[0x08];          /* +0x00..+0x07 */
    u32 primary_vram_base;    /* +0x08 */
    u8 pad_0c[0x0c];          /* +0x0c..+0x17 */
    u32 alt_vram_base;        /* +0x18 */
    u8 pad_1c[0x10];          /* +0x1c..+0x2b */
    u32 pal_vram_base;        /* +0x2c */
    u8 pad_30[0x02];          /* +0x30..+0x31 */
    u16 dict_flags;           /* +0x32 */
    u16 pal_dict_ofs;         /* +0x34 */
    u8 pad_36[0x06];          /* +0x36..+0x3b */
    u8 tex_dict[4];           /* +0x3c */
} G9TexDictRecord;

#define G9_AS_MODEL_SLOT_ENTRY(p)   ((G9ModelSlotEntry *)(p))
#define G9_AS_TEX_DICT_REC(p)       ((G9TexDictRecord *)(p))
#define G9_PAL_DICT_PTR(rec)        ((u8 *)(rec) + (rec)->pal_dict_ofs)
#define TexDict_ResolveVramOffsets  FUN_020464d4

/* FUN_02038238 & FUN_02038320: character model & texture binding */
#define G9_MODEL_BIND_FLAGS         2
#define G9_MODEL_BIND_MASK          65535u
#define G9_CHAR_MODE_EQUIP          1
#define G9_CHAR_STATE_EQUIPPED      2
#define G9_CHAR_STATE_READY         4

typedef struct G9CharSlotPair {
    u16 model_id;             /* +0x00 */
    u16 tex_id;               /* +0x02 */
} G9CharSlotPair;

typedef struct G9CharVisualActor {
    u8 pad_00[0x24];          /* +0x00..+0x23 */
    u8 char_data[0x68];       /* +0x24..+0x8b (36..139) */
    void *model_obj;          /* +0x8c (140) */
    G9CharSlotPair *slot_pair;/* +0x90 (144) */
    u16 model_id;             /* +0x94 (148) */
    u16 tex_id;               /* +0x96 (150) */
    u8 res_slot_idx;          /* +0x98 (152) */
    u8 pad_99[0x33];          /* +0x99..+0xcb */
    u32 equip_param;          /* +0xcc (204) */
    u8 pad_d0[0x0c];          /* +0xd0..+0xdb */
    u32 model_scale;          /* +0xdc (220) */
    u8 pad_e0[0x08];          /* +0xe0..+0xe7 */
    s32 visual_state;         /* +0xe8 (232) */
} G9CharVisualActor;

#define G9_AS_CHAR_SLOT_PAIR(p)     ((G9CharSlotPair *)(p))
#define CharVisual_LoadAndBind      FUN_02038238
#define CharVisual_ReloadAndBind    FUN_02038320

/* FUN_0204e2c0 & FUN_0204e50c: technique buff broadcast & AoE party pulse */
#define G9_ACTOR_KIND_PLAYER        1
#define G9_ACTOR_KIND_NPC           3
#define G9_NET_EVENT_BUFF_CAST      16u
#define G9_EFFECT_KIND_TECH_BUFF    11u
#define G9_TECH_BUFF_FLAG_A         0x2000000u
#define G9_TECH_BUFF_FLAG_B         0x100000u
#define G9_TECH_BUFF_PARAM_A        72u
#define G9_TECH_BUFF_PARAM_B        1u
#define G9_TECH_BUFF_PARAM_C        0xffffffffu
#define G9_TECH_TABLE_ID            5
#define G9_PARTY_MAX_IDX            3
#define G9_TECH_PULSE_BUFF_FX       39
#define G9_ACTOR_STATS_OFF          334

typedef struct G9TechParamRec {
    u8 raw[14];               /* +0x00..+0x0d */
} G9TechParamRec;

typedef struct G9TechAreaData {
    u8 raw[6];                /* +0x00..+0x05 */
} G9TechAreaData;

#define G9_AS_TECH_PARAM_REC(p)     (*(G9TechParamRec *)(p))
#define G9_TECH_AREA_DATA(rec)      (*(G9TechAreaData *)((rec).raw + 6))
#define G9_ACTOR_STATS_PTR(actor)   ((u8 *)(actor) + G9_ACTOR_STATS_OFF)
#define Tech_BroadcastAndSpawnBuff  FUN_0204e2c0
#define Tech_ApplyPartyAreaPulse    FUN_0204e50c

/* =========================================================================
 * Wave 2: Field Update, Effect Manager, AI Targeting, Cameras & Item Drops
 * ========================================================================= */

/* Wave 2 globals */
extern void *DAT_02108d64;
extern void *DAT_02108c58;
extern void *DAT_02108d68;
extern void *DAT_0210e24c;
extern void *DAT_0210e240;
extern u8 DAT_0211a640[];
extern u8 DAT_0211a51c[];
extern u64 DAT_0211c844[];
extern const s16 DAT_020ed83c[];
extern const s16 DAT_020ef43c[];
extern u32 DAT_020ed03c[];
extern const VecFx32 DAT_020ed63c;
extern const VecFx32 DAT_020ed778;
extern VecFx32 DAT_020fc958;
extern u8 DAT_020f93e0[];
extern u8 DAT_020f6f54[];
extern void *DAT_020f8be8[];
extern const char DAT_020f8b68[];
extern const char DAT_020f8b78[];
extern const char DAT_020f8b80[];
extern const char DAT_020f8b88[];
extern const char DAT_020f8b8c[];
extern const char DAT_020f8b90[];
extern const char DAT_020f8b9c[];
extern const char DAT_020f8ba4[];
extern const char DAT_020f8bac[];

#define g_G9StageTerrainMgr         DAT_02108d64
#define g_G9GameFlowCtx             DAT_02108c64
#define g_G9StageScriptMgr          DAT_02108c58
#define g_G9LightingMgr             DAT_02108d68
#define g_G9StageBgmMgr             DAT_0210e24c
#define g_G9AnimTableMgr            DAT_0210e240
#define g_G9AudioSyncBuf            DAT_0211a640
#define g_G9AreaSyncBuf             DAT_0211a51c
#define g_G9RngState64              DAT_0211c844
#define g_G9TrigTable               DAT_020ed83c
#define g_G9OrbitalFixedTrig        DAT_020ef43c
#define g_G9FootstepFxTable         DAT_020ed03c
#define g_G9HazardVolTemplate       DAT_020ed63c
#define g_G9SensorVolTemplate       DAT_020ed778
#define g_G9ZeroVec3                DAT_020fc958
#define g_G9SensorVtable            DAT_020f93e0
#define g_G9EnemyActorVtable        DAT_020f6f54
#define g_G9OrbitCamVtable          DAT_020f8be8
#define g_G9FmtStagePath            DAT_020f8b68
#define g_G9StrStageDirA            DAT_020f8b78
#define g_G9StrStageDirB            DAT_020f8b80
#define g_G9StrStageExt             DAT_020f8b88
#define g_G9StrCommonLocale         DAT_020f8b8c
#define g_G9FmtCommonPath           DAT_020f8b90
#define g_G9StrCommonDirA           DAT_020f8b9c
#define g_G9StrCommonDirB           DAT_020f8ba4
#define g_G9StrCommonExt            DAT_020f8bac

/* Wave 2 externs */
extern void FUN_0204156c(void *mgr);
extern void FUN_020328f0(void *ctx);
extern void FUN_020334c8(void);
extern void FUN_02030f4c(void *mgr);
extern void FUN_02042854(void *mgr);
extern void FUN_020316e8(void *out_key, void *ctx_sub);
extern s32 FUN_02032cd0(void *ctx);
extern void *FUN_020780f4(void);
extern void FUN_02078180(void *mgr);
extern void FUN_02050f8c(void *mgr, s32 area_id);
extern void *FUN_02031a74(void);
extern void FUN_02031f10(void *mgr, void *key);
extern void *FUN_020b77e4(void);
extern void FUN_020b7774(void *mgr);
extern void FUN_0204f288(void *mgr);
extern void FUN_02078184(void *mgr);
extern void *FUN_02096488(void);
extern void FUN_02096ab8(void *mgr);
extern void FUN_0204f38c(void *mgr);
extern void FUN_02084420(s32 active);
extern void FUN_0209df84(void);
extern void FUN_020a0ae4(void *buf, s32 val);
extern void FUN_0204ac70(void *mgr);
extern void FUN_0204a5d0(void *mgr, void *node);
extern void FUN_0204adbc(void *node);
extern void *FUN_020718e0(void);
extern s32 FUN_020719d8(void *mgr, void *event_entry);
extern void FUN_0203bc90(void *actor);
extern void FUN_0204b3ac(void *fx, void (*cb)(void *), void *ctx, s32 flags);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(void *out_screen, void *cam_mgr, void *world_pos, s32 mode);
extern void FUN_020c193c(s32 bank, s32 sfx_id, s32 sx, s32 sy, s32 param);
extern void FUN_020473e8(void *fx, void *req, s32 mode);
extern void FUN_020bf680(void *cyl, void *pt, s32 radius);
extern void FUN_020c0488(void *vol);
extern void *FUN_02047798(void *dst, const void *src);
extern s32 FUN_0204dab0(u32 owner_id);
extern s32 FUN_0204dac4(u32 owner_id);
extern void FUN_02032dfc(void *out_desc, void *ctx);
extern s32 FUN_0206d45c(void *desc);
extern void FUN_020478ec(void *fx, void *vol, void *rec, void *args);
extern void *FUN_02039200(void *handle);
extern s32 FUN_0203bf48(void *actor);
extern void FUN_02036348(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
extern void FUN_02037390(s32 *out_dist, const VecFx32 *delta);
extern s32 FUN_02086b2c(u32 self_id, const VecFx32 *origin);
extern void FUN_0204624c(u32 owner_id, void *out_pos, void *offset_desc);
extern void FUN_0205abac(MtxFx33 *dst, s32 sin_val, s32 cos_val);
extern void FUN_0205abc8(MtxFx33 *dst, s32 sin_val, s32 cos_val);
extern s32 FUN_02036c34(void *sys);
extern s32 FUN_02036c64(void *sys);
extern void FUN_020424fc(void *obj, s32 channel, s32 rate);
extern void *FUN_0203496c(void *owner, void *state_desc);
extern void *FUN_020508ec(void *mgr, void *key);
extern u32 FUN_020348d0(void *tbl, u32 idx);
extern void FUN_02033dec(void *mgr, void *model, u32 anim_id);
extern u32 FUN_020424d8(void *model, s32 track);
extern void FUN_0204248c(void *model, s32 track, s32 frame);
extern s32 FUN_02035d04(void *actor);
extern void FUN_020376d4(void *actor, s32 surface_id, s32 action, s32 *out_bank, s32 *out_id);
extern void FUN_020bf870(void *handle, void *out_pos);
extern void *FUN_0204475c(void *actor, s32 index);
extern void *FUN_020be450(void);
extern void *FUN_020be5c0(void *col_mgr, u32 handle_id, s32 mode);
extern void FUN_020472cc(void *desc, u32 kind);
extern void FUN_02046d00(void *dst, const void *src);
extern void *FUN_02084638(void *key);
extern s32 FUN_0204ef14(void *spec, s32 max_hp);
extern s32 FUN_0204ef7c(void *spec, s32 max_pp);
extern void FUN_0204e4e0(void *msg);
extern void FUN_020bce3c(void *msg);
extern void FUN_02036848(VecFx32 *dst, const VecFx32 *delta);
extern s32 FUN_02084c70(void *buf);
extern s32 FUN_02051420(void *mgr, u32 actor_id);
extern s32 FUN_02085438(void);
extern void FUN_0205191c(void *ctx, void *payload);
extern void FUN_020bc628(u32 *out_recip, u32 *io_val);
extern u32 FUN_020beccc(void *col_mgr, void *vol, s32 kind, void *desc, void *opts);
extern void FUN_020be4f8(void *col_mgr, u32 handle, s32 layer);
extern void *FUN_02041b4c(void *mgr, s32 flag);
extern u32 FUN_02035b60(u32 max_val);
extern void FUN_0203aa58(void *actor, s32 mode, void *char_data);
extern void *FUN_020ba8bc(u32 size, s32 align);
extern void *FUN_020ba374(const char *path, s32 *out_size, s32 align);
extern void *FUN_020ba440(void *raw_buf);
extern s32 FUN_02032bd4(void *ctx);
extern void FUN_02032c10(void *out_rec, void *ctx, s8 idx);
extern s32 FUN_0206d2e4(const s32 *rec, void *out_key);
extern void FUN_02041a50(void *out_locale);
extern void *FUN_0206e760(void *obj);
extern void *FUN_0207f4ec(void *resist_ctx, u32 actor_id);
extern u32 FUN_02037584(u32 res_id);
extern void FUN_0203526c(void *mgr, u32 actor_id, void *obj);
extern void *FUN_0203ff68(void *mgr, u32 res_id);
extern void FUN_02043a90(void *obj);
#ifndef G9_SELF_0204411C
extern void FUN_0204411c(void *obj);
#endif
extern void FUN_020723bc(void *obj);
extern void FUN_02040a6c(void *obj);
extern void *FUN_02034690(void *cam);
extern void *FUN_02084568(void *key);
extern void *FUN_020845a8(void *key);
extern void *FUN_020845fc(void *key);

#define G9StageTerrain_Update       FUN_0204156c
#define G9GameFlow_Step             FUN_020328f0
#define G9StageRender_Step          FUN_020334c8
#define G9StageScript_Update        FUN_02030f4c
#define G9Lighting_Update           FUN_02042854
#define G9GameFlow_ReadAreaKey      FUN_020316e8
#define G9GameFlow_IsFieldActive    FUN_02032cd0
#define G9FieldCtrl_GetInstance     FUN_020780f4
#define G9FieldCtrl_PreUpdate       FUN_02078180
#define G9StageBgm_SetArea          FUN_02050f8c
#define G9AreaEventMgr_GetInstance  FUN_02031a74
#define G9AreaEventMgr_ApplyKey     FUN_02031f10
#define G9HudOverlay_GetInstance    FUN_020b77e4
#define G9HudOverlay_Update         FUN_020b7774
#define G9DamageNumMgr_Update       FUN_0204f288
#define G9FieldCtrl_PostUpdate      FUN_02078184
#define G9QuestHud_GetInstance      FUN_02096488
#define G9QuestHud_Update           FUN_02096ab8
#define G9DamageNumMgr_Flush        FUN_0204f38c
#define G9ItemParam_SetLobbyMode    FUN_02084420
#define G9NetSession_Tick           FUN_0209df84
#define G9AudioSync_SubmitState     FUN_020a0ae4
#define G9FxMgr_PreStep             FUN_0204ac70
#define G9FxMgr_UnlinkNode          FUN_0204a5d0
#define G9FxNode_Destroy            FUN_0204adbc
#define G9WorldEventMgr_GetInstance FUN_020718e0
#define G9WorldEventMgr_Push        FUN_020719d8
#define G9Player_OnReviveFxDone     FUN_0203bc90
#define G9Effect_SetDoneCallback    FUN_0204b3ac
#define G9ScreenProj_GetInstance    FUN_02090c20
#define G9ScreenProj_Project        FUN_02090f74
#define G9Sound_PlayAtScreenPos     FUN_020c193c
#define G9Effect_InitFromRequest    FUN_020473e8
#define G9ColCyl_Init               FUN_020bf680
#define G9ColVol_Init               FUN_020c0488
#define G9ColShape_Copy             FUN_02047798
#define G9Actor_IsLocalPlayer       FUN_0204dab0
#define G9Actor_IsAllyNpc           FUN_0204dac4
#define G9GameFlow_CopyRuleDesc     FUN_02032dfc
#define G9PartyRule_IsPvpBlocked    FUN_0206d45c
#define G9Effect_RegisterHazardVol  FUN_020478ec
#define G9PlayerHandle_Deref        FUN_02039200
#define G9Player_IsTargetable       FUN_0203bf48
#define G9Vec3_Sub                  FUN_02036348
#define G9Vec3_LengthSq             FUN_02037390
#define G9Enemy_FindNearestOther    FUN_02086b2c
#define G9Actor_GetBoneWorldPos     FUN_0204624c
#define G9Mtx_RotY33                FUN_0205abac
#define G9Mtx_RotZ33                FUN_0205abc8
#define G9AnimSys_GetAltDelta       FUN_02036c34
#define G9AnimSys_GetBaseDelta      FUN_02036c64
#define G9Model_SetAnimSpeed        FUN_020424fc
#define G9SubModel_ResolveByState   FUN_0203496c
#define G9AnimTableMgr_Lookup       FUN_020508ec
#define G9AnimTable_GetAnimId       FUN_020348d0
#define G9ModelMgr_PlayAnim         FUN_02033dec
#define G9Model_GetAnimLength       FUN_020424d8
#define G9Model_SetAnimFrame        FUN_0204248c
#define G9Actor_GetSurfaceType      FUN_02035d04
#define G9Actor_ResolveFootstepSfx  FUN_020376d4
#define G9ColHandle_GetPosition     FUN_020bf870
#define G9Actor_GetFootColEntry     FUN_0204475c
#define G9ColMgr_GetInstance        FUN_020be450
#define G9ColMgr_GetHandle          FUN_020be5c0
#define G9EffectDesc_LoadPreset     FUN_020472cc
#define G9EffectDesc_Copy           FUN_02046d00
#define G9ItemDB_GetConsumableSpec  FUN_02084638
#define G9HealItem_CalcHpGain       FUN_0204ef14
#define G9HealItem_CalcPpGain       FUN_0204ef7c
#define G9HealMsg_Init              FUN_0204e4e0
#define G9NetMsg_SendHeal           FUN_020bce3c
#define G9Vec3_AddInPlace           FUN_02036848
#define G9AreaSync_GetZoneId        FUN_02084c70
#define G9EnemySync_FindSlotById    FUN_02051420
#define G9Party_GetMemberCount      FUN_02085438
#define G9EnemySync_ApplyAiState    FUN_0205191c
#define G9Math_ReciprocalRadius     FUN_020bc628
#define G9ColMgr_RegisterSensor     FUN_020beccc
#define G9ColMgr_SetSensorLayer     FUN_020be4f8
#define G9TerrainMgr_GetStepFxIds   FUN_02041b4c
#define G9Rand_NextMod              FUN_02035b60
#define G9CharVisual_UpdateFootAux  FUN_0203aa58
#define G9Heap_AllocAligned         FUN_020ba8bc
#define G9File_LoadAligned          FUN_020ba374
#define G9Rel_ResolveBuffer         FUN_020ba440
#define G9GameFlow_GetStageCount    FUN_02032bd4
#define G9GameFlow_GetStageRecord   FUN_02032c10
#define G9StageRec_FormatKey        FUN_0206d2e4
#define G9Locale_GetCode            FUN_02041a50
#define G9EntityBase_Ctor           FUN_0206e760
#define G9EnemyResist_Init          FUN_0207f4ec
#define G9EnemyRes_ResolveKind      FUN_02037584
#define G9EnemyMgr_Register         FUN_0203526c
#define G9EnemySpecMgr_GetSpec      FUN_0203ff68
#define G9Enemy_InitStats           FUN_02043a90
#define G9Enemy_InitParts           FUN_0204411c
#define G9Enemy_InitMotion          FUN_020723bc
#define G9Enemy_InitAi              FUN_02040a6c
#define G9CameraBase_Ctor           FUN_02034690
#define G9ItemDB_GetWeaponSpec      FUN_02084568
#define G9ItemDB_GetArmorSpec       FUN_020845a8
#define G9ItemDB_GetUnitSpec        FUN_020845fc

/* ---- Wave 2 Structs, Constants & Function Bridges ---- */

/* FUN_020315e8: field frame update */
typedef struct G9AreaKey4 {
    s8 bytes[4];              /* +0x00..+0x03 */
} G9AreaKey4;

typedef struct G9AudioStatePair {
    s32 state_a;              /* +0x00 */
    s32 state_b;              /* +0x04 */
} G9AudioStatePair;

typedef volatile G9AudioStatePair G9VolAudioStatePair;

typedef struct G9GameFlowHeader {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    u8 area_key_src[0x24];    /* +0x14..+0x37 */
    G9AudioStatePair audio_pair; /* +0x38..+0x3f */
} G9GameFlowHeader;

typedef struct G9SceneCamMgr {
    u8 pad_00[0x40];          /* +0x00..+0x3f */
    void *cameras[9];         /* +0x40..+0x63 */
    u32 active_cam_idx;       /* +0x64 */
} G9SceneCamMgr;

typedef void (*G9CamUpdateFn)(void *);
#define G9_CAM_CALL_UPDATE17(cam)   (((G9CamUpdateFn)(*(void ***)(cam))[17])(cam))
#define G9_AS_SCENE_CAM_MGR(p)      ((G9SceneCamMgr *)(p))
#define G9_AS_GAME_FLOW_HDR(p)      ((G9GameFlowHeader *)(p))
#define FieldFrame_UpdateAll        FUN_020315e8

/* FUN_0204a794: effect manager update */
#define G9_FX_DEFER_TYPE            3
#define G9_FX_HISTORY_SLOTS         10
#define G9_FX_NODE_TAG_MASK         0xfu
#define G9_FX_PENDING_NODE_SIZE     8u
#define G9_ANGLE_FULL_TURN          0x10000

typedef struct G9CamAngles {
    u8 pad_00[0x80];          /* +0x00..+0x7f */
    u16 pitch_angle;          /* +0x80 */
    u16 yaw_angle;            /* +0x82 */
} G9CamAngles;

#ifdef __cplusplus
struct G9FxListNode {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual s32 StepAndCheckDone(); /* slot 5 */

    u8 pad_04[0x0c];          /* +0x04..+0x0f */
    G9FxListNode *next;       /* +0x10 */
    u8 pad_14[0xcc];          /* +0x14..+0xdf */
    s32 fx_type;              /* +0xe0 */
};

struct G9FxPendingDel {
    G9FxListNode *item;       /* +0x00 */
    G9FxPendingDel *next;     /* +0x04 */
};

struct G9FxManager {
    s32 state_word;           /* +0x00 */
    G9FxListNode *head;       /* +0x04 */
    s16 pitch_sin;            /* +0x08 */
    s16 pitch_cos;            /* +0x0a */
    s16 yaw_sin;              /* +0x0c */
    s16 yaw_cos;              /* +0x0e */
    u32 curr_ids[10];         /* +0x10..+0x37 */
    u32 prev_ids[10];         /* +0x38..+0x5f */
};
#endif

#define G9_AS_CAM_ANGLES(p)         ((G9CamAngles *)(p))
#define G9_AS_FX_PENDING(p)         ((G9FxPendingDel *)(p))
#define FxManager_StepAndPrune      FUN_0204a794

/* FUN_0203b6e4: player revive visual/audio burst & HP/PP restore */
#define G9_WORLD_EVT_REVIVE         4
#define G9_WORLD_EVT_REVIVE_TIMER   30
#define G9_WORLD_EVT_REVIVE_PARAM   25
#define G9_EFFECT_KIND_REVIVE       9u
#define G9_EFFECT_FLAG_REVIVE_BIT   65536u
#define G9_SFX_REVIVE_ID            10

typedef struct G9WorldEventEntry {
    s32 event_type;           /* +0x00 */
    VecFx32 position;         /* +0x04..+0x0f */
    s32 value;                /* +0x10 */
    s32 timer;                /* +0x14 */
    s16 param_a;              /* +0x18 */
    s16 param_b;              /* +0x1a */
    s16 param_c;              /* +0x1c */
    s16 pad_1e;               /* +0x1e */
} G9WorldEventEntry;

typedef struct G9ReviveBaseStats {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    u16 max_hp;               /* +0x0c (12) */
    u16 max_pp;               /* +0x0e (14) */
} G9ReviveBaseStats;

typedef struct G9ReviveActor {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    G9ReviveBaseStats base_stats; /* +0x50..+0x5f (80..95) */
    u8 pad_60[0x3c];          /* +0x60..+0x9b */
    VecFx32 pos;              /* +0x9c (156) */
    u8 pad_a8[0x0c];          /* +0xa8..+0xb3 */
    VecFx32 prev_pos;         /* +0xb4 (180) */
    u8 pad_c0[0x3c];          /* +0xc0..+0xfb */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x4e];         /* +0x100..+0x14d */
    u16 cur_hp_pp[2];         /* +0x14e..+0x151 (334..337) */
    u8 pad_152[0x76];         /* +0x152..+0x1c7 */
    void *revive_fx;          /* +0x1c8 (456) */
} G9ReviveActor;

#define Player_TriggerReviveBurst   FUN_0203b6e4

/* FUN_020477f0: hazard effect initialization */
#define G9_HAZARD_STATE_ACTIVE      2
#define G9_HAZARD_CYL_RADIUS        2048
#define G9_HAZARD_COL_HEIGHT        4096
#define G9_HAZARD_FLAG_NO_PVP       0x400000u

typedef struct G9HazardRequest {
    u8 pad_00[0x5c];          /* +0x00..+0x5b */
    u32 param_word;           /* +0x5c (92) */
} G9HazardRequest;

typedef struct G9HazardEffect {
    u8 pad_00[0x5c];          /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[0x44];          /* +0x68..+0xab */
    s32 anim_mode;            /* +0xac (172) */
    u8 pad_b0[0x34];          /* +0xb0..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    u32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[0x18];          /* +0xec..+0x103 */
    u32 req_param;            /* +0x104 (260) */
    u8 pad_108[0x08];         /* +0x108..+0x10f */
    u8 cyl_shape[0x24];       /* +0x110..+0x133 (272..307) */
    u8 col_vol[0x08];         /* +0x134..+0x13b (308..315) */
    s32 col_height;           /* +0x13c (316) */
    u8 col_copy[0x28];        /* +0x140..+0x167 (320..359) */
    s32 hit_target_id;        /* +0x168 (360) */
} G9HazardEffect;

#define Effect_InitHazardVolume     FUN_020477f0

/* FUN_02037294: enemy nearest-target selection */
#define G9_STATUS_CONFUSED          3
#define G9_ENEMY_AI_FLAG_UNTARGET   2u

typedef struct G9TargetPlayerObj {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c (156) */
} G9TargetPlayerObj;

typedef struct G9EnemyAiFlags {
    u8 pad_00[0x2c];          /* +0x00..+0x2b */
    u32 state_flags;          /* +0x2c (44) */
} G9EnemyAiFlags;

typedef struct G9TargetEnemyObj {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    u32 actor_id;             /* +0x0c (12) */
    G9EnemyAiFlags *ai_flags; /* +0x10 (16) */
    u8 pad_14[0x24];          /* +0x14..+0x37 */
    VecFx32 pos;              /* +0x38 (56) */
    u8 pad_44[0x20];          /* +0x44..+0x63 */
    u8 resist_ctx[4];         /* +0x64 (100) */
} G9TargetEnemyObj;

#define G9_AS_TARGET_PLAYER(p)      ((G9TargetPlayerObj *)(p))
#define G9_AS_TARGET_ENEMY(p)       ((G9TargetEnemyObj *)(p))
#define EnemyAI_FindNearestTarget   FUN_02037294

/* FUN_0204d4c4: orbital transform computation */
#define G9_ORBIT_DIR_CW             2
#define G9_ORBIT_ANGLE_STEP         4096

typedef struct G9OrbitTracker {
    u32 reserved_00;          /* +0x00 */
    u32 owner_id;             /* +0x04 */
    u32 reserved_08;          /* +0x08 */
    u32 local_offset;         /* +0x0c (12) */
    s32 spin_dir;             /* +0x10 (16) */
    u8 pad_14[0x28];          /* +0x14..+0x3b */
    u16 yaw_angle;            /* +0x3c (60) */
    u16 pitch_angle;          /* +0x3e (62) */
} G9OrbitTracker;

#define OrbitTracker_ComputeTransform FUN_0204d4c4

/* FUN_02036b30: multi-channel animation speed updater */
#define G9_ANIM_CHANNEL_COUNT       5
#define G9_ANIM_TABLE_FLAG_ALT      2
#define G9_ANIM_ENTRY_FLAG_UNITY    1u

typedef struct G9AnimRateRecord {
    s8 channels[5];           /* +0x00..+0x04 */
    s8 pad_05[11];            /* +0x05..+0x0f */
    s32 rate;                 /* +0x10 */
} G9AnimRateRecord;

typedef struct G9AnimRateOwner {
    G9AnimRateRecord *records;/* +0x00 */
    s32 count;                /* +0x04 */
} G9AnimRateOwner;

typedef struct G9AnimTrackEntry {
    G9AnimRateOwner *owner;   /* +0x00 */
    s32 pad_04;               /* +0x04 */
    s32 table_idx;            /* +0x08 */
    s32 sub_idx;              /* +0x0c */
    s8 pad_10[0x104 - 0x10];  /* +0x10..+0x103 */
    s32 speed_scale;          /* +0x104 */
    s8 pad_108[0x114 - 0x108];/* +0x108..+0x113 */
    u32 flags;                /* +0x114 */
} G9AnimTrackEntry;

typedef struct G9AnimModelSlot {
    void *model_obj;          /* +0x00 */
    s8 pad_04[0x46 - 4];      /* +0x04..+0x45 */
    s16 flags;                /* +0x46 */
    s8 pad_48[0x70 - 0x48];   /* +0x48..+0x6f */
} G9AnimModelSlot;

typedef struct G9AnimTrackSystem {
    s8 pad_00[0x98];          /* +0x00..+0x97 */
    G9AnimModelSlot *slots;   /* +0x98 */
    s8 pad_9c[0xb8 - 0x9c];   /* +0x9c..+0xb7 */
    G9AnimTrackEntry *entries;/* +0xb8 */
    s32 entry_count;          /* +0xbc */
} G9AnimTrackSystem;

#define G9_FX_MUL_ROUND(a, b)       ((s32)(((s64)(a) * (b) + FX32_HALF) >> FX32_SHIFT))
static inline s32 g9_fx_mul(s32 a, s32 b)
{
    return (s32)(((s64)a * b + FX32_HALF) >> FX32_SHIFT);
}
#define AnimTrackSys_UpdateSpeeds   FUN_02036b30

/* FUN_020347b8: sub-model animation switch & random phase seed */
#define G9_SUBMDL_FLAG_VISIBLE      1u
#define G9_STATE_FLAG_HIDE_BIT      2u
#define G9_OWNER_FLAG_RAND_PHASE    1u
#define G9_RAND_PHASE_SCALE         4095

typedef struct G9SubModelNode {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    u32 vis_flags;            /* +0x18 (24) */
} G9SubModelNode;

typedef struct G9SubModelOwner {
    u8 pad_00[0x08];          /* +0x00..+0x07 */
    u32 owner_flags;          /* +0x08 */
} G9SubModelOwner;

#define G9_AS_SUBMODEL_NODE(p)      ((G9SubModelNode *)(p))
#define G9_LCG_SAMPLE_RAW(state)    ((u32)((((state) >> 32) * G9_RAND_PHASE_SCALE) >> 32))
#define G9_LCG_SCALE_PHASE(samp, range) ((s32)(((s64)(s32)(samp) * (s32)((range) - (u32)FX32_ONE) + FX32_HALF) >> FX32_SHIFT))
#define SubModel_SwitchStateAnim    FUN_020347b8

/* FUN_020368b0: footstep/action impact effect & sound */
#define G9_FOOTSTEP_TYPE_COUNT      3
#define G9_FOOTSTEP_TYPE_SPLASH     1
#define G9_SFX_SPLASH_BANK          1
#define G9_SFX_SPLASH_ID            18

typedef struct G9FootColEntry {
    u32 col_handle_id;        /* +0x00 */
} G9FootColEntry;

#ifdef __cplusplus
union G9Vec3Union {
    struct { fx32 x, y, z; };
    u32 v[3];
};

typedef struct G9EffectSpawnDescU {
    u32 words_00[8];          /* +0x00..+0x1f */
    G9Vec3Union pos;          /* +0x20..+0x2b */
    u32 words_2c[6];          /* +0x2c..+0x43 */
    u32 param_a;              /* +0x44 (17) */
    u32 param_b;              /* +0x48 (18) */
    u32 param_c;              /* +0x4c (19) */
    u32 words_50;             /* +0x50 (20) */
    u32 effect_kind;          /* +0x54 (21) */
    u32 words_58[3];          /* +0x58..+0x63 */
} G9EffectSpawnDescU;

struct G9FootstepActor {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9();
    virtual void QueryFootHeight(s32 foot_idx, fx32 *out_height); /* slot 10 */
};
#endif

#define G9_AS_FOOT_COL_ENTRY(p)     ((G9FootColEntry *)(p))
#define Actor_SpawnFootstepEffect   FUN_020368b0

/* FUN_02048d20: technique projectile effect spawner */
#define G9_PROJ_TYPE_SPREAD         10
#define G9_PROJ_TYPE_ALT_A          12
#define G9_PROJ_TYPE_ALT_B          9
#define G9_PROJ_FX_KIND_DEFAULT     56u
#define G9_PROJ_FX_KIND_ALT_A       57u
#define G9_PROJ_FX_KIND_ALT_B       58u
#define G9_PROJ_FAST_DIV            5
#define G9_PROJ_SPREAD_ANGLE        4096u
#define G9_PROJ_MARK_MIN_TYPE       8
#define G9_PROJ_MARK_SPAN           4u
#define G9_PROJ_FLAG_MARKED         2048u

typedef struct G9ProjSpawnDesc {
    u32 words_00[5];          /* +0x00..+0x13 (0..4) */
    s32 life_ticks;           /* +0x14 (5) */
    u32 words_18[2];          /* +0x18..+0x1f (6..7) */
    VecFx32 pos;              /* +0x20..+0x2b (8..10) */
    u32 words_2c[3];          /* +0x2c..+0x37 (11..13) */
    u16 pad_38;               /* +0x38 */
    u16 heading;              /* +0x3a (58) */
    u32 words_3c[6];          /* +0x3c..+0x53 (15..20) */
    u32 fx_kind;              /* +0x54 (21) */
    u32 owner_id;             /* +0x58 (22) */
    s32 step_rate;            /* +0x5c (23) */
    u32 extra_param;          /* +0x60 (24) */
} G9ProjSpawnDesc;

typedef struct G9SpawnedEffectObj {
    u8 pad_00[0xe4];          /* +0x00..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
} G9SpawnedEffectObj;

#define G9_AS_SPAWNED_FX(p)         ((G9SpawnedEffectObj *)(p))
#define Effect_SpawnTechProjectile  FUN_02048d20

/* FUN_0204ee04: recovery item application & heal message */
typedef struct G9ItemKey4 {
    u8 bytes[4];              /* +0x00..+0x03 */
} G9ItemKey4;

typedef struct G9HealActorMaxStats {
    u8 pad_00[0x38];          /* +0x00..+0x37 */
    u16 max_hp;               /* +0x38 */
    u16 max_pp;               /* +0x3a */
} G9HealActorMaxStats;

typedef struct G9HealActorCurStats {
    u16 cur_hp;               /* +0x00 */
    u16 cur_pp;               /* +0x02 */
} G9HealActorCurStats;

typedef struct G9HealNetMsg {
    s32 header;               /* +0x00 */
    u8 slot;                  /* +0x04 */
    u8 reserved_05;           /* +0x05 */
    u16 pad_06;               /* +0x06 */
    s16 hp_gain;              /* +0x08 */
    s16 pp_gain;              /* +0x0a */
} G9HealNetMsg;

#ifdef __cplusplus
struct G9HealTargetActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual s32 GetActorType(); /* slot 16 */

    u8 pad_04[0x20];          /* +0x04..+0x23 */
    G9HealActorMaxStats max_stats; /* +0x24..+0x5f */
    u8 pad_60[0xee];          /* +0x60..+0x14d */
    G9HealActorCurStats cur_stats; /* +0x14e..+0x151 */
};

static inline bool g9_is_player_actor(G9HealTargetActor *actor)
{
    return actor->GetActorType() == G9_ACTOR_KIND_PLAYER;
}

static inline bool g9_is_npc_actor(G9HealTargetActor *actor)
{
    return actor->GetActorType() == G9_ACTOR_KIND_NPC;
}
#endif

#define G9_AS_HEAL_TARGET(p)        ((G9HealTargetActor *)(p))
#define Item_ApplyHealToActor       FUN_0204ee04

/* FUN_02036730: entity world anchor position resolver */
#define G9_ANCHOR_MODE_ROOT         0
#define G9_ANCHOR_MODE_BONE         1
#define G9_MODEL_SLOT_FLAG_READY    1

typedef struct G9AnchorDesc {
    s8 mode;                  /* +0x00 */
    s8 slot_idx;              /* +0x01 */
    s8 bone_idx;              /* +0x02 */
    s8 pad_03;                /* +0x03 */
    VecFx32 local_off;        /* +0x04..+0x0f */
} G9AnchorDesc;

typedef struct G9AnchorHolderRef {
    u8 pad_00[0x1c];          /* +0x00..+0x1b */
    G9AnchorDesc anchor;      /* +0x1c..+0x2b */
} G9AnchorHolderRef;

typedef struct G9AnchorEntity {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    G9AnchorHolderRef **spec_ref; /* +0x14 */
    u8 pad_18[0x20];          /* +0x18..+0x37 */
    VecFx32 pos;              /* +0x38 */
    u16 yaw;                  /* +0x44 */
    u16 pad_46;               /* +0x46 */
    u8 pad_48[0x50];          /* +0x48..+0x97 */
    G9AnimModelSlot *model_slots; /* +0x98 */
} G9AnchorEntity;

#define Entity_ResolveAnchorWorldPos FUN_02036730

/* FUN_02051990: enemy network sync packet handler */
#define G9_ENEMY_SYNC_ACTIVE_STATE  3
#define G9_ENEMY_SYNC_MAX_ENTRIES   8
#define G9_ENEMY_SYNC_ENTRY_HDR_SZ  52

typedef struct G9EnemySyncPacket {
    u8 pad_00[4];             /* +0x00..+0x03 */
    s8 zone_id;               /* +0x04 */
    s8 area_idx;              /* +0x05 */
    s8 entry_count;           /* +0x06 */
    s8 pad_07;                /* +0x07 */
    u32 sync_token;           /* +0x08 */
    u8 payload[4];            /* +0x0c (12) */
} G9EnemySyncPacket;

typedef struct G9EnemySyncEntry {
    u32 actor_id;             /* +0x00 */
    s16 hp_val;               /* +0x04 */
    s8 extra_len;             /* +0x06 */
    s8 pad_07;                /* +0x07 */
    fx32 pos_x;               /* +0x08 */
    fx32 pos_z;               /* +0x0c */
    u8 status_data[24];       /* +0x10..+0x27 (16..39) */
    u8 ai_data[12];           /* +0x28..+0x33 (40..51) */
    u8 extra_payload[4];      /* +0x34 (52) */
} G9EnemySyncEntry;

typedef struct G9EnemySyncContext {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    u8 ai_state_buf[4];       /* +0x14 (20) */
} G9EnemySyncContext;

#ifdef __cplusplus
struct G9SyncEnemyObj {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void ApplyExtraSync(void *payload); /* slot 18 */

    u8 pad_04[0x08];          /* +0x04..+0x0b */
    u32 actor_id;             /* +0x0c */
    G9EnemySyncContext *ctx;  /* +0x10 */
    u8 pad_14[0x20];          /* +0x14..+0x33 */
    s32 hp_val;               /* +0x34 */
    G9Vec3Union pos;          /* +0x38..+0x43 */
    u8 pad_44[0x20];          /* +0x44..+0x63 */
    u8 status_buf[4];         /* +0x64 */
};

struct G9EnemySyncState {
    s32 sync_mode;            /* +0x00 */
    G9SyncEnemyObj *enemies[14]; /* +0x04..+0x3b */
    s32 sync_done;            /* +0x3c */
    s32 ack_count;            /* +0x40 */
    u32 sync_token;           /* +0x44 */
};

struct G9EnemySyncMgr {
    u8 pad_00[0x4c];          /* +0x00..+0x4b */
    s32 area_idx;             /* +0x4c */
    u8 pad_50[0x14];          /* +0x50..+0x63 */
    G9EnemySyncState *state;  /* +0x64 */
};
#endif

#define G9_AS_SYNC_ENTRY(p)         ((G9EnemySyncEntry *)(p))
#define G9_NEXT_SYNC_ENTRY(ent)     ((G9EnemySyncEntry *)((u8 *)(ent) + (G9_ENEMY_SYNC_ENTRY_HDR_SZ + (ent)->extra_len)))
#define EnemySyncMgr_ApplyPacket    FUN_02051990

/* FUN_020526fc: cone/sector collision sensor constructor */
#define G9_SENSOR_MAX_TARGETS       7
#define G9_SENSOR_ANGLE_FULL        0xffffu
#define G9_SENSOR_COL_LAYER         2

typedef struct G9ConeSensorObj {
    void *vtable;             /* +0x00 */
    u32 active_flag;          /* +0x04 */
    u32 origin_x;             /* +0x08 */
    u32 origin_z;             /* +0x0c */
    u32 radius;               /* +0x10 */
    u32 inv_radius;           /* +0x14 */
    u16 center_yaw;           /* +0x18 */
    u16 half_arc;             /* +0x1a */
    s32 cos_threshold;        /* +0x1c */
    u8 cyl_shape[0x24];       /* +0x20..+0x43 */
    u8 col_vol[0x0c];         /* +0x44..+0x4f */
    u8 col_copy[0x28];        /* +0x50..+0x77 */
    u32 col_handle;           /* +0x78 */
    u32 hit_ids[7];           /* +0x7c..+0x97 */
    u32 hit_dists[7];         /* +0x98..+0xb3 */
    u8 pad_b4[0x108 - 0xb4];  /* +0xb4..+0x107 */
    u8 hit_flags[7];          /* +0x108..+0x10e */
    u8 max_hits;              /* +0x10f */
    u8 hit_count;             /* +0x110 */
    u8 state_flag;            /* +0x111 */
    u8 sensor_mode;           /* +0x112 */
} G9ConeSensorObj;

#define ConeSensor_Ctor             FUN_020526fc

/* FUN_0203b298: randomized ground footstep dust effect */
#define G9_DUST_FX_ID_COUNT         5
#define G9_DUST_FX_CLEAR_BIT        2u
#define G9_DUST_FX_SET_BIT          16384u
#define G9_DUST_RAND_SPAN           40u
#define G9_DUST_RAND_BASE           75u
#define G9_DUST_RAND_DIV            100u

typedef struct G9DustFiveIds {
    u16 sub_ids[5];           /* +0x00..+0x09 */
} G9DustFiveIds;

typedef struct G9DustFxIds {
    u16 group_id;             /* +0x00 */
    u16 style_id;             /* +0x02 */
    G9DustFiveIds sub_group;  /* +0x04..+0x0d */
} G9DustFxIds;

typedef struct G9DustEffectDesc {
    u16 group_id;             /* +0x00 */
    u16 style_id;             /* +0x02 */
    u16 sub_ids[5];           /* +0x04..+0x0d */
    u16 pad_0e[7];            /* +0x0e..+0x1b */
    u32 flags;                /* +0x1c */
    VecFx32 pos;              /* +0x20..+0x2b */
    VecFx32 scale;            /* +0x2c..+0x37 */
    u16 pad_38;               /* +0x38 */
    u16 yaw;                  /* +0x3a */
    u32 pad_3c[7];            /* +0x3c..+0x57 */
    u32 owner_id;             /* +0x58 */
    u32 pad_5c[2];            /* +0x5c..+0x63 */
} G9DustEffectDesc;

typedef struct G9DustStepActor {
    u8 pad_00[0x24];          /* +0x00..+0x23 */
    u8 char_data[0x68];       /* +0x24..+0x8b (36..139) */
    void *model_obj;          /* +0x8c (140) */
    u8 pad_90[0x30];          /* +0x90..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
    u8 pad_c2[0x3a];          /* +0xc2..+0xfb */
    u32 actor_id;             /* +0xfc (252) */
} G9DustStepActor;

#define G9_AS_DUST_FX_IDS(p)        ((G9DustFxIds *)(p))
#define Player_SpawnGroundDustFx    FUN_0203b298

/* FUN_0204005c: localized stage/common text table loader */
#define G9_TEXT_PATH_BUF_SIZE       64u
#define G9_TEXT_COMMON_SLOTS        2
#define G9_TEXT_HEAP_ALIGN_NEG      (-16)
#define G9_TEXT_HEAP_ALIGN_POS      16

typedef struct G9CommonTextSlot {
    void *raw_buf;            /* +0x00 */
    void *resolved_tbl;       /* +0x04 */
} G9CommonTextSlot;

typedef struct G9TextTableSet {
    s32 stage_count;          /* +0x00 */
    u32 *stage_ids;           /* +0x04 */
    G9CommonTextSlot common[2]; /* +0x08..+0x17 */
} G9TextTableSet;

typedef struct G9TextMgrHost {
    u8 pad_00[0x20];          /* +0x00..+0x1f */
    G9TextTableSet *tables;   /* +0x20 */
} G9TextMgrHost;

#define G9_AS_TEXT_TABLE_SET(p)     ((G9TextTableSet *)(p))
#define G9_COMMON_SLOT_RAW_REF(ents, off) (*(void **)((u8 *)(ents) + (off)))
#define G9_COMMON_SLOT_RES_REF(tbl, off)  (*(void **)((u8 *)(tbl) + (off) + 12))
#define TextTableMgr_LoadLocalized  FUN_0204005c

/* FUN_020352dc: enemy actor constructor */
#define G9_ENEMY_FLAG_REGISTERED    4u
#define G9_ENEMY_INIT_MASK          0x2000fu
#define G9_ENEMY_INIT_MODE          5
#define G9_ENEMY_INIT_PARAM         205

typedef struct G9EnemyActorObj {
    void *vtable;             /* +0x00 (0) */
    u32 entity_flags;         /* +0x04 (4) */
    s32 state_08;             /* +0x08 (8) */
    u32 actor_id;             /* +0x0c (12) */
    s32 ai_ctrl_10;           /* +0x10 (16) */
    void *enemy_spec;         /* +0x14 (20) */
    u8 pad_18[0x20];          /* +0x18..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 (56..67) */
    s16 yaw;                  /* +0x44 (68) */
    s16 pad_46;               /* +0x46 */
    s32 base_scale;           /* +0x48 (72) */
    VecFx32 scale_vec;        /* +0x4c..+0x57 (76..87) */
    s16 pitch;                /* +0x58 (88) */
    s16 pad_5a;               /* +0x5a */
    s32 field_5c;             /* +0x5c (92) */
    s32 field_60;             /* +0x60 (96) */
    u8 resist_ctx[0x24];      /* +0x64..+0x87 (100..135) */
    s32 target_slot;          /* +0x88 (136) */
    s32 field_8c;             /* +0x8c (140) */
    u32 enemy_kind;           /* +0x90 (144) */
    u32 status_mask;          /* +0x94 (148) */
    s32 field_98;             /* +0x98 (152) */
    s32 field_9c;             /* +0x9c (156) */
    s32 field_a0;             /* +0xa0 (160) */
    s32 field_a4;             /* +0xa4 (164) */
    s32 field_a8;             /* +0xa8 (168) */
    s32 field_ac;             /* +0xac (172) */
    s32 field_b0;             /* +0xb0 (176) */
    s32 ai_phase;             /* +0xb4 (180) */
    s32 field_b8;             /* +0xb8 (184) */
    s32 field_bc;             /* +0xbc (188) */
    s32 active_move;          /* +0xc0 (192) */
    s32 field_c4;             /* +0xc4 (196) */
    s32 field_c8;             /* +0xc8 (200) */
    s16 field_cc;             /* +0xcc (204) */
    s16 pad_ce;               /* +0xce */
    s32 field_d0;             /* +0xd0 (208) */
} G9EnemyActorObj;

#define EnemyActor_Ctor             FUN_020352dc

/* FUN_020407cc & FUN_020408f0: orbital camera constructors */
#define G9_CAM_DEFAULT_PITCH        0x800u
#define G9_CAM_DEFAULT_DIST         0x5000

typedef struct G9OrbitCamera {
    void *vtable;             /* +0x00 */
    u32 pad_04[5];            /* +0x04..+0x17 */
    s32 pos_x;                /* +0x18 */
    s32 pos_y;                /* +0x1c */
    s32 pos_z;                /* +0x20 */
    s32 target_x;             /* +0x24 */
    s32 target_y;             /* +0x28 */
    s32 target_z;             /* +0x2c */
    s32 up_x;                 /* +0x30 */
    s32 up_y;                 /* +0x34 */
    s32 up_z;                 /* +0x38 */
    u32 pad_3c[12];           /* +0x3c..+0x6b */
    s32 focus_x;              /* +0x6c */
    s32 focus_y;              /* +0x70 */
    s32 focus_z;              /* +0x74 */
    s32 state_flag;           /* +0x78 */
    s32 distance;             /* +0x7c */
    u16 rot_x;                /* +0x80 */
    u16 rot_y;                /* +0x82 */
    u16 rot_z;                /* +0x84 */
    u16 roll_mode;            /* +0x86 */
} G9OrbitCamera;

#define OrbitCamera_CtorA           FUN_020407cc
#define OrbitCamera_CtorB           FUN_020408f0

/* FUN_020509bc: drop box model selector by item category & rarity */
#define G9_ITEM_CAT_WEAPON          0
#define G9_ITEM_CAT_ARMOR           1
#define G9_ITEM_CAT_UNIT            2
#define G9_ITEM_CAT_CONSUMABLE      3
#define G9_ITEM_CAT_MESETA          4
#define G9_WEAPON_SUB_RARE_SPEC     17
#define G9_ITEM_FLAG_SPECIAL_RARE   3
#define G9_ITEM_RARE_STAR_MIN       6

typedef struct G9WeaponSpecHdr {
    u8 pad_00[10];            /* +0x00..+0x09 */
    u16 rarity_bits;          /* +0x0a: upper 5 bits = rarity - 1 */
} G9WeaponSpecHdr;

typedef struct G9ItemSpec16 {
    u16 rarity : 5;
    u16 rest   : 11;
} G9ItemSpec16;

typedef struct G9ItemSpec8 {
    u8 rarity : 5;
    u8 rest   : 3;
} G9ItemSpec8;

typedef struct G9DropBoxModelTable {
    u8 pad_00[0x48];          /* +0x00..+0x47 (0..71) */
    u16 meseta_model;         /* +0x48 (72) */
    u16 consumable_model;     /* +0x4a (74) */
    u16 armor_unit_model;     /* +0x4c (76) */
    u16 weapon_model;         /* +0x4e (78) */
    u16 rare_box_model;       /* +0x50 (80) */
} G9DropBoxModelTable;

#define G9_AS_WEAPON_SPEC(p)        ((G9WeaponSpecHdr *)(p))
#define G9_AS_ITEM_SPEC16(p)        ((G9ItemSpec16 *)(p))
#define G9_AS_ITEM_SPEC8(p)         ((G9ItemSpec8 *)(p))
#define DropBox_SelectModelByItem   FUN_020509bc

/* =========================================================================
 * Wave 3: Weapons/PA, Stage Init, 2D Zones, Save FSM, Tech Projectiles & UI
 * ========================================================================= */

#ifdef G9_USE_ARM_G3D_RES
#pragma thumb off
extern void FUN_0201d120(void *res, u32 slot, u32 param);
#pragma thumb on
#endif

#ifdef G9_USE_ARM_ABS
#pragma thumb off
extern s32 FUN_02000ec4(s32 x);
#pragma thumb on
#else
extern s32 FUN_02000ec4(s32 x);
#endif

#ifdef G9_USE_ARM_BILLBOARD
#pragma thumb off
extern void FUN_0201d3fc(void *res, s32 param);
extern s32 FUN_0205b300(const MtxFx43 *src, MtxFx43 *dst);
extern void FUN_0206564c(const void *src, void *dst);
extern void FUN_0205b960(const VecFx32 *vec, const MtxFx43 *m, VecFx32 *dst);
#pragma thumb on
#endif

#ifdef G9_USE_ARM_ATAN2
#pragma thumb off
extern u16 FUN_0205c9e4(s32 x, s32 z);
#pragma thumb on
#endif

#ifdef G9_USE_ARM_G3D_ID
#pragma thumb off
extern s32 FUN_0201d30c(void *res, s32 idx);
#pragma thumb on
#endif

/* Wave 3 globals (exact relocation symbols preserved) */
extern void *DAT_0210e234;
extern void *PTR_02108c64;
extern void *PTR_02108c84;
extern void *PTR_02108d08;
extern void *UNK_02108cf4;
extern u32 DAT_020ec288[];
extern const s32 UNK_020f2bb0[];
extern const s32 UNK_020f2b08[];
extern const VecFx32 UNK_020f2a60;
extern const VecFx32 UNK_020f2a90;
extern void *UNK_0211a540[];
extern u8 DAT_0211a578[];
extern u32 DAT_02108d60;
extern VecFx32 DAT_020f8bd4;
extern VecFx32 D_020f8bd4;

typedef struct G9TrigPair16 {
    s16 sin_val;
    s16 cos_val;
} G9TrigPair16;

extern const G9TrigPair16 DAT_020f083c[];
extern const G9TrigPair16 DAT_020f10fc[];

#define g_G9ShadowFxMgr             DAT_0210e234
#define g_G9GameFlowPtr             PTR_02108c64
#define g_G9ModelMgrPtr             PTR_02108c84
#define g_G9CharResMgrPtr           PTR_02108d08
#define g_G9EnemyMgrPtr             UNK_02108cf4
#define g_G9StageCtrlMasks          DAT_020ec288
#define g_G9TechTierTableA          UNK_020f2bb0
#define g_G9TechTierTableB          UNK_020f2b08
#define g_G9TechMaskTemplateA       UNK_020f2a60
#define g_G9TechMaskTemplateB       UNK_020f2a90
#define g_G9PartyHudSlots           UNK_0211a540
#define g_G9PaNetSyncCtx            DAT_0211a578
#define g_G9FormationInitFlags      DAT_02108d60
#define g_G9FormationUnitZWrite     DAT_020f8bd4
#define g_G9FormationUnitZRead      D_020f8bd4
#define g_G9WeaponRotTableA         DAT_020f083c
#define g_G9WeaponRotTableB         DAT_020f10fc

/* Wave 3 externs */
extern s32 FUN_0203a820(void *tag, s32 mode);
extern s32 FUN_02045bb4(s32 actor_id);
extern void FUN_020847c8(s32 actor_id, void *rec);
extern void FUN_0204f458(void *mgr, void *weapon_obj);
extern void FUN_0208087c(s32 actor_id, void *rec, u32 sub_idx);
extern void FUN_0204fbec(void *weapon_obj, s32 flag);
extern void FUN_02039534(void *dst_rec, void *src_rec);
extern void *FUN_0204f400(void *mgr, s32 actor_id, void *rec);
extern void FUN_020380d4(void *actor);
extern void FUN_0203acc0(void *actor);
extern void FUN_0203ae04(void *actor);
#ifndef G9_SELF_0203A850
extern void FUN_0203a850(void *actor, void *rec, s32 mode);
#endif
#ifndef G9_SELF_0203A6F8
extern void FUN_0203a6f8(void *actor, void *rec);
#endif
extern void FUN_02038700(void *actor, u32 chain_param, s32 state);
extern void FUN_020403d0(void *spawn_mgr, void *pos, u32 angle, s32 mode);
extern void FUN_020405a8(void *spawn_mgr, void *pos, u32 angle);
extern void FUN_02030b6c(void *ctrl, void *entry, u32 *counter, s32 is_slot5);
#ifndef G9_SELF_020403F0
extern void FUN_020403f0(void *spawn_mgr);
#endif
extern void FUN_0208e2a4(void *obj);
extern void FUN_0208e63c(void *obj);
extern s32 FUN_02032c5c(void *ctx, void *out_pos, void *out_angle);
extern s32 FUN_02032c80(void *ctx, void *out_pos, void *out_angle);
extern s32 FUN_02031164(void *session, void *input);
extern void *FUN_02030ae4(void *obj);
extern void *FUN_0208ded4(void *obj);
extern void *FUN_0208e2d0(void *obj);
extern void *FUN_0209c438(void *obj);
extern s32 FUN_02084be8(void *area_buf);
extern void *FUN_02031c74(void *mgr);
extern void FUN_020968a0(void *hud, s32 flag_id, s32 enabled);
extern s32 FUN_020c4848(void);
extern s32 FUN_020c4ec8(void);
extern s32 FUN_020871d8(void *fsm, s32 step);
extern s32 FUN_0208703c(void *fsm, s32 step);
extern void FUN_020ba8cc(void *a, void *b, void *c, void *d);
extern void FUN_0207a514(void *fx, void *parent, s32 val, s32 kind, s32 sub);
extern void FUN_0207a3f4(void *out_rec, s32 kind, s32 tech_lv, s32 flag);
extern void FUN_0207a1ec(void *out_pos, void *src_pos, u32 yaw);
extern void FUN_0207a5b4(void *fx);
extern s32 FUN_02078198(s32 owner_id);
extern void FUN_02088488(void *slot_obj);
extern s32 FUN_02073198(void);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_02044570(void *enemy, s32 part_idx, s32 flag);
extern void FUN_02044630(void *enemy, s32 part_idx, s32 flag);
extern s32 FUN_0208b1e0(void *a, void *b);
extern s32 FUN_02087138(void *save_mgr);
extern s32 FUN_020848d0(s32 race, s32 cls);
extern s32 FUN_0203a1a8(void *item_key, s32 sub_kind);
extern s32 FUN_0208b21c(void *item, s32 sub_id, s32 cls_idx);
extern void FUN_020c32b4(void *draw_cmd, void *tex_ctx);
extern s32 FUN_0203a9d4(void *actor);
extern u8 *FUN_02084798(s32 weapon_cat, s32 pa_id);
extern s32 FUN_0203b694(void *actor);
extern s32 FUN_020b6e0c(void *inv_sub, s32 unit_id);
extern s32 FUN_0203b638(void *actor, s32 pp_cost, s32 save_pct);
extern s32 FUN_02077930(void);
extern s32 FUN_02077d50(s32 mgr);
extern void FUN_0208d688(void *net_ctx, s32 actor_id, s32 target_val, s32 event_id, s32 arg1, s32 arg2);
extern void FUN_02094928(void *actor, s32 slot);
extern void FUN_020472bc(void *fx);
extern void FUN_0203bfb4(void *actor);
extern void *FUN_0204a580(void);
extern void FUN_0204a670(void *fx_mgr, s32 actor_id);
extern void FUN_020bed1c(void *col_mgr, s32 handle);
extern void FUN_0203c824(void *sub_fx);
extern void FUN_0203a9a4(void *actor, s32 flag);
extern void FUN_0203a834(void *actor);
extern void FUN_02038154(void *actor);
extern void FUN_0203eee4(void *res_mgr, u8 slot_idx);
extern void FUN_0206d178(void *entry);
extern void FUN_0208286c(void *entry);
extern void FUN_0206d1ec(void *entry, s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 FUN_02074f94(void *enemy);
extern void FUN_020c0484(void *collider, s32 flags);
extern void FUN_02074fc4(void *enemy, void *fx, s32 slot, s32 flag);
extern u16 *FUN_0203ffe8(void *text_mgr, s32 enemy_type, u32 attack_idx);
extern void *FUN_02049f0c(void *desc, s32 kind);
extern void FUN_02048c68(void *fx);
extern void FUN_02048c80(void *fx);
extern void FUN_02040570(void *spawn_mgr, VecFx32 *out_pos, u16 *out_yaw);
extern void FUN_020bbfbc(VecFx32 *vec, u16 yaw);
extern void FUN_0203647c(VecFx32 *out, VecFx32 *a, VecFx32 *b);
extern u32 FUN_02077cb0(u32 mgr, u32 slot);
extern s32 FUN_0204fbd0(void *weapon);
extern void *FUN_0207a0c4(s32 owner_id, VecFx32 *pos, s32 elem_kind, s32 bone_idx);
extern void FUN_0204b450(void *fx, s32 mode);

#ifdef __cplusplus
extern bool FUN_02032d2c(void *ctx, s32 sub_id);
#endif

#define G9G3dRes_ApplyPalette       FUN_0201d120
#define G9WeaponItem_IsValid        FUN_0203a820
#define G9Actor_HasWeaponModel      FUN_02045bb4
#define G9WeaponTable_ApplyStats    FUN_020847c8
#define G9WeaponMgr_ReleaseModel    FUN_0204f458
#define G9Actor_SyncEquipData       FUN_0208087c
#define G9WeaponObj_SetVisibility   FUN_0204fbec
#define G9WeaponRec_Copy            FUN_02039534
#define G9WeaponMgr_CreateModel     FUN_0204f400
#define G9Player_ResetMotionState   FUN_020380d4
#define G9Player_InitCombatSub      FUN_0203acc0
#define G9Player_InitSkillSub       FUN_0203ae04
#define G9Player_EquipArmor         FUN_0203a850
#define G9Player_EquipWeapon        FUN_0203a6f8
#define G9Player_StartIdleAnim      FUN_02038700
#define G9SpawnMgr_SetOrigin        FUN_020403d0
#define G9SpawnMgr_SetAltOrigin     FUN_020405a8
#define G9StageCtrl_Init            FUN_02030b6c
#define G9SpawnMgr_BuildFormation   FUN_020403f0
#define G9StageSubA_Start           FUN_0208e2a4
#define G9StageSubB_Start           FUN_0208e63c
#define G9GameFlow_GetMainSpawn     FUN_02032c5c
#define G9GameFlow_GetAltSpawn      FUN_02032c80
#define G9StageSession_ResolveMask  FUN_02031164
#define G9StageCtrl_Ctor            FUN_02030ae4
#define G9StageSubA_Ctor            FUN_0208ded4
#define G9StageSubB_Ctor            FUN_0208e2d0
#define G9StageSubC_Ctor            FUN_0209c438
#define G9AreaSync_IsReady          FUN_02084be8
#define G9AreaEventMgr_GetActive    FUN_02031c74
#define G9QuestHud_SetFlag          FUN_020968a0
#define G9GameFlow_CheckSubFlag     FUN_02032d2c
#define G9SaveIo_IsFinished         FUN_020c4848
#define G9SaveIo_GetError           FUN_020c4ec8
#define G9SaveFsm_StartWriteStep    FUN_020871d8
#define G9SaveFsm_StartVerifyStep   FUN_0208703c
#define G9Heap_QueryUsage           FUN_020ba8cc
#define G9TechProj_InitBase         FUN_0207a514
#define G9TechParam_Load            FUN_0207a3f4
#define G9TechProj_AdvanceOrigin    FUN_0207a1ec
#define G9TechProj_ReleaseCol       FUN_0207a5b4
#define G9Actor_IsEnemy             FUN_02078198
#define G9HudSlot_Refresh           FUN_02088488
#define G9Player_GetLocalActorId    FUN_02073198
#define G9Heap_AllocArray           FUN_020ba8a0
#define G9EnemyPart_SetHitFlag      FUN_02044570
#define G9EnemyPart_SetGuardFlag    FUN_02044630
#define G9ItemIcon_CanRender        FUN_0208b1e0
#define G9SaveMgr_HasActiveChar     FUN_02087138
#define G9Char_ResolveClassIndex    FUN_020848d0
#define G9ItemKey_HasSubKind        FUN_0203a1a8
#define G9Item_IsUsableByClass      FUN_0208b21c
#define G9UiSprite_Draw             FUN_020c32b4
#define G9Player_GetActivePaId      FUN_0203a9d4
#define G9PaTable_GetEntry          FUN_02084798
#define G9Player_NeedsPpCheck       FUN_0203b694
#define G9Inventory_GetUnitBonus    FUN_020b6e0c
#define G9Player_TryConsumePp       FUN_0203b638
#define G9PhotonMgr_GetInstance     FUN_02077930
#define G9PhotonMgr_GetChargeState  FUN_02077d50
#define G9NetSync_SendPaEvent       FUN_0208d688
#define G9PartyHud_NotifyDespawn    FUN_02094928
#define G9Effect_Stop               FUN_020472bc
#define G9Player_ClearSubState      FUN_0203bfb4
#define G9FxMgr_GetInstance         FUN_0204a580
#define G9FxMgr_RemoveByOwner       FUN_0204a670
#define G9ColMgr_Unregister         FUN_020bed1c
#define G9PlayerSubFx_Release       FUN_0203c824
#define G9Player_ResetWeaponSlot    FUN_0203a9a4
#define G9Player_ReleaseArmor       FUN_0203a834
#define G9Player_ClearVisuals       FUN_02038154
#define G9CharRes_FreeSlot          FUN_0203eee4
#define G9LobbyEntry_Reset          FUN_0206d178
#define G9LobbyEntry_Clear          FUN_0208286c
#define G9LobbyEntry_Configure      FUN_0206d1ec
#define G9Enemy_AllocAttackSlot     FUN_02074f94
#define G9ColVol_SetFlags           FUN_020c0484
#define G9Enemy_BindAttackEffect    FUN_02074fc4
#define G9EnemySpec_GetAttackFxIds  FUN_0203ffe8
#define G9Effect_SpawnProjectileEx  FUN_02049f0c
#define G9WeaponFx_RenderCallback   FUN_02048c68
#define G9WeaponFx_TriggerSlash     FUN_02048c80
#define G9SpawnMgr_GetFallbackPos   FUN_02040570
#define G9Vec3_RotateY              FUN_020bbfbc
#define G9Vec3_SubDelta             FUN_0203647c
#define G9PhotonMgr_GetSlotElement  FUN_02077cb0
#define G9WeaponObj_HasOffhand      FUN_0204fbd0
#define G9AuraFx_CreateOnBone       FUN_0207a0c4
#define G9Effect_SetMode            FUN_0204b450

/* ---- Wave 3 Structs, Constants & Function Bridges ---- */

/* FUN_0203a6f8: player weapon equip & model/palette apply */
#define G9_PLAYER_FLAG_EQUIP_PENDING 32u
#define G9_WEAPON_SUB_MASK          15u

typedef struct G9WeaponRenderSub {
    u8 pad_00[0x1c];          /* +0x00..+0x1b (0..27) */
    void *g3d_res;            /* +0x1c (28) */
} G9WeaponRenderSub;

typedef struct G9WeaponModelSlot {
    u8 pad_00[0x30];          /* +0x00..+0x2f (0..47) */
    G9WeaponRenderSub *render_sub; /* +0x30 (48) */
} G9WeaponModelSlot;

typedef struct G9WeaponObjPair {
    u8 pad_00[0x14];          /* +0x00..+0x13 (0..19) */
    G9WeaponModelSlot *primary_mdl; /* +0x14 (20) */
    G9WeaponModelSlot *offhand_mdl; /* +0x18 (24) */
} G9WeaponObjPair;

#ifdef __cplusplus
struct G9WeaponEquipActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();  virtual void v4();
    virtual void v5();  virtual void v6();  virtual void v7();  virtual void v8();  virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void OnWeaponEquipped(); /* slot 50 */

    u8 pad_04[0xf4];          /* +0x04..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    s32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x4c];         /* +0x100..+0x14b */
    u16 palette_arg;          /* +0x14c (332) */
    u8 pad_14e[0x32];         /* +0x14e..+0x17f */
    u8 saved_weapon_rec[4];   /* +0x180 (384) */
    u32 equip_bits;           /* +0x184 (388) */
    u8 pad_188[0x28];         /* +0x188..+0x1af */
    G9WeaponObjPair *weapon_obj; /* +0x1b0 (432) */
};
#endif

#define G9_AS_WEAPON_OBJ_PAIR(p)    ((G9WeaponObjPair *)(p))
#define G9_APPLY_WEAPON_PAL(sub, arg) do { \
    u16 _pal_arg = (arg); \
    void *_res = (sub)->g3d_res; \
    if (_res) G9G3dRes_ApplyPalette(_res, 0, _pal_arg); \
} while (0)
#define Player_EquipWeaponModel     FUN_0203a6f8

/* FUN_0203b43c: player field spawn initialization */
#define G9_SPAWN_RADIUS_CITY        1024
#define G9_SPAWN_RADIUS_FIELD       696
#define G9_PLAYER_STATE_IDLE        24
#define G9_PLAYER_IDLE_ANIM_MODE    4
#define G9_PLAYER_FLAG_ACTIVE       8u
#define G9_PLAYER_FLAG_HIDE_A       2u
#define G9_PLAYER_FLAG_HIDE_B       1u
#define G9_EFFECT_KIND_SHADOW       5u
#define G9_SHADOW_Y_OFFSET          205
#define G9_PLAYER_SUBSTATE_NONE     ((s8)255)

typedef struct G9SpawnPlayerActor {
    u8 pad_00[0x9c];          /* +0x00..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 (156..167) */
    u8 pad_a8[0x24];          /* +0xa8..+0xcb */
    s32 equip_slot;           /* +0xcc (204) */
    u32 pad_d0;               /* +0xd0 (208) */
    u32 chain_param;          /* +0xd4 (212) */
    u8 pad_d8[0x08];          /* +0xd8..+0xdf */
    G9SpawnedEffectObj *shadow_fx; /* +0xe0 (224) */
    u8 pad_e4[0x14];          /* +0xe4..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x08];         /* +0x100..+0x107 */
    s32 move_radius;          /* +0x108 (264) */
    u8 pad_10c[0x74];         /* +0x10c..+0x17f */
    u8 weapon_rec[32];        /* +0x180..+0x19f (384..415) */
    u8 armor_rec[4];          /* +0x1a0 (416) */
    u8 pad_1a4[0x5b];         /* +0x1a4..+0x1fe */
    s8 pending_slot;          /* +0x1ff (511) */
    u8 pad_200[0x40];         /* +0x200..+0x23f */
    s32 action_state;         /* +0x240 (576) */
} G9SpawnPlayerActor;

#define Player_InitFieldSpawn       FUN_0203b43c

/* FUN_02031014: stage session controller setup */
#define G9_STAGE_CTRL_SIZE          8u
#define G9_STAGE_SUB_AB_SIZE        20u
#define G9_STAGE_SUB_C_SIZE         224u
#define G9_STAGE_SPECIAL_CTRL_IDX   5u

typedef struct G9StageInputEntry {
    u32 active_id;            /* +0x00 */
    u32 payload;              /* +0x04 */
} G9StageInputEntry;

typedef struct G9StageInitInput {
    u32 entry_count;          /* +0x00 */
    G9StageInputEntry *entries; /* +0x04 */
} G9StageInitInput;

typedef struct G9StageSession {
    u32 reserved_00;          /* +0x00 */
    void *controllers[6];     /* +0x04..+0x1b (4..27) */
    void *sub_a;              /* +0x1c (28) */
    void *sub_b;              /* +0x20 (32) */
    void *sub_c;              /* +0x24 (36) */
    void *spawn_mgr;          /* +0x28 (40) */
    u32 ctrl_count;           /* +0x2c (44) */
    u8 pad_30[0x0c];          /* +0x30..+0x3b */
    VecFx32 custom_spawn_pos; /* +0x3c..+0x47 (60..71) */
    u16 custom_spawn_yaw;     /* +0x48 (72) */
    u16 pad_4a;               /* +0x4a */
    s32 use_custom_spawn;     /* +0x4c (76) */
} G9StageSession;

#define StageSession_InitControllers FUN_02031014

/* FUN_02034ee0: 2D collision zone hit-test */
#define G9_ZONE_SHAPE_CIRCLE        0
#define G9_ZONE_SHAPE_AABB          1
#define G9_ZONE_SHAPE_QUAD          2
#define G9_ZONE_FLAG_ENABLED        1u
#define G9_ZONE_FLAG_ALT_RESULT     2u

#ifdef __cplusplus
struct G9FixedVal {
    s32 raw;
    inline G9FixedVal() {}
    inline G9FixedVal(s32 v) : raw(v) {}
};

struct G9Vec2Fx {
    s32 x, y;
    inline G9Vec2Fx() {}
    inline G9Vec2Fx(s32 vx, s32 vy) : x(vx), y(vy) {}
};

extern G9FixedVal FUN_020bc5cc(const G9FixedVal &a, const G9FixedVal &b);
extern s32 FUN_020bca08(const G9Vec2Fx *pt, const G9Vec2Fx &v0, const G9Vec2Fx &v1, const G9Vec2Fx &v2, const G9Vec2Fx &v3);

#define G9Fixed_Mul                 FUN_020bc5cc
#define G9Geom_PointInQuad2D        FUN_020bca08

struct G9AreaZone2D {
    G9Vec2Fx pts[4];
    s32 min_x, min_y, max_x, max_y;
    u8 flags;
    s8 shape;
    inline s32 IsEnabled() const { if (flags & G9_ZONE_FLAG_ENABLED) return 1; return 0; }
    inline s32 IsAltResult() const { if (flags & G9_ZONE_FLAG_ALT_RESULT) return 1; return 0; }
    inline s32 InBounds(s32 px, s32 py) const {
        if (min_x <= px && px <= max_x && min_y <= py && py <= max_y) return 1;
        return 0;
    }
};

static inline s32 g9_fx_lt(s32 a, s32 b)
{
    if (a < b) return 1;
    return 0;
}
#endif

#define AreaZone2D_TestPoint        FUN_02034ee0

/* FUN_02032a9c: area trigger rule matcher */
#define G9_TRIGGER_KEY_TYPE_AREA    1
#define G9_TRIGGER_FLAG_SLOTS       3

#ifdef __cplusplus
struct G9AreaTriggerRule {
    s32 min_val;
    s32 max_val;
    s8 selector;
    s8 mode;
    s8 on_ids[3];
    s8 off_ids[3];

    bool CheckMode0(bool is_zero) const { return mode == 0 && is_zero; }
    bool CheckMode(bool is_zero, bool pred) const { return CheckMode0(is_zero) || (mode == 1 && pred); }
    bool MatchKey(s32 sel, bool is_zero, bool pred) const { return selector == sel && CheckMode(is_zero, pred); }
    bool CheckMin(s32 lvl) const { return min_val < 0 || min_val <= lvl; }
    bool CheckMax(s32 lvl) const { return max_val < 0 || lvl <= max_val; }
    bool MatchLevel(s32 lvl) const { return CheckMin(lvl) && CheckMax(lvl); }
    bool Match(s32 sel, bool is_zero, bool pred, s32 lvl) const {
        return MatchKey(sel, is_zero, pred) && MatchLevel(lvl);
    }
};

struct G9AreaEventDesc {
    u8 pad_00[59];            /* +0x00..+0x3a */
    u8 rule_count;            /* +0x3b (59) */
    u8 pad_3c[4];             /* +0x3c..+0x3f */
    G9AreaTriggerRule *rules; /* +0x40 (64) */
};
#endif

typedef struct G9SaveProgressSlot {
    u8 pad_00[3384];          /* +0x00..+0xd37 */
    s32 progress_level;       /* +0xd38 (3384) */
} G9SaveProgressSlot;

#define G9_AS_AREA_EVENT_DESC(p)    ((G9AreaEventDesc *)(p))
#define G9_AS_SAVE_PROGRESS(p)      ((G9SaveProgressSlot *)(p))
#define AreaEvent_ApplyTriggerRules FUN_02032a9c

/* FUN_020874b8: async save I/O state machine */
#define G9_SAVE_STATE_IDLE          0
#define G9_SAVE_STATE_WRITE_A       1
#define G9_SAVE_STATE_WRITE_B       2
#define G9_SAVE_STATE_VERIFY_A      3
#define G9_SAVE_STATE_VERIFY_B      4
#define G9_SAVE_STATE_COMPLETE      5
#define G9_SAVE_STATE_ERROR         6

typedef struct G9SaveIoFsm {
    u8 pad_00[52];            /* +0x00..+0x33 */
    s32 state;                /* +0x34 (52) */
    u8 pad_38[6440 - 56];     /* +0x38..+0x1927 */
    void *io_buf;             /* +0x1928 (6440) */
    u8 pad_192c[8];           /* +0x192c..+0x1933 */
    s32 mode_flag;            /* +0x1934 (6452) */
} G9SaveIoFsm;

#define SaveIoFsm_Step              FUN_020874b8

/* FUN_0207b26c & FUN_0207cfac: technique projectile initializers */
#define G9_TECH_TIER_COUNT          3
#define G9_TECH_SPEED_SHIFT         7
#define G9_TECH_LIFE_MULT           30
#define G9_TECH_FLAG_ACTIVE         1u
#define G9_TECH_FLAG_STOPPED        65536u
#define G9_TECH_DAMAGE_DEFAULT_A    22
#define G9_TECH_DAMAGE_DEFAULT_B    27

typedef struct G9TechParam6 {
    u8 bytes[6];              /* +0x00..+0x05 */
} G9TechParam6;

typedef struct G9TechParentInfo {
    u8 pad_00[96];            /* +0x00..+0x5f */
    s32 damage_power;         /* +0x60 (96) */
} G9TechParentInfo;

typedef struct G9TechProjActor {
    u8 pad_00[68];            /* +0x00..+0x43 */
    s32 base_frame;           /* +0x44 (68) */
    s32 end_frame;            /* +0x48 (72) */
    s32 frame_rate;           /* +0x4c (76) */
    u8 pad_50[12];            /* +0x50..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[120];           /* +0x6c..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 attack_power;         /* +0x100 (256) */
    u8 pad_104[12];           /* +0x104..+0x10f */
    s32 move_speed;           /* +0x110 (272) */
    s32 tech_level;           /* +0x114 (276) */
    s32 tech_tier;            /* +0x118 (280) */
    u8 pad_11c[40];           /* +0x11c..+0x143 */
    u8 col_vol[52];           /* +0x144..+0x177 (324..375) */
    u32 col_handle;           /* +0x178 (376) */
    s32 pad_17c;              /* +0x17c (380) */
    s32 tier_param;           /* +0x180 (384) */
    s32 proj_speed;           /* +0x184 (388) */
    s32 pad_188;              /* +0x188 (392) */
    s32 proj_mode;            /* +0x18c (396) */
} G9TechProjActor;

#define TechProj_InitBoltA          FUN_0207b26c
#define TechProj_InitBoltB          FUN_0207cfac

/* FUN_020884f0: party HUD / bubble slot layout sorter */
#define G9_HUD_PARTY_SLOT_COUNT     4
#define G9_HUD_GROUP_COUNT          2
#define G9_HUD_GROUP_MAX_ITEMS      2
#define G9_HUD_DEPTH_THRESHOLD      1119

typedef struct G9PartyHudSlotObj {
    u8 pad_00[232];           /* +0x00..+0xe7 */
    s32 actor_id;             /* +0xe8 (232) */
    u8 pad_ec[88];            /* +0xec..+0x143 */
    s32 visible;              /* +0x144 (324) */
    s32 screen_x;             /* +0x148 (328) */
    s32 screen_depth;         /* +0x14c (332) */
    u8 pad_150[24];           /* +0x150..+0x167 */
    s32 layout_side;          /* +0x168 (360) */
    s32 group_idx;            /* +0x16c (364) */
    s32 can_center;           /* +0x170 (368) */
} G9PartyHudSlotObj;

#define G9_AS_PARTY_HUD_SLOT(p)     ((G9PartyHudSlotObj *)(p))
#define PartyHud_SortAndRefresh     FUN_020884f0

/* FUN_0204411c: enemy hitbox part array initializer */
#define G9_PART_FLAG_HIT            1
#define G9_PART_FLAG_WEAK           2
#define G9_PART_FLAG_GUARD          4

typedef struct G9PartShapeCapsule {
    u16 axis_flags;           /* +0x00 */
    u16 pad_02;               /* +0x02 */
    u32 radius;               /* +0x04 */
    u32 height;               /* +0x08 */
} G9PartShapeCapsule;

typedef struct G9EnemyPartSpec {
    s8 shape_kind;            /* +0x00 */
    s8 pad_01;                /* +0x01 */
    s8 part_flags;            /* +0x02 */
    s8 anchor_kind;           /* +0x03 */
    s8 model_slot;            /* +0x04 */
    s8 bone_idx;              /* +0x05 */
    s8 pad_06[2];             /* +0x06..+0x07 */
    u32 off_x;                /* +0x08 */
    u32 off_y;                /* +0x0c */
    u32 off_z;                /* +0x10 */
    void *shape_data;         /* +0x14 */
} G9EnemyPartSpec;            /* 24 bytes */

typedef struct G9EnemyPartRuntime {
    s32 col_handle;           /* +0x00 */
    s32 part_idx;             /* +0x04 */
    s32 anchor_mode;          /* +0x08 */
    s32 model_slot;           /* +0x0c */
    s32 bone_idx;             /* +0x10 */
    u32 off_x;                /* +0x14 */
    u32 off_y;                /* +0x18 */
    u32 off_z;                /* +0x1c */
    s16 state_flags;          /* +0x20 */
    s16 aux_flags;            /* +0x22 */
    s32 shape_mode;           /* +0x24 */
    u32 radius;               /* +0x28 */
    u32 height;               /* +0x2c */
    u16 axis_flags;           /* +0x30 */
    u16 pad_32;               /* +0x32 */
} G9EnemyPartRuntime;         /* 52 bytes */

typedef struct G9EnemyPartSpecTable {
    u8 pad_00[16];            /* +0x00..+0x0f */
    G9EnemyPartSpec *specs;   /* +0x10 (16) */
    s32 part_count;           /* +0x14 (20) */
} G9EnemyPartSpecTable;

typedef struct G9EnemyPartsOwner {
    u8 pad_00[20];            /* +0x00..+0x13 */
    G9EnemyPartSpecTable *spec_tbl; /* +0x14 (20) */
    u8 pad_18[136];           /* +0x18..+0x9f */
    G9EnemyPartRuntime *parts;/* +0xa0 (160) */
    s32 part_count;           /* +0xa4 (164) */
} G9EnemyPartsOwner;

#define G9_AS_PART_RUNTIME_ARR(p)   ((G9EnemyPartRuntime *)(p))
#define G9_AS_PART_CAPSULE(p)       ((G9PartShapeCapsule *)(p))
#define EnemyParts_BuildFromSpec    FUN_0204411c

/* FUN_02031ce8: area settings resolver (by-value struct return) */
#define G9_AREA_OVERRIDE_KEEP       (-2)
#define G9_AREA_SUB8_COUNT          8

typedef struct G9AreaSub8 {
    s8 vals[8];
} G9AreaSub8;

typedef struct G9AreaSub10 {
    u16 vals[5];
} G9AreaSub10;

typedef struct G9AreaSettings {
    s8 param_00;
    s8 param_01;
    s8 param_02;
    s8 param_03;
    s8 param_04;
    s8 param_05;
    s8 param_06;
    s8 param_07;
    s8 param_08;
    s8 param_09;
    s8 param_0a;
    s8 pad_0b;
    u16 flags_0c;
    G9AreaSub8 sub_0e;
    G9AreaSub10 sub_16;
} G9AreaSettings;

typedef struct G9AreaOverrideDesc {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    s8 overrides[19];         /* +0x18..+0x2a */
} G9AreaOverrideDesc;

typedef struct G9AreaSettingsMgr {
    u8 pad_00[0x1c];          /* +0x00..+0x1b */
    G9AreaSettings *base_cfg; /* +0x1c */
} G9AreaSettingsMgr;

extern const G9AreaSettings DAT_020ec2d8;
#define g_G9DefaultAreaSettings     DAT_020ec2d8
#define G9_AS_AREA_OVERRIDE(p)      ((G9AreaOverrideDesc *)(p))
#define AreaSettings_Resolve        FUN_02031ce8

/* FUN_0208b2a4 & FUN_0208b99c: item class eligibility icons & equip check */
#define G9_CLASS_ICON_COUNT         7
#define G9_CLASS_HIGHLIGHT_ICON     92
#define G9_CLASS_ICON_START_X       (173 << FX32_SHIFT)
#define G9_CLASS_ICON_STEP_X        (11 << FX32_SHIFT)
#define G9_WEAPON_SUB_ALL_EQUIP     17

typedef struct G9ClassIconTable {
    u16 sprite_ids[8];        /* 0..6 = class icons, 7 = disabled fallback */
} G9ClassIconTable;

typedef struct G9IconDrawCmd {
    u16 sprite_id;            /* +0x00 */
    u16 param_a;              /* +0x02 */
    u16 param_b;              /* +0x04 */
    u16 pad_06;               /* +0x06 */
    s32 pos_x;                /* +0x08 */
    s32 pos_y;                /* +0x0c */
} G9IconDrawCmd;

typedef struct G9ItemPreviewUi {
    G9ItemKey4 item_key;      /* +0x00..+0x03 */
    u8 pad_04[28];            /* +0x04..+0x1f */
    void *tex_ctx;            /* +0x20 (32) */
} G9ItemPreviewUi;

typedef struct G9SaveCharProfile {
    u8 pad_00[32];            /* +0x00..+0x1f */
    s8 race;                  /* +0x20 (32) */
    s8 gender;                /* +0x21 (33) */
    s8 job_class;             /* +0x22 (34) */
    u8 pad_23[51];            /* +0x23..+0x55 */
    u8 level;                 /* +0x56 (86) */
} G9SaveCharProfile;

typedef struct G9EquipSpecRec {
    u32 weapon_flags;         /* +0x00: bits 18..19 gender, 20..26 class */
    u8 pad_04[3];             /* +0x04..+0x06 */
    u8 weapon_req_lv;         /* +0x07 */
    u8 pad_08[5];             /* +0x08..+0x0c */
    u8 armor_req_lv;          /* +0x0d (13) */
    u16 armor_equip_mask;     /* +0x0e (14): bits 0..1 gender, 2..8 class */
} G9EquipSpecRec;

extern G9ClassIconTable DAT_020f3eec;
#define g_G9ClassIconTable          DAT_020f3eec
#define G9_AS_SAVE_CHAR_PROFILE(p)  ((G9SaveCharProfile *)(p))
#define G9_AS_EQUIP_SPEC_REC(p)     ((G9EquipSpecRec *)(p))
#define G9_AS_VECFX16_PTR(p)        ((VecFx16 *)(p))
#define ItemUi_DrawClassIcons       FUN_0208b2a4
#define Item_CanActiveCharEquip     FUN_0208b99c

/* FUN_0208f544: Photon Art execution & PP spend */
#define G9_PA_UNIT_PP_SAVE          0x29
#define G9_PA_NET_EVENT_ID          7
#define G9_PA_MELEE_CAT_MIN         1
#define G9_PA_MELEE_CAT_MAX         7
#define G9_PA_RANGED_CAT_MIN        8
#define G9_PA_RANGED_CAT_MAX        13

#ifdef __cplusplus
struct G9PlayerInvSub {
    virtual void v0();
    virtual void v1();
    virtual s32 GetEquippedWeaponInfo(void *out_info); /* slot 2 */
};

struct G9PaActorObj {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual s32 GetActorType();                          /* slot 16 (+0x40) */
    virtual void v17(); virtual void v18(); virtual void v19();
    virtual void StartPhotonArt(u16 yaw, s32 pa_arg);    /* slot 20 (+0x50) */

    u8 pad_04[0x1c];          /* +0x04..+0x1f */
    G9PlayerInvSub inv_sub;   /* +0x20 */
    u8 pad_24[0xd8];          /* +0x24..+0xfb */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0x38];         /* +0x100..+0x137 */
    u16 charge_gauge;         /* +0x138 */
    u8 pad_13a[0x04];         /* +0x13a..+0x13d */
    u16 target_yaw;           /* +0x13e */
    u8 pad_140[0x10];         /* +0x140..+0x14f */
    u16 cur_pp;               /* +0x150 */
    u8 pad_152[0x2f];         /* +0x152..+0x180 */
    u8 weapon_category;       /* +0x181 */
    u8 pad_182[0xba];         /* +0x182..+0x23b */
    s32 charge_state;         /* +0x23c */
};

static inline s32 g9_pa_is_npc(G9PaActorObj *actor) { return (actor->GetActorType() == G9_ACTOR_KIND_NPC) ? 1 : 0; }
static inline s32 g9_pa_is_melee(s32 cat) { return (cat >= G9_PA_MELEE_CAT_MIN && cat <= G9_PA_MELEE_CAT_MAX) ? 1 : 0; }
static inline s32 g9_pa_is_ranged(s32 cat) { return (cat >= G9_PA_RANGED_CAT_MIN && cat <= G9_PA_RANGED_CAT_MAX) ? 1 : 0; }
#endif

#define Player_ExecutePhotonArt     FUN_0208f544

/* FUN_0203de2c: player actor teardown/despawn */
#define G9_PLAYER_STATE_DESPAWN_HUD 0x12
#define G9_PLAYER_SUB_FX_SLOTS      4
#define G9_PLAYER_TEARDOWN_FLAG_A   4u
#define G9_PLAYER_TEARDOWN_BIT_B    0x08000000u
#define G9_PLAYER_TEARDOWN_CLEAR_C  0x40000000u
#define G9_CAM_CALL_RESET20(cam)    (((G9CamUpdateFn)(*(void ***)(cam))[20])(cam))

#ifdef __cplusplus
struct G9DespawnPlayerActor {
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
    virtual void v48(); virtual void v49();
    virtual void CleanupVirtual(); /* slot 50 (+0xc8) */

    u8 pad_04[0x94];          /* +0x04..+0x97 */
    u8 res_slot_idx;          /* +0x98 */
    u8 pad_99[0x47];          /* +0x99..+0xdf */
    void *shadow_fx;          /* +0xe0 */
    u8 pad_e4[0x14];          /* +0xe4..+0xf7 */
    volatile u32 action_flags;/* +0xf8 */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0x43];         /* +0x100..+0x142 */
    s8 hud_slot_idx;          /* +0x143 */
    u8 pad_144[0xbb];         /* +0x144..+0x1fe */
    s8 pending_slot;          /* +0x1ff */
    u8 pad_200[0x38];         /* +0x200..+0x237 */
    s32 state_timer;          /* +0x238 */
    s32 charge_state;         /* +0x23c */
    s32 action_state;         /* +0x240 */
    u8 pad_244[0x0c];         /* +0x244..+0x24f */
    u32 teardown_flags;       /* +0x250 */
    u8 pad_254[0x40];         /* +0x254..+0x293 */
    void *aura_fx;            /* +0x294 */
    void *sub_effects[4];     /* +0x298..+0x2a7 */
    u8 pad_2a8[0x904];        /* +0x2a8..+0xbab */
    s32 col_handle;           /* +0xbac */
};
#endif

#define Player_TeardownOnDespawn    FUN_0203de2c

/* FUN_020828d0: lobby/mission list controller constructor */
#define G9_LOBBY_MAIN_SLOTS         20
#define G9_LOBBY_PRESET_SLOTS       4

typedef struct G9LobbyListEntry {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    u8 slot_kind;             /* +0x18 */
    u8 field_19;              /* +0x19 */
    u8 sub_mode;              /* +0x1a */
    u8 field_1b;              /* +0x1b */
    u8 pad_1c[8];             /* +0x1c..+0x23 */
    s32 state_val;            /* +0x24 */
    u8 pad_28[6];             /* +0x28..+0x2d */
    u8 flag_2e;               /* +0x2e */
    u8 priority_rank;         /* +0x2f */
    s32 field_30;             /* +0x30 */
} G9LobbyListEntry;           /* 52 bytes */

typedef struct G9LobbyListCtrl {
    G9LobbyListEntry main_list[G9_LOBBY_MAIN_SLOTS]; /* +0x000..+0x40f */
    s32 main_count;           /* +0x410 */
    s32 main_selected;        /* +0x414 */
    G9LobbyListEntry presets[G9_LOBBY_PRESET_SLOTS]; /* +0x418..+0x4e7 */
    s32 preset_count;         /* +0x4e8 */
    s32 preset_cursor;        /* +0x4ec */
    s32 preset_scroll;        /* +0x4f0 */
    s32 preset_selected;      /* +0x4f4 */
} G9LobbyListCtrl;

#define G9_LOBBY_PRESETS_END(ctrl)  ((G9LobbyListEntry *)&(ctrl)->preset_count)
#define LobbyListCtrl_Ctor          FUN_020828d0

/* FUN_02037404: enemy ranged projectile attack spawner */
#define G9_ENEMY_MUZZLE_FX_KIND     49u
#define G9_ENEMY_PROJ_FX_KIND       56u
#define G9_ENEMY_PROJ_SPAWN_SUB     7
#define G9_ENEMY_PROJ_COL_RADIUS    614u
#define G9_ENEMY_PROJ_COL_FLAGS     8
#define G9_ENEMY_PROJ_ID_COUNT      5

typedef struct G9ColShapeTail32 {
    u32 words[8];
} G9ColShapeTail32;

typedef struct G9EnemyAttackDesc {
    u16 fx_ids[7];            /* +0x00..+0x0d (0..6) */
    u16 pad_0e[9];            /* +0x0e..+0x1f */
    VecFx32 pos;              /* +0x20..+0x2b (8..10) */
    u32 pad_2c[3];            /* +0x2c..+0x37 (11..13) */
    u16 pad_38;               /* +0x38 */
    u16 yaw;                  /* +0x3a (58) */
    u32 pad_3c[6];            /* +0x3c..+0x53 (15..20) */
    u32 fx_kind;              /* +0x54 (21) */
    u32 owner_id;             /* +0x58 (22) */
    s32 step_rate;            /* +0x5c (23) */
    u32 extra_val;            /* +0x60 (24) */
} G9EnemyAttackDesc;

typedef struct G9EnemyProjCaster {
    u8 pad_00[12];            /* +0x00..+0x0b */
    u32 actor_id;             /* +0x0c (12) */
    u32 pad_10;               /* +0x10 */
    s8 **spec_meta;           /* +0x14 (20) */
    u8 pad_18[76];            /* +0x18..+0x63 */
    u8 resist_ctx[4];         /* +0x64 (100) */
} G9EnemyProjCaster;

#define G9_COPY_COL_TAIL32(dst, src) (*(G9ColShapeTail32 *)(dst) = *(G9ColShapeTail32 *)(src))
#define Enemy_SpawnRangedAttack     FUN_02037404

/* FUN_02048b14: weapon-attached slash/charge effect updater */
#define G9_WEAPON_FX_CAT_ROT_A      13
#define G9_WEAPON_FX_CAT_ROT_B      10
#define G9_WEAPON_FX_SLASH_MIN      8
#define G9_WEAPON_FX_SLASH_MAX      13

typedef struct G9WeaponSlashEffect {
    u8 pad_00[48];            /* +0x00..+0x2f */
    void *render_node;        /* +0x30 (48) */
    u8 pad_34[40];            /* +0x34..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[8];             /* +0x68..+0x6f */
    MtxFx33 orient_mtx;       /* +0x70..+0x93 (112..147) */
    u8 pad_94[84];            /* +0x94..+0xe7 */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[24];            /* +0xec..+0x103 */
    u32 bone_idx;             /* +0x104 (260) */
    VecFx32 bone_offset;      /* +0x108..+0x113 (264..275) */
    s32 locked_flag;          /* +0x114 (276) */
    s32 skip_slash;           /* +0x118 (280) */
    s32 weapon_cat;           /* +0x11c (284) */
    s32 pad_120;              /* +0x120 (288) */
    s32 cb_bound;             /* +0x124 (292) */
    s32 pad_128;              /* +0x128 (296) */
    u16 use_callback;         /* +0x12c (300) */
} G9WeaponSlashEffect;

#define Effect_UpdateWeaponSlash    FUN_02048b14

/* FUN_020403f0: 4-member party formation spawn point builder */
#define G9_FORMATION_SLOTS          4u
#define G9_FORMATION_FLAG_INIT      1u
#define G9_ANGLE_QUARTER_TURN       0x4000
#define G9_ANGLE_HALF_TURN          0x8000
#define G9_ANGLE_THREE_QUARTER      0xc000

typedef struct G9FormationSlot {
    VecFx32 pos;              /* +0x00..+0x0b */
    u16 yaw;                  /* +0x0c */
    u16 pad_0e;               /* +0x0e */
    u32 valid_flag;           /* +0x10 */
} G9FormationSlot;            /* 20 bytes (0x14) */

typedef struct G9PartySpawnMgr {
    VecFx32 origin_pos;       /* +0x00..+0x0b */
    u16 origin_yaw;           /* +0x0c */
    u16 pad_0e;               /* +0x0e */
    u32 has_origin;           /* +0x10 */
    G9FormationSlot slots[4]; /* +0x14..+0x63 */
    u8 pad_64[0x14];          /* +0x64..+0x77 */
    u32 spread_enabled;       /* +0x78 */
} G9PartySpawnMgr;

#define PartySpawnMgr_BuildFormation FUN_020403f0

/* FUN_02049468: dual weapon-element aura effect updater */
#define G9_AURA_ELEM_NONE           6
#define G9_AURA_BONE_PRIMARY        8
#define G9_AURA_BONE_OFFHAND        5
#define G9_AURA_FLAG_SUPPRESS       1u

typedef struct G9AuraChildFx {
    u8 pad_00[260];           /* +0x00..+0x103 */
    s32 reset_flag;           /* +0x104 (260) */
    s32 elem_kind;            /* +0x108 (264) */
} G9AuraChildFx;

typedef struct G9AuraOwnerActor {
    u8 pad_00[432];           /* +0x00..+0x1af */
    void *weapon_obj;         /* +0x1b0 (432) */
} G9AuraOwnerActor;

typedef struct G9AuraHostEffect {
    u8 pad_00[228];           /* +0x00..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[32];            /* +0xec..+0x10b */
    s32 allow_offhand;        /* +0x10c (268) */
    G9AuraChildFx *primary_aura; /* +0x110 (272) */
    G9AuraChildFx *offhand_aura; /* +0x114 (276) */
    s32 disabled;             /* +0x118 (280) */
} G9AuraHostEffect;

#define G9_AS_AURA_CHILD(p)         ((G9AuraChildFx *)(p))
#define G9_AS_AURA_OWNER(p)         ((G9AuraOwnerActor *)(p))
#define WeaponAura_UpdateElements   FUN_02049468

/* =========================================================================
 * Wave 4: Status/Damage, Tech Bolts, Enemy Hits, Net Actions & Attachments
 * ========================================================================= */

#define G9_FX_ROUND_FLOAT(dur)      ((s32)(((dur) > 0) ? (0.5f + (float)((dur) << 12)) : ((float)((dur) << 12) - 0.5f)))
#define G9_NZ_BIT(flags, mask)      ((!(((flags) & (mask)) == 0)) != 0)
#define G9_BOOL_NONZERO(val)        ((!!(val)) != 0)
#define G9_NEZ(val)                 ((val) != 0)
#define G9_IS_TRUE(cond)            (((cond) ? 1 : 0) != 0)
#define G9_IS_FALSE(cond)           (((cond) ? 1 : 0) == 0)
#define G9_SAFE_DELETE_FX(slot)     do { void *_p = (slot); if (_p) { G9FxNode_Destroy(_p); (slot) = 0; } } while (0)

/* Wave 4 globals */
extern s32 DAT_020f2a30[];
extern s32 DAT_020f2a3c[];
extern s32 DAT_020fc988;
extern s32 UNK_020f2c1c[];
extern s32 UNK_020f2b8c[];
extern VecFx32 UNK_020f2a48;
extern VecFx32 UNK_020f2a54;
extern MtxFx43 UNK_02105768;
extern const s8 UNK_020f3e04[];
extern void *DAT_02108c68;
extern s32 DAT_020f2b5c[];
extern s32 DAT_020f2b68[];
extern s32 DAT_020f2c04[];
extern u16 DAT_020f2a0a[];

#define g_G9BurstScaleLowTbl        DAT_020f2a30
#define g_G9BurstScaleHighTbl       DAT_020f2a3c
#define g_G9FloorClampY             DAT_020fc988
#define g_G9TechTierTableC          UNK_020f2c1c
#define g_G9TechTierTableD          UNK_020f2b8c
#define g_G9TechMaskTemplateC       UNK_020f2a48
#define g_G9TechMaskTemplateD       UNK_020f2a54
#define g_G9ActiveCamMtx43          UNK_02105768
#define g_G9ItemStatUiLayout        UNK_020f3e04
#define g_G9StageGimmickMgr         DAT_02108c68
#define g_G9DebrisScaleBaseTbl      DAT_020f2b5c
#define g_G9DebrisScaleRangeTbl     DAT_020f2b68
#define g_G9DebrisSpreadTbl         DAT_020f2c04
#define g_G9DebrisParamTbl          DAT_020f2a0a

/* Wave 4 externs */
extern void FUN_0207f4d4(void *slot);
extern s32 FUN_0207f7a4(void *ctx, s32 type, s32 level);
extern s32 FUN_0207f7d8(void *ctx, s32 type, s32 level);
extern s32 FUN_0207f8b0(void *ctx, s32 slot_idx, s32 val);
extern s32 FUN_020459a4(s32 actor_id);
extern u32 FUN_020a8bb0(void *rec);
extern s32 FUN_0207efd8(VecFx32 *a, VecFx32 *b);
extern s32 FUN_0207b860(void *rng, s32 max_val);
extern void FUN_0207f3fc(void *zone_id);
extern void FUN_0207f418(void *zone_id);
extern s32 FUN_02078188(s32 actor_id);
extern void *FUN_020856f4(s32 actor_id);
extern void FUN_02032838(void *dst_id, void *src_id);
extern s32 FUN_0204e944(VecFx32 *out_pos, s32 actor_id, s32 mode);
extern s32 FUN_0207f4b4(void *zone_id);
extern s32 FUN_0207f45c(void *id_a, void *id_b);
extern s32 FUN_0204e88c(VecFx32 *a, VecFx32 *b, u32 radius);
extern s32 FUN_0204dd54(s32 actor_id, u32 tech_kind);
extern s32 FUN_0203bf3c(void *actor);
extern s32 FUN_0203b41c(void *actor);
extern void FUN_0203807c(void *model, s32 x, s32 y, s32 z);
extern void FUN_020391cc(void *actor, s32 flag);
extern void FUN_020b5ad8(void *mgr, s32 actor_id);
extern void FUN_0206f558(void *evt);
extern void FUN_02039050(void *actor, void (*cb)(void *));
extern void FUN_0203aaf0(void *actor, s32 flag);
extern void FUN_0206f664(void);
extern void FUN_0206f5e4(void);
extern void FUN_0207088c(void *actor, s32 arg);
extern void *FUN_02086150(u32 actor_id);
extern s32 FUN_0203eb14(u32 slot_idx);
extern void FUN_0203c004(void *actor);
extern void FUN_0203bc80(void *actor);
#ifndef G9_SELF_02080198
extern void FUN_02080198(void *fx, void *model);
#endif
extern void FUN_0204bf88(void *fx);
extern void FUN_020369c8(void *enemy, s32 val, s32 kind, s32 part_idx);
extern void FUN_02037930(void *ai_obj, void *dmg, void *ctx);
extern void FUN_020362ec(void *enemy, u32 attacker_id, u32 extra, s32 code);
extern void *FUN_0203686c(void *enemy, s32 part_id);
extern s32 FUN_020b9a2c(void *enemy, s32 hit_kind);
extern u32 FUN_02084cc0(void *area_buf);
extern void FUN_02087d50(void *fx);
extern void FUN_02087f64(void *fx);
extern void FUN_02087f8c(void *fx);
extern void FUN_0206e730(void *node, void (*cb)(void *));
extern void FUN_0206e740(void *node, void *ctx);
extern void FUN_020492e8(void *fx, s32 param);
extern void FUN_02047314(void *desc, s32 param);
extern void *FUN_02079114(void);
extern void *FUN_02077f3c(void);
extern void *FUN_020b07b0(void *save_mgr);
extern void *FUN_020b0828(void *save_mgr);
extern s32 FUN_0208b09c(void *ui, void *item);
extern s32 FUN_02078038(void *mgr);
extern s32 FUN_020848e0(s32 cat, s32 val);
extern void FUN_0203955c(void *rec);
extern void FUN_020b5b64(void *stat_ui, void *rec, s32 col);
extern void FUN_020b5e54(void *stat_ui, void *rec, s32 col);
extern void FUN_020b5f5c(void *stat_ui, void *rec, s32 col);
extern void FUN_020b5c64(void *stat_ui, void *rec, s32 col);
extern void FUN_020b5d54(void *stat_ui, void *rec, s32 col);
extern void FUN_020c331c(s32 icon, s32 x, s32 y, s32 ctx);
extern void FUN_02079160(void *mgr, void *pos, s32 a, s32 b, s32 val, s32 c, s32 d, s32 e, s32 f);
extern s32 FUN_0204c1d8(void *loader, s32 *out_sel);
extern s32 FUN_0204b748(void *loader);
extern void *FUN_02045bd8(s32 id, void *key, s32 idx, s32 sub, s32 sel, void (*cb)(void), void *ctx);
extern void *FUN_02045b50(s32 id, s32 a, s32 b);
extern void FUN_02045e90(void *dst, void *ptrs, s32 result);
extern void FUN_0204bd24(void);
extern void *FUN_02030540(void *obj);
extern void *FUN_02034b78(void);
extern void FUN_020302e8(VecFx32 *out_pos, void *obj);
extern void FUN_02030da8(void *out_key, void *obj);
extern void FUN_02079c14(void *out_pkt, void *key, s32 mode);
extern void FUN_02033170(void *flow_sub);
extern void FUN_02079f10(void *obj);
extern void FUN_0207a070(void *obj);
extern void FUN_02035144(void *mgr, s32 handle);
extern void FUN_0207a030(void *obj);
extern s32 FUN_02044c84(void *out_shape, void *src_desc, VecFx32 *pos, u16 yaw);
extern s32 FUN_020350d0(void *mgr, void *shape);
extern s32 FUN_02033418(void *mgr, s32 group, s32 kind);
extern void FUN_02085380(void *pkt);
extern void FUN_0206f6bc(void *actor, s32 a, s32 b);
extern void FUN_0206f93c(void *actor, s32 a, s32 b);
extern void FUN_0206fa64(void *actor, s32 a);
#ifndef G9_SELF_0206FB84
extern void FUN_0206fb84(void *actor, s32 a);
#endif
extern void FUN_0206fd10(void *actor);
extern void FUN_0206fd64(void *actor);
extern void FUN_0207005c(void *actor);
extern void FUN_0207007c(void *actor);
extern void FUN_0206f670(void *actor);
extern void FUN_0206f810(void *actor);
extern void FUN_0206f570(void *actor);
extern void FUN_02090754(void *actor);
extern void FUN_0208d98c(void *req);
extern void FUN_0203bca0(void *actor);
extern void *FUN_02085640(void);
extern s32 FUN_0208546c(void);
extern s32 FUN_0203b3e4(void *actor);

#ifndef G9_SELF_0207F540
extern void FUN_0207f540(void *resist_ctx, void *dmg);
#endif
#ifndef G9_SELF_020368B0
extern void FUN_020368b0(void *enemy, s32 part_idx, s32 kind, s32 action, s32 is_local);
#endif
#ifndef G9_SELF_0206F3F4
extern void FUN_0206f3f4(void *actor, s32 delta_hp, s32 flinch, s32 knockback);
#endif
#ifdef G9_USE_REVIVE_2ARG
extern void FUN_0203b6e4(void *actor, s32 param);
#endif

#define G9Math_Abs                  FUN_02000ec4
#define G9Status_ClearAilment       FUN_0207f4d4
#define G9Status_GetAilmentRate     FUN_0207f7a4
#define G9Status_GetAilmentDur      FUN_0207f7d8
#define G9Status_GetBuffDur         FUN_0207f8b0
#define G9Actor_HasArmorModel       FUN_020459a4
#define G9ArmorRec_GetModelKind     FUN_020a8bb0
#define G9Vec3_NotEqual             FUN_0207efd8
#define G9Rng_NextInt               FUN_0207b860
#define G9ZoneId_Init               FUN_0207f3fc
#define G9ZoneId_Clear              FUN_0207f418
#define G9Actor_IsPlayerOrNpc       FUN_02078188
#define G9Actor_GetZoneId           FUN_020856f4
#define G9ZoneId_Copy               FUN_02032838
#define G9Enemy_GetWorldPos         FUN_0204e944
#define G9ZoneId_IsValid            FUN_0207f4b4
#define G9ZoneId_Equals             FUN_0207f45c
#define G9Geom_WithinRadiusXZ       FUN_0204e88c
#define G9Actor_GetTechLevel        FUN_0204dd54
#define G9Player_CanTakeHit         FUN_0203bf3c
#define G9Player_IsInvincible       FUN_0203b41c
#define G9Model_SetWorldPos         FUN_0203807c
#define G9Player_ResetComboState    FUN_020391cc
#define G9DamageNumMgr_ClearOwner   FUN_020b5ad8
#define G9DamageEvt_Init            FUN_0206f558
#define G9Player_SetHitCallback     FUN_02039050
#define G9Player_SetHitFlash        FUN_0203aaf0
#define G9Player_OnKnockbackHit     FUN_0206f664
#define G9Player_OnStandardHit      FUN_0206f5e4
#define G9Player_AimRangedInput     FUN_0207088c
#define G9PartySlot_GetState        FUN_02086150
#define G9CharRes_IsSlotLoaded      FUN_0203eb14
#define G9Player_EndInvulnTimer     FUN_0203c004
#define G9Player_OnAuraFxDone       FUN_0203bc80
#define G9Effect_UpdateSpecialBone  FUN_02080198
#define G9Effect_RebuildMatrix      FUN_0204bf88
#define G9Enemy_ShowDamageNumber    FUN_020369c8
#define G9EnemyAi_OnPartHit         FUN_02037930
#define G9Enemy_ApplyHitImpulse     FUN_020362ec
#define G9Enemy_GetHitReactionRec   FUN_0203686c
#define G9Enemy_CanFlinch           FUN_020b9a2c
#define G9AreaSync_GetLocalId       FUN_02084cc0
#define G9Status_ApplyHitEffects    FUN_0207f540
#define G9Enemy_SpawnHitEffect      FUN_020368b0
#define G9BillboardFx_StepParams    FUN_02087d50
#define G9BillboardFx_PreRender     FUN_02087f64
#define G9BillboardFx_PostRender    FUN_02087f8c
#define G9RenderNode_SetPostCb      FUN_0206e730
#define G9RenderNode_SetPostCtx     FUN_0206e740
#define G9G3dRes_ResetMaterial      FUN_0201d3fc
#define G9WeaponAura_SetFadeSpeed   FUN_020492e8
#define G9Effect_SpawnDirect        FUN_02047314
#define G9FontMgr_GetInstance       FUN_02079114
#define G9UiTexMgr_GetInstance      FUN_02077f3c
#define G9SaveMgr_GetEquippedWeapon FUN_020b07b0
#define G9SaveMgr_GetEquippedArmor  FUN_020b0828
#define G9ItemUi_ResolveSubOffset   FUN_0208b09c
#define G9UiTexMgr_GetIconCtx       FUN_02078038
#define G9Item_ResolveStatLabelVal  FUN_020848e0
#define G9ItemRec_Normalize         FUN_0203955c
#define G9StatUi_DrawWeaponCmpA     FUN_020b5b64
#define G9StatUi_DrawArmorCmpA      FUN_020b5e54
#define G9StatUi_DrawArmorCmpB      FUN_020b5f5c
#define G9StatUi_DrawWeaponCmpB     FUN_020b5c64
#define G9StatUi_DrawWeaponCmpC     FUN_020b5d54
#define G9UiIcon_DrawAt             FUN_020c331c
#define G9FontMgr_DrawNumber        FUN_02079160
#define G9WeaponLoader_SelectPart   FUN_0204c1d8
#define G9WeaponLoader_Finish       FUN_0204b748
#define G9WeaponArc_LoadPartAsync   FUN_02045bd8
#define G9WeaponArc_LoadOffhand     FUN_02045b50
#define G9WeaponModel_CommitParts   FUN_02045e90
#define G9WeaponLoader_OnPartLoaded FUN_0204bd24
#define G9Gimmick_GetTriggerDesc    FUN_02030540
#define G9TriggerMgr_GetInstance    FUN_02034b78
#define G9Gimmick_GetWorldPos       FUN_020302e8
#define G9Gimmick_BuildNetKey       FUN_02030da8
#define G9GimmickPkt_Init           FUN_02079c14
#define G9GameFlow_NotifyGimmick    FUN_02033170
#define G9Gimmick_CloseVisual       FUN_02079f10
#define G9Gimmick_OnDeactivate      FUN_0207a070
#define G9TriggerMgr_RemoveBox      FUN_02035144
#define G9Gimmick_OnDestroy         FUN_0207a030
#define G9Gimmick_BuildTriggerBox   FUN_02044c84
#define G9TriggerMgr_AddBox         FUN_020350d0
#define G9StageGimmick_Trigger      FUN_02033418
#define G9NetActionPkt_Init         FUN_02085380
#define G9Player_ApplyHpDelta       FUN_0206f3f4
#define G9Player_OnActionKind3      FUN_0206f6bc
#define G9Player_OnActionKind4      FUN_0206f93c
#define G9Player_OnActionKind5      FUN_0206fa64
#define G9Player_OnActionKind7      FUN_0206fb84
#define G9Player_OnActionKind8      FUN_0206fd10
#define G9Player_OnActionKind9      FUN_0206fd64
#define G9Player_OnActionKind10     FUN_0207005c
#define G9Player_OnActionKind11     FUN_0207007c
#define G9Player_OnActionKind12     FUN_0206f670
#define G9Player_OnActionKind13     FUN_0206f810
#define G9Player_OnActionKind14Cb   FUN_0206f570
#define G9Player_OnActionRevive     FUN_0203b6e4
#define G9Player_SyncLocalState     FUN_02090754
#define G9NetPosReq_Init            FUN_0208d98c
#define G9Player_OnActionKind18     FUN_0203bca0
#define G9Player_GetLocalPtr        FUN_02085640
#define G9Party_GetLocalSlotId      FUN_0208546c
#define G9Player_NeedsPosSync       FUN_0203b3e4

/* ---- Wave 4 Structs, Constants & Function Bridges ---- */

/* FUN_0207f540: actor status ailment & buff-slot applicator */
#define G9_STATUS_FLAG_CLEAR_ALL    64
#define G9_STATUS_FLAG_CLEAR_KIND1  1024

typedef struct G9StatusBuffSlot {
    s32 duration;             /* +0x00 */
    s32 level;                /* +0x04 */
} G9StatusBuffSlot;

typedef struct G9StatusStateObj {
    s32 owner_id;             /* +0x00 */
    s32 ailment_type;         /* +0x04 */
    s32 ailment_rate;         /* +0x08 */
    s32 ailment_timer;        /* +0x0c */
    s32 ailment_level;        /* +0x10 */
    G9StatusBuffSlot slots[2];/* +0x14..+0x23 */
} G9StatusStateObj;

typedef struct G9StatusHitPayload {
    u8 pad_00[8];             /* +0x00..+0x07 */
    s16 hit_flags;            /* +0x08 */
    s16 aux_flags;            /* +0x0a */
    s8 ailment_type;          /* +0x0c */
    s8 ailment_level;         /* +0x0d */
    s8 custom_dur;            /* +0x0e */
    s8 buff_levels[2];        /* +0x0f..+0x10 */
    s8 buff_durs[2];          /* +0x11..+0x12 */
} G9StatusHitPayload;

#define StatusState_ApplyHit        FUN_0207f540

/* FUN_0203a850: armor/shield equip & model bind */
#define G9_ARMOR_MAX_VARIANT        33
#define G9_PLAYER_FLAG_ARMOR_PEND   64u

typedef struct G9ArmorEquipActor {
    u8 pad_00[0xf8];          /* +0x00..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    s32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x43];         /* +0x100..+0x142 */
    s8 armor_model_kind;      /* +0x143 (323) */
    u8 pad_144[0x08];         /* +0x144..+0x14b */
    u16 palette_arg;          /* +0x14c (332) */
    u8 pad_14e[0x06];         /* +0x14e..+0x153 */
    u16 photon_gauge;         /* +0x154 (340) */
    u8 pad_156[0x4a];         /* +0x156..+0x19f */
    u8 saved_armor_rec[20];   /* +0x1a0..+0x1b3 (416..435) */
    G9WeaponObjPair *armor_obj; /* +0x1b4 (436) */
} G9ArmorEquipActor;

#define Player_EquipArmorModel      FUN_0203a850

/* FUN_0207ee74: expanding particle burst initializer */
#define G9_BURST_LIFE_FRAMES        5
#define G9_BURST_RAND_MAX           4095

typedef struct G9BurstParticleFx {
    u8 pad_00[72];            /* +0x00..+0x47 */
    s32 end_frame;            /* +0x48 (72) */
    s32 frame_rate;           /* +0x4c (76) */
    VecFx32 scale;            /* +0x50..+0x5b (80..91) */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[156];           /* +0x68..+0x103 */
    s32 scale_step;           /* +0x104 (260) */
} G9BurstParticleFx;

#define BurstParticleFx_Init        FUN_0207ee74

/* FUN_0204e738: actor-to-actor range & zone check */
#define Party_CheckActorsInRange    FUN_0204e738

/* FUN_0204ddd8: technique cast PP validation & spend */
#define G9_TECH_UNIT_PP_SAVE        43u

typedef struct G9TechParamSplit14 {
    G9TechParam6 normal_part; /* +0x00..+0x05 */
    G9TechParam6 charged_part;/* +0x06..+0x0b */
    u8 tail[2];               /* +0x0c..+0x0d */
} G9TechParamSplit14;

typedef struct G9TechCasterActor {
    u8 pad_00[32];            /* +0x00..+0x1f */
    u8 inv_ctx[4];            /* +0x20 (32) */
} G9TechCasterActor;

#define G9_AS_TECH_SPLIT14(p)       ((G9TechParamSplit14 *)(p))
#define G9_AS_TECH_CASTER(p)        ((G9TechCasterActor *)(p))
#define Tech_TryConsumeCastPp       FUN_0204ddd8

/* FUN_0206f3f4: player HP delta, flinch & damage popup */
#define G9_PLAYER_FLAG_SUPER_ARMOR  0x100u
#define G9_PLAYER_FLINCH_ANIM       7
#define G9_PLAYER_STATE_FLINCH      4
#define G9_PLAYER_DMG_EVT_TIMER     10

typedef struct G9DamagePopupEvt {
    s32 evt_kind;             /* +0x00 */
    VecFx32 pos;              /* +0x04..+0x0f */
    s32 amount;               /* +0x10 */
    s32 timer;                /* +0x14 */
    s32 extra_a;              /* +0x18 */
    s32 extra_b;              /* +0x1c */
} G9DamagePopupEvt;

#ifdef __cplusplus
struct G9DamageablePlayer {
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
    virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual void OnFlinchStart(); /* slot 51 (+0xcc) */

    u8 pad_04[0x4c];          /* +0x04..+0x4f */
    G9ReviveBaseStats base_stats; /* +0x50..+0x5f */
    u8 pad_60[0x2c];          /* +0x60..+0x8b */
    void *model_obj;          /* +0x8c */
    u8 pad_90[0x0c];          /* +0x90..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 */
    u8 pad_a8[0x0c];          /* +0xa8..+0xb3 */
    VecFx32 prev_pos;         /* +0xb4..+0xbf */
    u8 pad_c0[0x18];          /* +0xc0..+0xd7 */
    s32 flinch_param;         /* +0xd8 */
    u8 pad_dc[0x1c];          /* +0xdc..+0xf7 */
    u32 action_flags;         /* +0xf8 */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0x4e];         /* +0x100..+0x14d */
    u16 cur_hp;               /* +0x14e */
    u8 pad_150[0xf0];         /* +0x150..+0x23f */
    s32 action_state;         /* +0x240 */
};
#endif

#define Player_ApplyDamageOrHeal    FUN_0206f3f4

/* FUN_0208f398: player attack/combo input dispatcher */
#define G9_ACTION_FLAG_SPECIAL_ATK  0x400000u
#define G9_ACTION_FLAG_CHAIN_READY  0x80u
#define G9_WEAPON_CAT_NO_COMBO_A    12
#define G9_WEAPON_CAT_NO_COMBO_B    13
#define G9_WEAPON_CAT_SPECIAL_ALT   16

#ifdef __cplusplus
struct G9AttackDispatchActor {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40();
    virtual void DoAttack1(u16 yaw, s32 arg);   /* +0x44 */
    virtual void DoAttack2(u16 yaw, s32 arg);   /* +0x48 */
    virtual void DoAttack3(u16 yaw, s32 arg);   /* +0x4c */
    virtual void v50();
    virtual void DoSpecialAtk(u16 yaw, s32 arg);/* +0x54 */
    virtual void DoAltAtk(u16 yaw, s32 arg);    /* +0x58 */

    u8 pad_04[0xf4];          /* +0x04..+0xf7 */
    u32 action_flags;         /* +0xf8 */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0x38];         /* +0x100..+0x137 */
    u16 charge_gauge;         /* +0x138 */
    u8 pad_13a[0x04];         /* +0x13a..+0x13d */
    u16 target_yaw;           /* +0x13e */
    u8 pad_140[0x41];         /* +0x140..+0x180 */
    u8 weapon_category;       /* +0x181 */
    u8 pad_182[0xba];         /* +0x182..+0x23b */
    s32 charge_state;         /* +0x23c */
    s32 action_state;         /* +0x240 */
};
#endif

#define Player_DispatchAttackInput  FUN_0208f398

/* FUN_0203a594: player invulnerability/aura countdown stepper */
#define G9_PLAYER_FLAG_DUAL_AURA    0x8000u
#define G9_PLAYER_FLAG_AURA_SFX     0x80000u
#define G9_SFX_AURA_BANK            1
#define G9_SFX_AURA_ID              30

typedef struct G9PartySlotState {
    u8 pad_00[140];           /* +0x00..+0x8b */
    s8 active_flag;           /* +0x8c (140) */
} G9PartySlotState;

typedef struct G9AuraTimerPlayer {
    u8 pad_00[152];           /* +0x00..+0x97 */
    u8 res_slot_idx;          /* +0x98 (152) */
    u8 pad_99[27];            /* +0x99..+0xb3 */
    VecFx32 prev_pos;         /* +0xb4..+0xbf (180..191) */
    u8 pad_c0[56];            /* +0xc0..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    u32 actor_id;             /* +0xfc (252) */
    u8 pad_100[196];          /* +0x100..+0x1c3 */
    void *aura_fx;            /* +0x1c4 (452) */
    u8 pad_1c8[48];           /* +0x1c8..+0x1f7 */
    s32 invuln_timer;         /* +0x1f8 (504) */
    u8 pad_1fc[75];           /* +0x1fc..+0x246 */
    s8 aura_tick_count;       /* +0x247 (583) */
} G9AuraTimerPlayer;

#define G9_AS_PARTY_SLOT_STATE(p)   ((G9PartySlotState *)(p))
#define Player_StepInvulnAura       FUN_0203a594

/* FUN_02080394: bone-attached effect position & orientation update */
#define G9_SPECIAL_BONE_MIN         14
#define G9_SPECIAL_BONE_MAX         17
#define G9_BONE_FX_FLAG_FLOOR_Y     2
#define G9_BONE_FX_FLAG_SYNC_YAW    4
#define G9_BONE_FX_FLAG_COPY_ROT    8

typedef struct G9BoneOwnerActor {
    u8 pad_00[140];           /* +0x00..+0x8b */
    void *model_obj;          /* +0x8c (140) */
    u8 pad_90[48];            /* +0x90..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
} G9BoneOwnerActor;

typedef struct G9BoneFollowEffect {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[4];             /* +0x6c..+0x6f */
    MtxFx33 orient_mtx;       /* +0x70..+0x93 (112..147) */
    u8 pad_94[84];            /* +0x94..+0xe7 */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[17];            /* +0xec..+0xfc */
    u8 attach_flags;          /* +0xfd (253) */
    s8 bone_idx;              /* +0xfe (254) */
    s8 alt_rot_bone;          /* +0xff (255) */
    s8 use_local_offset;      /* +0x100 (256) */
    u8 pad_101;               /* +0x101 */
    s16 off_x;                /* +0x102 (258) */
    s16 off_y;                /* +0x104 (260) */
    s16 off_z;                /* +0x106 (262) */
    u16 base_yaw;             /* +0x108 (264) */
    u16 synced_yaw;           /* +0x10a (266) */
} G9BoneFollowEffect;

#define G9_AS_BONE_OWNER(p)         ((G9BoneOwnerActor *)(p))
#define Effect_SyncToOwnerBone      FUN_02080394

/* FUN_0207a6f8 & FUN_0207aeec: technique bolt C & ground bolt D */
#define G9_TECH_DAMAGE_DEFAULT_C    19
#define G9_TECH_DAMAGE_DEFAULT_D    21
#define TechProj_InitBoltC          FUN_0207a6f8
#define TechProj_InitGroundBolt     FUN_0207aeec

/* FUN_02036148: enemy part damage/heal packet handler */
#define G9_ENEMY_DMG_NUM_HEAL       3
#define G9_ENEMY_DMG_NUM_HIT        2
#define G9_ENEMY_DMG_FLAG_POPUP     1024
#define G9_ENEMY_KIND_NO_IMPULSE    3

typedef struct G9EnemyHitDamage {
    s16 delta_hp;             /* +0x00 */
    u8 pad_02[6];             /* +0x02..+0x07 */
    s16 flags;                /* +0x08 */
    s8 flinch_kind;           /* +0x0a */
    s8 hit_code;              /* +0x0b */
    u8 pad_0c[7];             /* +0x0c..+0x12 */
    s8 fx_type;               /* +0x13 (19) */
    s8 fx_action;             /* +0x14 (20) */
} G9EnemyHitDamage;

typedef struct G9EnemyHitContext {
    u32 attacker_id;          /* +0x00 */
    u8 pad_04[5];             /* +0x04..+0x08 */
    s8 part_index;            /* +0x09 */
    s8 spawn_fx_flag;         /* +0x0a */
} G9EnemyHitContext;

typedef struct G9EnemyHitPacket {
    u8 pad_00[8];             /* +0x00..+0x07 */
    G9EnemyHitDamage dmg;     /* +0x08..+0x1f */
    G9EnemyHitContext ctx;    /* +0x20..+0x2b */
} G9EnemyHitPacket;

typedef struct G9EnemyPartSpecEntry {
    u8 pad_00;                /* +0x00 */
    s8 reaction_id;           /* +0x01 */
    u8 pad_02[22];            /* +0x02..+0x17 */
} G9EnemyPartSpecEntry;       /* 24 bytes */

typedef struct G9EnemyHitReactionRec {
    u8 pad_00[20];            /* +0x00..+0x13 */
    s8 patterns[4];           /* +0x14..+0x17 (20..23) */
    u32 extras[4];            /* +0x18..+0x27 (24..39) */
} G9EnemyHitReactionRec;

#ifdef __cplusplus
struct G9EnemyAiHitObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void OnHitReceived(void *dmg, void *ctx, s32 pattern); /* slot 4 */

    u32 state_04;
    u32 state_08;
    u32 state_0c;
};

struct G9EnemyHitSpecTable {
    u8 pad_00[16];            /* +0x00..+0x0f */
    G9EnemyPartSpecEntry *entries; /* +0x10 */
    s32 part_count;           /* +0x14 */
};

struct G9DamageableEnemy {
    u8 pad_00[16];            /* +0x00..+0x0f */
    G9EnemyAiHitObj *ai_obj;  /* +0x10 (16) */
    G9EnemyHitSpecTable *spec_tbl; /* +0x14 (20) */
    s16 max_hp;               /* +0x18 (24) */
    u8 pad_1a[26];            /* +0x1a..+0x33 */
    s32 cur_hp;               /* +0x34 (52) */
    u8 pad_38[44];            /* +0x38..+0x63 */
    u8 resist_ctx[44];        /* +0x64..+0x8f (100..143) */
    s32 enemy_kind;           /* +0x90 (144) */
};
#endif

#define G9_AS_HIT_REACTION_REC(p)   ((G9EnemyHitReactionRec *)(p))
#define Enemy_ApplyHitPacket        FUN_02036148

/* FUN_02087bdc: camera-billboarded gauge effect updater */
#define G9_BILLBOARD_Y_DEADBAND     48
#define G9_BILLBOARD_SCALE_DIV      128

typedef struct G9BillboardModelNode {
    u8 pad_00[28];            /* +0x00..+0x1b */
    void *g3d_res;            /* +0x1c (28) */
    u8 pad_20[76];            /* +0x20..+0x6b */
    s32 pos_x;                /* +0x6c (108) */
    s32 pos_y;                /* +0x70 (112) */
    s32 pos_z;                /* +0x74 (116) */
    s32 scale_a_x;            /* +0x78 (120) */
    s32 scale_a_y;            /* +0x7c (124) */
    s32 scale_a_z;            /* +0x80 (128) */
    s32 scale_b_x;            /* +0x84 (132) */
    s32 scale_b_y;            /* +0x88 (136) */
    s32 scale_b_z;            /* +0x8c (140) */
    MtxFx33 orient_mtx;       /* +0x90..+0xb3 (144..179) */
} G9BillboardModelNode;

typedef struct G9BillboardGaugeFx {
    u8 pad_00[48];            /* +0x00..+0x2f */
    G9BillboardModelNode *model; /* +0x30 (48) */
    u8 pad_34[40];            /* +0x34..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[8];             /* +0x68..+0x6f */
    MtxFx33 orient_mtx;       /* +0x70..+0x93 (112..147) */
    u8 pad_94[112];           /* +0x94..+0x103 */
    s32 cb_bound;             /* +0x104 (260) */
    u8 pad_108[12];           /* +0x108..+0x113 */
    s32 scale_base;           /* +0x114 (276) */
    s32 pad_118;              /* +0x118 (280) */
    s32 scale_extra;          /* +0x11c (284) */
    u8 pad_120[12];           /* +0x120..+0x12b */
    VecFx32 world_anchor;     /* +0x12c..+0x137 (300..311) */
    u8 pad_138[8];            /* +0x138..+0x13f */
    s32 finished;             /* +0x140 (320) */
    u8 pad_144[24];           /* +0x144..+0x15b */
    s32 width_ratio;          /* +0x15c (348) */
    s32 x_shift;              /* +0x160 (352) */
    s32 smoothed_y;           /* +0x164 (356) */
} G9BillboardGaugeFx;

#define BillboardGaugeFx_Update     FUN_02087bdc

/* FUN_020492fc: weapon photon burst release effect */
#define G9_BURST_END_SCALE          0xb33
#define G9_BURST_FADE_SPEED         0x800
#define G9_BURST_FLAG_DONE          0x04000000u
#define G9_BURST_STATE_END          5
#define G9_BURST_FX_KIND            0x37u
#define G9_BURST_SFX_ID             0x18u

typedef struct G9WeaponBurstHost {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    VecFx32 scale;            /* +0x50..+0x5b */
    u8 pad_5c[0x88];          /* +0x5c..+0xe3 */
    u32 flags;                /* +0xe4 */
    u32 owner_id;             /* +0xe8 */
    u8 pad_ec[0x18];          /* +0xec..+0x103 */
    s32 active_flag;          /* +0x104 */
    s32 closing_flag;         /* +0x108 */
    struct G9WeaponBurstHost *paired_offhand; /* +0x10c */
    void *primary_aura;       /* +0x110 */
    void *offhand_aura;       /* +0x114 */
    s32 burst_done;           /* +0x118 */
} G9WeaponBurstHost;

#define WeaponAura_TriggerBurst     FUN_020492fc

/* FUN_0208ab78: item stat comparison UI renderer */
#define G9_STAT_ICON_X              0xb0000
#define G9_STAT_ICON_Y              0xfb000
#define G9_STAT_LABEL_ICON          6
#define G9_STAT_LABEL_X             0xd8000
#define G9_STAT_LABEL_Y             0x107000
#define G9_STAT_UI_POS_OFF          84

typedef struct G9ItemStatRecord {
    u8 key[4];                /* +0x00..+0x03 */
    s32 words[3];             /* +0x04..+0x0f */
} G9ItemStatRecord;

typedef struct G9ScreenPair2D {
    s32 x;
    s32 y;
} G9ScreenPair2D;

typedef struct G9ItemCompareUi {
    G9ItemStatRecord selected_rec; /* +0x00..+0x0f */
    u8 pad_10[16];            /* +0x10..+0x1f */
    s32 icon_tex_ctx;         /* +0x20 (32) */
    u8 pad_24[4];             /* +0x24..+0x27 */
    s32 normalize_flag;       /* +0x28 (40) */
    s32 compare_col;          /* +0x2c (44) */
    u8 pad_30[44];            /* +0x30..+0x5b */
    void *stat_panel;         /* +0x5c (92) */
} G9ItemCompareUi;

#define G9_AS_ITEM_STAT_REC(p)      ((G9ItemStatRecord *)(p))
#define G9_STAT_UI_POS_REF          (*(const G9ScreenPair2D *)(g_G9ItemStatUiLayout + G9_STAT_UI_POS_OFF))
#define ItemUi_DrawStatComparison   FUN_0208ab78

/* FUN_0204b5cc: async weapon model part loader FSM */
#define G9_WEAPON_PART_LOAD_MAX     7

#ifdef __cplusplus
struct G9WeaponLoaderFsm {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void OnPartsCommitted(); /* slot 3 */
    virtual void v4();
    virtual s32 StepLoadQueue();     /* slot 5 */

    s32 state;                /* +0x04 */
    s32 part_idx;             /* +0x08 */
    s32 pad_0c[2];            /* +0x0c..+0x13 */
    void *part_ptrs[8];       /* +0x14..+0x33 */
    u8 commit_dst[0x9c];      /* +0x34..+0xcf (52..207) */
    G9ItemKey4 item_key;      /* +0xd0..+0xd3 */
    u8 pad_d4[0x14];          /* +0xd4..+0xe7 */
    s32 actor_id;             /* +0xe8 */
    s32 ready_state;          /* +0xec (236) */
    u8 pad_f0[0x14];          /* +0xf0..+0x103 */
    s32 sub_mode;             /* +0x104 (260) */
};
#endif

#define WeaponLoaderFsm_Step        FUN_0204b5cc

/* FUN_02079d94: stage gimmick/switch event handler */
#define G9_GIMMICK_EVT_INIT         0
#define G9_GIMMICK_EVT_SEND_NET     1
#define G9_GIMMICK_EVT_DEACTIVATE   2
#define G9_GIMMICK_EVT_ARM_TIMER    3
#define G9_GIMMICK_EVT_TRIGGER      4
#define G9_GIMMICK_EVT_DESTROY      5
#define G9_GIMMICK_TRIGGER_FLAG     0x80u
#define G9_GIMMICK_DONE_BIT         2
#define G9_GIMMICK_DEFAULT_TIMER    15
#define G9_GIMMICK_SFX_BANK         4
#define G9_GIMMICK_SFX_ID           1
#define G9_GAME_FLOW_GIMMICK_OFF    0x6c

typedef struct G9TriggerShape9 {
    s32 words[9];
} G9TriggerShape9;

typedef struct G9GimmickNetPkt {
    s32 words[3];
} G9GimmickNetPkt;

typedef struct G9GimmickSpecDesc {
    u8 pad_00[18];            /* +0x00..+0x11 */
    s8 gimmick_kind;          /* +0x12 (18) */
} G9GimmickSpecDesc;

typedef struct G9GimmickTrigDesc {
    u8 pad_00[0x0c];          /* +0x00..+0x0b */
    u8 box_params[4];         /* +0x0c */
} G9GimmickTrigDesc;

typedef struct G9StageGimmickObj {
    u32 reserved_00;          /* +0x00 */
    G9GimmickSpecDesc *spec;  /* +0x04 */
    u8 pad_08[0x24];          /* +0x08..+0x2b */
    u16 yaw;                  /* +0x2c */
    u16 pad_2e;               /* +0x2e */
    u32 pad_30;               /* +0x30 */
    u8 *trigger_byte_ptr;     /* +0x34 */
    s32 state_flags;          /* +0x38 */
    u32 pad_3c;               /* +0x3c */
    s32 trigger_handle;       /* +0x40 */
    s32 active_timer;         /* +0x44 */
} G9StageGimmickObj;

#define G9_AS_GIMMICK_TRIG_DESC(p)  ((G9GimmickTrigDesc *)(p))
#define G9_GAME_FLOW_GIMMICK_SUB    ((u8 *)g_G9GameFlowCtx + G9_GAME_FLOW_GIMMICK_OFF)
#define StageGimmick_HandleEvent    FUN_02079d94

/* FUN_0207ddec: randomized ground debris burst initializer */
#define G9_DEBRIS_LIFE_MIN          10
#define G9_DEBRIS_LIFE_SPAN         15
#define G9_DEBRIS_FRAME_MAX         31
#define G9_DEBRIS_TILT_SPAN         0x2aaa
#define G9_DEBRIS_TILT_HALF         0x1555
#define G9_DEBRIS_YAW_SPAN          65536
#define G9_DEBRIS_CHILD_FX_KIND     33u

typedef struct G9DebrisBurstFx {
    u8 pad_00[0x48];          /* +0x00..+0x47 */
    s32 end_frame;            /* +0x48 */
    s32 frame_rate;           /* +0x4c */
    VecFx32 scale;            /* +0x50..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 */
    u16 rot_x;                /* +0x68 */
    u16 rot_y;                /* +0x6a */
    u16 rot_z;                /* +0x6c */
    u16 pad_6e;               /* +0x6e */
    u8 pad_70[0x38];          /* +0x70..+0xa7 */
    s32 anim_frame;           /* +0xa8 (168) */
    s32 anim_mode;            /* +0xac (172) */
    u8 pad_b0[0x34];          /* +0xb0..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    u32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[0x18];          /* +0xec..+0x103 */
    VecFx32 origin_pos;       /* +0x104..+0x10f (260..271) */
    s32 fade_step;            /* +0x110 (272) */
    s32 step_counter;         /* +0x114 (276) */
    s32 pad_118;              /* +0x118 (280) */
    u16 tier_param;           /* +0x11c (284) */
} G9DebrisBurstFx;

#define DebrisBurstFx_Init          FUN_0207ddec

/* FUN_0208d7e4: network player action/status packet dispatcher */
#define G9_PHOTON_GAUGE_FULL        10000

typedef struct G9NetActionPacket {
    u32 header;               /* +0x00 */
    s16 arg_a;                /* +0x04 */
    s16 arg_b;                /* +0x06 */
    u16 kind;                 /* +0x08 */
    s16 actor_id;             /* +0x0a */
} G9NetActionPacket;

typedef struct G9NetPosSyncReq {
    u32 header;               /* +0x00 */
    VecFx32 pos;              /* +0x04..+0x0f */
    u16 facing_yaw;           /* +0x10 */
    u8 mode;                  /* +0x12 */
    s8 armor_kind;            /* +0x13 */
    s32 actor_id;             /* +0x14 */
} G9NetPosSyncReq;

#ifdef __cplusplus
struct G9NetActionActor {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void OnActionKind6(); /* slot 27 */

    u8 pad_04[0x98];          /* +0x04..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 (156..167) */
    u8 pad_a8[0x18];          /* +0xa8..+0xbf */
    u16 facing_yaw;           /* +0xc0 (192) */
    u8 pad_c2[0x3a];          /* +0xc2..+0xfb */
    s32 actor_id;             /* +0xfc (252) */
    u8 pad_100[0x43];         /* +0x100..+0x142 */
    s8 armor_kind;            /* +0x143 (323) */
    u8 pad_144[0x10];         /* +0x144..+0x153 */
    s16 photon_gauge;         /* +0x154 (340) */
    u8 pad_156[0xf6];         /* +0x156..+0x24b */
    u8 net_sync_ctx[4];       /* +0x24c (588) */
};
#endif

#define G9_AS_NET_ACTION_ACTOR(p)   ((G9NetActionActor *)(p))
#define NetAction_BroadcastAndApply FUN_0208d7e4

/* FUN_02076164: enemy attachment world transform composer */
#define G9_ATTACH_MODE_ORIGIN       0
#define G9_ATTACH_MODE_ROOT_YAW     1
#define G9_ATTACH_MODE_BONE         2

typedef struct G9AttachTransformCfg {
    u8 pad_00[2];             /* +0x00..+0x01 */
    s8 mode;                  /* +0x02 */
    s8 model_slot;            /* +0x03 */
    s8 bone_idx;              /* +0x04 */
    u8 pad_05;                /* +0x05 */
    u16 rot_x;                /* +0x06 */
    u16 rot_y;                /* +0x08 */
    u16 rot_z;                /* +0x0a */
    VecFx32 local_off;        /* +0x0c..+0x17 */
} G9AttachTransformCfg;

#define Enemy_ComposeAttachTransform FUN_02076164

/* =========================================================================
 * Wave 5: Model Loaders, Enemy Sync Send, Projectiles, Cameras & HUD Gauges
 * ========================================================================= */

#define G9_MIN2(a, b)               ((a) <= (b) ? (a) : (b))
#define G9_MAX2(a, b)               ((a) >= (b) ? (a) : (b))

/* Optional cross-wave externs for functions defined in Waves 1-4 */
#ifdef G9_IMPORT_W1_W4_CALLS
extern void FUN_020464d4(void *out_tex, void *out_pal, s32 res_idx, void *key, s32 alt);
extern void FUN_02048d20(s32 type, VecFx32 *pos, s32 angle, s32 owner, s32 a, s32 b, s32 dur, s32 fast);
extern void *FUN_020408f0(void *cam);
extern void FUN_02036b30(void *sys);
extern s32 FUN_02036730(void *entity, VecFx32 *out_pos);
#endif

/* Wave 5 globals (exact relocation symbols preserved) */
extern s32 UNK_020f2c28[];
extern VecFx32 UNK_020f2acc;
extern u32 DAT_0211a4ec[];
extern s32 DAT_020fa750[];
extern s32 UNK_020fa750[];
extern s32 DAT_020fa758;
extern G9ClassIconTable DAT_020f41fc;
extern G9ClassIconTable DAT_020f41ec;
extern u8 DAT_020f6d44[];
extern s16 UNK_020ed83c[];
extern u32 DAT_02108cf8[];
extern s32 DAT_020f6f44[];
extern s32 UNK_020f2b14[];
extern char DAT_020f71ec[];
extern const u32 DAT_020ed084[];

typedef struct G9TexName16 {
    s32 words[4];
} G9TexName16;

extern const G9TexName16 UNK_020f2c54;

#define g_G9TechScaleTableE         UNK_020f2c28
#define g_G9TechMaskTemplateE       UNK_020f2acc
#define g_G9CamInterpInitFlags      DAT_0211a4ec
#define g_G9CamInterpStepTbl        DAT_020fa750
#define g_G9CamInterpStepTblAlt     UNK_020fa750
#define g_G9CamInterpStepInv        DAT_020fa758
#define g_G9LightningTexName        UNK_020f2c54
#define g_G9GaugeNormalIcons        DAT_020f41fc
#define g_G9GaugeLowIcons           DAT_020f41ec
#define g_G9SceneCamMgrVtable       DAT_020f6d44
#define g_G9TrigTableUnk            UNK_020ed83c
#define g_G9ShadowPulseFlags        DAT_02108cf8
#define g_G9ShadowPulseRange        DAT_020f6f44
#define g_G9SplashRadiusTbl         UNK_020f2b14
#define g_G9DebugGaugeFmt           DAT_020f71ec
#define g_G9AilmentFxKindTbl        DAT_020ed084

/* Wave 5 externs */
extern void FUN_0204b18c(void *obj, void *key, void *req);
extern s32 FUN_02045920(s32 id, void *key);
extern u32 FUN_02045948(s32 id, s32 idx);
extern s32 FUN_02045b1c(s32 id, void *key, s32 mode);
extern void FUN_02051948(void *pkt, s32 count, s32 total_extra);
extern s32 FUN_0204dbc4(void *key, s32 kind);
extern s32 FUN_0204c7e4(void *key);
extern void FUN_020461f8(VecFx32 *out_off, u32 sub_id);
extern void FUN_02080ae0(s32 actor_id, s32 flag);
extern s32 FUN_020424b4(void *model, s32 track);
extern s32 FUN_020b6ad4(void *inv, void *out_item);
extern s32 FUN_02046724(s32 *out_sfx, u32 actor_id, void *item, s32 flag);
extern void FUN_0204c624(VecFx32 *out_pos, void *weapon_mdl);
extern s32 FUN_0204a9cc(void *query);
extern void FUN_020be5d4(void *col_mgr, u32 handle, s32 mode, void *shape);
extern void *FUN_02034b8c(void *pos, u32 margin);
extern void *FUN_02047ae8(void *query);
extern void *FUN_020837e8(void *cam);
extern void *FUN_02036c88(void *actor, s32 slot);
extern void FUN_020bc610(s32 *out_val, s32 *num, s32 *den);
extern void FUN_02083a70(VecFx32 *vec, s32 scale);
extern void FUN_02083d30(VecFx32 *out, s32 *weight, VecFx32 *vec);
extern void FUN_020710a4(void *cam, VecFx32 *tgt);
extern void FUN_020346f8(void *cam);
extern void FUN_02040744(void *cam);
extern void FUN_0207c4b4(void *fx);
extern void FUN_0207a120(s32 owner_id, VecFx32 *pos, u32 yaw, s32 a, s32 b);
extern void FUN_0207edf4(void *fx, s32 a, s32 b);
extern void FUN_0207c6f0(void *fx);
extern void FUN_0204fc0c(s32 kind, void *impact, VecFx32 *pos, s32 radius);
extern void *FUN_0207edbc(void *fx_desc, s32 tier, void *start_pos, VecFx32 *end_pos);
extern s32 FUN_0204e8bc(VecFx32 *pos, s32 a, s32 b);
extern s32 FUN_02077fec(void *tex_mgr);
extern s32 FUN_0203b674(void *actor);
extern void FUN_02034e8c(void *dst, void *src);
extern void FUN_02034e98(void *vec2, s32 scale);
extern s32 FUN_020462f0(s32 owner, s32 a, s32 b, s32 c);
extern s32 FUN_020b5b28(s32 owner);
extern void FUN_02046000(s32 owner, VecFx32 *out_off, s32 a, s32 b, s32 c, s32 is_offhand);
extern void FUN_020b5b4c(s32 owner);
extern void FUN_02037e48(void *mgr, u32 a, u32 b, u32 c);
extern void FUN_020c691c(void *sub);
extern void FUN_020340d4(void *mgr);
extern void *FUN_020716fc(void *obj);
extern void *FUN_02072278(void *obj);
extern void *FUN_020793f4(void *obj);
extern void *FUN_020842dc(void *obj);
extern void *FUN_02083654(void *obj);
extern void *FUN_020a06c4(void *obj);
extern void *FUN_020ae76c(void *obj);
extern void *FUN_020b78fc(void *obj);
extern u32 FUN_0204ad14(void *fx_mgr, VecFx32 *pos);
extern s32 FUN_0207a5dc(void *fx);
extern void FUN_0205b2a8(MtxFx43 *mtx, s32 sin_val, s32 cos_val);
extern void FUN_0205b2c8(MtxFx43 *mtx, s32 sin_val, s32 cos_val);
extern void *FUN_0207e858(void *fx_desc, s32 a, s32 tier);
extern void FUN_02036f40(void *enemy);
extern void FUN_0204ed4c(s32 actor, void *rec);
extern void FUN_0204eff0(s32 actor, void *rec);
extern void FUN_0204ede0(s32 actor, void *rec);
extern void FUN_0204ecbc(s32 actor, void *rec);
extern void FUN_020abd74(void *actor);
extern void FUN_020abe84(void *actor);
extern void FUN_020ab774(void *actor);
extern void FUN_0203dfa8(void *actor);
extern void FUN_0203ac14(void *actor);
extern void FUN_020adb08(void *actor);
extern void FUN_020abf78(void *actor);
extern void FUN_020ac2b4(void *actor);
extern void FUN_0203cc8c(void *actor);
extern void FUN_0203caa8(void *actor);
extern void FUN_0203d55c(void *actor);
extern void *FUN_020b08a0(void *save_mgr);
extern u32 FUN_02077c98(void *pmgr, s32 slot);
extern void FUN_02077c78(void *pmgr, u32 val, s32 slot);
extern void FUN_0203afe8(void *actor, s32 moving);
extern void FUN_020397d4(void *actor);
extern void FUN_0203caa0(s32 x, s32 y, char *fmt, s32 val);
extern s32 FUN_020bbfa8(s32 mask);
extern s32 FUN_020bbf6c(s32 mask);
extern void FUN_0207f690(void *status_ctx);
extern void FUN_02036a88(void *enemy, s32 flag);
extern void FUN_02036a4c(void *enemy, s32 flag);
extern void *FUN_0204b4d4(void *fx);
extern void *FUN_020428a0(void *light_mgr, u32 actor_id);
extern void FUN_02036864(void *enemy);

#ifndef __cplusplus
extern void FUN_020bc5cc(s32 *out_prod, s32 *a, s32 *b);
#endif

#define G9WeaponReq_ApplyBase       FUN_0204b18c
#define G9ArmorArc_IsCached         FUN_02045920
#define G9ArmorArc_GetCachedPart    FUN_02045948
#define G9WeaponArc_IsCached        FUN_02045b1c
#define G9EnemySyncPkt_InitHdr      FUN_02051948
#define G9WeaponKey_MatchesKind     FUN_0204dbc4
#define G9WeaponKey_GetBoneIndex    FUN_0204c7e4
#define G9WeaponKey_GetMuzzleOff    FUN_020461f8
#define G9PartyHud_NotifyKnockdown  FUN_02080ae0
#define G9Model_GetAnimFrame        FUN_020424b4
#define G9Inventory_GetEquippedRec  FUN_020b6ad4
#define G9WeaponSfx_Resolve         FUN_02046724
#define G9WeaponMdl_GetTipPos       FUN_0204c624
#define G9HitQuery_Execute          FUN_0204a9cc
#define G9ColMgr_UpdateShape        FUN_020be5d4
#define G9StageCol_CheckWall        FUN_02034b8c
#define G9HitQuery_Init             FUN_02047ae8
#define G9CutsceneCam_GetActor      FUN_020837e8
#define G9Actor_GetModelSlot        FUN_02036c88
#define G9Math_DivFx32Ptr           FUN_020bc610
#define G9Vec3_ScaleInPlace         FUN_02083a70
#define G9Vec3_ScalePtr             FUN_02083d30
#define G9Camera_SetLookTarget      FUN_020710a4
#define G9Camera_UpdateMatrices     FUN_020346f8
#define G9Camera_CommitViewport     FUN_02040744
#define G9BeamFx_PostRenderCb       FUN_0207c4b4
#define G9BeamFx_SpawnSpark         FUN_0207a120
#define G9BurstFx_SetFadeMode       FUN_0207edf4
#define G9BeamFx_OnImpactStart      FUN_0207c6f0
#define G9Impact_SpawnAoE           FUN_0204fc0c
#define G9BurstFx_SpawnSpan         FUN_0207edbc
#define G9BeamFx_SnapTargetPos      FUN_0204e8bc
#define G9UiTexMgr_GetGaugeCtx      FUN_02077fec
#define G9Player_HasGaugeEnabled    FUN_0203b674
#define G9Vec2_Copy                 FUN_02034e8c
#define G9Vec2_ScaleFx              FUN_02034e98
#define G9Math_Atan2                FUN_0205c9e4
#define G9WeaponAtk_GetSubArg       FUN_020462f0
#define G9WeaponAtk_GetExtraParam   FUN_020b5b28
#define G9WeaponAtk_GetTipOffset    FUN_02046000
#define G9WeaponAtk_ConsumeShot     FUN_020b5b4c
#define G9SceneMgr_InitBase         FUN_02037e48
#define G9SceneSub_Init             FUN_020c691c
#define G9SceneMgr_ResetTables      FUN_020340d4
#define G9CamCtrl1_Ctor             FUN_020716fc
#define G9CamCtrl2_Ctor             FUN_02072278
#define G9CamCtrl3_Ctor             FUN_020793f4
#define G9CamCtrl4_Ctor             FUN_020842dc
#define G9CamCtrl5_Ctor             FUN_02083654
#define G9CamCtrl6_Ctor             FUN_020a06c4
#define G9CamCtrl7_Ctor             FUN_020ae76c
#define G9CamCtrl8_Ctor             FUN_020b78fc
#define G9G3dRes_GetId              FUN_0201d30c
#define G9FxMgr_DistSqToCam         FUN_0204ad14
#define G9TechProj_StepBase         FUN_0207a5dc
#define G9Mtx_RotX43                FUN_0205b2a8
#define G9Mtx_RotY43                FUN_0205b2c8
#define G9GroundBurst_Spawn         FUN_0207e858
#define G9Enemy_UpdateShadowBase    FUN_02036f40
#define G9Math_MulFx32Ptr           FUN_020bc5cc
#define G9Reward_DispatchTypeA      FUN_0204ed4c
#define G9Reward_DispatchTypeB      FUN_0204eff0
#define G9Reward_DispatchTypeC      FUN_0204ede0
#define G9Reward_DispatchDefault    FUN_0204ecbc
#define G9Player_TickSub01          FUN_020abd74
#define G9Player_TickSub02          FUN_020abe84
#define G9Player_TickSub03          FUN_020ab774
#define G9Player_TickSub04          FUN_0203dfa8
#define G9Player_TickSub05          FUN_0203ac14
#define G9Player_TickSub06          FUN_020adb08
#define G9Player_TickSub07          FUN_020abf78
#define G9Player_TickSub08          FUN_020ac2b4
#define G9Player_TickSub09          FUN_0203cc8c
#define G9Player_TickSub10          FUN_0203caa8
#define G9Player_TickSub11          FUN_0203d55c
#define G9SaveMgr_GetEquippedArmorB FUN_020b08a0
#define G9PhotonMgr_GetSlotVal      FUN_02077c98
#define G9PhotonMgr_SetSlotVal      FUN_02077c78
#define G9Player_SetMoveState       FUN_0203afe8
#define G9Player_SyncRenderAux      FUN_020397d4
#define G9DebugFont_PrintInt        FUN_0203caa0
#define G9Pad_IsHeld                FUN_020bbfa8
#define G9Pad_IsTriggered           FUN_020bbf6c
#define G9Status_TickTimers         FUN_0207f690
#define G9Enemy_ClearAilmentVisual  FUN_02036a88
#define G9Enemy_StartAilmentVisual  FUN_02036a4c
#define G9Effect_DestroyDirect      FUN_0204b4d4
#define G9Lighting_IsActorLit       FUN_020428a0
#define G9Enemy_OnAilmentFxDone     FUN_02036864

/* ---- Wave 5 Structs, Constants & Function Bridges ---- */

/* FUN_0204c36c: weapon/armor model loader initializer */
#define G9_LOADER_STATE_COMMIT      3
#define G9_LOADER_DEFAULT_TAG       3u

#ifdef __cplusplus
struct G9Arr5Inner {
    u16 vals[5];
};

struct G9Arr5Copyable {
    G9Arr5Inner inner;
    G9Arr5Copyable() {}
    G9Arr5Copyable(const G9Arr5Copyable &other) : inner(other.inner) {}
};

struct G9WeaponInitReq {
    u16 field_00;
    u16 field_02;
    G9Arr5Copyable arr5;
    u32 d0, d1, d2, d3;
    VecFx32 vec_a;
    VecFx32 vec_b;
    u16 g0, g1, g2, g3;
    u32 bone_id, h1, h2, h3, h4;
};

struct G9WeaponLoaderInitObj {
    s32 vtable_word;          /* +0x00 */
    s32 state;                /* +0x04 */
    volatile s32 part_idx;    /* +0x08 */
    s32 pad_0c;               /* +0x0c */
    s32 pad_10;               /* +0x10 */
    void *part_ptrs[7];       /* +0x14..+0x2f */
    u8 pad_30[0xac - 0x30];   /* +0x30..+0xab */
    s32 anim_mode;            /* +0xac (172) */
    u8 pad_b0[0xd0 - 0xb0];   /* +0xb0..+0xcf */
    G9ItemKey4 item_key;      /* +0xd0 (208) */
    u8 pad_d4[0xe8 - 0xd4];   /* +0xd4..+0xe7 */
    s32 actor_id;             /* +0xe8 (232) */
    u8 pad_ec[0xfc - 0xec];   /* +0xec..+0xfb */
    u8 tag_byte;              /* +0xfc (252) */
    u8 pad_fd[3];             /* +0xfd..+0xff */
    u32 flags_100;            /* +0x100 */
    s32 sub_mode;             /* +0x104 (260) */
    u8 saved_key[16];         /* +0x108 (264) */
    s32 field_118;            /* +0x118 (280) */
    s32 field_11c;            /* +0x11c (284) */
};

extern G9WeaponInitReq DAT_020f9220;
#define g_G9DefaultWeaponReq        DAT_020f9220
#endif

#define WeaponLoader_InitAndPrefetch FUN_0204c36c

/* FUN_0205179c: network enemy-sync packet builder & sender */
#define G9_ENEMY_SYNC_SEND_STATE    4
#define G9_ENEMY_SYNC_PKT_HDR_SZ    0xcu
#define G9_ENEMY_SYNC_REC_SZ        0x34u
#define G9_ENEMY_SYNC_PKT_ALIGN     0x10

typedef struct G9SyncStatusBody {
    u32 words[6];
} G9SyncStatusBody;

typedef struct G9SyncAiTail {
    u16 halfs[6];
} G9SyncAiTail;

typedef struct G9SyncSendRecord {
    u32 actor_id;             /* +0x00 */
    s16 hp_val;               /* +0x04 */
    s8 extra_len;             /* +0x06 */
    s8 slot_idx;              /* +0x07 */
    u32 pos_x;                /* +0x08 */
    u32 pos_z;                /* +0x0c */
    G9SyncStatusBody status;  /* +0x10..+0x27 */
    G9SyncAiTail ai_tail;     /* +0x28..+0x33 */
} G9SyncSendRecord;

typedef struct G9SyncReqPacket {
    u8 pad_00;                /* +0x00 */
    s8 dest_slot;             /* +0x01 */
    u8 pad_02[2];             /* +0x02..+0x03 */
    s8 area_idx;              /* +0x04 */
    u8 pad_05[3];             /* +0x05..+0x07 */
    u32 sync_token;           /* +0x08 */
} G9SyncReqPacket;

#ifdef __cplusplus
struct G9SyncSendEnemyObj {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual s32 GetExtraSyncSize();              /* slot 16 */
    virtual void WriteExtraSync(void *dst_buf);  /* slot 17 */

    u8 pad_04[0x08];          /* +0x04..+0x0b */
    u32 actor_id;             /* +0x0c */
    G9EnemySyncContext *ctx;  /* +0x10 */
    u8 pad_14[0x20];          /* +0x14..+0x33 */
    s32 hp_val;               /* +0x34 */
    VecFx32 pos;              /* +0x38..+0x43 */
    u8 pad_44[0x20];          /* +0x44..+0x63 */
    u8 status_buf[4];         /* +0x64 */
};

struct G9EnemySyncSendState {
    s32 sync_mode;            /* +0x00 */
    G9SyncSendEnemyObj *enemies[8]; /* +0x04..+0x23 */
};

struct G9EnemySyncSendMgr {
    u8 pad_00[0x4c];          /* +0x00..+0x4b */
    s32 area_idx;             /* +0x4c */
    u8 pad_50[0x14];          /* +0x50..+0x63 */
    G9EnemySyncSendState *state; /* +0x64 */
};
#endif

#define G9_WRITE_SYNC_BODY(p, val)  (*(G9SyncStatusBody *)((u8 *)(p) + 0x10) = (val))
#define G9_WRITE_SYNC_TAIL(p, val)  (*(G9SyncAiTail *)((u8 *)(p) + 0x28) = (val))
#define G9_PKT_HDR_TOKEN(pkt)       (*(u32 *)((u8 *)(pkt) + 8))
#define EnemySyncMgr_BuildAndSend   FUN_0205179c

/* FUN_0204f0c4: weapon/charge flash effect spawner */
#define G9_FLASH_FX_KIND            1u
#define G9_FLASH_SFX_ID             0x13u
#define G9_FLASH_FLAG_BIT           0x08000000u
#define G9_FLASH_SCALE_MODE2        0x999
#define G9_FLASH_OFFHAND_KIND_A     3
#define G9_FLASH_OFFHAND_KIND_B     11

typedef struct G9FlashEffectDesc {
    u16 field_00;             /* +0x00 */
    u16 field_02;             /* +0x02 */
    u16 sub_ids[5];           /* +0x04..+0x0d */
    u16 pad_0e;               /* +0x0e */
    s32 field_10;             /* +0x10 */
    s32 field_14;             /* +0x14 */
    s32 field_18;             /* +0x18 */
    u32 flags;                /* +0x1c */
    VecFx32 pos;              /* +0x20..+0x2b */
    VecFx32 scale;            /* +0x2c..+0x37 */
    u16 rot_s0, rot_s1, rot_s2, rot_s3; /* +0x38..+0x3f */
    s32 bone_id;              /* +0x40 */
    s32 sfx_bank;             /* +0x44 */
    s32 sfx_id;               /* +0x48 */
    s32 sfx_param;            /* +0x4c */
    s32 field_50;             /* +0x50 */
    s32 fx_kind;              /* +0x54 */
    s32 owner_id;             /* +0x58 */
    s32 field_5c;             /* +0x5c */
    s32 field_60;             /* +0x60 */
} G9FlashEffectDesc;

#define WeaponFlash_SpawnEffect     FUN_0204f0c4

/* FUN_0206fb84: player knockdown damage handler */
#define G9_PLAYER_KNOCKDOWN_ANIM    8
#define G9_PLAYER_STATE_KNOCKDOWN   0x10
#define G9_PLAYER_KNOCKDOWN_TIMER   0x3c
#define G9_SFX_KNOCKDOWN_ID         0x17

#ifdef __cplusplus
struct G9KnockdownPlayer {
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
    virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual void OnFlinchStart();                    /* +0xcc */
    virtual void vd0();                              /* +0xd0 */
    virtual void StartInvulnWindow(s32 frames, s32 a, s32 b); /* +0xd4 */

    u8 pad_04[0x4c];          /* +0x04..+0x4f */
    G9ReviveBaseStats base_stats; /* +0x50..+0x5f */
    u8 pad_60[0x2c];          /* +0x60..+0x8b */
    void *model_obj;          /* +0x8c */
    u8 pad_90[0x0c];          /* +0x90..+0x9b */
    G9Vec3Union pos;          /* +0x9c..+0xa7 */
    u8 pad_a8[0x0c];          /* +0xa8..+0xb3 */
    VecFx32 prev_pos;         /* +0xb4..+0xbf */
    u8 pad_c0[0x18];          /* +0xc0..+0xd7 */
    s32 flinch_param;         /* +0xd8 */
    u8 pad_dc[0x1c];          /* +0xdc..+0xf7 */
    u32 action_flags;         /* +0xf8 */
    s32 actor_id;             /* +0xfc */
    u8 pad_100[0x4e];         /* +0x100..+0x14d */
    u16 cur_hp;               /* +0x14e */
    u8 pad_150[0xf0];         /* +0x150..+0x23f */
    s32 action_state;         /* +0x240 */
};
#endif

#define Player_ApplyKnockdownHit    FUN_0206fb84

/* FUN_0203b10c: player attack animation SFX & flash frame trigger */
#define G9_ATTACK_STATE_ALT_SFX     12
#define G9_WEAPON_SUB_SPECIAL_SFX   10
#define G9_WEAPON_SUB_TIP_POS       16

typedef struct G9AnimEventTiming {
    u8 header[6];             /* +0x00..+0x05 */
    u8 sfx_frame;             /* +0x06 */
    u8 flash_frame;           /* +0x07 */
} G9AnimEventTiming;

typedef struct G9AnimTriggerPlayer {
    u8 pad_00[32];            /* +0x00..+0x1f */
    u8 inv_ctx[108];          /* +0x20..+0x8b (32..139) */
    void *model_obj;          /* +0x8c (140) */
    u8 pad_90[12];            /* +0x90..+0x9b */
    VecFx32 pos;              /* +0x9c..+0xa7 (156..167) */
    u8 pad_a8[40];            /* +0xa8..+0xcf */
    u32 weapon_slot;          /* +0xd0 (208) */
    u8 pad_d4[36];            /* +0xd4..+0xf7 */
    u32 action_flags;         /* +0xf8 (248) */
    s32 actor_id;             /* +0xfc (252) */
    u8 pad_100[176];          /* +0x100..+0x1af */
    G9WeaponObjPair *weapon_obj; /* +0x1b0 (432) */
    u8 pad_1b4[73];           /* +0x1b4..+0x1fc */
    u8 sfx_pending;           /* +0x1fd (509) */
    u8 flash_pending;         /* +0x1fe (510) */
    u8 pad_1ff[65];           /* +0x1ff..+0x23f */
    s32 action_state;         /* +0x240 (576) */
} G9AnimTriggerPlayer;

#define G9_AS_ANIM_EVENT_TIMING(p)  ((G9AnimEventTiming *)(p))
#define G9_AS_ITEM_KEY4(rec)        (*(G9ItemKey4 *)&(rec))
#define Player_StepAttackAnimEvents FUN_0203b10c

/* FUN_02047958: linear projectile flight, wall & hit step */
#define G9_PROJ_FLAG_STOP_ON_HIT    0x800u
#define G9_PROJ_FLAG_STOP_ON_WALL   0x1000u
#define G9_PROJ_FLAG_TRACK_WALL     0x400000u
#define G9_PROJ_WALL_MARGIN         256u

typedef struct G9HitOwnerFlagObj {
    u8 pad_00[329];           /* +0x00..+0x148 */
    s8 wall_hit_flag;         /* +0x149 (329) */
} G9HitOwnerFlagObj;

typedef struct G9LinearProjFx {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[120];           /* +0x6c..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    u32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    u32 attack_power;         /* +0x100 (256) */
    u32 speed;                /* +0x104 (260) */
    u32 wall_entered;         /* +0x108 (264) */
    u32 wall_exited;          /* +0x10c (268) */
    u8 cyl_shape[12];         /* +0x110..+0x11b (272..283) */
    u32 col_radius;           /* +0x11c (284) */
    u8 pad_120[72];           /* +0x120..+0x167 */
    u32 col_handle;           /* +0x168 (360) */
} G9LinearProjFx;

#define G9_AS_HIT_OWNER_FLAG(p)     ((G9HitOwnerFlagObj *)(p))
#define LinearProjFx_StepFlight     FUN_02047958

/* FUN_0207cce4: type-3/15 bone-snapped technique burst initializer */
#define G9_TECH_DAMAGE_DEFAULT_E    26
#define G9_TECH_OWNER_BONE_ID       2

typedef struct G9TechBurstActor {
    u8 pad_00[80];            /* +0x00..+0x4f */
    VecFx32 scale;            /* +0x50..+0x5b (80..91) */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[124];           /* +0x6c..+0xe7 */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 attack_power;         /* +0x100 (256) */
    u8 pad_104[8];            /* +0x104..+0x10b */
    s32 burst_flag;           /* +0x10c (268) */
    s32 pad_110;              /* +0x110 (272) */
    s32 tech_level;           /* +0x114 (276) */
    s32 tech_tier;            /* +0x118 (280) */
    s32 pad_11c;              /* +0x11c (284) */
    u8 cyl_shape[36];         /* +0x120..+0x143 (288..323) */
    u8 col_vol[52];           /* +0x144..+0x177 (324..375) */
    u32 col_handle;           /* +0x178 (376) */
} G9TechBurstActor;

#define TechProj_InitBurstE         FUN_0207cce4

/* FUN_02083ec8: cutscene camera interpolation stepper */
#define G9_CAM_INTERP_FRAMES        0x4b
#define G9_CAM_INTERP_TARGET_DIST   12288
#define G9_CAM_INTERP_BONE_ID       11

typedef struct G9CamInterpState {
    s32 progress;             /* +0x00 */
    VecFx32 start_pos;        /* +0x04..+0x0f */
    VecFx32 start_target;     /* +0x10..+0x1b */
    VecFx32 end_pos;          /* +0x1c..+0x27 */
    VecFx32 end_target;       /* +0x28..+0x33 */
} G9CamInterpState;

typedef struct G9CutsceneCamObj {
    u8 pad_00[0x18];          /* +0x00..+0x17 */
    VecFx32 pos;              /* +0x18..+0x23 */
    VecFx32 target;           /* +0x24..+0x2f */
    u8 pad_30[0x138 - 0x30];  /* +0x30..+0x137 */
    G9CamInterpState interp;  /* +0x138..+0x16b */
} G9CutsceneCamObj;

typedef struct G9CamTargetActor {
    u8 pad_00[68];            /* +0x00..+0x43 */
    u16 yaw;                  /* +0x44 (68) */
} G9CamTargetActor;

#define G9_AS_CAM_TARGET_ACTOR(p)   ((G9CamTargetActor *)(p))
#define G9_FX_SCALE_QUARTER(t)      ((u16)((((s64)(t) * 16384) + FX32_HALF) >> FX32_SHIFT))
#define CutsceneCam_StepInterp      FUN_02083ec8

/* FUN_0207c324: lightning/beam technique updater */
#define G9_BEAM_TEX_RES_IDX         20
#define G9_BEAM_TRAIL_FX_KIND       34u
#define G9_BEAM_IMPACT_POWER        24

typedef struct G9ImpactQuery13 {
    s32 words[13];
} G9ImpactQuery13;

typedef struct G9BeamTechFx {
    u8 pad_00[48];            /* +0x00..+0x2f */
    void *render_node;        /* +0x30 (48) */
    u8 pad_34[24];            /* +0x34..+0x4b */
    s32 frame_rate;           /* +0x4c (76) */
    u8 pad_50[12];            /* +0x50..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[40];            /* +0x6c..+0x93 */
    s32 elapsed_frames;       /* +0x94 (148) */
    u8 pad_98[80];            /* +0x98..+0xe7 */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[24];            /* +0xec..+0x103 */
    VecFx32 start_pos;        /* +0x104..+0x10f (260..271) */
    u8 pad_110[8];            /* +0x110..+0x117 */
    s32 cb_bound;             /* +0x118 (280) */
    u32 tex_vram;             /* +0x11c (284) */
    u32 pal_vram;             /* +0x120 (288) */
    u8 pad_124[20];           /* +0x124..+0x137 */
    s32 skip_spark;           /* +0x138 (312) */
    u8 pad_13c[8];            /* +0x13c..+0x143 */
    s32 tech_tier;            /* +0x144 (324) */
    s32 pad_148;              /* +0x148 (328) */
    s32 impact_frame;         /* +0x14c (332) */
    s32 target_actor;         /* +0x150 (336) */
    s32 target_part;          /* +0x154 (340) */
} G9BeamTechFx;

#define BeamTechFx_Step             FUN_0207c324

/* FUN_0208bddc: 6-segment HUD bar gauge renderer */
#define G9_GAUGE_MAX_VAL            9999
#define G9_GAUGE_BAR_PIXELS         48
#define G9_GAUGE_SEG_PIXELS         8
#define G9_GAUGE_SEG_COUNT          6
#define G9_GAUGE_LOW_THRESHOLD      15
#define G9_GAUGE_DISABLED_ICON      105
#define G9_GAUGE_START_X            0x15000
#define G9_GAUGE_POS_Y              0xda000
#define G9_GAUGE_STEP_X             0x8000

typedef struct G9HudGaugeWidget {
    u8 pad_00[40];            /* +0x00..+0x27 */
    s32 max_val;              /* +0x28 (40) */
    s32 cur_val;              /* +0x2c (44) */
    u8 pad_30[24];            /* +0x30..+0x47 */
    s32 display_px;           /* +0x48 (72) */
    s32 color_state;          /* +0x4c (76) */
} G9HudGaugeWidget;

typedef struct G9GaugeDrawCmd {
    u16 sprite_id;            /* +0x00 */
    u16 param_a;              /* +0x02 */
    u16 param_b;              /* +0x04 */
    u16 pad_06;               /* +0x06 */
    s32 pos_x;                /* +0x08 */
    s32 pos_y;                /* +0x0c */
} G9GaugeDrawCmd;

#define HudGauge_DrawBar            FUN_0208bddc

/* FUN_02034cf8: 2D collision zone initializer (circle / AABB / OBB) */
typedef struct G9Vec2U32 {
    u32 x;
    u32 y;
} G9Vec2U32;

typedef struct G9Box2DU32 {
    G9Vec2U32 min_pt;
    G9Vec2U32 max_pt;
} G9Box2DU32;

typedef struct G9ZoneInitParam {
    u32 shape_type;
    union {
        struct { u32 x, y, radius; } circle;
        G9Box2DU32 box;
        struct { u32 x, y; G9Vec2U32 axis_a; G9Vec2U32 axis_b; u32 scale_a, scale_b; } obb;
    } shape;
} G9ZoneInitParam;

typedef struct G9AreaZone2DInit {
    G9Vec2U32 corners[4];     /* +0x00..+0x1f */
    u32 min_x;                /* +0x20 (32) */
    u32 min_y;                /* +0x24 (36) */
    u32 max_x;                /* +0x28 (40) */
    u32 max_y;                /* +0x2c (44) */
    u8 flags;                 /* +0x30 (48) */
    s8 shape_type;            /* +0x31 (49) */
} G9AreaZone2DInit;

#define AreaZone2D_InitShape        FUN_02034cf8

/* FUN_02080198: special weapon-bone attachment & shot spawner */
#define G9_SPECIAL_BONE_SPAWN_A     15
#define G9_SPECIAL_BONE_SPAWN_B     17
#define G9_SPECIAL_BONE_OFFHAND     16
#define G9_SPECIAL_CAT_HALF_DUR     11

typedef struct G9WeaponBoneAttachFx {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[8];             /* +0x68..+0x6f */
    MtxFx33 orient_mtx;       /* +0x70..+0x93 (112..147) */
    u8 pad_94[84];            /* +0x94..+0xe7 */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[17];            /* +0xec..+0xfc */
    u8 attach_flags;          /* +0xfd (253) */
    s8 bone_code;             /* +0xfe (254) */
    s8 alt_rot_bone;          /* +0xff (255) */
    u8 pad_100[12];           /* +0x100..+0x10b */
    s8 weapon_cat;            /* +0x10c (268) */
    s8 weapon_sub;            /* +0x10d (269) */
    u8 shot_idx;              /* +0x10e (270) */
} G9WeaponBoneAttachFx;

#define Effect_SyncSpecialWeaponBone FUN_02080198

/* FUN_0203415c: scene/camera manager constructor */
#define G9_SCENE_CAM_SLOTS          9
#define G9_SCENE_AUX_SLOTS          13

typedef struct G9SceneInitCfg {
    u16 init_a;               /* +0x00 */
    u16 init_b;               /* +0x02 */
    u16 init_c;               /* +0x04 */
    u16 default_cam;          /* +0x06 */
    u32 cam_mask;             /* +0x08 */
    u32 extra_words[3];       /* +0x0c..+0x17 */
} G9SceneInitCfg;             /* 24 bytes (6 u32s) */

typedef struct G9SceneMgrObj {
    void *vtable;             /* +0x00 */
    u8 pad_04[24];            /* +0x04..+0x1b */
    u16 field_1c;             /* +0x1c (28) */
    u16 pad_1e;               /* +0x1e */
    u32 field_20;             /* +0x20 (32) */
    u32 state_flags;          /* +0x24 (36) */
    G9SceneInitCfg cfg;       /* +0x28..+0x3f (40..63) */
    void *cameras[9];         /* +0x40..+0x63 (64..99) */
    u32 active_cam;           /* +0x64 (100) */
    u32 field_68;             /* +0x68 (104) */
    u32 field_6c;             /* +0x6c (108) */
    u32 field_70;             /* +0x70 (112) */
    u32 field_74;             /* +0x74 (116) */
    u32 field_78;             /* +0x78 (120) */
    u32 field_7c;             /* +0x7c (124) */
    u32 aux_slots[13];        /* +0x80..+0xb3 (128..179) */
    s8 flag_b4;               /* +0xb4 (180) */
    s8 flag_b5;               /* +0xb5 (181) */
    u16 field_b6;             /* +0xb6 (182) */
    u8 sub_ctx[4];            /* +0xb8 (184) */
} G9SceneMgrObj;

#define SceneMgr_Ctor               FUN_0203415c

/* FUN_0204bb8c: effect camera-distance visibility cull check */
typedef struct G9FxMgrCullLimit {
    u8 pad_00[100];           /* +0x00..+0x63 */
    u32 max_dist_sq;          /* +0x64 (100) */
} G9FxMgrCullLimit;

typedef struct G9CullRenderNode {
    u8 pad_00[28];            /* +0x00..+0x1b */
    void *g3d_res;            /* +0x1c (28) */
    u8 pad_20[76];            /* +0x20..+0x6b */
    VecFx32 node_pos;         /* +0x6c..+0x77 (108..119) */
} G9CullRenderNode;

typedef struct G9CullCheckEffect {
    u8 pad_00[48];            /* +0x00..+0x2f */
    G9CullRenderNode *render_node; /* +0x30 (48) */
    u8 pad_34[40];            /* +0x34..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[48];            /* +0x68..+0x97 */
    u32 attach_bone;          /* +0x98 (152) */
    u8 pad_9c[72];            /* +0x9c..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    s32 owner_id;             /* +0xe8 (232) */
} G9CullCheckEffect;

#define G9_AS_FX_MGR_CULL(p)        ((G9FxMgrCullLimit *)(p))
#define Effect_IsWithinDrawRange    FUN_0204bb8c

/* FUN_0207acc8: arcing/parabolic technique projectile stepper */
#define G9_ARC_TRAIL_FX_KIND        31u
#define G9_ARC_END_FX_KIND          39u

typedef struct G9ArcTechProj {
    u8 pad_00[92];            /* +0x00..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u16 pad_68;               /* +0x68 (104) */
    u16 yaw;                  /* +0x6a (106) */
    u8 pad_6c[120];           /* +0x6c..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    u32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[44];            /* +0xec..+0x117 */
    s32 tech_tier;            /* +0x118 (280) */
    u8 pad_11c[96];           /* +0x11c..+0x17b */
    u16 ang_step;             /* +0x17c (380) */
    u16 pad_17e;              /* +0x17e */
    s32 origin_x;             /* +0x180 (384) */
    s32 origin_y;             /* +0x184 (388) */
    s32 origin_z;             /* +0x188 (392) */
    s32 trail_timer;          /* +0x18c (396) */
    s32 trail_interval;       /* +0x190 (400) */
    s32 max_steps;            /* +0x194 (404) */
    s32 cur_step;             /* +0x198 (408) */
    s32 max_z;                /* +0x19c (412) */
    s32 arc_radius;           /* +0x1a0 (416) */
} G9ArcTechProj;

#define TechProj_StepArcFlight      FUN_0207acc8

/* FUN_02036d14: enemy ground shadow/marker position & pulsing scale */
#define G9_SHADOW_FLAG_PULSE        0x10u
#define G9_SHADOW_PULSE_ANGLE_STEP  0xb60u

typedef struct G9ShadowSpecRec {
    u32 reserved_00;          /* +0x00 */
    s32 off_x;                /* +0x04 */
    s32 off_z;                /* +0x08 */
    s32 scale_x;              /* +0x0c */
    s32 scale_z;              /* +0x10 */
} G9ShadowSpecRec;

typedef struct G9ShadowFxNode {
    u8 pad_00[0x50];          /* +0x00..+0x4f */
    VecFx32 scale;            /* +0x50..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 */
    u16 pad_68;               /* +0x68 */
    u16 yaw;                  /* +0x6a */
} G9ShadowFxNode;

typedef struct G9ShadowEnemyObj {
    u8 pad_00[0x14];          /* +0x00..+0x13 */
    G9ShadowSpecRec **spec_ref; /* +0x14 */
    u8 pad_18[0x20];          /* +0x18..+0x37 */
    VecFx32 pos;              /* +0x38..+0x43 */
    u16 yaw;                  /* +0x44 */
    u16 pad_46;               /* +0x46 */
    u8 pad_48[0x4c];          /* +0x48..+0x93 */
    u32 status_mask;          /* +0x94 */
    u8 pad_98[0x2c];          /* +0x98..+0xc3 */
    G9ShadowFxNode *shadow_fx;/* +0xc4 */
    u8 pad_c8[0x04];          /* +0xc8..+0xcb */
    u16 pulse_phase;          /* +0xcc */
    u16 pad_ce;               /* +0xce */
    s32 ground_y;             /* +0xd0 */
} G9ShadowEnemyObj;

#define Enemy_UpdateGroundShadow    FUN_02036d14

/* FUN_0207d10c: piercing/exploding technique projectile stepper */
#define G9_PIERCE_HIT_PARAM_A       72
#define G9_PIERCE_HIT_PARAM_B       3
#define G9_PIERCE_SPLASH_KIND       10

typedef struct G9PierceTechProj {
    u8 pad_00[68];            /* +0x00..+0x43 */
    s32 base_frame;           /* +0x44 (68) */
    s32 end_frame;            /* +0x48 (72) */
    u8 pad_4c[16];            /* +0x4c..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
    u8 pad_68[124];           /* +0x68..+0xe3 */
    u32 flags;                /* +0xe4 (228) */
    s32 owner_id;             /* +0xe8 (232) */
    u8 pad_ec[20];            /* +0xec..+0xff */
    s32 attack_power;         /* +0x100 (256) */
    u8 pad_104[12];           /* +0x104..+0x10f */
    s32 move_speed;           /* +0x110 (272) */
    s32 pad_114;              /* +0x114 (276) */
    s32 tech_tier;            /* +0x118 (280) */
    s32 pad_11c;              /* +0x11c (284) */
    u8 cyl_shape[12];         /* +0x120..+0x12b (288..299) */
    s32 col_radius;           /* +0x12c (300) */
    u8 pad_130[72];           /* +0x130..+0x177 */
    s32 col_handle;           /* +0x178 (376) */
    s32 trail_timer;          /* +0x17c (380) */
    s32 trail_interval;       /* +0x180 (384) */
} G9PierceTechProj;

#define TechProj_StepPierceAndBurst FUN_0207d10c

/* FUN_0204ead0: item/reward record lookup & dispatcher */
#define G9_ITEM_KEY_EMPTY_U32       0xffffffffu

typedef struct G9RewardItemRec {
    G9ItemKey4 key;           /* +0x00..+0x03 */
    u32 words[3];             /* +0x04..+0x0f */
} G9RewardItemRec;

extern G9RewardItemRec FUN_0204e994(s32 reward_type, s32 entry_val);
#define G9Reward_LookupRecord       FUN_0204e994
#define RewardItem_DispatchToActor  FUN_0204ead0

/* FUN_0203c8f0: main per-frame player actor update dispatcher */
#define G9_PLAYER_PAUSE_BIT         4u
#define G9_PAD_DEBUG_HOLD           1024
#define G9_PAD_DEBUG_TRIG           4

typedef struct G9MainTickPlayer {
    u8 pad_00[312];           /* +0x00..+0x137 */
    u16 idle_counter;         /* +0x138 (312) */
    u16 frame_counter;        /* +0x13a (314) */
    u8 pad_13c[7];            /* +0x13c..+0x142 */
    s8 armor_model_kind;      /* +0x143 (323) */
    u8 pad_144[16];           /* +0x144..+0x153 */
    s16 photon_gauge;         /* +0x154 (340) */
    u8 pad_156[74];           /* +0x156..+0x19f */
    u8 saved_armor_rec[160];  /* +0x1a0..+0x23f (416..575) */
    u32 action_state;         /* +0x240 (576) */
    u8 pad_244[12];           /* +0x244..+0x24f */
    u32 tick_flags;           /* +0x250 (592) */
    u16 timer_a;              /* +0x254 (596) */
    u16 timer_b;              /* +0x256 (598) */
    u8 pad_258[40];           /* +0x258..+0x27f */
    u32 photon_slots[3];      /* +0x280..+0x28b (640..651) */
    u32 photon_clear;         /* +0x28c (652) */
    u8 pad_290[2960];         /* +0x290..+0xe1f */
    u32 move_streak;          /* +0xe20 (3616) */
    u32 move_pulse;           /* +0xe24 (3620) */
    u32 pad_e28;              /* +0xe28 (3624) */
    u32 debug_gauge_on;       /* +0xe2c (3628) */
} G9MainTickPlayer;

#define Player_UpdateFrameAll       FUN_0203c8f0

/* FUN_0203649c: enemy status-ailment visual effect controller */
#define G9_AILMENT_FX_FREEZE_KIND   63u
#define G9_AILMENT_FX_FREEZE_DUR    12288000u

typedef struct G9AilmentFxInstance {
    u8 pad_00[72];            /* +0x00..+0x47 */
    u32 end_frame;            /* +0x48 (72) */
    u8 pad_4c[16];            /* +0x4c..+0x5b */
    VecFx32 pos;              /* +0x5c..+0x67 (92..103) */
} G9AilmentFxInstance;

typedef struct G9EnemyAilmentActor {
    u8 pad_00[12];            /* +0x00..+0x0b */
    u32 actor_id;             /* +0x0c (12) */
    u32 pad_10;               /* +0x10 */
    u32 **spec_words;         /* +0x14 (20) */
    u8 pad_18[76];            /* +0x18..+0x63 */
    u8 resist_ctx[36];        /* +0x64..+0x87 (100..135) */
    u32 cur_ailment;          /* +0x88 (136) */
    G9AilmentFxInstance *ailment_fx; /* +0x8c (140) */
} G9EnemyAilmentActor;

#define G9_AS_AILMENT_FX_INST(p)    ((G9AilmentFxInstance *)(p))
#define Enemy_UpdateAilmentVisual   FUN_0203649c

#ifdef __cplusplus
}
#endif

#endif /* PSZ_GAME_V9_H */
