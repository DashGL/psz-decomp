/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero Batch 14A readable layer:
 *   Group 1 (0x02088264..0x02093908): Speech/UI Item Detail, Net Action & Field HUD
 *   Group 2 (0x02094040..0x0209baac): Quest Rules, Field Combat/HUD, NPC AI & Stage Hit
 *   Group 3 (0x0209c314..0x020a7014): Loot Drop, Stage Mechanisms, PlayRecord & Chat UI
 *   Group 4 (0x020a75e0..0x020b0bd8): PictoChat, Spawn/Actor Combat, Shop & Bag/Screen UI
 *   Group 5 (0x020b0d90..0x020b4708): Bag/Sub-BG/TouchPad, Map Gen, Sprites & Zone Stage
 */
#ifndef PSZ_UI_V6_H
#define PSZ_UI_V6_H

/* Override nitro_sdk.h's narrow/swapped memory helper prototypes so calls use
 * the true NitroSDK ABI without editing nitro_sdk.h. */
#define FUN_0200c938 _nitro_narrow_FUN_0200c938
#define FUN_020654b4 _nitro_swapped_FUN_020654b4
#define FUN_0206557c _nitro_swapped_FUN_0206557c
#include <psz_core.h>
#undef FUN_0200c938
#undef FUN_020654b4
#undef FUN_0206557c

#ifdef __cplusplus
extern "C" {
#endif

/* ---- True-ABI NitroSDK memory helpers ---- */
extern void FUN_0200c938(void *dst, u32 byte_len);
extern void FUN_020654b4(u32 fill_val, void *dst, u32 byte_len);
extern void FUN_0206557c(u32 fill_val, void *dst, u32 byte_len);

#define UiV6_MemZero(dst, len)          FUN_0200c938((dst), (len))
#define UiV6_CpuClear16(dst, len)       FUN_020654b4(0u, (dst), (len))
#define UiV6_CpuClearFast(dst, len)     FUN_0206557c(0u, (dst), (len))

/* ---- Codegen-neutral math, bit, and cast helpers ---- */
typedef enum UiV6SelectBool {
    UIV6_SEL_FALSE = 0,
    UIV6_SEL_TRUE  = 1
} UiV6SelectBool;

#define UIV6_FLAG_BOOL(expr)            ((expr) ? 1 : 0)
#define UIV6_IS_NONZERO(val)            ((val) != 0)
#define UIV6_ENUM_BIT(val, mask)        (((val) & (mask)) ? UIV6_SEL_TRUE : UIV6_SEL_FALSE)
#define UIV6_FX32_MUL_ROUND(a, b)       ((s32)(((s64)(a) * (b) + 2048) >> 12))
#define UIV6_TO_U8(val)                 ((u8)(val))
#define UIV6_TO_S8(val)                 ((s8)(val))
#define UIV6_TO_U16(val)                ((u16)(val))
#define UIV6_TO_S16(val)                ((s16)(val))
#define UIV6_TO_U32(val)                ((u32)(val))
#define UIV6_TO_S32(val)                ((s32)(val))
#define UIV6_EXTRACT_U7_AT25(word)      ((((word) & (s32)0xfe000000) >> 25) & 0x7f)
#define UIV6_EXTRACT_BIT12(word)        (((word) & 0x1000) >> 12)
#define UIV6_LOAD_VEC2(arr, idx)        (*(const UiVec2Fx *)&(arr)[idx])
#define ITEM_ATTR_SLIDE(rec, idx)       ((const ItemAttrRecord *)((const u8 *)(rec) + (idx)))
#define UiV6_ZeroVec16(ptr)             vec16_zero((VecFx16 *)(ptr))

/* ============================================================================
 * GROUP 1: Speech/UI Item Detail, Net Action & Field HUD (0x02088264..0x02093908)
 * ============================================================================ */

/* ---- Constants: Group 1 ---- */
#define SPEECH_BUBBLE_TAIL_Z            (-8)
#define SPEECH_BUBBLE_MIN_DY            512
#define SPEECH_BUBBLE_BASE_HALF_W       170
#define SPEECH_BUBBLE_BASE_Y            256
#define SPEECH_BUBBLE_CLAMP_LEN_SQ      97
#define SPEECH_BUBBLE_CLAMP_NUM         1092

#define UI_PANEL_INPUT_MODE_PRIMARY     0
#define UI_PANEL_INPUT_MODE_COMBO_A     1
#define UI_PANEL_INPUT_MODE_COMBO_B     2
#define UI_PANEL_INPUT_MODE_COMBO_C     3
#define UI_PANEL_INPUT_MODE_SECONDARY   4

#define UI_ROOM_PANEL_SLOT_COUNT        4
#define UI_ROOM_PANEL_SLOT_BYTES        16u
#define UI_ROOM_PANEL_SLOT_EMPTY        (-1)
#define UI_ROOM_PANEL_ARCHIVE_MODE      2

#define ITEM_EQUIP_GROUP_SWORD          0
#define ITEM_EQUIP_GROUP_WEAPON         1
#define ITEM_EQUIP_GROUP_SHIELD         2
#define ITEM_EQUIP_GROUP_ARMOR          3
#define ITEM_EQUIP_GROUP_SLOT_EXT       4
#define ITEM_EQUIP_GROUP_UNIT           5
#define ITEM_EQUIP_GROUP_MAG            6

#define ITEM_DESC_TEXT_ALIGN_CENTER     2
#define ITEM_DESC_NUM_DIGITS_2          2
#define ITEM_DESC_NUM_STYLE_WEAPON      3
#define ITEM_DESC_NUM_STYLE_ARMOR       1
#define ITEM_DESC_NUM_FLAGS_DEFAULT     8
#define ITEM_DESC_NUM_NONE              (-1)
#define ITEM_DESC_WEAPON_ICON_ID        2
#define ITEM_DESC_WEAPON_ICON_X         0xf0000
#define ITEM_DESC_WEAPON_ICON_Y         0x107000
#define ITEM_DESC_MAG_ICON_ID           6
#define ITEM_DESC_MAG_ICON_X            0xd8000
#define ITEM_DESC_MAG_ICON_Y            0x107000
#define ITEM_DESC_FRAME_ICON_ID         63
#define ITEM_DESC_FRAME_ICON_X          0xb0000
#define ITEM_DESC_FRAME_ICON_Y          0xfb000
#define ITEM_DESC_ARMOR_ICON_ID         33
#define ITEM_DESC_ARMOR_ICON_X          0xe0000
#define ITEM_DESC_ARMOR_ICON_Y          0x113000
#define ITEM_DESC_ARMOR_TEXT_Y          12
#define ITEM_DESC_UNIT_TEXT_X           72
#define ITEM_DESC_UNIT_TEXT_Y           12
#define ITEM_DESC_UNIT_BASE_ATTR        31
#define ITEM_DESC_UNIT_ALL_ATTR         39
#define ITEM_DESC_UNIT_ICON_COUNT       6u
#define ITEM_DESC_UNIT_START_X          0xae000
#define ITEM_DESC_UNIT_STEP_X           0xb000
#define ITEM_DESC_UNIT_ICON_Y           0x113000
#define ITEM_DESC_UNIT_EMPTY_ICON_ID    84

#define ITEM_STAR_TOTAL_COUNT           7
#define ITEM_STAR_BASE_COUNT            5
#define ITEM_STAR_STEP_X                0xa000
#define ITEM_STAR_SPRITE_GOLD           0x28
#define ITEM_STAR_SPRITE_EMPTY          0x29
#define ITEM_STAR_SPRITE_RARE           0x2a

#define ITEM_GAUGE_FULL_WIDTH           0x30
#define ITEM_GAUGE_TILE_WIDTH           8
#define ITEM_GAUGE_TILE_STEP_X          0x8000
#define ITEM_GAUGE_FULL_TILE_IDX        7

#define ITEM_SLOT_ICON_OFFSET_X         45056
#define ITEM_KIND_WEAPON                0
#define ITEM_KIND_ARMOR                 1
#define ITEM_KIND_UNIT                  2
#define ITEM_KIND_CONSUMABLE            3
#define ITEM_KIND_MESETA                4
#define ITEM_SUBKIND_SPECIAL_WEAPON     17
#define ITEM_SUBKIND_UNIT_MAT_0         0
#define ITEM_SUBKIND_UNIT_MAT_1         1
#define ITEM_SUBKIND_UNIT_MAT_2         2
#define ITEM_SUBKIND_PROTECTED_3        3
#define ITEM_SUBKIND_SPECIAL_ID_MIN     0x23
#define ITEM_SUBKIND_SPECIAL_ID_MAX     0x27
#define ITEM_SUBKIND_RESTRICTED_CODE    9
#define ITEM_UNIT_EQUIP_SLOT_COUNT      4
#define FIELD_MODE_LOBBY                2

#define CHAR_NAME_MAX_LEN               13
#define CHAR_NAME_WIDGET_TEXT_BYTES     60u
#define CHAR_NAME_WIDGET_DEFAULT_STATE  2
#define CHAR_NAME_WIDGET_NO_INDEX       (-1)

#define NET_ACTOR_PKT_CAT               2
#define NET_ACTOR_PKT_CMD               6
#define NET_ACTOR_PKT_SIZE              20

#define FIELD_QUICK_ITEM_ID             9
#define FIELD_ACTOR_FLAG_ITEM_USED      0x100000u

#define HUD_PROMPT_FLAG_SUB_OVERLAY     2
#define HUD_PROMPT_FLAG_ICON_A_0        4
#define HUD_PROMPT_FLAG_ICON_A_1        8
#define HUD_PROMPT_FLAG_ICON_B_0        16
#define HUD_PROMPT_FLAG_ICON_B_1        32
#define HUD_PROMPT_FLAG_SPRITE_OFF      64
#define HUD_PROMPT_FLAG_SPRITE_ON       128
#define HUD_PROMPT_ICON_X               524288
#define HUD_PROMPT_MAIN_ICON_Y          847872
#define HUD_PROMPT_SUB_ICON_Y           925696
#define HUD_PROMPT_SUB_ICON_ID          12

#define FIELD_ACTION_NONE               (-1)
#define PARTY_RACE_SLOT_COUNT           4
#define PARTY_RACE_GROUP_COUNT          3
#define PARTY_RACE_COUNTS_BYTES         12u
#define PARTY_RACE_INACTIVE_STATE       3
#define PARTY_RACE_VOICE_TABLE_ID       24

#define HUD_GAUGE_ICON_X                4096
#define HUD_GAUGE_ICON_Y                0x16f000
#define HUD_GAUGE_FRAME_BASE_PRI        6
#define HUD_GAUGE_FRAME_BASE_SEC        50

#define ITEM_PREVIEW_ICON_X             0x8000
#define ITEM_PREVIEW_MESETA_ICON_Y      0x139000
#define ITEM_PREVIEW_STD_ICON_Y         0x133000
#define ITEM_PREVIEW_FRAME_ICON_ID      41
#define ITEM_PREVIEW_FRAME_X            0x13000
#define ITEM_PREVIEW_FRAME_Y            0x13f000

#define STAGE_ANIM_TRACK_DEFAULT_MODE   2
#define STAGE_ANIM_VEC3_STRIDE          12
#define STAGE_ANIM_SCALAR_STRIDE        4

#define STAGE_TRIG_FLAG_LOCKED          2u
#define STAGE_TRIG_FLAG_NOTIFIED        1u
#define STAGE_TRIG_PKT_TYPE             3
#define STAGE_TRIG_PKT_CAT              5
#define STAGE_TRIG_PKT_CMD              6

/* ---- Types: Group 1 ---- */
typedef struct UiVec3Fx {
    s32 x;
    s32 y;
    s32 z;
} UiVec3Fx;

typedef struct UiVec2Fx {
    s32 x;
    s32 y;
} UiVec2Fx;

typedef struct SpeechBubbleCtrl {
    u8 _pad00[0x5c];
    VecFx32 world_anchor;               /* +0x5c */
    u8 _pad68[0xdc];
    s32 tail_enabled;                   /* +0x144 */
    s32 screen_x;                       /* +0x148 */
    s32 screen_y;                       /* +0x14c */
    u8 _pad150[0x10];
    s32 tail_offset_x;                  /* +0x160 */
} SpeechBubbleCtrl;

typedef struct UiPanelInputState {
    u8 _pad00[0x34];
    u8 primary_btn[8];                  /* +0x34 */
    u8 secondary_btn[8];                /* +0x3c */
    u8 combo_left[8];                   /* +0x44 */
    u8 combo_right[8];                  /* +0x4c */
} UiPanelInputState;

typedef struct UiRoomPanel {
    u8 _pad00[0x20];
    s32 archive_handle;                 /* +0x20 */
    s32 state_a;                        /* +0x24 */
    s32 state_b;                        /* +0x28 */
    s32 active_slot;                    /* +0x2c */
    s32 sub_a;                          /* +0x30 */
    s32 sub_b;                          /* +0x34 */
    s32 sub_c;                          /* +0x38 */
    s32 primary_slots[4];               /* +0x3c */
    s32 secondary_slots[4];             /* +0x4c */
    s32 footer_flag;                    /* +0x5c */
} UiRoomPanel;

typedef struct ItemCodeKey {
    u8 bytes[4];
} ItemCodeKey;

typedef struct ItemAttrRecord {
    u8 rarity_minus_one : 5;            /* +0x00 */
    u8 _pad01;                          /* +0x01 */
    u8 attr_ids[3];                     /* +0x02 */
    s8 attr_vals[3];                    /* +0x05 */
} ItemAttrRecord;

typedef struct ItemDescPanel {
    ItemCodeKey item_key;               /* +0x00 */
    u8 _pad04[0x1c];
    void *sprite_layer;                 /* +0x20 */
    u8 _pad24[0x0c];
    void *primary_text;                 /* +0x30 */
    void *secondary_text;               /* +0x34 */
    s32 label_loaded;                   /* +0x38 */
    u8 _pad3c[0x10];
    s32 gauge_tags[4];                  /* +0x4c */
    void *context_owner;                /* +0x5c */
} ItemDescPanel;

typedef struct ItemResistIconSet {
    u16 icon_ids[6];
} ItemResistIconSet;

typedef struct UiSpriteDesc {
    u16 sprite_id;                      /* +0x00 */
    u16 param_a;                        /* +0x02 */
    u16 param_b;                        /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    s32 pos_x;                          /* +0x08 */
    s32 pos_y;                          /* +0x0c */
} UiSpriteDesc;

typedef struct ItemStarFrame {
    s32 pos_x;                          /* +0x00 */
    s32 pos_y;                          /* +0x04 */
    u16 sprite_id;                      /* +0x08 */
    u8 _pad0a[6];                       /* +0x0a */
    u8 draw_pos[8];                     /* +0x10 */
} ItemStarFrame;

typedef struct ItemDescLayoutTable {
    s32 _reserved[5];
    s32 star_start_x;                   /* +0x14 */
    s32 star_start_y;                   /* +0x18 */
    s32 armor_num_x;                    /* +0x1c */
    s32 armor_num_y;                    /* +0x20 */
} ItemDescLayoutTable;

typedef struct ItemGaugeTileRow {
    u16 tiles[8];
} ItemGaugeTileRow;

typedef struct ItemWeaponParam {
    u8 _pad00[4];
    s8 rare_grind_min;                  /* +0x04 */
} ItemWeaponParam;

typedef struct ItemArmorParam {
    u8 _pad00[9];
    s8 rare_grind_min;                  /* +0x09 */
} ItemArmorParam;

typedef struct ItemSlotEntry {
    ItemCodeKey key;                    /* +0x00 */
    s32 packed_grind;                   /* +0x04 */
    s32 equip_flags;                    /* +0x08 */
} ItemSlotEntry;

typedef struct PlayerStatsSub {
    u8 _pad00[0x2a];
    u8 level;                           /* +0x2a */
} PlayerStatsSub;

typedef struct FieldPlayerSettings {
    u8 _pad00[2];
    s8 char_name[14];                   /* +0x02 */
    u8 _pad10[0x10];
    s8 area_mode;                       /* +0x20 */
    u8 _pad21[0x0b];
    PlayerStatsSub stats;               /* +0x2c */
} FieldPlayerSettings;

typedef struct PlayerBagCtrl {
    u8 _pad00[8];
    s16 capacity;                       /* +0x08 */
} PlayerBagCtrl;

typedef struct PlayerSessionObj {
    u8 _pad00[0x0c];
    s16 bag_cap;                        /* +0x0c */
    s16 bag_max_cap;                    /* +0x0e */
    PlayerBagCtrl bag_ctrl;             /* +0x10 */
} PlayerSessionObj;

typedef struct CharNameTextCfg {
    s32 words[8];
} CharNameTextCfg;

typedef struct CharNameWidget {
    void *text_obj;                     /* +0x00 */
    s8 name_buf[14];                    /* +0x04 */
    u8 sub_a[18];                       /* +0x12 */
    u8 sub_b[36];                       /* +0x24 */
    s32 cursor_idx;                     /* +0x48 */
    s32 state_mode;                     /* +0x4c */
    s32 flags_a;                        /* +0x50 */
    s32 flags_b;                        /* +0x54 */
} CharNameWidget;

typedef struct NetActorActionPkt {
    u32 header;                         /* +0x00 */
    u16 angle;                          /* +0x04 */
    s8 action_type;                     /* +0x06 */
    s8 sub_param;                       /* +0x07 */
    s32 actor_index;                    /* +0x08 */
    s32 param_b;                        /* +0x0c */
    s16 param_c;                        /* +0x10 */
    s16 _pad12;                         /* +0x12 */
} NetActorActionPkt;

typedef struct FieldItemPayload {
    ItemCodeKey key;                    /* +0x00 */
    UiVec3Fx extra;                     /* +0x04 */
} FieldItemPayload;

typedef struct FieldItemActor {
    u8 _pad00[0xf8];
    u32 action_flags;                   /* +0xf8 */
    s32 actor_id;                       /* +0xfc */
} FieldItemActor;

typedef struct SubDisplayPromptCtrl {
    s32 sprite_layer;                   /* +0x00 */
    s32 anim_frame;                     /* +0x04 */
} SubDisplayPromptCtrl;

typedef struct FieldHudPromptCtrl {
    u8 _pad00[8];
    void *main_layer;                   /* +0x08 */
    void *sub_layer;                    /* +0x0c */
    u8 _pad10[4];
    s32 prompt_flags;                   /* +0x14 */
    SubDisplayPromptCtrl *toggle_sprite; /* +0x18 */
} FieldHudPromptCtrl;

typedef struct FieldSceneDesc {
    s32 category;                       /* +0x00 */
    s32 sub_kind;                       /* +0x04 */
} FieldSceneDesc;

typedef struct FieldActionState {
    u8 _pad00[0x0c];
    s32 current_state;                  /* +0x0c */
    u8 _pad10[0x0c];
    s32 cached_category;                /* +0x1c */
    s32 cached_sub_kind;                /* +0x20 */
    u8 _pad24[8];
    s32 state_timer;                    /* +0x2c */
    s32 special_flag;                   /* +0x30 */
} FieldActionState;

typedef struct PartyMemberRec {
    u8 _pad00[0x20];
    s8 race_id;                         /* +0x20 */
    u8 _pad21[0x6f];
    u8 slot_state;                      /* +0x90 */
} PartyMemberRec;

typedef struct StageAnimTrack {
    void *vtable;                       /* +0x00 */
    s32 external_flag;                  /* +0x04 */
    u8 _pad08[8];
    s32 elem_count;                     /* +0x10 */
    u8 _pad14[0x20];
    s32 play_mode;                      /* +0x34 */
    void *pos_array;                    /* +0x38 */
    void *rot_array;                    /* +0x3c */
    void *scale_array;                  /* +0x40 */
    void *vel_array;                    /* +0x44 */
    void *scalar_a;                     /* +0x48 */
    void *scalar_b;                     /* +0x4c */
    void *scalar_c;                     /* +0x50 */
    void *scalar_d;                     /* +0x54 */
    void *scalar_e;                     /* +0x58 */
    void *scalar_f;                     /* +0x5c */
} StageAnimTrack;

typedef struct StageTriggerObj {
    u8 _pad00[0x4c];
    u8 *state_flags;                    /* +0x4c */
    u8 _pad50[0x0c];
    s8 hit_threshold;                   /* +0x5c */
    s8 hit_count;                       /* +0x5d */
    u8 _pad5e[0x0e];
    u32 notify_flags;                   /* +0x6c */
    u8 _pad70[0xec];
    u8 switch_ctrl[4];                  /* +0x15c */
} StageTriggerObj;

typedef struct StageTriggerPktBuf {
    s8 guid[3];                         /* +0x00 */
    u8 guid_hi;                         /* +0x03 */
    s8 pkt_type;                        /* +0x04 */
    s8 reserved_5;                      /* +0x05 */
    s8 pkt_cat;                         /* +0x06 */
    s8 pkt_cmd;                         /* +0x07 */
    s8 payload_guid[4];                 /* +0x08 */
    s8 payload_extra[4];                /* +0x0c */
} StageTriggerPktBuf;

/* ---- Global symbol bridges: Group 1 ---- */
extern const MtxFx43 DAT_02105768[];
extern const char DAT_020faa18[];
extern const char DAT_020faa30[];
extern s32 DAT_020f3e04[];
extern const s32 UNK_020f3e04[];
extern ItemDescLayoutTable DAT_020f3e84;
extern ItemResistIconSet DAT_020f3ec8;
extern ItemGaugeTileRow DAT_020f40c0[];
extern CharNameTextCfg UNK_020f420c;
extern void *UNK_02108c64;
extern ItemCodeKey UNK_0211a588[1];
extern UiVec3Fx UNK_0211a58c[1];
extern u8 UNK_0211a578[];
extern u8 UNK_0211a51c[];
extern u8 UNK_020faf48[];

#define g_SpeechCameraMtx               DAT_02105768
#define g_UiRoomArchivePath             DAT_020faa18
#define g_UiRoomArchiveKey              DAT_020faa30
#define g_ItemDescCoordTableDat         DAT_020f3e04
#define g_ItemDescCoordTableUnk         UNK_020f3e04
#define g_ItemDescLayout                DAT_020f3e84
#define g_ItemResistIcons               DAT_020f3ec8
#define g_ItemGaugeTileRows             DAT_020f40c0
#define g_CharNameTextDefaultCfg        UNK_020f420c
#define g_FieldActiveSceneCtx           UNK_02108c64
#define g_FieldQuickUseItemKey          UNK_0211a588
#define g_FieldQuickUseItemExtra        UNK_0211a58c
#define g_FieldNetSyncCtx               UNK_0211a578
#define g_FieldHudGaugeCtrl             UNK_0211a51c
#define g_StageAnimTrackVtable          UNK_020faf48

/* ---- Function symbol bridges & prototypes: Group 1 ---- */
#define SpeechBubble_ComputeTailVerts   FUN_02088264
#define UiPanelInput_TestEdgeMode       FUN_0208882c
#define UiRoomPanel_Ctor                FUN_02088bd0
#define ItemDescPanel_RenderDetail      FUN_0208aadc
#define ItemDescPanel_DrawWeaponInfo    FUN_0208acf8
#define ItemDescPanel_DrawMagInfo       FUN_0208ad8c
#define ItemDescPanel_DrawArmorInfo     FUN_0208af0c
#define ItemDescPanel_DrawUnitResistIcons FUN_0208aff0
#define ItemDescPanel_DrawRarityStars   FUN_0208b3e4
#define ItemDescPanel_DrawStatGauge     FUN_0208b444
#define ItemSlot_DrawIcon               FUN_0208b58c
#define ItemSlot_IsRareEquippedMax      FUN_0208b6b0
#define ItemSlot_IsUsableInContext      FUN_0208b7d0
#define ItemSlot_CanDiscardOrSell       FUN_0208badc
#define CharNameWidget_Ctor             FUN_0208bc20
#define NetActorAction_SendAndApply     FUN_0208d6d0
#define FieldItemUse_TryActivateSlot    FUN_02090538
#define FieldHudPrompt_RenderOverlays   FUN_02090a28
#define FieldActionState_UpdateFromDesc FUN_0209158c
#define PartyRace_SelectMajorityVoice   FUN_02091694
#define FieldHudGauge_DrawAnimatedIcon  FUN_02091708
#define ItemPreview_DrawCategoryIcon    FUN_0209178c
#define StageAnimTrack_Ctor             FUN_02091d98
#define StageTrigger_StepCounterAndNotify FUN_02093908

/* External callees used by Group 1 */
#define UiV6_ProjectWorldToScreen       FUN_0205b960
#define UiV6_Fx32Sqrt                   FUN_0205c540
#define UiV6_Fx32Div                    FUN_0205c520
#define UiV6_InputIsHeld                FUN_02030700
#define UiV6_InputIsTriggered           FUN_02030738
#define UiV6_GetArchiveMgr              FUN_020c1fc8
#define UiV6_OpenArchiveEntry           FUN_020c2438
#define UiV6_RoomPanelSetup             FUN_02088e68
#define UiV6_LookupItemRecord           FUN_020845fc
#define UiV6_ClassifyItemEquipGroup     FUN_0208b0b4
#define UiV6_DrawSwordDetail            FUN_0208ab78
#define UiV6_DrawShieldDetail           FUN_0208ae24
#define UiV6_DrawSlotExtDetail          FUN_0208afa8
#define UiV6_ResolveItemAttrSlot        FUN_0208b09c
#define UiV6_CalcItemAttrValue          FUN_020848e0
#define UiV6_GetItemAttrLabel           FUN_0209e1a8
#define UiV6_GetNumRenderer             FUN_02079114
#define UiV6_GetHudDisplayMgr           FUN_02077f3c
#define UiV6_GetHudSubSheet             FUN_02078038
#define UiV6_GetHudMainSheet            FUN_02077fec
#define UiV6_DrawTextLabel              FUN_020c3788
#define UiV6_DrawNumberAt               FUN_02079160
#define UiV6_DrawSpriteAt               FUN_020c331c
#define UiV6_DrawSpriteLayerAt          FUN_020c331c
#define UiV6_CopyVec2Fx                 FUN_0208971c
#define UiV6_DrawSpriteDesc             FUN_020c32b4
#define UiV6_GetSpecialItemIcon         FUN_0208b670
#define UiV6_GetStdItemIcon             FUN_0208b604
#define UiV6_ItemMatchesCategory        FUN_0204db98
#define UiV6_ItemMatchesSubKind         FUN_0203a1a8
#define UiV6_GetWeaponParam             FUN_02084568
#define UiV6_GetArmorParam              FUN_020845a8
#define UiV6_GetPlayerSession           FUN_02086e3c
#define UiV6_GetPlayerSettings          FUN_020870c4
#define UiV6_IsPlayerSessionActive      FUN_02087138
#define UiV6_ItemMatchesCode            FUN_0208b8a0
#define UiV6_ContextAllowsItem          FUN_020b707c
#define UiV6_GetEquippedWeaponSlot      FUN_020b077c
#define UiV6_GetEquippedArmorSlot       FUN_020b07f4
#define UiV6_GetEquippedUnitSlot        FUN_020b08e4
#define UiV6_TextSubAInit               FUN_020c4434
#define UiV6_TextSubBInit               FUN_0207775c
#define UiV6_TextObjCtor                FUN_020c3564
#define UiV6_TextObjSetMode             FUN_020c35ac
#define UiV6_TextObjApplyCfg            FUN_020c35d4
#define UiV6_TextObjSetVisible          FUN_020c38f0
#define UiV6_StrCopyBounded             FUN_020c3f00
#define UiV6_NetPktInit                 FUN_02036094
#define UiV6_NetPktSetHeader            FUN_020360a4
#define UiV6_NetBroadcastPkt            FUN_020bce3c
#define UiV6_FindFieldActorByIndex      FUN_0208555c
#define UiV6_ApplyLocalActorAction      FUN_0206f250
#define UiV6_SceneQueryState            FUN_02032dfc
#define UiV6_SceneCheckMode             FUN_0206d36c
#define UiV6_SceneCheckSpecial          FUN_0206d3dc
#define UiV6_QuickItemCanUse            FUN_0204ec80
#define UiV6_QuickItemBuildPayload      FUN_0204e994
#define UiV6_QuickItemCommitUse         FUN_0204ea84
#define UiV6_QuickItemBroadcast         FUN_0208d784
#define UiV6_HudRenderBegin             FUN_020144f0
#define UiV6_HudRenderEnd               FUN_02014714
#define UiV6_PromptSpriteSetVisible     FUN_020b3088
#define UiV6_HudPromptDescInit          FUN_02090b44
#define UiV6_GetPartyMember             FUN_02086150
#define UiV6_LookupVoiceTable           FUN_020c1ec4
#define UiV6_HudGaugeIsVisible          FUN_02084bf8
#define UiV6_HudGaugeUsePrimary         FUN_02084c1c
#define UiV6_HudGaugeGetAnimFrame       FUN_02053860
#define UiV6_GetItemCategoryIcon        FUN_02091814
#define UiV6_StageAnimBaseCtor          FUN_020918b4
#define UiV6_AllocZeroArray             FUN_0200c2dc
#define UiV6_StageObjWriteGuid          FUN_02030da8
#define UiV6_StageSwitchSetState        FUN_02030808

extern s32 FUN_02030700(void *btn);
extern s32 FUN_02030738(void *btn);
extern void *FUN_020c1fc8(void);
extern s32 FUN_020c2438(void *mgr, const char *path, const char *key, s32 mode);
extern void FUN_02088e68(void *panel);
extern ItemAttrRecord *FUN_020845fc(ItemCodeKey *key);
extern s32 FUN_0208b0b4(void *panel, ItemAttrRecord *rec);
extern void FUN_0208ab78(void *panel, ItemAttrRecord *rec);
extern void FUN_0208acf8(ItemDescPanel *panel, ItemAttrRecord *desc);
extern void FUN_0208ae24(void *panel, ItemAttrRecord *rec);
extern void FUN_0208af0c(ItemDescPanel *panel, ItemAttrRecord *desc);
extern void FUN_0208afa8(void *panel, ItemAttrRecord *rec);
extern void FUN_0208aff0(ItemDescPanel *panel, ItemAttrRecord *desc);
extern void FUN_0208ad8c(ItemDescPanel *panel, ItemAttrRecord *desc);
extern void FUN_0208b3e4(ItemDescPanel *panel, s32 star_count);
extern s32 FUN_0208b09c(void *panel, void *desc);
extern s32 FUN_020848e0(s32 attr_id, s32 attr_val);
extern void *FUN_0209e1a8(s32 attr_id, s32 sub_id);
extern void *FUN_02079114(void);
extern void *FUN_02077f3c(void);
extern void *FUN_02078038(void *mgr);
extern void *FUN_02077fec(void *mgr);
extern void FUN_020c3788(void *text_obj, void *label, s32 x, s32 y, s32 align);
extern void FUN_02079160(void *renderer, void *pos, s32 digits, s32 style, s32 val, s32 a, s32 b, s32 flags, s32 c);
extern void FUN_020c331c(u16 sprite_id, s32 x, s32 y, void *sheet);
extern void FUN_0208971c(void *dst, void *src);
extern void FUN_020c32b4(void *desc, void *sheet);
extern s32 FUN_0208b6b0(void *owner, ItemSlotEntry *item);
extern s32 FUN_0208b670(void *owner, void *item);
extern s32 FUN_0208b604(void *owner, void *key);
extern s32 FUN_0204db98(void *item, s32 category);
extern s32 FUN_0203a1a8(void *key, s32 sub_kind);
extern ItemWeaponParam *FUN_02084568(void *key);
extern ItemArmorParam *FUN_020845a8(void *key);
extern PlayerSessionObj *FUN_02086e3c(void);
extern FieldPlayerSettings *FUN_020870c4(void *session);
extern s32 FUN_02087138(void *session);
extern s32 FUN_0208b8a0(void *item, s32 code);
extern s32 FUN_020b707c(void *ctx, void *item);
extern s32 FUN_020b077c(void *session);
extern s32 FUN_020b07f4(void *session);
extern s32 FUN_020b08e4(void *session, u32 slot_idx);
extern void FUN_020c4434(void *sub);
extern void FUN_0207775c(void *sub);
extern void *FUN_020c3564(void *mem);
extern void FUN_020c35ac(void *text_obj, s32 mode);
extern void FUN_020c35d4(void *text_obj, void *cfg);
extern void FUN_020c38f0(void *text_obj, s32 visible);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 cat, s32 cmd, s32 size);
extern void FUN_020bce3c(void *pkt);
extern void *FUN_0208555c(s32 actor_idx);
extern void FUN_0206f250(void *actor, u16 angle, s32 action_type, s32 sub_param, s32 param_b, s32 param_c);
extern void FUN_02032dfc(void *out_desc, void *scene_ctx);
extern s32 FUN_0206d36c(void *desc, s32 *out_mode);
extern s32 FUN_0206d3dc(void *desc, s32 *out_special);
extern s32 FUN_0204ec80(s32 actor_id, s32 item_id);
extern void FUN_0204e994(void *out_payload, s32 item_id, s32 count);
extern s32 FUN_0204ea84(void *item_key, s32 count);
extern void FUN_0208d784(void *net_ctx, s32 actor_id, void *item_key, s32 count);
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern void FUN_020b3088(SubDisplayPromptCtrl *ctrl, u32 mode);
extern void FUN_02090b44(void *desc);
extern PartyMemberRec *FUN_02086150(s32 slot_idx);
extern s32 FUN_020c1ec4(s32 table_id, s32 index);
extern s32 FUN_02084bf8(void *ctrl);
extern s32 FUN_02084c1c(void *ctrl);
extern s32 FUN_02053860(void);
extern s32 FUN_02091814(void *item);
extern void FUN_020918b4(void *track, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void *FUN_0200c2dc(s32 count, s32 stride, s32 a, void (*ctor)(void *), void (*dtor)(void *));
extern void FUN_02030da8(void *out_guid, void *obj);
extern void FUN_02030808(void *sw, s32 a, s32 b);

/* ============================================================================
 * GROUP 2: Quest Rules, Field Combat/HUD, NPC AI & Stage Hit (0x02094040..0x0209baac)
 * ============================================================================ */

#define UIV6_S8_BIT(idx)                ((s32)(s8)(1 << (idx)))
#define UIV6_DEG_TO_FX_ANGLE(deg_u8)    ((u16)((u32)((s32)FUN_02009d14(182.04443359375f, (float)((s32)(deg_u8) << 12))) >> 12))
#define UIV6_VEC3_DIST_SQ_FX(v) \
    ((UIV6_FX32_MUL_ROUND((v).x, (v).x) + UIV6_FX32_MUL_ROUND((v).y, (v).y)) + UIV6_FX32_MUL_ROUND((v).z, (v).z))

/* ---- Constants: Group 2 ---- */
#define QUEST_CUTSCENE_STATE_ID         0xc
#define QUEST_CUTSCENE_FLAG_ACTIVE      0x20u
#define QUEST_DESC_CAT_DELEGATE         8u
#define QUEST_DESC_INVALID_VAL          (~0u)

#define FIELD_ACTOR_SYNC_INTERVAL       10
#define FIELD_PLAYER_ATK_CAT_MELEE      1
#define FIELD_PLAYER_ATK_CAT_TECH       2
#define FIELD_PLAYER_ATK_SUB_SPECIAL    4
#define FIELD_PLAYER_COL_RADIUS         2048
#define FIELD_PLAYER_STEP_CHECK_RAD     256
#define FIELD_PLAYER_PUSH_STATE_LIMIT   12u
#define FIELD_PLAYER_FLAG_COL_LOCKED    4u
#define FIELD_PLAYER_FLAG_COL_EXPIRED   0x200000u
#define FIELD_PLAYER_FLAG_ACTIVE_TICK   8u
#define FIELD_PLAYER_COL_FLAG_ENABLED   1u
#define FIELD_PLAYER_IDLE_THRESH_SHORT  30
#define FIELD_PLAYER_IDLE_THRESH_LONG   120
#define FIELD_PLAYER_IDLE_FLAG_SHORT    1u
#define FIELD_PLAYER_IDLE_FLAG_LONG     2u
#define FIELD_PLAYER_REGEN_TICKS        150u
#define FIELD_PLAYER_REGEN_RATE_STILL   204
#define FIELD_PLAYER_REGEN_RATE_MOVING  40
#define FIELD_PLAYER_RACE_NEWMAN        1
#define FIELD_PLAYER_RACE_CAST          2
#define FIELD_PLAYER_STATE_IDLE         0
#define FIELD_PLAYER_STATE_RUN          3
#define FIELD_PLAYER_STATE_ATK_BASE     5
#define FIELD_PLAYER_STATE_SPECIAL_IDLE 14

#define NPC_BB_DIST_THRESH_COUNT        2
#define NPC_BB_KEY_DIST_NEAR            23
#define NPC_BB_KEY_TARGET_VALID         25
#define NPC_BB_KEY_TARGET_READY         26
#define NPC_BB_STATUS_CHECK_A           20
#define NPC_BB_STATUS_CHECK_B           5
#define NPC_BEHAVIOR_STATE_ASSIST       2
#define NPC_BEHAVIOR_STATE_FOLLOW       4
#define NPC_TARGET_MODE_SELF_NEAR       0
#define NPC_TARGET_MODE_LEADER_NEAR     1
#define NPC_TARGET_MODE_ALT             2
#define NPC_BEHAVIOR_FLAG_ACTION_DIRTY  8u
#define NPC_PARTY_MEMBER_CAP            5
#define NPC_VOICE_EVENT_MAX_ID          24
#define NPC_EVENT_ACTOR_A               1
#define NPC_EVENT_ACTOR_B               2
#define NPC_EVENT_BB_WEIGHT             5
#define NPC_FOLLOW_RAND_RANGE           3
#define NPC_FOLLOW_WAIT_SHORT_STATE     6
#define NPC_FOLLOW_WAIT_SHORT_RANGE     15
#define NPC_FOLLOW_WAIT_LONG_STATE      14
#define NPC_FOLLOW_WAIT_LONG_RANGE      90

#define STAGE_HIT_SLOT_LIMIT            4
#define STAGE_HIT_FLAG_REGISTERED       0x20u
#define LOOT_NARC_STATE_MOUNTED         2
#define LOOT_MGR_STATE_ACTIVE           3
#define LOOT_RARE_SEED_MOD              7
#define LOOT_TABLE_SEED_MOD             31
#define STAGE_CONT_STATE_TYPE0          0x11
#define STAGE_CONT_STATE_TYPE1          0x0e
#define STAGE_CONT_STATE_TYPE2          0x10
#define STAGE_CONT_STATE_TYPE3          0x0f

/* ---- Types: Group 2 ---- */
typedef struct QuestWarpPoint {
    VecFx32 pos;                        /* +0x00 */
    u16 yaw;                            /* +0x0c */
    u16 _pad0e;
} QuestWarpPoint;

typedef struct QuestWarpSpawnDesc {
    s32 words[6];                       /* +0x00..+0x17 */
    s32 extra_arg;                      /* +0x18 */
} QuestWarpSpawnDesc;

typedef struct FieldPlayerActor {
    void *vt_main;                      /* +0x00 */
    u8 _pad04[0x1c];
    void *vt_sub_a;                     /* +0x20 */
    u8 _pad24[0x20];
    s8 race_kind;                       /* +0x44 */
    u8 _pad45[0x17];
    u16 max_hp;                         /* +0x5c */
    u16 max_pp;                         /* +0x5e */
    u8 _pad60[0x3c];
    VecFx32 pos;                        /* +0x9c */
    u8 _padA8[0x0c];
    s32 col_x;                          /* +0xb4 */
    s32 _padB8;
    s32 col_z;                          /* +0xbc */
    u16 yaw;                            /* +0xc0 */
    u16 move_angle;                     /* +0xc2 */
    u8 _padC4[0x2c];
    void *vt_sub_b;                     /* +0xf0 */
    u8 _padF4[4];
    u32 action_flags;                   /* +0xf8 */
    s32 actor_id;                       /* +0xfc */
    u8 _pad100[0x0c];
    s32 motion_param;                   /* +0x10c */
    u8 _pad110[0x24];
    u16 regen_ticks;                    /* +0x134 */
    u16 still_ticks;                    /* +0x136 */
    u16 sync_ticks;                     /* +0x138 */
    u8 _pad13a[4];
    u16 sync_state;                     /* +0x13e */
    u8 _pad140[0x40];
    u8 equip_key[4];                    /* +0x180 */
    u8 _pad184[0xbc];
    s32 action_state;                   /* +0x240 */
    u8 _pad244[8];
    void *vt_sub_c;                     /* +0x24c */
    void *hitbox_ctrl;                  /* +0x250 */
    u8 col_shape[0x24];                 /* +0x254 */
    u8 col_entry[4];                    /* +0x278 */
    u32 col_flags;                      /* +0x27c */
    u8 _pad280[0x2c];
    s32 col_handle;                     /* +0x2ac */
    s32 col_disable_timer;              /* +0x2b0 */
    u32 idle_flags;                     /* +0x2b4 */
    s32 idle_frames;                    /* +0x2b8 */
    s8 attack_cat;                      /* +0x2bc */
    s8 attack_sub;                      /* +0x2bd */
    u8 _pad2be[0x52];
    VecFx32 prev_pos;                   /* +0x310 */
} FieldPlayerActor;

typedef struct QuestStateRow {
    u32 key;                            /* +0x00 */
    u32 value;                          /* +0x04 */
} QuestStateRow;

typedef struct QuestStateTableDesc {
    u32 category;                       /* +0x00 */
    QuestStateRow *rows;                /* +0x04 */
    s32 count;                          /* +0x08 */
} QuestStateTableDesc;

typedef struct AttackWeaponInfo {
    u8 _pad00[8];
    u8 range_code;                      /* +0x08 */
    u8 hit_limit;                       /* +0x09 */
    u8 _pad0a[8];
    u16 arc_angle;                      /* +0x12 */
    u8 _pad14[4];
} AttackWeaponInfo;

typedef struct AttackSpecialParam {
    u8 _pad00[3];
    s8 extra_hits;                      /* +0x03 */
    u8 _pad04;
    u8 range_code;                      /* +0x05 */
    u8 arc_deg;                         /* +0x06 */
} AttackSpecialParam;

typedef struct NpcSlotTableEntry {
    u32 value;                          /* +0x00 */
    u32 slot_id;                        /* +0x04 */
} NpcSlotTableEntry;

typedef struct NpcSlotTable {
    u32 _pad00;
    s32 count;                          /* +0x04 */
    NpcSlotTableEntry entries[1];       /* +0x08 */
} NpcSlotTable;

typedef struct NpcPartyOwnerRef {
    u8 _pad00[0x64];
    s32 tactic_bit;                     /* +0x64 */
    u8 _pad68[0x0c];
    s16 behavior_param;                 /* +0x74 */
    u16 _pad76;
    u8 blackboard[4];                   /* +0x78 */
} NpcPartyOwnerRef;

typedef struct NpcActorIdBox {
    s32 actor_id;                       /* +0x00 */
} NpcActorIdBox;

typedef struct NpcBehaviorCtrl {
    s32 member_idx;                     /* +0x00 */
    NpcPartyOwnerRef *party_mgr;        /* +0x04 */
    NpcActorIdBox *actor_box;           /* +0x08 */
    s32 target_id;                      /* +0x0c */
    s16 behavior_state;                 /* +0x10 */
    s16 sub_state;                      /* +0x12 */
    s16 target_mode;                    /* +0x14 */
    s16 action_id;                      /* +0x16 */
    s32 search_radius;                  /* +0x18 */
    s32 engage_dist;                    /* +0x1c */
    u8 _pad20[0x20];
    VecFx32 anchor_pos;                 /* +0x40 */
    u8 _pad4c[4];
    u32 state_flags;                    /* +0x50 */
} NpcBehaviorCtrl;

typedef struct NpcTargetRef {
    s32 target_id;                      /* +0x00 */
    s16 state_val;                      /* +0x04 */
    s16 _pad06;
} NpcTargetRef;

typedef struct NpcPartySlotBank {
    void *actor_slots[5];               /* +0x00 */
    void *behavior_slots[5];            /* +0x14 */
    NpcTargetRef target_refs[5];        /* +0x28 */
    void *cooldown_tables[5];           /* +0x50 */
    u8 _pad64[0x14];
    u8 blackboard[4];                   /* +0x78 */
    u8 _pad7c[0xac];
    void *voice_queue;                  /* +0x128 */
} NpcPartySlotBank;

typedef struct NpcSlotDesc {
    s32 kind;                           /* +0x00 */
    s32 slot_idx;                       /* +0x04 */
} NpcSlotDesc;

typedef struct NpcMoveSubCtrl {
    s32 _pad00;
    s32 busy_flag;                      /* +0x04 */
} NpcMoveSubCtrl;

typedef struct NpcFollowOwner {
    s32 _pad00[2];
    NpcMoveSubCtrl *move_ctrl;          /* +0x08 */
    s32 move_speed;                     /* +0x0c */
    s32 _pad10[8];
    s32 active_flag;                    /* +0x30 */
    s32 next_state;                     /* +0x34 */
    s32 next_delay;                     /* +0x38 */
} NpcFollowOwner;

typedef struct NpcFollowTask {
    s32 _pad00;
    u8 target_info[2];                  /* +0x04 */
    s16 phase;                          /* +0x06 */
    s32 delay_ticks;                    /* +0x08 */
    NpcFollowOwner *owner;              /* +0x0c */
} NpcFollowTask;

typedef struct StageHitProxyObj {
    u32 _pad00;
    u32 flags;                          /* +0x04 */
    u8 _pad08[0xc4];
    s8 slot_mask;                       /* +0xcc */
} StageHitProxyObj;

typedef struct LootNarcStatus {
    u32 _pad00;
    s32 state;                          /* +0x04 */
} LootNarcStatus;

typedef struct LootDropMgrObj {
    s32 mgr_state;                      /* +0x00 */
    u8 seed_byte;                       /* +0x04 */
    u8 _pad05[0x9b];
    LootNarcStatus *narc;               /* +0xa0 */
    void *table_a;                      /* +0xa4 */
    void *table_b;                      /* +0xa8 */
    void *table_c;                      /* +0xac */
} LootDropMgrObj;

typedef struct StageContainerDesc {
    s32 words[4];                       /* +0x00..+0x0f */
    s8 sub_bytes[8];                    /* +0x10..+0x17 */
} StageContainerDesc;

typedef struct StageContainerObj {
    u32 _pad00;
    StageContainerDesc *desc;           /* +0x04 */
    u8 _pad08[0x34];
    s16 anim_timer;                     /* +0x3c */
    s16 visual_state;                   /* +0x3e */
} StageContainerObj;

#ifdef __cplusplus
struct NpcVoiceEventPair {
    s16 slot_idx;
    s16 event_id;
    NpcVoiceEventPair() : slot_idx(0), event_id(0) {}
    bool hasValidSlot() const { return slot_idx >= 0 && slot_idx < NPC_PARTY_MEMBER_CAP; }
    bool hasPositiveEvent() const { return hasValidSlot() && event_id > 0; }
    bool isValid() const { return hasPositiveEvent() && event_id <= NPC_VOICE_EVENT_MAX_ID; }
};
#endif

/* ---- Global symbol bridges: Group 2 ---- */
extern FieldPlayerActor *DAT_02108d04;
extern u16 DAT_0211a3b8;
extern s32 DAT_0211a5c4;
extern u8 DAT_020fb090[];
extern u8 DAT_020fb180[];
extern u8 DAT_020fb0ac[];
extern u8 DAT_020fb1b0[];
extern const u8 DAT_020f44a4[];
extern const VecFx32 DAT_020fc958;
extern s32 UNK_020fc98c;
extern s32 UNK_020f452c[];
extern u8 DAT_020fb1d4[];
extern const u8 DAT_020f4510[];

#define g_ActiveFieldPlayer             DAT_02108d04
#define g_QuestTransitionFlags          DAT_0211a3b8
#define g_FieldMoveSyncCtx              DAT_0211a5c4
#define g_FieldPlayerVtMain             DAT_020fb090
#define g_FieldPlayerVtSubA             DAT_020fb0ac
#define g_FieldPlayerVtSubB             DAT_020fb180
#define g_FieldPlayerVtSubC             DAT_020fb1b0
#define g_FieldPlayerDefaultAtk         DAT_020f44a4
#define g_FieldPlayerDefaultPrevPos     DAT_020fc958
#define g_FieldPlayerIdleMoveThreshSq   UNK_020fc98c
#define g_NpcDistThresholds             UNK_020f452c
#define g_NpcFollowDefaultSpec          DAT_020fb1d4
#define g_NpcAssistDefaultPair          DAT_020f4510

/* ---- Function symbol bridges & prototypes: Group 2 ---- */
#define QuestRoute_TriggerCutsceneTransition FUN_02094040
#define QuestStateDesc_BuildFromEntry   FUN_02094154
#define QuestStateDesc_FindRow          FUN_02094190
#define FieldActor_SyncMoveAndStep      FUN_02094638
#define FieldPlayer_Ctor                FUN_02094ab8
#define FieldPlayer_UpdateAttackHitbox  FUN_02094ee0
#define FieldPlayer_UpdateCollisionBounds FUN_02094fac
#define FieldPlayer_UpdateIdleTimers    FUN_020958c8
#define FieldPlayer_TickPassiveRegen    FUN_02095af0
#define FieldPlayer_TickFrame           FUN_02095bd4
#define NpcSlotTable_FindIndex          FUN_020967f0
#define NpcBehavior_EvalDistanceAndTarget FUN_02096fa4
#define NpcBehavior_SelectNextAction    FUN_02097160
#define NpcBehavior_PollFollowOrAssist  FUN_02097444
#define NpcBehavior_SelectTargetByMode  FUN_020974c4
#define NpcBehavior_ApplyActionPreset   FUN_02097884
#define NpcPartyAi_ReleaseMemberSlot    FUN_02097d5c
#define NpcPartyAi_QueueVoiceEvent      FUN_0209825c
#define NpcPartyAi_RecordActorEvent     FUN_02098494
#define NpcTaskFollow_StepDelayAndPickNext FUN_02099358
#define StageHitProxy_SetSlotBit        FUN_0209a39c
#define StageHitProxy_ValidateRegistered FUN_0209a4b4
#define LootDropMgr_ActivateLoadedTables FUN_0209a920
#define StageContainer_InitVisualState  FUN_0209baac

/* External callees used by Group 2 */
#define UiV6_WarpDescInit               FUN_020328d8
#define UiV6_WarpDescSetArea            FUN_02032838
#define UiV6_WarpDescSetPose            FUN_020781e0
#define UiV6_WarpDescSubmit             FUN_02078244
#define UiV6_CutsceneSetEventId         FUN_02079388
#define UiV6_CutsceneSetActive          FUN_020793a0
#define UiV6_QuestStateDelegateCat8     FUN_02083244
#define UiV6_QuestStateWritePair        FUN_0206d0c4
#define UiV6_ActorApplyMoveVec          FUN_02070810
#define UiV6_NetSendMoveSync            FUN_0208d5fc
#define UiV6_ActorStepMotion            FUN_0206f150
#define UiV6_FieldActorBaseCtor         FUN_02039230
#define UiV6_FieldPlayerSubCtor         FUN_0208dea8
#define UiV6_FieldPlayerColSubInit      FUN_02094ab0
#define UiV6_WeaponQueryAtkInfo         FUN_02084684
#define UiV6_PlayerGetSpecialIndex      FUN_0203a9d4
#define UiV6_WeaponQuerySpecialParam    FUN_02084798
#define UiV6_HitboxSetArcVolume         FUN_02052668
#define UiV6_SpatialMgrGet              FUN_020be450
#define UiV6_PlayerIsColDisabled        FUN_0203b3c8
#define UiV6_PlayerIsPushSkipped        FUN_0203b41c
#define UiV6_SpatialSetEntryFlags       FUN_020be58c
#define UiV6_SpatialSetCircleShape      FUN_020be5d4
#define UiV6_SpatialQueryPushback       FUN_020be610
#define UiV6_CircleShapeInit            FUN_020bf680
#define UiV6_StageTestWalkablePos       FUN_02034b8c
#define UiV6_PlayerIsRegenPaused        FUN_0203ae60
#define UiV6_PlayerRecoverHp            FUN_02070098
#define UiV6_PlayerRecoverPp            FUN_020700d4
#define UiV6_PlayerUpdateRunAnim        FUN_0203ab7c
#define UiV6_HitboxUpdateTransform      FUN_02052878
#define UiV6_FieldPlayerUpdateAction    FUN_02095120
#define UiV6_PlayerUpdateTimers         FUN_0203ac14
#define UiV6_PlayerPostFrameTick        FUN_020397d4
#define UiV6_Fx32MulVal                 FUN_020bc5cc
#define UiV6_ActorDistSqToPoint         FUN_02086cb8
#define UiV6_NpcBlackboardAddScore      FUN_0209c734
#define UiV6_NpcBlackboardSetFlag       FUN_0209c714
#define UiV6_NpcBlackboardClearFlag     FUN_0209c754
#define UiV6_ActorLookupById            FUN_020b7c38
#define UiV6_ActorIsDeadOrGone          FUN_020375f0
#define UiV6_ActorHasStatus             FUN_020b7ed0
#define UiV6_ActorQueryFlag             FUN_020b7e90
#define UiV6_NpcDataMgrGet              FUN_02099444
#define UiV6_NpcDataGetActionCount      FUN_02099de0
#define UiV6_NpcDataGetOtherParam       FUN_02099df8
#define UiV6_NpcPartyGetMemberKind      FUN_02098248
#define UiV6_NpcBlackboardChooseAction  FUN_0209c8c0
#define UiV6_NpcBehaviorSetTarget       FUN_0209794c
#define UiV6_GetLeaderActorId           FUN_0208546c
#define UiV6_IsFieldCombatActive        FUN_0203382c
#define UiV6_NpcBehaviorTryTrigger      FUN_02097200
#define UiV6_NpcBehaviorBuildAssist     FUN_02097320
#define UiV6_NpcBehaviorApplyAssist     FUN_0209785c
#define UiV6_ActorGetPosition           FUN_020866b4
#define UiV6_NpcPartyFindTargetA        FUN_02098064
#define UiV6_NpcPartyFindTargetB        FUN_0209806c
#define UiV6_NpcDataLoadPresetFields    FUN_02099cd0
#define UiV6_NpcDataLoadSearchRadius    FUN_02099d30
#define UiV6_NpcDataLoadActionCfg       FUN_02099a80
#define UiV6_NpcActorApplyActionCfg     FUN_02098cf4
#define UiV6_NpcDataLoadEngageDist      FUN_02099d44
#define UiV6_NpcActorSlotDtor           FUN_02098e00
#define UiV6_NpcBehaviorSlotDtor        FUN_02096d84
#define UiV6_NpcCooldownTableFree       FUN_02099480
#define UiV6_NpcVoiceQueuePush          FUN_0209ecc4
#define UiV6_NpcVoiceQueuePushCount     FUN_0209ed00
#define UiV6_ActorIsPlayerRole          FUN_020b7b90
#define UiV6_ActorIsBossRole            FUN_020b7ba8
#define UiV6_ActorIsMiniBossRole        FUN_020b7bbc
#define UiV6_ActorIsRangedRole          FUN_020b7bd0
#define UiV6_ActorIsSupportRole         FUN_020b7bf8
#define UiV6_NpcFollowResolveDest       FUN_02098ed0
#define UiV6_NpcMoveTowardDest          FUN_02098960
#define UiV6_NpcMoveFallback            FUN_0209885c
#define UiV6_NpcMoveTick                FUN_02098bc8
#define UiV6_RandomBoundedInt           FUN_02035b60
#define UiV6_RelResolveTable            FUN_020ba440
#define UiV6_LootDropOnRareSeed         FUN_0209a9bc
#define UiV6_LootDropInitMainTables     FUN_0209aa0c
#define UiV6_LootDropInitBonusTable     FUN_0209ad54
#define UiV6_LootDropReleaseNarc        FUN_0209b0b8

extern void FUN_020328d8(void *desc);
extern void FUN_02032838(void *desc, s32 area_id);
extern void FUN_020781e0(void *desc, void *pos, u16 yaw);
extern void FUN_02078244(void *desc);
extern void FUN_02079388(s32 event_id);
extern void FUN_020793a0(s32 active);
extern void FUN_02083244(void *out_desc, s32 row_idx);
extern void FUN_0206d0c4(void *out_desc, u32 cat, u32 key);
extern QuestStateRow *FUN_02094190(QuestStateTableDesc *desc, s32 row_idx);
extern u16 FUN_02070810(void *actor, VecFx32 *move_vec);
extern void FUN_0208d5fc(s32 *sync_ctx, s32 actor_id, VecFx32 *move_vec, s32 move_mode, u16 sync_state, u16 move_angle);
extern void FUN_0206f150(void *actor, s32 move_mode, s32 motion_param);
extern void FUN_02039230(void *actor, s32 a, s32 b, void *d, s32 e);
extern void FUN_0208dea8(void *sub);
extern void FUN_02094ab0(void *sub);
extern float FUN_02009d14(float a, float b);
extern s32 FUN_02084684(s32 actor_id, void *equip_key, void *out_info);
extern s32 FUN_0203a9d4(void *actor);
extern AttackSpecialParam *FUN_02084798(u8 sub_id, s32 special_idx);
extern void FUN_02052668(void *hitbox, s32 radius, s32 angle, s32 hits);
extern void *FUN_020be450(void);
extern s32 FUN_0203b3c8(void *actor);
extern s32 FUN_0203b41c(void *actor);
extern void FUN_020be58c(void *mgr, s32 handle, s32 layer, void *entry);
extern void FUN_020be5d4(void *mgr, s32 handle, s32 layer, void *shape);
extern s32 FUN_020be610(void *mgr, s32 handle, UiVec2Fx *out_delta);
extern void FUN_020bf680(void *shape, UiVec2Fx *center, s32 radius);
extern s32 FUN_02034b8c(VecFx32 *pos, s32 radius);
extern s32 FUN_0203ae60(void *actor);
extern s32 FUN_02070098(void *actor, s32 amount);
extern s32 FUN_020700d4(void *actor, s32 amount);
extern void FUN_0203ab7c(void *actor);
extern void FUN_020958c8(FieldPlayerActor *player);
extern void FUN_02052878(void *hitbox, VecFx32 *pos, u32 yaw);
extern void FUN_02094fac(FieldPlayerActor *player);
extern void FUN_02095120(void *actor);
extern void FUN_0203ac14(void *actor);
extern void FUN_02095af0(FieldPlayerActor *player);
extern void FUN_020397d4(void *actor);
extern void FUN_020bc5cc(void *out_val, void *lhs, void *rhs);
extern s32 FUN_02086cb8(void *pos, void *dist_sq);
extern void FUN_0209c734(void *bb, s32 actor_id, s32 key, s32 weight);
extern void FUN_0209c714(void *bb, s32 actor_id, s32 key);
extern void FUN_0209c754(void *bb, s32 actor_id, s32 key);
extern void *FUN_020b7c38(s32 actor_id);
extern s32 FUN_020375f0(void *actor);
extern s32 FUN_020b7ed0(void *actor, s32 status_id);
extern s32 FUN_020b7e90(void *actor, s32 flag_id);
extern void *FUN_02099444(void);
extern s32 FUN_02099de0(void *mgr, s32 member_idx);
extern s32 FUN_02099df8(void *mgr, s32 member_idx);
extern s32 FUN_02098248(void *party_mgr, s32 member_idx);
extern s32 FUN_0209c8c0(void *bb, s32 *out_actor, s32 self_id, s32 target_id, s32 count, s32 other, s32 kind, s32 param, u32 tactic_mask, void *state_ptr);
extern void FUN_0209794c(void *ctrl, s32 target_id);
extern s32 FUN_0208546c(void);
extern s32 FUN_0203382c(void);
extern s32 FUN_02097200(void *ctrl, void *spec);
extern void FUN_02097320(void *out_spec, void *ctrl, void *pair);
extern void FUN_0209785c(void *ctrl, void *pair);
extern s32 FUN_020866b4(s32 actor_id, void *out_pos);
extern s32 FUN_02098064(void *party_mgr, s32 member_idx, void *origin, void *radius_sq);
extern s32 FUN_0209806c(void *party_mgr, s32 member_idx, void *origin, void *radius_sq);
extern s32 FUN_02099cd0(void *data_mgr, s16 *out_fields, s32 member_idx, s32 selection);
extern void FUN_02099d30(s32 *out_val, void *data_mgr, s32 member_idx, s32 state_id);
extern s32 FUN_02099a80(void *data_mgr, s32 *out_cfg, s32 member_idx, s32 action_id);
extern s32 FUN_02098cf4(void *actor_box, s32 *cfg, s32 force);
extern void FUN_02099d44(s32 *out_val, void *data_mgr, s32 member_idx, s32 action_id);
extern void FUN_02098e00(void *actor_slot);
extern void FUN_02096d84(void *behavior_slot);
extern void FUN_02099480(void *cooldown_tbl);
extern void FUN_0209ecc4(void *voice_queue, void *event_pair);
extern void FUN_0209ed00(void *voice_queue, void *event_pair, s32 count);
extern s32 FUN_020b7b90(void *actor);
extern s32 FUN_020b7ba8(void *actor);
extern s32 FUN_020b7bbc(void *actor);
extern s32 FUN_020b7bd0(void *actor);
extern s32 FUN_020b7bf8(void *actor);
extern s32 FUN_02098ed0(void *task, void *out_dest);
extern void FUN_02098960(void *move_ctrl, void *target_info, void *dest, s32 speed);
extern void FUN_0209885c(void *move_ctrl, void *target_info, s32 speed, s32 arg);
extern void FUN_02098bc8(void *move_ctrl);
extern s32 FUN_02035b60(s32 bound);
extern void *FUN_020ba440(void *raw_data);
extern void FUN_0209a9bc(void);
extern void FUN_0209aa0c(void *mgr);
extern void FUN_0209ad54(void *mgr);
extern void FUN_0209b0b8(void *mgr);

/* ============================================================================
 * GROUP 3: Loot Drop, Stage Mechanisms, PlayRecord & Chat UI (0x0209c314..0x020a7014)
 * ============================================================================ */

/* ---- Constants: Group 3 ---- */
#define TECH_DISK_LEVEL_MASK            0xffc03fffu
#define TECH_DISK_LEVEL_SHIFT           14
#define TECH_DISK_MODE_ALT_VAL          8u
#define TECH_DISK_LEVEL_BAND_DIV        5
#define TECH_DISK_BAND_COUNT            20u

#define HUD_PARTY_CARD_COUNT            4
#define HUD_PARTY_CARD_SLOT_COUNT       4
#define HUD_PARTY_CARD_DEF_PARAM_A      19u
#define HUD_PARTY_CARD_DEF_PARAM_B      28u
#define HUD_PARTY_CARD_DEF_PARAM_C      0xffu

#define STAGE_EXPLODE_FX_GROUP          4
#define STAGE_EXPLODE_FX_ID             8
#define STAGE_SHAKE_DIST_BASE           0x8000
#define STAGE_SHAKE_STRENGTH_BASE       0x5000
#define STAGE_SHAKE_FRAMES              0x0f

#define STAGE_INTERACT_KIND_LIMIT       5
#define STAGE_INTERACT_COUNTER_MAX      30
#define STAGE_INTERACT_ACT_DEC          1
#define STAGE_INTERACT_ACT_INC          2
#define STAGE_INTERACT_ACT_ALT_DEC      3
#define STAGE_INTERACT_CAM_FLAG         1u
#define STAGE_INTERACT_CAM_SPEED        4096

#define STAGE_HANDLE_INVALID            65535u
#define STAGE_SCENE_NAME_LEN            64
#define STAGE_FADE_FX_GROUP             6
#define STAGE_FADE_FX_ID                8
#define STAGE_FADE_STEP                 128u
#define STAGE_FADE_OPAQUE_MAX           65535u

#define STAGE_BEACON_TYPE_ID            0x1a
#define STAGE_BEACON_FX_OFFSET_Y        0x3000
#define STAGE_BEACON_POS_LIFT_Y         0x1000
#define STAGE_BEACON_FX_PARAM           0x14

#define STAGE_SCENE_CAM_MODE_NONE       9
#define STAGE_TIPS_CAT_COUNT            9
#define STAGE_TIPS_MSG_BANK_A           8
#define STAGE_TIPS_MSG_BANK_B           9

#define ITEM_BAG_BASE_CAPACITY          0x28
#define ITEM_BAG_MILESTONE_COUNT        5
#define PLAY_RECORD_IGNORED_ENEMY       67
#define PLAY_RECORD_DIFF_SLOTS          3

#define STAGE_FX_GROUP_RETIRE_FLAG      1u
#define STAGE_FX_GROUP_RETIRE_FRAMES    90

#define MINIMAP_CELL_STEP               73728
#define MINIMAP_LEADER_OFFSET           49152
#define MINIMAP_MEMBER_OFFSET           36864
#define MINIMAP_ICON_LEADER             79
#define MINIMAP_ICON_MEMBER             45
#define MINIMAP_ICON_FLAG_A             40
#define MINIMAP_ICON_FLAG_B             41
#define MINIMAP_FLAG_BIT_A              1u
#define MINIMAP_FLAG_BIT_B              2u

#define STAGE_SWITCH_SFX_GROUP          4
#define STAGE_SWITCH_SFX_OPEN           4
#define STAGE_SWITCH_SFX_CLOSE          5
#define STAGE_GATE_TRIG_TYPE_ID         32

#define TOUCH_MENU_SLOT_COUNT           4
#define TOUCH_MENU_PANEL_BYTES          64u
#define TOUCH_MENU_GRID_STEP_X          120
#define TOUCH_MENU_GRID_BASE_X          32
#define TOUCH_MENU_GRID_STEP_Y          29
#define TOUCH_MENU_GRID_BASE_Y          16
#define TOUCH_MENU_MARKER_FLAGS_BYTES   24u
#define TOUCH_MENU_MARKER_HIDDEN_BIT    2u
#define TOUCH_MENU_MARKER_ENABLE_BIT    4u

#define G2_OAM_EFFECT_AFFINE            0x100
#define G2_OAM_EFFECT_AFFINE_DBL        0x300
#define G2_OAM_MODE_BITMAP              3
#define G2_OAM_X_MASK                   0x1ffu
#define G2_OAM_Y_MASK                   0xff

#define CHAT_LOG_SFX_CONFIRM            17
#define CHAT_LOG_SFX_DELETE             16
#define CHAT_LOG_BASE_SLOT_OFFSET       7
#define CHAT_LOG_ACT_SELECT             0
#define CHAT_LOG_ACT_EDIT               1
#define CHAT_LOG_ACT_DELETE             2

/* ---- Types: Group 3 ---- */
typedef struct TechDiskRangeByte {
    u8 low : 4;
    u8 high : 4;
} TechDiskRangeByte;

typedef struct LootTechDiskItem {
    u32 header;                         /* +0x00 */
    u32 packed_level;                   /* +0x04 */
} LootTechDiskItem;

typedef struct HudPartyCardSlot {
    s16 col_a[4];                       /* +0x00 */
    s16 col_b[4];                       /* +0x08 */
    s16 col_c[4];                       /* +0x10 */
    u8 active_flag;                     /* +0x18 */
    u8 _pad19[3];
} HudPartyCardSlot;

typedef struct HudPartyCardRec {
    HudPartyCardSlot *slot;             /* +0x00 */
    s32 val_a;                          /* +0x04 */
    s32 val_b;                          /* +0x08 */
    s32 val_c;                          /* +0x0c */
    s16 val_d;                          /* +0x10 */
    u8 byte_a;                          /* +0x12 */
    u8 byte_b;                          /* +0x13 */
    u8 param_a;                         /* +0x14 */
    u8 param_b;                         /* +0x15 */
    u8 param_c;                         /* +0x16 */
    u8 _pad17;
} HudPartyCardRec;

typedef struct HudPartyCardBank {
    void *handles[4];                   /* +0x00 */
    HudPartyCardRec recs[4];            /* +0x10 */
    HudPartyCardSlot slots[4];          /* +0x70 */
} HudPartyCardBank;

typedef struct StageCamShakeVtbl {
    void *_slots0[8];                   /* +0x00..+0x1f */
    void (*reset_view)(void *self, s32 param); /* +0x20 */
    void *_slots1[9];                   /* +0x24..+0x47 */
    void (*apply_shake)(void *self, s32 strength, s32 frames); /* +0x48 */
} StageCamShakeVtbl;

typedef struct StageCamObj {
    StageCamShakeVtbl *vtbl;            /* +0x00 */
} StageCamObj;

typedef struct StageSceneMgrObj {
    u8 _pad00[0x40];
    StageCamObj *cameras[9];            /* +0x40..+0x63 */
    s32 active_cam_idx;                 /* +0x64 */
} StageSceneMgrObj;

typedef struct StageBaseObj {
    void *vtable;                       /* +0x00 */
    void *desc_handle;                  /* +0x04 */
    u8 _pad08[0x14];
    VecFx32 pos;                        /* +0x1c */
    u8 _pad28[6];
    u8 action_code;                     /* +0x2e */
    u8 _pad2f;
    u32 fade_target;                    /* +0x34 */
    u32 fade_cur;                       /* +0x38 */
} StageBaseObj;

typedef struct StageFadeObj {
    u8 _pad00[0x1c];
    VecFx32 pos;                        /* +0x1c */
    u8 _pad28[0x0c];
    u32 fade_target;                    /* +0x34 */
    u32 fade_cur;                       /* +0x38 */
} StageFadeObj;

typedef struct StageInteractDesc {
    u8 _pad00[0x20];
    s8 kind;                            /* +0x20 */
} StageInteractDesc;

typedef struct StageInteractObj {
    u8 _pad00[0x2e];
    u8 action_code;                     /* +0x2e */
    u8 _pad2f[0x19];
    u8 effect_sub[4];                   /* +0x48 */
    u8 _pad4c[0xd4];
    StageInteractDesc *desc;            /* +0x120 */
    u8 _pad124[0x20];
    s32 counter_val;                    /* +0x144 */
    u8 cam_target[0x5c];                /* +0x148 */
    u32 cam_flags;                      /* +0x1a4 */
} StageInteractObj;

typedef struct StageDestroyVtbl {
    void *_slot0;                       /* +0x00 */
    void (*destroy)(void *self);        /* +0x04 */
} StageDestroyVtbl;

typedef struct StageDestroyObj {
    StageDestroyVtbl *vtbl;             /* +0x00 */
} StageDestroyObj;

typedef struct StageSceneSlotObj {
    s8 name_buf[64];                    /* +0x00 */
    StageDestroyObj *sub_obj;           /* +0x40 */
    u16 model_handle;                   /* +0x44 */
    u16 effect_handle;                  /* +0x46 */
    u16 col_handle;                     /* +0x48 */
    u16 _pad4a;
    void *extra_buf;                    /* +0x4c */
    u32 _pad50;
    s16 active_flag;                    /* +0x54 */
} StageSceneSlotObj;

typedef struct StageBeaconDesc {
    s32 object_id;                      /* +0x00 */
    u8 _pad04[0x0c];
    u16 param_val;                      /* +0x10 */
} StageBeaconDesc;

typedef struct StageBeaconObj {
    void *vtable;                       /* +0x00 */
    StageBeaconDesc *desc;              /* +0x04 */
    u8 _pad08[0x14];
    VecFx32 base_pos;                   /* +0x1c */
    u8 _pad28[8];
    s32 object_id;                      /* +0x30 */
    s32 state_val;                      /* +0x34 */
    u8 fx_ctrl[0x24];                   /* +0x38 */
    u16 fx_angle;                       /* +0x5c */
    u16 _pad5e;
    VecFx32 fx_pos;                     /* +0x60 */
} StageBeaconObj;

typedef struct StageSceneNodeObj {
    u8 _pad00[0x88];
    StageDestroyObj *child_a;           /* +0x88 */
    StageDestroyObj *child_b;           /* +0x8c */
    s32 model_ref;                      /* +0x90 */
    s32 effect_ref;                     /* +0x94 */
    u16 model_handle;                   /* +0x98 */
    u16 effect_handle;                  /* +0x9a */
    void *extra_handle;                 /* +0x9c */
    VecFx32 saved_pos;                  /* +0xa0 */
    s16 saved_yaw;                      /* +0xac */
    s16 _padAe;
    s32 saved_cam_idx;                  /* +0xb0 */
} StageSceneNodeObj;

typedef struct StageTipsDeck {
    u32 _pad00;
    void *cat_msg_table;                /* +0x04 */
    void *common_msg_table;             /* +0x08 */
    s32 category_id;                    /* +0x0c */
    u32 _pad10;
    s32 *order_array;                   /* +0x14 */
} StageTipsDeck;

typedef struct BagMilestoneEntry {
    s8 flag_id;                         /* +0x00 */
    s8 capacity_delta;                  /* +0x01 */
} BagMilestoneEntry;

typedef struct PlayRecordSub {
    u8 _pad00[0xc2];
    u8 diff_max_vals[3];                /* +0xc2 */
} PlayRecordSub;

#ifdef __cplusplus
extern void FUN_020a1444(void *tracker, s32 val);
#endif

typedef struct PlayRecordBlock {
    u8 _pad00[0x17];
    u8 milestone_bits[0xd5];            /* +0x17 */
    s32 kill_tracker;                   /* +0xec */
    u8 _padF0[0xa4];
    PlayRecordSub diff_sub;             /* +0x194 */
#ifdef __cplusplus
    inline void reset_kill_tracker() { FUN_020a1444(&this->kill_tracker, 0); }
#endif
} PlayRecordBlock;

typedef struct PlayerSaveBlock {
    u8 _pad00[0x644];
    PlayRecordBlock play_record;        /* +0x644 */
} PlayerSaveBlock;

typedef struct StageFxSlotItem {
    u8 _pad00[0x68];
    void *effect_handle;                /* +0x68 */
    u8 _pad6c[8];
} StageFxSlotItem;                      /* 0x74 = 116 bytes */

typedef struct StageEffectGroupObj {
    u8 _pad00[0x34];
    StageFxSlotItem *items;             /* +0x34 */
    s32 active_param;                   /* +0x38 */
    u32 group_flags;                    /* +0x3c */
    s16 retire_timer;                   /* +0x40 */
    s16 item_count;                     /* +0x42 */
} StageEffectGroupObj;

typedef struct MinimapMemberRec {
    u8 _pad00[0x2e];
    s8 grid_col;                        /* +0x2e */
} MinimapMemberRec;

typedef struct MinimapStatusRec {
    s32 member_id;                      /* +0x00 */
    u8 _pad04[0x0d];
    u8 status_flags;                    /* +0x11 */
} MinimapStatusRec;

typedef struct StageSwitchObj {
    u8 _pad00[0x1c];
    VecFx32 pos;                        /* +0x1c */
    u8 _pad28[0x24];
    u8 anim_ctrl[0xfc];                 /* +0x4c */
    s32 state_timer;                    /* +0x148 */
} StageSwitchObj;

typedef struct StageGateDesc {
    u8 cond_c[8];                       /* +0x00 */
    u8 cond_d[8];                       /* +0x08 */
    u8 cond_a[8];                       /* +0x10 */
    u8 cond_b[8];                       /* +0x18 */
    u8 _pad20[0x10];
    s8 gate_mode;                       /* +0x30 */
} StageGateDesc;

typedef struct StageGateTriggerObj {
    void *vtable;                       /* +0x00 */
    StageGateDesc **desc_ptr;           /* +0x04 */
    u8 _pad08[0x28];
    void *sub_vtable;                   /* +0x30 */
    u8 _pad34[0x0c];
    s16 state_a;                        /* +0x40 */
    s16 state_b;                        /* +0x42 */
    StageGateDesc *desc;                /* +0x44 */
    u8 slot_a[8];                       /* +0x48 */
    u8 slot_b[8];                       /* +0x50 */
    u8 slot_c[8];                       /* +0x58 */
    u8 slot_d[8];                       /* +0x60 */
    s32 trigger_flags;                  /* +0x68 */
} StageGateTriggerObj;

typedef struct StageGateEvalObj {
    u8 _pad00[0x48];
    StageGateDesc *desc;                /* +0x48 */
    u8 _pad4c[0xd8];
    u8 sensor_0[8];                     /* +0x124 */
    u8 sensor_1[8];                     /* +0x12c */
    u8 sensor_2[8];                     /* +0x134 */
    u8 sensor_5[8];                     /* +0x13c */
    u8 sensor_7[8];                     /* +0x144 */
    u8 _pad14c[0x28];
    u32 gate_flags;                     /* +0x174 */
} StageGateEvalObj;

typedef struct TouchMarkerDesc {
    u32 _pad00;
    s32 pos_x;                          /* +0x04 */
    s32 pos_y;                          /* +0x08 */
    s8 sprite_id;                       /* +0x0c */
    u8 marker_flags;                    /* +0x0d */
    u8 _pad0e[6];
} TouchMarkerDesc;                      /* 20 bytes */

typedef struct TouchMenuCtrlObj {
    void *vt_main;                      /* +0x00 */
    u8 _pad04[0x1c];
    void *vt_sub;                       /* +0x20 */
    u8 _pad24[0x14];
    s32 sheet_handle;                   /* +0x38 */
    s32 state_a;                        /* +0x3c */
    s16 state_b;                        /* +0x40 */
    s16 _pad42;
    s32 enabled_a;                      /* +0x44 */
    s32 enabled_b;                      /* +0x48 */
    TouchMarkerDesc *markers;           /* +0x4c */
    s32 marker_count;                   /* +0x50 */
    u16 marker_flags[12];               /* +0x54 */
    u8 _pad6c[0x60];
    s32 extra_a;                        /* +0xcc */
    s32 extra_b;                        /* +0xd0 */
    s32 selected_slot;                  /* +0xd4 */
    s32 extra_c;                        /* +0xd8 */
    s32 extra_d;                        /* +0xdc */
    s32 extra_e;                        /* +0xe0 */
    s32 focus_a;                        /* +0xe4 */
    s32 highlight_idx;                  /* +0xe8 */
    s32 extra_f;                        /* +0xec */
    s32 ready_flag;                     /* +0xf0 */
} TouchMenuCtrlObj;

typedef struct TouchMenuSingletonBox {
    u8 _pad00[0x14];
    TouchMenuCtrlObj *instance;         /* +0x14 */
} TouchMenuSingletonBox;

typedef struct G2OamAttrWords {
    u32 attr01;                         /* +0x00 */
    u16 attr2;                          /* +0x04 */
} G2OamAttrWords;

typedef struct ChatLogListCtrl {
    u8 _pad00[8];
    s32 scroll_offset;                  /* +0x08 */
    u8 _pad0c[8];
    s32 has_confirm_cb;                 /* +0x14 */
} ChatLogListCtrl;

typedef struct ChatLogPanelObj {
    u8 _pad00[0xd4];
    s32 cursor_row;                     /* +0xd4 */
    u8 _padD8[0x18];
    s32 input_lock;                     /* +0xf0 */
    s32 panel_mode;                     /* +0xf4 */
    u32 _padF8;
    ChatLogListCtrl *list_ctrl;         /* +0xfc */
    u8 _pad100[0x3c];
    s32 edit_state;                     /* +0x13c */
    u8 _pad140[8];
    s32 selected_action;                /* +0x148 */
} ChatLogPanelObj;

#ifdef __cplusplus
extern void FUN_020c3588(void *obj);
extern void FUN_020c3578(void *obj);
extern void *FUN_020a439c(void *mem, s32 offset, s32 x, s32 y);

struct TouchMenuSlotWidget {
    s32 _pad00[15];
    s32 text_stride;
    inline ~TouchMenuSlotWidget() {
        FUN_020c38f0(this, 0);
        FUN_020c3588(this);
        FUN_020c3578(this);
    }
    inline void operator delete(void *ptr) {
        FUN_020ba8ac(ptr);
    }
};

struct TouchMenuSlotGroup {
    s32 _pad00[3];
    TouchMenuSlotWidget *slots[4];
};

inline TouchMenuSlotWidget *TouchMenuSlotWidget_AllocNew(u32 bytes) {
    return static_cast<TouchMenuSlotWidget *>(FUN_020ba894(bytes));
}

inline TouchMenuSlotWidget *TouchMenuSlotWidget_InitAt(TouchMenuSlotWidget *slot, s32 offset, s32 x, s32 y) {
    return static_cast<TouchMenuSlotWidget *>(FUN_020a439c(slot, offset, x, y));
}
#endif

/* ---- Global symbol bridges: Group 3 ---- */
extern u8 DAT_0211a500;
extern u8 DAT_0211a501;
extern s8 DAT_0211a3c4[];
extern u8 DAT_0211a502;
extern TechDiskRangeByte DAT_020f4724[2][20];
extern s8 DAT_020fb4b4[];
extern StageSceneMgrObj *DAT_02108c84;
extern StageSceneMgrObj *UNK_02108c84;
extern s32 UNK_020fb624[];
extern s32 UNK_020fb604[];
extern void *DAT_020fb90c;
extern u64 UNK_0211c844[];
extern void * const UNK_020fbb68[];
extern void * const UNK_020fbb64;
extern s32 UNK_020f4bcc[];
extern BagMilestoneEntry DAT_020f4c20[];
extern s32 DAT_0211a658;
extern UiVec2Fx UNK_020f4cd0[1];
extern u8 UNK_020fbf2c[];
extern u8 UNK_020fbf54[];
extern u8 UNK_020fc018[];
extern u8 UNK_020fc034[];
extern TouchMenuSingletonBox UNK_0211a664[1];
extern s8 UNK_020fc1dc[];

#define g_LootOverrideActive            DAT_0211a500
#define g_LootOverrideRegion            DAT_0211a501
#define g_FieldDifficultyTable          DAT_0211a3c4
#define g_LootOverrideMode              DAT_0211a502
#define g_TechDiskLevelRanges           DAT_020f4724
#define g_TechDiskRegionCaps            DAT_020fb4b4
#define g_SceneCamMgrDat                DAT_02108c84
#define g_SceneMgrUnk                   UNK_02108c84
#define g_StageInteractKindMap          UNK_020fb624
#define g_StageInteractModeTags         UNK_020fb604
#define g_StageBeaconVtable             DAT_020fb90c
#define g_TipsShuffleLcg                UNK_0211c844
#define g_TipsCategoryPaths             UNK_020fbb68
#define g_TipsCommonPath                UNK_020fbb64
#define g_TipsCategoryCounts            UNK_020f4bcc
#define g_BagMilestoneTable             DAT_020f4c20
#define g_PlayRecordKillStageTag        DAT_0211a658
#define g_PartyMinimapOrigin            UNK_020f4cd0
#define g_StageGateTrigVtMain           UNK_020fbf2c
#define g_StageGateTrigVtSub            UNK_020fbf54
#define g_TouchMenuVtMain               UNK_020fc018
#define g_TouchMenuVtSub                UNK_020fc034
#define g_TouchMenuSingletonBox         UNK_0211a664
#define g_ChatLogSelectionState         UNK_020fc1dc

/* ---- Function symbol bridges & prototypes: Group 3 ---- */
#define LootDrop_RollTechDiskLevel      FUN_0209c314
#define HudPartyCardBank_Ctor           FUN_0209c438
#define StageObject_TriggerExplosionShake FUN_0209d2f4
#define StageInteractObj_TickAndCamera  FUN_0209e8a0
#define StageSceneSlot_ReleaseAll       FUN_0209f1dc
#define StageFadeObj_TickOpacity        FUN_0209f9e4
#define StageFloatBeacon_Ctor           FUN_020a03ac
#define StageSceneNode_Teardown         FUN_020a09f0
#define StageTipsDeck_LoadAndShuffle    FUN_020a0ae4
#define ItemBag_SyncCapacityFromMilestones FUN_020a0e1c
#define PlayRecord_LogEnemyKill         FUN_020a1158
#define PlayRecord_ResetTrackerRange    FUN_020a11b4
#define PlayRecord_UpdateDifficultyMax  FUN_020a1234
#define StageEffectGroup_TickAndRetire  FUN_020a17d4
#define PartyMinimap_DrawMemberOverlays FUN_020a2674
#define StageSwitchObj_ApplyStateFx     FUN_020a36e8
#define StageGateTrigger_Ctor           FUN_020a38a0
#define StageGateObj_EvalCondition      FUN_020a4088
#define TouchMenuSlotGroup_Dtor         FUN_020a44dc
#define TouchMenuSlotGroup_RebuildGrid  FUN_020a4640
#define TouchMenuCtrl_Ctor              FUN_020a49e4
#define TouchMenuCtrl_RenderMarkers     FUN_020a4f28
#define G2Oam_PackAttrWords             FUN_020a6020
#define ChatLogPanel_ExecSelectedAction FUN_020a7014

/* External callees used by Group 3 */
#define UiV6_LootRollUniform            FUN_0209beac
#define UiV6_SpawnStageFxAt             FUN_02033658
#define UiV6_GetLocalPlayerActor        FUN_02085640
#define UiV6_StageInteractMgrGet        FUN_0209f170
#define UiV6_StageInteractSetProgress   FUN_0209f404
#define UiV6_StageInteractNotifySub     FUN_02099f50
#define UiV6_StageInteractIsInRange     FUN_0209eaf4
#define UiV6_SceneCamEnterFocus         FUN_02034534
#define UiV6_SceneCamRestoreFocus       FUN_02034528
#define UiV6_StageObjBaseUpdate         FUN_0203041c
#define UiV6_StageSlotPreRelease        FUN_0209f2bc
#define UiV6_SceneUnregisterEffect      FUN_02037d20
#define UiV6_SceneDetachModel           FUN_02033fcc
#define UiV6_SceneUnregisterModel       FUN_02037b88
#define UiV6_SceneUnregisterCol         FUN_02037c5c
#define UiV6_StageFadeCalcTarget        FUN_0209fa44
#define UiV6_StageObjSetOpacity         FUN_0203067c
#define UiV6_StageObjBaseCtor           FUN_0203020c
#define UiV6_StageObjGetGuid            FUN_020302e8
#define UiV6_StageObjGetId              FUN_0203068c
#define UiV6_StageFxCtrlInit            FUN_02044904
#define UiV6_StageFxCtrlSetOffset       FUN_02044c08
#define UiV6_StageFxCtrlAttach          FUN_020449cc
#define UiV6_StageFxCtrlSetParam        FUN_02044a98
#define UiV6_SceneReleaseExtra          FUN_02033db0
#define UiV6_MsgMgrGetInstance          FUN_0208f068
#define UiV6_MsgMgrLoadBank             FUN_0208ef48
#define UiV6_AllocArrayRaw              FUN_020ba8a0
#define UiV6_GetPlayerSaveBlock         FUN_0208724c
#define UiV6_CheckMilestoneBit          FUN_020a1580
#define UiV6_BagExpandCapacity          FUN_020b04d0
#define UiV6_PlayRecordIncEnemy         FUN_020a13ec
#define UiV6_PlayRecordTagEnemy         FUN_020a13a0
#define UiV6_StageFxSlotFadeOut         FUN_020af9f8
#define UiV6_StageFxSlotUpdate          FUN_020afa4c
#define UiV6_StageFxSlotApply           FUN_020aeb34
#define UiV6_StageFxReleaseHandle       FUN_0203497c
#define UiV6_SceneQueryMemberState      FUN_02032f00
#define UiV6_DrawSpriteOverlay          FUN_020c324c
#define UiV6_StageSwitchResetAnim       FUN_02099f1c
#define UiV6_IsFieldAudioMuted          FUN_02033704
#define UiV6_StageGateSubCtor           FUN_02076f0c
#define UiV6_StageSensorInit            FUN_020306e4
#define UiV6_TouchMenuReleaseSlot       FUN_020a47bc
#define UiV6_TouchMenuClearGroup        FUN_020a45f4
#define UiV6_TouchMenuBaseDtor          FUN_020c2b68
#define UiV6_TouchMenuRefreshGrid       FUN_020a4888
#define UiV6_UiBaseCtrlCtor             FUN_020b9cb0
#define UiV6_TouchMenuSubCtor           FUN_020a4920
#define UiV6_ArchiveIsHandleReady       FUN_020c2608
#define UiV6_PlayUiSfx                  FUN_020c193c
#define UiV6_ChatLogGetEntry            FUN_020aff4c
#define UiV6_ChatLogApplySelection      FUN_020a5298
#define UiV6_ChatLogSetConfirmCb        FUN_020a7490
#define UiV6_ChatLogConfirmCallback     FUN_020a6ff0
#define UiV6_TouchMenuSubmitReq         FUN_020a5148
#define UiV6_ChatLogSetStatusText       FUN_020a73a0
#define UiV6_ChatLogDeleteEntry         FUN_020a73e8

extern s32 FUN_0209beac(s32 bound);
extern void FUN_02033658(s32 group, s32 fx_id, VecFx32 *pos);
extern FieldPlayerActor *FUN_02085640(void);
extern void *FUN_0209f170(void);
extern void FUN_0209f404(void *mgr, s32 progress);
extern void FUN_02099f50(void *sub);
extern s32 FUN_0209eaf4(void *obj);
extern void FUN_02034534(void *mgr, s32 slot, s32 speed);
extern void FUN_02034528(void *mgr, s32 slot, void *target, s32 speed);
extern void FUN_0203041c(void *obj);
extern void FUN_0209f2bc(void *slot);
extern s32 FUN_02037d20(void *mgr, u16 handle);
extern void FUN_02033fcc(void *mgr, u16 handle);
extern s32 FUN_02037b88(void *mgr, u16 handle);
extern s32 FUN_02037c5c(void *mgr, u16 handle);
extern u32 FUN_0209fa44(void *obj);
extern void FUN_0203067c(void *obj, u16 opacity);
extern void FUN_0203020c(void *obj, void *source, s32 type_id);
extern void FUN_020302e8(void *out_guid, void *obj);
extern s32 FUN_0203068c(void *obj);
extern void FUN_02044904(void *fx_ctrl, void *guid, u16 param);
extern void FUN_02044c08(void *fx_ctrl, void *offset, s32 mode);
extern void FUN_020449cc(void *fx_ctrl, s32 obj_id, void *cfg);
extern void FUN_02044a98(void *fx_ctrl, s32 param);
extern void FUN_02033db0(void *mgr, void *extra);
extern void *FUN_0208f068(void);
extern void *FUN_0208ef48(void *mgr, void *path, s32 bank_id);
extern void *FUN_020ba8a0(s32 byte_len);
extern PlayerSaveBlock *FUN_0208724c(void *session);
extern s32 FUN_020a1580(s32 flag_id, void *bits);
extern void FUN_020b04d0(void *bag_ctrl, s32 delta);
extern void FUN_020a13ec(void *tracker, s32 kind);
extern void FUN_020a13a0(void *tracker, s32 kind, s32 stage_tag);
extern void FUN_020af9f8(void *item, s32 arg);
extern void FUN_020afa4c(void *item, s32 arg, s32 param);
extern void FUN_020aeb34(void *item);
extern void FUN_0203497c(void *fx_handle);
extern s32 FUN_02032f00(void *scene_ctx, s32 member_id);
extern void FUN_020c324c(void *desc, void *sheet);
extern void FUN_02099f1c(void *anim_ctrl);
extern s32 FUN_02033704(void);
extern void FUN_02076f0c(void *sub, s32 obj_id, s32 mode);
extern void FUN_020306e4(void *sensor, void *desc_slot, s32 a, s32 b);
extern void FUN_020a47bc(void *group, s32 slot_idx);
extern void FUN_020a45f4(void *group);
extern void FUN_020c2b68(void *group);
extern void FUN_020a4888(void *group, s32 visible);
extern void FUN_020b9cb0(void *ctrl, void *parent);
extern void FUN_020a4920(void *sub);
#define UiV6_DrawSpriteToHandle(desc, handle) FUN_020c32b4((desc), (void *)(handle))
extern s32 FUN_020c2608(void *mgr, s32 handle);
extern void FUN_020c193c(s32 bank, s32 sfx_id, s32 a, s32 b, s32 pan);
extern void *FUN_020aff4c(void *list_ctrl, s32 idx);
extern void FUN_020a5298(void *panel, void *entry);
extern void FUN_020a7490(void *panel, void (*cb)(void));
extern void FUN_020a6ff0(void);
extern void FUN_020a5148(void *panel, s32 req_id);
extern void FUN_020a73a0(void *panel, s32 status);
extern void FUN_020a73e8(void *panel, s32 row);

static inline u8 PlayerSession_GetLevel(void)
{
    PlayerStatsSub *stats = &UiV6_GetPlayerSettings(UiV6_GetPlayerSession())->stats;
    return stats->level;
}

#define UiV6_PlayRecordBase(save)       ((u8 *)&(save)->play_record)
#define PLAY_RECORD_MILESTONE_OFF       23

/* ============================================================================
 * GROUP 4: PictoChat, Spawn/Actor Combat, Shop & Bag/Screen UI (0x020a75e0..0x020b0bd8)
 * ============================================================================ */

#define UIV6_INT_TO_FX32_ROUND(n) \
    ((s32)((n) > 0 ? (float)((n) << 12) + 0.5f : (float)((n) << 12) - 0.5f))

/* ---- Constants: Group 4 ---- */
#define WEAPON_GRIND_OP_ADD3            0
#define WEAPON_GRIND_OP_ADD5            1
#define WEAPON_GRIND_OP_CLEAR           2
#define WEAPON_GRIND_OP_SUB10           3
#define WEAPON_GRIND_KEEP_MASK          0x01ffffffu
#define WEAPON_GRIND_SHIFT              25
#define WEAPON_GRIND_SUB_STEP           10

#define PLAYER_LOW_HP_PERCENT           33

#define BOSS_TENTACLE_SEG_COUNT         7
#define BOSS_TENTACLE_SEG_PARAM         7

#define FIELD_ENEMY_SYNC_INTERVAL       30u
#define ACTION_PALETTE_KIND_LIMIT       44
#define ACTION_PALETTE_SLOT0_KEY        1
#define ACTION_PALETTE_SLOT1_KEY        2
#define ACTION_PALETTE_SLOT2_KEY        2048
#define ACTION_PALETTE_COOLDOWN_VAL     2
#define ACTION_PALETTE_DEFAULT_STATE    6
#define ACTION_PALETTE_FAIL_SFX_ID      5

#define DPAD_DIR_UP                     1
#define DPAD_DIR_UP_RIGHT               2
#define DPAD_DIR_RIGHT                  3
#define DPAD_DIR_DOWN_RIGHT             4
#define DPAD_DIR_DOWN                   5
#define DPAD_DIR_DOWN_LEFT              6
#define DPAD_DIR_LEFT                   7
#define DPAD_DIR_UP_LEFT                8

#define INTERACT_PROMPT_FLAG_DONE       2u
#define INTERACT_EVENT_CMD_8            8

#define UI_DIALOG_SUB_COUNT             4
#define STAGE_AMBIENT_PHASE_MOD         30
#define STAGE_AMBIENT_FULL_TURN         65536
#define FLOCK_BOID_INIT_RADIUS          2048
#define FLOCK_BOID_RAND_HALF            2048
#define FLOCK_BOID_POS_SCALE            8192
#define FLOCK_BOID_MAX_DIST             0xffff000
#define FLOCK_STEER_DIST_REF            0x800
#define FLOCK_STEER_MIN_FORCE           0xcd
#define FLOCK_STEER_MAX_FORCE           0x19a
#define FLOCK_COHESION_FORCE            0xcd
#define FLOCK_FX32_ONE                  0x1000

#define SAVED_STATE_ENTRY_BYTES         772
#define ITEM_BAG_EXPANDED_MAX_STACK     999
#define ITEM_BAG_UNIT_KIND              2
#define ITEM_BAG_UNIT_KEY_LIMIT         4u
#define ITEM_BAG_UNIT_BIT_SHIFT         3

#define STAGE_PROJ_SLOT_LIMIT           4
#define STAGE_PROJ_ALLOC_BYTES          284
#define STAGE_PROJ_QUARTER_TURN         16384
#define STAGE_PROJ_HALF_TURN            32768
#define STAGE_PROJ_MODE3_SPEED          2816
#define STAGE_PROJ_MODE3_PARAM          512
#define STAGE_PROJ_MAX_PROBE_STEPS      75u
#define STAGE_PROJ_PROBE_RADIUS         0x100

/* ---- Types: Group 4 ---- */
typedef void (*PictoPixelFn)(void *canvas, s32 x, s32 y);

typedef struct PictoCanvasObj {
    u8 _pad00[0x1808];
    PictoPixelFn pixel_cb;              /* +0x1808 */
} PictoCanvasObj;

typedef union WeaponGrindWord {
    s32 as_s32;
    u32 as_u32;
} WeaponGrindWord;

typedef struct WeaponGrindItem {
    ItemCodeKey key;                    /* +0x00 */
    WeaponGrindWord grind;              /* +0x04 */
} WeaponGrindItem;

typedef struct PlayerStatsBytes {
    u8 data[8];
} PlayerStatsBytes;

typedef struct PlayerStatsTail {
    s32 pre[3];                         /* +0x00..+0x0b */
    u16 max_hp;                         /* +0x0c (offset 56 inside PlayerStatsSnap) */
    u16 max_pp;                         /* +0x0e */
    s32 post[10];                       /* +0x10..+0x37 */
} PlayerStatsTail;                      /* 56 bytes */

typedef struct PlayerStatsSnap {
    s32 vec_a[4];                       /* +0x00 */
    s32 vec_b[4];                       /* +0x10 */
    s8 tags[4];                         /* +0x20 */
    PlayerStatsBytes extra_bytes;       /* +0x24 */
    PlayerStatsTail tail;               /* +0x2c */
} PlayerStatsSnap;

typedef struct PlayerHealthSnap {
    u16 cur_hp;                         /* +0x00 */
    s16 vals[3];                        /* +0x02 */
} PlayerHealthSnap;

typedef struct FieldPlayerHpView {
    u8 _pad00[36];
    PlayerStatsSnap stats;              /* +0x24 */
    u8 _pad88[0x14];
    VecFx32 pos;                        /* +0x9c (156) */
    u8 _padA8[0xa6];
    PlayerHealthSnap health;            /* +0x14e (334) */
} FieldPlayerHpView;

typedef struct ActorHitParamOut {
    s32 active_kind;                    /* +0x00 */
    u8 _pad04[0xac];
    u32 flags;                          /* +0xb0 (176) */
} ActorHitParamOut;

typedef struct BossTentacleHandle {
    s32 _pad00;
    s32 sub_flag;                       /* +0x04 */
} BossTentacleHandle;

typedef struct BossTentacleEntry {
    u8 data[0x54];                      /* +0x00 */
    s32 seg_param;                      /* +0x54 */
    u8 _pad58[0x0c];
} BossTentacleEntry;

typedef struct BossTentacleOwner {
    u8 _pad00[0x7f8];
    BossTentacleHandle *handles[7];     /* +0x7f8 */
    BossTentacleEntry entries[7];       /* +0x814 */
    u8 flags[7];                        /* +0xaa4 */
} BossTentacleOwner;

typedef struct FieldEnemyColObj {
    u8 _pad00[0x9c];
    VecFx32 pos;                        /* +0x9c (156) */
    u8 _padA8[0x0c];
    s32 col_x;                          /* +0xb4 (180) */
    s32 _padB8;
    s32 col_z;                          /* +0xbc (188) */
    u16 yaw;                            /* +0xc0 (192) */
    u16 move_angle;                     /* +0xc2 */
    u8 _padC4[0x34];
    u32 action_flags;                   /* +0xf8 (248) */
    s32 actor_id;                       /* +0xfc (252) */
    u8 _pad100[0x140];
    s32 action_state;                   /* +0x240 (576) */
    u8 _pad244[8];
    u8 sync_sub[4];                     /* +0x24c (588) */
    u32 interact_flags;                 /* +0x250 (592) */
    s16 palette_state;                  /* +0x254 (596) */
    u16 _pad256;
    u8 _pad258[0x0c];
    s32 interact_timer;                 /* +0x264 (612) */
    u32 push_sync_ticks;                /* +0x268 (616) */
    u8 _pad26c[0x14];
    s32 slot_cd_0;                      /* +0x280 (640) */
    s32 slot_cd_1;                      /* +0x284 (644) */
    s32 slot_cd_2;                      /* +0x288 (648) */
    u32 _pad28c;
    s16 slot_key_mask;                  /* +0x290 (656) */
    u16 _pad292;
    u8 _pad294[0x8b4];
    UiVec2Fx circle_center;             /* +0xb48 (2888) */
    s32 circle_rad;                     /* +0xb50 (2896) */
    u8 col_shape[0x24];                 /* +0xb54 (2900) */
    u8 col_entry[4];                    /* +0xb78 (2936) */
    u32 col_flags;                      /* +0xb7c (2940) */
    u32 _padB80;
    u8 col_collider[0x28];              /* +0xb84 (2948) */
    s32 col_handle;                     /* +0xbac (2988) */
    u8 _padBb0[0x1e0];
    s32 col_disable_timer;              /* +0xd90 (3472) */
    u8 _padD94[0x89];
    s8 dpad_dir;                        /* +0xe1d */
} FieldEnemyColObj;

typedef struct StageAmbientObj {
    u8 _pad00[0x30];
    void *cb_owner;                     /* +0x30 (48) */
    u8 _pad34[0x18];
    s32 phase_div;                      /* +0x4c (76) */
    VecFx32 pos;                        /* +0x50 (80) */
    u8 _pad5c[0x0e];
    u16 yaw;                            /* +0x6a (106) */
    u8 _pad6c[0x28];
    s32 phase_accum;                    /* +0x94 (148) */
    u8 _pad98[0x18];
    s32 active_thresh;                  /* +0xb0 (176) */
    u32 _padB4;
    s32 active_timer;                   /* +0xb8 (184) */
    u8 _padBc[0x48];
    s32 cb_attached;                    /* +0x104 (260) */
    u32 _pad108;
    s32 target_height;                  /* +0x10c (268) */
} StageAmbientObj;

typedef struct FlockBoidObj {
    void *vtable;                       /* +0x00 */
    s32 boid_id;                        /* +0x04 */
    s32 radius;                         /* +0x08 */
    VecFx32 pos;                        /* +0x0c */
    VecFx32 vel;                        /* +0x18 */
    VecFx32 accel;                      /* +0x24 */
    s16 state_val;                      /* +0x30 */
    u16 _pad32;
    s32 speed;                          /* +0x34 */
    s32 neighbor_count;                 /* +0x38 (idx 14) */
    s32 steer_a;                        /* +0x3c */
    struct FlockBoidObj *leader;        /* +0x40 */
    s32 leader_dist;                    /* +0x44 */
    VecFx32 target_pos;                 /* +0x48 */
    VecFx32 home_pos;                   /* +0x54 */
    s32 timer_a;                        /* +0x60 */
    s32 timer_b;                        /* +0x64 */
} FlockBoidObj;

typedef struct SavedStateEntry {
    u8 data[772];
} SavedStateEntry;

typedef struct SavedStatePool {
    void *vtable;                       /* +0x00 */
    s32 capacity;                       /* +0x04 */
    s32 active_count;                   /* +0x08 */
    SavedStateEntry *entries;           /* +0x0c */
    s32 owns_entries;                   /* +0x10 */
    s32 cursor;                         /* +0x14 */
} SavedStatePool;

typedef struct ItemBagSlot {
    ItemCodeKey key;                    /* +0x00 */
    u8 payload[12];                     /* +0x04 */
} ItemBagSlot;                          /* 16 bytes */

typedef struct ItemBagCtrlObj {
    u32 _pad00;
    ItemBagSlot *slots;                 /* +0x04 */
    s16 capacity;                       /* +0x08 */
    u16 _pad0a;
} ItemBagCtrlObj;

typedef struct ItemEquipBagObj {
    u32 _pad00;
    ItemBagSlot *slots;                 /* +0x04 */
    u32 *slot_flags;                    /* +0x08 */
    s16 capacity;                       /* +0x0c */
} ItemEquipBagObj;

typedef struct StageProjFxObj {
    u8 _pad00[0x2c];
    s32 owner_id;                       /* +0x2c (44) */
    u8 effect_slot;                     /* +0x30 (48) */
    u8 _pad31[3];
    VecFx32 origin;                     /* +0x34 (52) */
    u8 _pad40[0x18];
    u16 heading_yaw;                    /* +0x58 (88) */
    s16 mode3_param;                    /* +0x5a (90) */
    s16 active_state;                   /* +0x5c (92) */
    u16 _pad5e;
    s32 step_speed;                     /* +0x60 (96) */
    u8 _pad64[0x10];
    u16 sfx_frame;                      /* +0x74 (116) */
    u16 _pad76;
    u16 probe_step;                     /* +0x78 (120) */
    u16 max_valid_step;                 /* +0x7a (122) */
    void *child_fx[3];                  /* +0x7c (124) */
    UiVec2Fx circle_center;             /* +0x88 (136) */
    s32 circle_rad;                     /* +0x90 (144) */
    u32 _pad94;
    u8 col_shape[0x58];                 /* +0x98 (152) */
    s32 col_handle;                     /* +0xf0 (240) */
    u8 _padF4[0x24];
    s32 cleaned_up;                     /* +0x118 (280) */
} StageProjFxObj;

#ifdef __cplusplus
extern void FUN_020aecb8(void *sub);
extern void FUN_020c2624(void *mgr, s32 *slot);
extern void FUN_020af55c(void *panel);

#define UiV6_TextObjReset               FUN_020c3588
#define UiV6_TextObjDtor                FUN_020c3578
#define UiV6_ArchiveReleaseSlot         FUN_020c2624
#define UiV6_DialogPanelClear           FUN_020af55c

struct UiDialogSubItem {
    inline ~UiDialogSubItem() { FUN_020aecb8(this); }
    inline void operator delete(void *ptr) { FUN_020ba8ac(ptr); }
};

struct UiDialogPanel {
    void *vtbl;                         /* +0x00 */
    s32 _pad04[4];                      /* +0x04 */
    u8 base_ctx[4];                     /* +0x14 */
    u8 text_obj[0x40];                  /* +0x18 */
    s32 archive_slot;                   /* +0x58 */
    s32 _pad5c[3];                      /* +0x5c */
    UiDialogSubItem *sub_items[4];      /* +0x68 */
};
#endif

/* ---- Global symbol bridges: Group 4 ---- */
extern FieldPlayerHpView *UNK_02108d04;
extern const s32 UNK_020f5374[];
extern const s32 UNK_020f52c4[];
extern const s32 UNK_020f5424[];
extern const s32 UNK_020f5214[];
extern void *UNK_02108c68;
extern u8 DAT_020fc4e0[];
extern u8 UNK_020fc598[];
extern VecFx32 UNK_020fc958;
extern FlockBoidObj *DAT_0211a9a8[];
extern u8 DAT_020fc5d8[];
extern s16 DAT_020ed83c[];

#define g_ActiveFieldPlayerUnk          UNK_02108d04
#define g_ActionPaletteModeGate         UNK_020f5374
#define g_ActionPaletteHasCooldown      UNK_020f52c4
#define g_ActionPaletteHasFailSfx       UNK_020f5424
#define g_ActionPalettePassResult       UNK_020f5214
#define g_FieldInteractEventCtx         UNK_02108c68
#define g_UiDialogPanelVtbl             DAT_020fc4e0
#define g_FlockBoidVtable               UNK_020fc598
#define g_ZeroVecFx32Unk                UNK_020fc958
#define g_FlockNeighborList             DAT_0211a9a8
#define g_SavedStatePoolVtbl            DAT_020fc5d8
#define g_SinCosFx16Table               DAT_020ed83c

/* ---- Function symbol bridges & prototypes: Group 4 ---- */
#define PictoCanvas_DrawLine            FUN_020a75e0
#define WeaponItem_ApplyGrindOp         FUN_020a8e8c
#define FieldPlayer_IsHpBelowThird      FUN_020a93a8
#define ActorHitInfo_DispatchByMode     FUN_020a9cf4
#define BossTentacle_InitSegments       FUN_020ab6a4
#define FieldEnemy_UpdateColTimer       FUN_020abd74
#define FieldEnemy_ApplyColPushback     FUN_020abf78
#define ActionPalette_ExecPrimarySlot   FUN_020ac93c
#define ActionPalette_ExecAltSlot       FUN_020aca34
#define ActionPalette_ExecContextSlot   FUN_020acb2c
#define FieldActor_ApplyDpadMoveAngle   FUN_020acd18
#define FieldPlayer_ResolveInteractOrAction FUN_020ada74
#define UiDialogPanel_DtorA             FUN_020af030
#define UiDialogPanel_Delete            FUN_020af0a4
#define UiDialogPanel_DtorB             FUN_020af120
#define StageAmbientObj_TickOrbit       FUN_020af804
#define FlockBoid_Ctor                  FUN_020af8e0
#define FlockBoid_SteerSeparation       FUN_020afbdc
#define FlockBoid_SteerCohesion         FUN_020afca0
#define SavedStatePool_Ctor             FUN_020afec0
#define ItemBag_FindStackOrEmptySlot    FUN_020b02d8
#define ItemBag_ClearUnitEquipBit       FUN_020b0714
#define StageProjFx_SpawnConfigured     FUN_020b0990
#define StageProjFx_ProbeWalkableReach  FUN_020b0bd8

/* External callees used by Group 4 */
#define UiV6_ItemIsWeaponCategory       FUN_0203a820
#define UiV6_WeaponAddGrind             FUN_020a8f40
#define UiV6_CopyVec4Words              FUN_020c4450
#define UiV6_ActorHitFillStandard       FUN_020a9da0
#define UiV6_ActorHitFillTech           FUN_020aa594
#define UiV6_ActorHitFillSpecial        FUN_020aa83c
#define UiV6_ActorHitFillMode38         FUN_020aa9e4
#define UiV6_ActorHitFillBaseStats      FUN_020aa4e4
#define UiV6_ActorHitFillHalfPower      FUN_020aa520
#define UiV6_ActorHitFillMode39         FUN_020aa558
#define UiV6_ActorTransformSetOffset    FUN_020ab740
#define UiV6_BossSegAttachHandle        FUN_02046ca4
#define UiV6_BossSegActivate            FUN_02048578
#define UiV6_EnemyColSyncBounds         FUN_02047798
#define UiV6_EnemySendPosSync           FUN_0208de5c
#define UiV6_ActionPaletteMgrGet        FUN_02077930
#define UiV6_ActionPaletteGetSlotKind   FUN_02077cb0
#define UiV6_ActionPaletteRunPrimary    FUN_0208f09c
#define UiV6_ActionPaletteRunAlt        FUN_0208f1c0
#define UiV6_ActionPaletteRunContext    FUN_0208f2b4
#define UiV6_ActorCalcMoveAngle         FUN_0203d448
#define UiV6_FieldActorStepMove         FUN_02094594
#define UiV6_ActionPaletteGetState      FUN_02077d50
#define UiV6_FieldPromptMgrGet          FUN_0204f3b8
#define UiV6_FieldPromptIsPending       FUN_0204f464
#define UiV6_FieldPromptConfirm         FUN_0204f4d4
#define UiV6_FieldHasPendingEvent       FUN_020b491c
#define UiV6_FieldEventDispatch         FUN_02033400
#define UiV6_FieldTryContextAction      FUN_0208f2f8
#define UiV6_StageAmbientStepBase       FUN_02047440
#define UiV6_StageAmbientIsReady        FUN_0204771c
#define UiV6_StageAmbientCanOrbit       FUN_0204770c
#define UiV6_StageCbSetFn               FUN_0206e728
#define UiV6_StageCbSetCtx              FUN_0206e738
#define UiV6_StageAmbientCallback       FUN_020af8c0
#define UiV6_StageAmbientCommitPose     FUN_0204bf88
#define UiV6_FlockRandFx                FUN_02071188
#define UiV6_Vec3Sub                    FUN_02036348
#define UiV6_Vec3NormalizeInPlace       FUN_02036368
#define UiV6_Vec3ScaleInPlace           FUN_02083a70
#define UiV6_Vec3Accumulate             FUN_02036848
#define UiV6_SavedStateEntryCtor        FUN_020963b0
#define UiV6_SavedStateEntryReset       FUN_02080d10
#define UiV6_ItemKeyIsEmpty             FUN_020b0244
#define UiV6_ItemIsStackable            FUN_02084900
#define UiV6_ItemGetQuantity            FUN_020849d4
#define UiV6_ItemGetMaxStack            FUN_02084944
#define UiV6_ItemKeysEqual              FUN_020458f8
#define UiV6_ItemSlotCanAddQty          FUN_02084a60
#define UiV6_ItemEquipCheckBit          FUN_020b0760
#define UiV6_ProjAllocObj               FUN_020ba918
#define UiV6_ProjCtor                   FUN_020b100c
#define UiV6_ProjSetPos                 FUN_020b0a64
#define UiV6_ProjSetYaw                 FUN_020b0a88
#define UiV6_ProjCalcDefaultYaw         FUN_020b0f70

extern s32 FUN_0203a820(ItemCodeKey *key, s32 category);
extern void FUN_020a8f40(WeaponGrindItem *item, s32 delta);
extern void FUN_020c4450(void *dst, void *src);
extern void FUN_020a9da0(void *actor, void *out, s32 mode);
extern void FUN_020aa594(void *actor, void *out, s32 mode);
extern void FUN_020aa83c(void *actor, void *out, s32 mode);
extern void FUN_020aa9e4(void *actor, void *out);
extern void FUN_020aa4e4(void *actor, void *out);
extern void FUN_020aa520(void *actor, void *out);
extern void FUN_020aa558(void *actor, void *out);
extern void FUN_020ab740(void *entry, void *pos);
extern BossTentacleHandle *FUN_02046ca4(void *entry, s32 a, s32 b);
#ifdef __cplusplus
extern void FUN_02048578(void *handle);
#else
extern void FUN_02048578();
#endif
extern void FUN_02047798(void *collider, void *shape);
extern void FUN_0208de5c(void *sync_sub, s32 actor_id, VecFx32 *pos, u16 yaw);
extern void *FUN_02077930(void);
extern s32 FUN_02077cb0(void *mgr, s32 slot);
extern s32 FUN_0208f09c(void *actor, s32 slot);
extern s32 FUN_0208f1c0(void *actor, s32 slot);
extern s32 FUN_0208f2b4(void *actor, s32 slot);
extern u16 FUN_0203d448(void *actor, s32 mask_a, s32 mask_b);
extern void FUN_02094594(void *actor);
extern s32 FUN_02077d50(void *mgr);
extern void *FUN_0204f3b8(void);
extern s32 FUN_0204f464(void *prompt_mgr);
extern void FUN_0204f4d4(void *prompt_mgr);
extern s32 FUN_020b491c(void);
extern void FUN_02033400(void *ctx, s32 cmd);
extern s32 FUN_0208f2f8(void *actor);
extern s32 FUN_020acb2c(FieldEnemyColObj *actor, s32 slot, s32 mode);
extern s32 FUN_02047440(void *obj);
extern s32 FUN_0204771c(void *obj);
extern s32 FUN_0204770c(void *obj);
extern void FUN_0206e728(void *cb_owner, void (*fn)(void *));
extern void FUN_0206e738(void *cb_owner, void *ctx);
extern void FUN_020af8c0(void *ctx);
extern void FUN_0204bf88(void *obj);
extern s32 FUN_02071188(void);
extern void FUN_02036348(VecFx32 *out, VecFx32 *lhs, VecFx32 *rhs);
extern void FUN_02036368(VecFx32 *vec);
extern void FUN_02083a70(VecFx32 *vec, s32 scale);
extern void FUN_02036848(VecFx32 *acc, VecFx32 *addend);
extern void FUN_020963b0(void *entry);
extern void FUN_02080d10(void *entry);
extern s32 FUN_020b0244(ItemCodeKey *key);
extern s32 FUN_02084900(ItemCodeKey *key);
extern s32 FUN_020849d4(void *item);
extern s32 FUN_02084944(ItemCodeKey *key);
extern s32 FUN_020458f8(ItemCodeKey *a, ItemCodeKey *b);
extern s32 FUN_02084a60(void *slot, s32 qty, s32 max_cap);
extern s32 FUN_020b0760(u32 *flags_ptr, u32 key);
extern StageProjFxObj *FUN_020ba918(s32 byte_len);
extern StageProjFxObj *FUN_020b100c(StageProjFxObj *obj, void *parent, s32 slot, s32 mode, s32 val);
extern void FUN_020b0a64(StageProjFxObj *obj, s32 x, s32 y, s32 z);
extern void FUN_020b0a88(StageProjFxObj *obj, s32 yaw);
extern s32 FUN_020b0f70(StageProjFxObj *obj);

/* ============================================================================
 * GROUP 5: Bag/Sub-BG/TouchPad, Map Gen, Sprites & Zone Stage (0x020b0d90..0x020b4708)
 * ============================================================================ */

#define UIV6_ROOM_LINK_KEY(rec, dir)    (((dir) >= 0 && (dir) < 4) ? (rec)->link_keys[(dir)] : -1)
#define UIV6_ROOM_LINK_FLAG(rec, dir)   (((dir) >= 0 && (dir) < 4) ? !!((rec)->link_flags[(dir)] & 7u) : 0)

/* ---- Constants: Group 5 ---- */
#define STAGE_PROJ_HIT_ACTION_A         35
#define STAGE_PROJ_HIT_ACTION_B         36
#define STAGE_PROJ_FALLBACK_FX_Y        4096
#define STAGE_PROJ_FALLBACK_FX_PARAM    16
#define STAGE_PROJ_FALLBACK_FX_ID       36
#define STAGE_PROJ_REF_AXIS_Z           4096
#define STAGE_PROJ_FULL_CIRCLE          65536
#define STAGE_PROJ_SFX_BANK_A           58
#define STAGE_PROJ_SFX_BANK_B           59
#define STAGE_PROJ_SFX_BANK_C           60
#define STAGE_PROJ_SFX_FRAME_1A         12u
#define STAGE_PROJ_SFX_FRAME_1B         16u
#define STAGE_PROJ_SFX_FRAME_2          20u
#define STAGE_PROJ_SFX_FRAME_3          18u
#define STAGE_PROJ_CHILD_FX_COUNT       3
#define STAGE_PROJ_CAM_RESET_DIST       20480

#define SUBMAP_HUD_ICON_X               0x70000
#define SUBMAP_HUD_ICON_Y               0x133000
#define SUBMAP_HUD_CURSOR_X             0x11000
#define SUBMAP_HUD_CURSOR_BASE_Y        0x136000
#define SUBMAP_HUD_CURSOR_SPRITE_ID     3

#define MAPGEN_WALKER_SLOT_LIMIT        20
#define MAPGEN_ROOM_FLAG_VISITED        64u
#define MAPGEN_ROOM_FLAG_SPECIAL        4u
#define MAPGEN_ROOM_FLAG_LOCKED         8u
#define MAPGEN_ROOM_FLAG_BRANCH_ALT     32u
#define MAPGEN_SUB_A_BYTES              0x50u
#define MAPGEN_SUB_B_BYTES              0x58u
#define MAPGEN_BRANCH_ROLL_MAX          100u
#define MAPGEN_KIND_COUNT               8
#define MAPGEN_WEIGHT_ARRAY_BYTES       32u
#define MAPGEN_WEIGHT_TIER_COUNT        5
#define MAPGEN_WEIGHT_ROLL_MAX          10000
#define MAPGEN_LINK_DIR_COUNT           4
#define MAPGEN_GATE_LINK_MASK           7
#define MAPGEN_GATE_LINK_FLAG           4u
#define MAPGEN_REC_SKIP_KIND_A          5
#define MAPGEN_REC_SKIP_KIND_B          6

#define STAGE_BARRIER_TYPE_ID           37
#define STAGE_BARRIER_SFX_ID            8

#define SUBDISP_ICON_X                  4096
#define SUBDISP_ICON_Y                  0x16f000
#define SUBDISP_SPIN_X                  0xeb000
#define SUBDISP_SPIN_Y                  0x16a000
#define SUBDISP_SPIN_FRAME_DIV          6
#define SUBDISP_SPIN_BASE_ID            11
#define SUBDISP_SPIN_FRAME_MAX          30
#define SUBDISP_SPIN_OVERLAY_ID         10

#define STAGE_DEBRIS_CTRL_BYTES         12u
#define STAGE_DEBRIS_INIT_SPEED         8192
#define STAGE_DEBRIS_RAND_MASK          4095
#define STAGE_DEBRIS_RAND_HALF          2048
#define STAGE_DEBRIS_Y_SCALE            8192
#define STAGE_DEBRIS_SPEED_SCALE        3277
#define STAGE_DEBRIS_SPEED_BASE         6144
#define STAGE_DEBRIS_PHASE_STEP_RANGE   64
#define STAGE_DEBRIS_PHASE_STEP_BASE    160
#define STAGE_DEBRIS_PHASE_INIT_RANGE   65535
#define STAGE_DEBRIS_LAUNCH_SCALE       10240
#define STAGE_DEBRIS_LAUNCH_BASE        16384
#define STAGE_DEBRIS_LAUNCH_FORCE_BASE  24576
#define STAGE_DEBRIS_POS_SCALE          38912
#define STAGE_DEBRIS_Y_BASE             4096
#define STAGE_DEBRIS_DAMP_SCALE         4915
#define STAGE_DEBRIS_PHASE_LIMIT        32768u
#define STAGE_DEBRIS_LERP_FACTOR        82

#define PICKUP_PROX_AXIS_MAX            6144
#define PICKUP_PROX_DIST_SQ_MAX         576u
#define BEACON_IND_AXIS_MAX             2048
#define BEACON_IND_DIST_SQ_MAX          64u
#define BEACON_IND_PROMPT_IDLE          255u

/* ---- Types: Group 5 ---- */
typedef struct SpatialHitEntry {
    u8 _pad00[0x0c];
    u8 pos_shape[0x24];                 /* +0x0c (12) */
    s32 hit_value;                      /* +0x30 (48) */
    u32 entry_flags;                    /* +0x34 (52) */
    u8 _pad38[8];
    s32 target_id;                      /* +0x40 (64) */
} SpatialHitEntry;

typedef struct SpatialHitNode {
    u32 _pad00;
    struct SpatialHitNode *next;        /* +0x04 */
    SpatialHitEntry entry;              /* +0x08 */
} SpatialHitNode;

typedef struct StageFxSpawnDesc {
    u16 model_id;                       /* +0x00 */
    u16 _pad02;
    s32 _pad04[7];                      /* +0x04..+0x1f */
    VecFx32 pos;                        /* +0x20 (word 8) */
    s32 _pad2c[6];                      /* +0x2c..+0x43 */
    s32 flag_17;                        /* +0x44 (word 17) */
    s32 param_18;                       /* +0x48 (word 18) */
    s32 param_19;                       /* +0x4c (word 19) */
    s32 _pad50;                         /* +0x50 (word 20) */
    s32 fx_id;                          /* +0x54 (word 21) */
    s32 owner_id;                       /* +0x58 (word 22) */
    s32 _pad5c[2];                      /* +0x5c..+0x63 (words 23..24) */
} StageFxSpawnDesc;                     /* 100 bytes = 25 ints */

typedef struct SubMapHudCtrl {
    s32 _pad00;
    s32 cursor_row;                     /* +0x04 */
    s32 _pad08[2];
    s32 display_mode;                   /* +0x10 */
    s32 _pad14;
    s32 sprite_layer;                   /* +0x18 */
} SubMapHudCtrl;

typedef struct MapGenRoomNode {
    u8 room_flags;                      /* +0x00 */
    u8 _pad01[7];
    s32 selected_dir;                   /* +0x08 */
} MapGenRoomNode;

typedef struct MapGenWalker {
    s32 slot_rooms[20];                 /* +0x00..+0x4f */
    s32 active_slots;                   /* +0x50 */
    s32 remaining_rooms;                /* +0x54 */
} MapGenWalker;

typedef struct MapGenSettings {
    s8 _pad00[5];
    s8 branch_ratio;                    /* +0x05 */
    s8 alt_branch_chance;               /* +0x06 */
    s8 std_branch_chance;               /* +0x07 */
    s8 gate_chance;                     /* +0x08 */
    s8 _pad09[5];
    s8 kind_tiers[8];                   /* +0x0e (14) */
    u16 tier_weights[5];                /* +0x16 (22) */
} MapGenSettings;

typedef struct MapGenSource {
    u8 _pad00[0x50];
    u32 room_count;                     /* +0x50 */
} MapGenSource;

typedef struct MapGenCtrl {
    void *sub_a;                        /* +0x00 */
    void *sub_b;                        /* +0x04 */
    s32 branch_budget;                  /* +0x08 */
    s32 branch_used;                    /* +0x0c */
    MapGenSettings *settings;           /* +0x10 */
} MapGenCtrl;

typedef struct MapGenItemNode {
    u8 flags;                           /* +0x00 */
    u8 _pad01[3];
    u8 link_count;                      /* +0x04 */
} MapGenItemNode;

typedef struct MapGenKindMasks {
    u16 masks[8];
} MapGenKindMasks;

typedef struct MapGenRoomRecord {
    u8 _pad00[8];
    s32 room_kind;                      /* +0x08 */
    u8 _pad0c[0x0c];
    s8 link_keys[4];                    /* +0x18 (24) */
    u8 link_flags[4];                   /* +0x1c (28) */
    u8 _pad20[8];
    s32 selected_dir;                   /* +0x28 (40) */
    u8 _pad2c[8];
} MapGenRoomRecord;                     /* 52 bytes */

typedef struct StageBarrierDesc {
    s8 _pad00[2];
    s8 category_id;                     /* +0x02 */
    u8 _pad03[0x0d];
    u16 col_param;                      /* +0x10 */
} StageBarrierDesc;

typedef struct StageBarrierObj {
    void *vtable;                       /* +0x00 */
    StageBarrierDesc **desc_ptr;        /* +0x04 */
    u8 _pad08[0x28];
    void *sub_vtable;                   /* +0x30 (48) */
    StageBarrierDesc *desc;             /* +0x34 (52) */
    s32 col_handle;                     /* +0x38 (56) */
} StageBarrierObj;

typedef struct StageBarrierSource {
    StageBarrierDesc *desc_direct;      /* +0x00 */
} StageBarrierSource;

typedef struct StageBarrierAltObj {
    void *vtable;                       /* +0x00 */
    StageBarrierDesc *desc;             /* +0x04 */
    u8 _pad08[0x30];
    s32 col_handle;                     /* +0x38 (56) */
} StageBarrierAltObj;

typedef struct StageBarrierMesh {
    u8 _pad00[0x0c];
    u8 mesh_data[4];                    /* +0x0c */
} StageBarrierMesh;

typedef struct StageDebrisSubCtrl {
    s32 _pad00[2];
    s32 active_flag;                    /* +0x08 */
} StageDebrisSubCtrl;

typedef struct StageDebrisObj {
    void *vtable;                       /* +0x00 */
    StageDebrisSubCtrl *sub_ctrl;       /* +0x04 */
    u8 guid_block[4];                   /* +0x08 */
    s32 obj_id;                         /* +0x0c */
    u8 _pad10[0x0c];
    VecFx32 pos;                        /* +0x1c (28) */
    VecFx32 anchor_pos;                 /* +0x28 (40) */
    VecFx32 vel;                        /* +0x34 (52) */
    s32 move_speed;                     /* +0x40 (64) */
    s32 phase_accum;                    /* +0x44 (68) */
    s32 phase_step;                     /* +0x48 (72) */
    s32 extra_val;                      /* +0x4c (76) */
    s16 rot_a;                          /* +0x50 (80) */
    s16 rot_b;                          /* +0x52 (82) */
    s16 rot_c;                          /* +0x54 (84) */
    s16 rot_d;                          /* +0x56 (86) */
} StageDebrisObj;

typedef struct ActorIdentityHalfs {
    u16 vals[9];                        /* +0x00..+0x11 */
} ActorIdentityHalfs;

typedef struct ActorIdentitySrc {
    ActorIdentityHalfs head;            /* +0x00..+0x11 */
    u16 tail_val;                       /* +0x12 (idx 9) */
} ActorIdentitySrc;

typedef struct ActorAppearHalfs {
    u16 vals[8];                        /* 16 bytes */
} ActorAppearHalfs;

typedef struct ActorAppearSrc {
    ActorAppearHalfs part_a;            /* +0x00 */
    ActorAppearHalfs part_b;            /* +0x10 */
    s8 signed_bytes[4];                 /* +0x20..+0x23 (32..35) */
    u8 unsigned_bytes[8];               /* +0x24..+0x2b (36..43) */
    u8 _pad2c[0x2a];
    u8 tail_byte;                       /* +0x56 (86) */
} ActorAppearSrc;

typedef struct ActorSpawnDescOut {
    ActorIdentityHalfs head;            /* +0x00 */
    u16 tail_val;                       /* +0x12 (18) */
    ActorAppearHalfs part_a;            /* +0x14 (20) */
    ActorAppearHalfs part_b;            /* +0x24 (36) */
    s8 signed_bytes[4];                 /* +0x34 (52) */
    u8 unsigned_bytes[8];               /* +0x38 (56) */
    u8 tail_byte;                       /* +0x40 (64) */
    u8 _pad41[3];
    VecFx32 pos;                        /* +0x44 (68) */
} ActorSpawnDescOut;

typedef struct WorldPickupVisual {
    u8 _pad00[0x5c];
    VecFx32 pos;                        /* +0x5c (92) */
} WorldPickupVisual;

typedef struct WorldPickupObj {
    u32 _pad00;
    u8 item_desc[16];                   /* +0x04 */
    WorldPickupVisual *visual;          /* +0x14 (20) */
    u8 category;                        /* +0x18 (24) */
    u8 _pad19[3];
    s32 collected;                      /* +0x1c (28) */
} WorldPickupObj;

typedef struct WorldPickupPromptMgr {
    u8 _pad00[0x0c];
    u8 active_slot;                     /* +0x0c (12) */
} WorldPickupPromptMgr;

typedef struct WorldBeaconGlobalBox {
    u8 _pad00[8];
    void *indicator_handle;             /* +0x08 */
    u8 _pad0c[8];
    WorldPickupVisual *target_visual;   /* +0x14 (20) */
} WorldBeaconGlobalBox;

/* ---- Global symbol bridges: Group 5 ---- */
extern u32 UNK_0211aa54[];
extern s32 UNK_020fc620[];
extern VecFx32 UNK_020fc630;
extern void *UNK_02108d08;
extern MapGenKindMasks DAT_020f5798;
extern u8 DAT_020faad0[];
extern u8 DAT_020fc6c8[];
extern u8 DAT_020fc6ec[];
extern u8 UNK_020fc740[];
extern void *DAT_0210e240;
extern WorldBeaconGlobalBox UNK_0211aa74[1];

#define g_ProjRefAxisInitFlags          UNK_0211aa54
#define g_ProjRefAxisTable              UNK_020fc620
#define g_ProjRefAxisZ                  UNK_020fc630
#define g_StageProjEffectMgr            UNK_02108d08
#define g_MapGenKindMasks               DAT_020f5798
#define g_StageBarrierBaseSubVt         DAT_020faad0
#define g_StageBarrierVtMain            DAT_020fc6c8
#define g_StageBarrierVtSub             DAT_020fc6ec
#define g_StageDebrisVtable             UNK_020fc740
#define g_WorldPickupModelTable         DAT_0210e240
#define g_WorldBeaconState              UNK_0211aa74

/* ---- Function symbol bridges & prototypes: Group 5 ---- */
#define StageProjFx_SweepSpatialHits    FUN_020b0d90
#define StageProjFx_ApplyHitAndSpawnFx  FUN_020b0e34
#define StageProjFx_CalcOriginYaw       FUN_020b0f70
#define StageProjFx_TickTimedSfx        FUN_020b13e8
#define StageProjFx_CleanupOnce         FUN_020b1f48
#define SubMapHud_RenderStatusIcons     FUN_020b2298
#define MapGenWalker_StepBranchSlot     FUN_020b257c
#define MapGenCtrl_Ctor                 FUN_020b2698
#define MapGenCtrl_RollBranchCount      FUN_020b27ec
#define MapGenCtrl_PickWeightedRoomKind FUN_020b2a54
#define MapGenCtrl_MarkOptionalGates    FUN_020b2bf4
#define MapGenRecord_MarkRandomGates    FUN_020b2c94
#define StageBarrierObj_Ctor            FUN_020b2d4c
#define StageBarrierObj_Dtor            FUN_020b2d90
#define StageBarrierObj_Delete          FUN_020b2dc8
#define StageBarrierObj_SetActiveMode   FUN_020b2e5c
#define SubDisplayPrompt_DrawIcons      FUN_020b3088
#define StageDebrisObj_Ctor             FUN_020b3448
#define StageDebrisObj_ResetLaunch      FUN_020b35a4
#define StageDebrisObj_TickDrift        FUN_020b36a0
#define ActorSpawnDesc_PackProfile      FUN_020b3bd8
#define WorldPickupObj_SpawnVisual      FUN_020b44a0
#define WorldPickupObj_CheckProximity   FUN_020b44f8
#define WorldBeacon_UpdatePlayerIndicator FUN_020b4708

/* External callees used by Group 5 */
#define UiV6_SpatialQueryHits           FUN_020be5ec
#define UiV6_ProjCheckHitTarget         FUN_020b0c84
#define UiV6_ShapeGetCenter2D           FUN_020bf73c
#define UiV6_ActorApplyHitAction        FUN_020437d8
#define UiV6_ActorIsHitBlocked          FUN_02078198
#define UiV6_StageFxDescInit            FUN_0203666c
#define UiV6_StageFxSpawnFromDesc       FUN_02046d94
#define UiV6_FxAcosIdx                  FUN_0205cc08
#define UiV6_Audio3DMgrGet              FUN_02090c20
#define UiV6_Audio3DCalcVolPan          FUN_02090f74
#define UiV6_StageFxReleaseChild        FUN_020472bc
#define UiV6_AudioStopChannel           FUN_020c189c
#define UiV6_ProjClearSubA              FUN_020b0b7c
#define UiV6_ProjClearSubB              FUN_020b0b9c
#define UiV6_EffectMgrStopSlotA         FUN_0203eee4
#define UiV6_EffectMgrStopSlotB         FUN_0203f078
#define UiV6_ProjFinalizeCleanup        FUN_020b0e10
#define UiV6_MapGenGetSlotRoom          FUN_020b2630
#define UiV6_MapGenGetRoomNode          FUN_020b23d4
#define UiV6_MapGenNextLinkedRoom       FUN_02083308
#define UiV6_MapGenInitSource           FUN_02083590
#define UiV6_MapGenSubACtor             FUN_020835c0
#define UiV6_MapGenSubBCtor             FUN_020b24f0
#define UiV6_MapGenRandBounded          FUN_020832b4
#define UiV6_MapGenSetLinkType          FUN_020b2854
#define UiV6_MapGenNotifyBranch         FUN_020b2a14
#define UiV6_MapGenGetSourceRoom        FUN_02083534
#define UiV6_MapGenHasLinkMask          FUN_020825f8
#define UiV6_StageBarrierRegCategory    FUN_020b80ac
#define UiV6_StageBarrierUnregCategory  FUN_020b80c0
#define UiV6_StageColMgrGet             FUN_02034b78
#define UiV6_StageColRemove             FUN_02035144
#define UiV6_StageColRegister           FUN_020350d0
#define UiV6_StageObjBaseDtor           FUN_020303bc
#define UiV6_StageObjGetMesh            FUN_02030540
#define UiV6_StageColBuildDesc          FUN_02044c84
#define UiV6_StageGuidClear             FUN_020302dc
#define UiV6_StageDebrisSubCtor         FUN_02034700
#define UiV6_LcgNextBounded             FUN_020b3410
#define UiV6_Vec3Lerp                   FUN_020bc078
#define UiV6_PickupCopyItemDesc         FUN_02039534
#define UiV6_PickupResolveModelId       FUN_020509bc
#define UiV6_PickupPromptMgrGet         FUN_020b3d04
#define UiV6_PickupPromptNotify         FUN_020b430c
#define UiV6_IndicatorIsVisible         FUN_020485b0
#define UiV6_IndicatorSetVisible        FUN_02048578
#define UiV6_IndicatorResetAnim         FUN_02048458

extern SpatialHitNode *FUN_020be5ec(void *mgr, s32 handle);
extern void FUN_020b0e34(StageProjFxObj *proj, SpatialHitEntry *entry, s32 action_id);
extern s32 FUN_020b0c84(void *proj, s32 target_id);
extern void FUN_020bf73c(void *shape, s32 *out_pos);
extern void FUN_020437d8(s32 owner_id, s32 action_id, s32 target_id, s32 hit_val, void *extra);
extern s32 FUN_02078198(s32 target_id);
extern void FUN_0203666c(void *desc);
extern void *FUN_02046d94(void *desc, s32 a, s32 b);
extern s32 FUN_0205cc08(fx32 dot);
extern void *FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_vol_pan, void *audio_mgr, VecFx32 *pos, s32 flags);
extern void FUN_020472bc(void *child_fx);
extern void FUN_020c189c(s32 group, s32 owner_id);
extern void FUN_020b0b7c(void *proj);
extern void FUN_020b0b9c(void *proj);
extern void FUN_0203eee4(void *fx_mgr, u32 slot);
extern void FUN_0203f078(void *fx_mgr, u32 slot);
extern void FUN_020b0e10(void *proj);
extern s32 FUN_020b2630(void *walker, s32 slot);
extern MapGenRoomNode *FUN_020b23d4(void *map, s32 room_id);
extern s32 FUN_02083308(void *room_node, s32 dir);
extern void FUN_02083590(void *source);
extern void *FUN_020835c0(void *mem, void *source);
extern void *FUN_020b24f0(void *mem, void *source);
extern u32 FUN_020832b4(u32 bound);
extern void FUN_020b2854(void *room, s32 dir, s32 link_type);
extern void FUN_020b2a14(void *ctrl, void *room, s32 amount, s32 arg);
extern MapGenRoomNode *FUN_02083534(void *source, u32 room_idx);
extern s32 FUN_020825f8(void *room, s32 dir, s32 mask);
extern void FUN_020b80ac(s32 cat_id, void *member);
extern void FUN_020b80c0(s32 cat_id);
extern void *FUN_02034b78(void);
extern void FUN_02035144(void *col_mgr, s32 handle);
extern s32 FUN_020350d0(void *col_mgr, void *col_desc);
extern void FUN_020303bc(void *obj);
extern StageBarrierMesh *FUN_02030540(void *obj);
extern s32 FUN_02044c84(void *out_desc, void *mesh_data, void *guid, u16 col_param);
extern void FUN_020302dc(void *guid);
extern StageDebrisSubCtrl *FUN_02034700(void *mem);
extern s32 FUN_020b3410(void *lcg_state, s32 bound);
extern void FUN_020bc078(VecFx32 *out_pos, VecFx32 *cur_pos, VecFx32 *vel, s32 *factor);
extern void FUN_02039534(void *dst, void *src);
extern u32 FUN_020509bc(void *model_table, void *item);
extern WorldPickupPromptMgr *FUN_020b3d04(void);
extern void FUN_020b430c(void *prompt_mgr, u8 category, u32 dist_sq);
extern s32 FUN_020485b0(void *indicator);
extern void FUN_02048458(void *indicator);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UI_V6_H */
