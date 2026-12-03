/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 21A final ARM9 sweep (0x02000000..0x0202ffff):
 * MSL_C/math runtime, game startup/display/audio/state controllers,
 * NitroSystem (NNS_G2d/NNS_G3d/NNS_Snd), and NitroWiFi (CPS/WCM).
 */
#ifndef PSZ_ARM9_FINAL_A_H
#define PSZ_ARM9_FINAL_A_H

/* Override nitro_sdk.h declarations where Batch 21A uses the true NitroSDK ABI
 * without modifying any existing header in include/.
 */
#define FUN_0206557c _fa_orig_FUN_0206557c
#ifdef FA_SELF_0201AB98
#define FUN_020658f4 _fa_orig_FUN_020658f4
#endif
#ifdef FA_SELF_02010E80
#define FUN_020656b8 _fa_orig_FUN_020656b8
#define FUN_02065774 _fa_orig_FUN_02065774
#define FUN_0206740c _fa_orig_FUN_0206740c
#endif
#include <psz_core.h>
#undef FUN_0206557c
#ifdef FA_SELF_0201AB98
#undef FUN_020658f4
#endif
#ifdef FA_SELF_02010E80
#undef FUN_020656b8
#undef FUN_02065774
#undef FUN_0206740c
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral primitive & pointer helpers (keeps .c bodies E1/E2/W7-free)
 * ========================================================================== */

typedef volatile u8  FaVu8;
typedef volatile u16 FaVu16;
typedef volatile u32 FaVu32;
typedef volatile u64 FaVu64;
typedef volatile s32 FaVs32;

#define FA_S8(v)                        ((s8)(v))
#define FA_U8(v)                        ((u8)(v))
#define FA_S16(v)                       ((s16)(v))
#define FA_U16(v)                       ((u16)(v))
#define FA_S32(v)                       ((s32)(v))
#define FA_U32(v)                       ((u32)(v))
#define FA_S64(v)                       ((s64)(v))
#define FA_U64(v)                       ((u64)(v))
#define FA_INT(v)                       ((int)(v))
#define FA_UINT(v)                      ((unsigned int)(v))
#define FA_LONG(v)                      ((long)(v))
#define FA_ULONG(v)                     ((unsigned long)(v))
#define FA_SHORT(v)                     ((short)(v))
#define FA_USHORT(v)                    ((unsigned short)(v))
#define FA_CHAR(v)                      ((char)(v))
#define FA_UCHAR(v)                     ((unsigned char)(v))
#define FA_SCHAR(v)                     ((signed char)(v))
#define FA_FLOAT(v)                     ((float)(v))
#define FA_DOUBLE(v)                    ((double)(v))
#define FA_PTR(v)                       ((void *)(v))
#define FA_CPTR(v)                      ((const void *)(v))
#define FA_CHAR_PTR(v)                  ((char *)(v))
#define FA_CCHAR_PTR(v)                 ((const char *)(v))
#define FA_U8_PTR(v)                    ((u8 *)(v))
#define FA_CU8_PTR(v)                   ((const u8 *)(v))
#define FA_U16_PTR(v)                   ((u16 *)(v))
#define FA_CU16_PTR(v)                  ((const u16 *)(v))
#define FA_S16_PTR(v)                   ((s16 *)(v))
#define FA_U32_PTR(v)                   ((u32 *)(v))
#define FA_CU32_PTR(v)                  ((const u32 *)(v))
#define FA_S32_PTR(v)                   ((s32 *)(v))
#define FA_FN_PTR(fn)                   ((void *)(fn))
#define FA_REG8(addr)                   (*(volatile u8 *)(addr))
#define FA_REG16(addr)                  (*(volatile u16 *)(addr))
#define FA_REG32(addr)                  (*(volatile u32 *)(addr))
#define FA_ADD_BYTES(p, off)            ((void *)((char *)(p) + (off)))
#define FA_U8_AT(p, off)                (*(u8 *)((char *)(p) + (off)))
#define FA_S8_AT(p, off)                (*(s8 *)((char *)(p) + (off)))
#define FA_U16_AT(p, off)               (*(u16 *)((char *)(p) + (off)))
#define FA_S16_AT(p, off)               (*(s16 *)((char *)(p) + (off)))
#define FA_S16_DEREF(addr)              (*(s16 *)(addr))
#define FA_U32_DEREF(addr)              (*(u32 *)(addr))
#define FA_S32_AT(p, off)               (*(s32 *)((char *)(p) + (off)))
#define FA_U32_AT(p, off)               (*(u32 *)((char *)(p) + (off)))
#define FA_PTR_AT(p, off)               (*(void **)((char *)(p) + (off)))
#define FA_VOL_U8(lval)                 (*(volatile u8 *)&(lval))
#define FA_VOL_U16(lval)                (*(volatile u16 *)&(lval))
#define FA_VOL_U32(lval)                (*(volatile u32 *)&(lval))
#define FA_BOOL(expr)                   ((expr) ? 1 : 0)
#define FA_NEZ(expr)                    ((expr) != 0)
#define FA_Z(expr)                      ((expr) == 0)

/* ============================================================================
 * Cluster 2: Game Startup, Display/VRAM, Sleep/Timer, GameState & SndHeap
 * ========================================================================== */

/* DS ARM9 Hardware MMIO Registers */
#define FA_REG_DISPCNT_MAIN             FA_REG32(0x04000000u)
#define FA_REG_BG0CNT_MAIN              FA_REG16(0x04000008u)
#define FA_REG_BG1CNT_MAIN              FA_REG16(0x0400000au)
#define FA_REG_BG3CNT_MAIN              FA_REG16(0x0400000eu)
#define FA_REG_BLDCNT_MAIN              FA_REG16(0x04000050u)
#define FA_REG_DISP3DCNT                FA_REG16(0x04000060u)
#define FA_REG_IME                      FA_REG16(0x04000208u)
#define FA_REG_POWCNT1                  FA_REG16(0x04000304u)
#define FA_REG_GX_SWAP_BUFFERS          FA_REG32(0x04000540u)
#define FA_REG_GX_SWAP_BUFFERS_S32      (*(volatile s32 *)0x04000540u)
#define FA_REG_GX_VIEWPORT              FA_REG32(0x04000580u)
#define FA_REG_DISPCNT_SUB              FA_REG32(0x04001000u)
#define FA_REG_BG0CNT_SUB               FA_REG16(0x04001008u)
#define FA_REG_BG1CNT_SUB               FA_REG16(0x0400100au)
#define FA_REG_BG2CNT_SUB               FA_REG16(0x0400100cu)
#define FA_REG_BG3CNT_SUB               FA_REG16(0x0400100eu)
#define FA_REG_KEY_XY_EXT               (*(unsigned short *)0x027fffa8u)

#define FA_VRAM_LCDC_BASE               0x06800000
#define FA_VRAM_LCDC_SIZE               0x000a4000
#define FA_OAM_MAIN_BASE                0x07000000
#define FA_OAM_SUB_BASE                 0x07000400
#define FA_OAM_SIZE                     0x00000400
#define FA_OAM_HIDE_FILL                0x000000c0
#define FA_PAL_MAIN_BASE                0x05000000
#define FA_PAL_SUB_BASE                 0x05000400
#define FA_PAL_SIZE                     0x00000400

#define FA_DISPCNT_DISPLAY_ON           0x00010000u
#define FA_DISPCNT_DISPLAY_OFF_MASK     0xfffeffffu
#define FA_DISP3DCNT_FOG_MASK           0xffffcfffu
#define FA_DISP3DCNT_FOG_CLEAR_MASK     0xcfefu
#define FA_DISP3DCNT_FOG_ENABLE_BIT     16u
#define FA_POWCNT1_ALL_2D_3D_MASK       0x020eu
#define FA_POWCNT1_MAIN_TOP_BIT         0x8000u
#define FA_KEY_XY_HINGE_CLOSED          0x8000
#define FA_KEY_XY_HINGE_SHIFT           15
#define FA_PAD_TEST_MODE_COMBO          0x0f03
#define FA_PLAYTIME_MAX_SECONDS         0x0036ee44u
#define FA_TICK_DIVISOR_MS              0x82eau
#define FA_MS_PER_SECOND                1000u
#define FA_SWAP_BUF_STATE_MASK          0x31e39u
#define FA_SWAP_BUF_STATE_MAX           17u
#define FA_SPECIAL_STATE_MASK           0x18c1u
#define FA_SPECIAL_STATE_MAX            12u

static inline void FaG2_SetMainBg0Priority(int prio) { FA_REG_BG0CNT_MAIN = FA_U16((FA_REG_BG0CNT_MAIN & ~3) | prio); }
static inline void FaG2_SetMainBg1Priority(int prio) { FA_REG_BG1CNT_MAIN = FA_U16((FA_REG_BG1CNT_MAIN & ~3) | prio); }
static inline void FaG2_SetMainBg3Priority(int prio) { FA_REG_BG3CNT_MAIN = FA_U16((FA_REG_BG3CNT_MAIN & ~3) | prio); }
static inline void FaG2S_SetSubBg0Priority(int prio) { FA_REG_BG0CNT_SUB = FA_U16((FA_REG_BG0CNT_SUB & ~3) | prio); }
static inline void FaG2S_SetSubBg1Priority(int prio) { FA_REG_BG1CNT_SUB = FA_U16((FA_REG_BG1CNT_SUB & ~3) | prio); }
static inline void FaG2S_SetSubBg2Priority(int prio) { FA_REG_BG2CNT_SUB = FA_U16((FA_REG_BG2CNT_SUB & ~3) | prio); }
static inline void FaG2S_SetSubBg3Priority(int prio) { FA_REG_BG3CNT_SUB = FA_U16((FA_REG_BG3CNT_SUB & ~3) | prio); }

typedef struct FaAppContext {
    void *receiver;           /* +0x00 */
    int vblank_counter;       /* +0x04 */
    unsigned int play_time_ms;/* +0x08 */
    int sleep_audio_muted;    /* +0x0c */
    int sleep_backlight_off;  /* +0x10 */
    unsigned long long last_tick; /* +0x14 */
    unsigned long long total_ticks; /* +0x1c */
} FaAppContext;

typedef struct FaGameStateView {
    int pad0;                 /* +0x00 */
    int pad4;                 /* +0x04 */
    int next_state;           /* +0x08 */
    unsigned int curr_state;  /* +0x0c */
} FaGameStateView;

typedef void (*FaSndDisposeCallback)(void *mem, u32 size, u32 data1, u32 data2);

typedef struct FaSndDisposeNode {
    u32 link_prev;            /* +0x00 */
    u32 link_next;            /* +0x04 */
    u32 block_size;           /* +0x08 */
    FaSndDisposeCallback cb;  /* +0x0c */
    u32 data1;                /* +0x10 */
    u32 data2;                /* +0x14 */
    u32 pad18;                /* +0x18 */
    u32 pad1c;                /* +0x1c */
    u8 payload[1];            /* +0x20 */
} FaSndDisposeNode;

typedef struct FaSndHeapBlock {
    u32 heap_handle;          /* +0x00 */
    u32 group_list_head;      /* +0x04 */
    u32 group_list_tail;      /* +0x08 */
    u16 level_count;          /* +0x0c */
    u16 pad0e;                /* +0x0e */
} FaSndHeapBlock;

#ifdef FA_SELF_0200C95C
extern void *DAT_02101dd4;
#define g_FaAppReceiverPtr              DAT_02101dd4
#elif defined(FA_SELF_0200CB20)
#ifdef __cplusplus
}
struct FaAppReceiverObj {
    virtual ~FaAppReceiverObj();
};
extern FaAppReceiverObj *DAT_02101dd4;
#define g_FaAppReceiverObj              DAT_02101dd4
extern "C" {
#endif
#elif defined(FA_SELF_0200CBB8)
extern int DAT_02101dd4;
#define g_FaAppReceiverRaw              DAT_02101dd4
#elif defined(FA_SELF_0200D0D0)
extern unsigned char DAT_02101dd4[];
#define g_FaAppCtxBytes                 DAT_02101dd4
#define FA_APP_PLAYTIME_MS_U32          (*(unsigned int *)(g_FaAppCtxBytes + 8))
#else
extern FaAppContext DAT_02101dd4;
#define g_FaAppCtx                      DAT_02101dd4
#endif

extern int D_02101dd4[];
#define g_FaAppCtxWords                 D_02101dd4
#define FA_APP_TOTAL_TICKS_S64          (*(long long *)&g_FaAppCtxWords[7])

extern int G_02101DD4[];
#define g_FaAppCtxBacklightWords        G_02101DD4

#ifdef FA_SELF_0200D064
extern int DAT_0211a51c;
#define g_FaSleepSessionFlag            DAT_0211a51c
#else
extern char DAT_0211a51c[];
#define g_FaSleepSessionBuf             DAT_0211a51c
#endif

extern int DAT_020f65d0;
#define g_FaSavedMasterVolume           DAT_020f65d0

extern unsigned int DAT_020ebba4[];
extern char DAT_020f65d4[], DAT_020f65f0[], DAT_020f6610[], DAT_020f6630[],
            DAT_020f6650[], DAT_020f6670[], DAT_020f6690[], DAT_020f66ac[];
#define g_FaSoundGroupSizes             DAT_020ebba4
#define g_FaSoundArchivePath            DAT_020f65d4
#define g_FaSoundBank0Path              DAT_020f65f0
#define g_FaSoundBank1Path              DAT_020f6610
#define g_FaSoundBank2Path              DAT_020f6630
#define g_FaSoundBank3Path              DAT_020f6650
#define g_FaSoundBank4Path              DAT_020f6670
#define g_FaSoundBank5Path              DAT_020f6690
#define g_FaFontResourcePath            DAT_020f66ac

/* Cluster 2 function bridges */
#define FaNode_DestroyAndFree           FUN_0200c530
#define FaApp_StartupInit               FUN_0200c95c
#define FaApp_Shutdown                  FUN_0200cb20
#define FaApp_MainTick                  FUN_0200cbb8
#define FaDisplay_ClearVramOamPal       FUN_0200cc70
#define FaDisplay_InitHardware          FUN_0200ccc4
#define FaDisplay_Configure2D3D         FUN_0200ccfc
#define FaDisplay_Set3DFogEnable        FUN_0200cebc
#define FaApp_UpdateLidSleep            FUN_0200cee8
#define FaApp_WaitVBlanks               FUN_0200d024
#define FaApp_IsBacklightOff            FUN_0200d04c
#define FaApp_GetTotalTicks             FUN_0200d058
#define FaApp_UpdatePlayTime            FUN_0200d064
#define FaApp_GetPlayTimeSeconds        FUN_0200d0d0
#define FaApp_SetPlayTimeSeconds        FUN_0200d0e4
#define FaApp_CanEnterSleep             FUN_0200d0f4
#define FaGameState_UsesAltSwapMode     FUN_0200d3f8
#define FaGameState_SkipsFrameWait      FUN_0200d418
#define FaGameState_IsSpecialState      FUN_0200d42c
#define FaApp_NoopStub                  FUN_0200d448
#define FaApp_ForwardToSubsystem        FUN_0200d44c
#define FaApp_UpdateCameraRig           FUN_0200d454
#define FaSndHeap_LoadState             FUN_0200f240
#define FaHeap_InsertAndCloseRange      FUN_0200fb94

/* Cluster 2 callee declarations & bridges */
#define FaNode_ReleaseElements          FUN_0200c444
#define FaNode_FreeBlock                FUN_020ba8b4
#define FaApp_VBlankIrqHandler          FUN_0200cc44
#define FaApp_StopActiveAudio           FUN_0200d4e8
#define FaDiv_U32                       FUN_0200a5ac
#define FaSndHeap_Clear                 FUN_0200f0d0
#define FaSndHeap_AfterClear            FUN_0200f364
#define FaSndHeap_InvalidateCache       FUN_0200f3a0
#define FaHeap_AppendRange              FUN_0200fb3c
#define FaHeap_CommitRange              FUN_020697f0
#define FaNnsList_Remove                FUN_02011ac0
#define FaNnsList_GetNext               FUN_02011b38
#define FaNnsHeap_LoadState             FUN_02012504
#define FaNnsHeap_SaveState             FUN_020124b4
#define FaMi_CpuFillFast                FUN_0206557c
#define FaOs_Init                       FUN_02067484
#define FaOs_InitTick                   FUN_02067d1c
#define FaOs_InitAlarm                  FUN_0205cb8c
#define FaFs_Init                       FUN_02056a88
#define FaTp_Init                       FUN_02068a60
#define FaRtc_Init                      FUN_02067f48
#define FaCard_SetCacheFlushThreshold   FUN_02055bcc
#define FaGx_Init                       FUN_0205ce08
#define FaGx_DispOn                     FUN_0205ce44
#define FaGx_SetGraphicsMode            FUN_0205ce8c
#define FaGx_SetBankForLCDC             FUN_0205cef4
#define FaGx_VBlankIntr                 FUN_0205cdd4
#define FaGx_SetDispSelect              FUN_0205cc88
#define FaGx_ResetBankForSubBG          FUN_0205dfa0
#define FaG3x_Init                      FUN_0205e5a4
#define FaG3x_InitMtxStack              FUN_0205e744
#define FaOs_SetIrqFunction             FUN_02065c30
#define FaOs_EnableIrqMask              FUN_02065e00
#define FaOs_WaitVBlankIntr             FUN_02068450
#define FaOs_GetTick                    FUN_02067e0c
#define FaOs_SleepOrExit                FUN_02067f88
#define FaPm_GetBackLight               FUN_0206b90c
#define FaPm_SetBackLight               FUN_0206b768
#define FaPm_GoSleepMode                FUN_0206b994
#define FaNns_G2dInit                   FUN_0201cbf0
#define FaGx_SetMasterBright            FUN_02051c60
#define FaGxs_SetMasterBright           FUN_02051d60
#define FaSubSys_ForwardTarget          FUN_02050cac
#define FaSubSys_PostTick               FUN_02050db4
#define FaSubSys_SetDmaMask             FUN_0205a45c
#define FaGfx_InitRenderer              FUN_020c2d5c
#define FaGfx_ShutdownRenderer          FUN_020c2d90
#define FaGfx_SwapAndPresent            FUN_020c2e5c
#define FaGfx_InitDefaultPalette        FUN_020c308c
#define FaPerf_BeginFrame               FUN_020c31b4
#define FaPerf_EndFrame                 FUN_020c31ec
#define FaRng_Seed                      FUN_020c1450
#define FaHeapMgr_Init                  FUN_020ba784
#define FaHeapMgr_Shutdown              FUN_020ba7e8
#define FaAlloc_NewBlock                FUN_020ba918
#define FaTaskMgr_Create                FUN_020ba088
#define FaTaskMgr_Destroy               FUN_020ba0a4
#define FaTaskMgr_Update                FUN_020ba258
#define FaInputMgr_Init                 FUN_020bbe44
#define FaInputMgr_Update               FUN_020bbea4
#define FaInputMgr_ReadHeld             FUN_020bbf60
#define FaTouchMgr_Init                 FUN_020bc0bc
#define FaTouchMgr_Shutdown             FUN_020bc120
#define FaTouchMgr_Update               FUN_020bc150
#define FaAudioMgr_Init                 FUN_020c1624
#define FaAudioMgr_Shutdown             FUN_020c163c
#define FaAudioMgr_Update               FUN_020c1654
#define FaAudioMgr_SetupGroups          FUN_020c16e8
#define FaAudioMgr_FinalizeInit         FUN_020c1828
#define FaAudioMgr_OpenArchive          FUN_020c19b0
#define FaAudioMgr_LoadBank             FUN_020c1a08
#define FaAudioMgr_SetChannel           FUN_020c1a78
#define FaAudioMgr_MuteAll              FUN_020c1b6c
#define FaAudioMgr_SetMasterVol         FUN_020c1b8c
#define FaAudioMgr_GetMasterVol         FUN_020c1ba4
#define FaAudioMgr_SetConfig            FUN_020c1bb4
#define FaFontMgr_GetInstance           FUN_020c3a1c
#define FaFontMgr_Create                FUN_020c3a28
#define FaFontMgr_Destroy               FUN_020c3a50
#define FaFontMgr_Load                  FUN_020c3968
#define FaFontMgr_Unload                FUN_020c39c8
#define FaMsgMgr_Create                 FUN_020c3b04
#define FaMsgMgr_Destroy                FUN_020c3b28
#define FaSaveMgr_Init                  FUN_0208f044
#define FaSaveMgr_Shutdown              FUN_0208f074
#define FaNet_CheckSleepBlock           FUN_020c4848
#define FaNet_HasPendingSession         FUN_020c4eb4
#define FaAppReceiver_Ctor              FUN_020b9cf4
#define FaAppReceiver_Tick              FUN_020b9ebc
#define FaCameraMgr_Create              FUN_02031a2c
#define FaCameraMgr_Destroy             FUN_02031a4c
#define FaCameraMgr_GetInstance         FUN_02031a74
#define FaCameraMgr_Update              FUN_02031bf8
#define FaEffectMgr_Create              FUN_02032468
#define FaEffectMgr_Destroy             FUN_02032488
#define FaLightMgr_Create               FUN_020334a8
#define FaLightMgr_Destroy              FUN_020334b0
#define FaRender_FlushLayerB            FUN_02033e98
#define FaRender_FlushLayerA            FUN_0203401c
#define FaRender_FlushLayerC            FUN_020343fc
#define FaRender_BeginScene             FUN_02034464
#define FaModelMgr_Create               FUN_0203522c
#define FaModelMgr_Destroy              FUN_02035250
#define FaUiMgr_Create                  FUN_02042744
#define FaUiMgr_Destroy                 FUN_0204276c
#define FaEnemyMgr_Create               FUN_0206e9ac
#define FaEnemyMgr_Destroy              FUN_0206e9dc
#define FaFieldMgr_Create               FUN_02072e10
#define FaFieldMgr_Destroy              FUN_02072fc0
#define FaQuestMgr_Create               FUN_02077958
#define FaQuestMgr_Destroy              FUN_0207793c
#define FaStageMgr_Create               FUN_020780b4
#define FaStageMgr_Destroy              FUN_020780d0
#define FaMapMgr_Create                 FUN_0207820c
#define FaItemDb_Create                 FUN_02084370
#define FaItemDb_Destroy                FUN_020844b0
#define FaSession_CheckNoSleep          FUN_02084bdc
#define FaSession_IsPlayTimerActive     FUN_02084bf8
#define FaPlayerMgr_Create              FUN_02084d48
#define FaPlayerMgr_Destroy             FUN_02084d78
#define FaNetMgr_Create                 FUN_02086db4
#define FaNetMgr_Destroy                FUN_02086e14
#define FaNetMgr_GetInstance            FUN_02086e3c
#define FaNetMgr_IsBusy                 FUN_020872c4
#define FaNetMgr_Update                 FUN_020874b8
#define FaBoot_SetInitialMode           FUN_02095f90
#define FaWifi_CheckNoSleep             FUN_020963d8
#define FaWifiMgr_Create                FUN_0209643c
#define FaWifiMgr_Destroy               FUN_02096460
#define FaChatMgr_Create                FUN_0209c9b0
#define FaChatMgr_Destroy               FUN_0209c9d8
#define FaLobbyMgr_Create               FUN_0209debc
#define FaLobbyMgr_Destroy              FUN_0209df38
#define FaDlpMgr_Create                 FUN_020b77a4
#define FaDlpMgr_Destroy                FUN_020b77c8
#define FaTextMgr_GetInstance           FUN_020c1fc8
#define FaTextMgr_Init                  FUN_020c1fe0
#define FaTextMgr_Destroy               FUN_020c2080

extern void FUN_0200c444(u32 ptr, u32 count, u32 dtor);
extern u32 FUN_020ba8b4(u32 block);
extern void FUN_0200cc44(void);
extern void FUN_0200cc70(void);
extern void FUN_0200ccc4(void);
extern void FUN_0200ccfc(void);
extern void FUN_0200cebc(int enabled);
extern int FUN_0200cee8(void);
extern void FUN_0200d024(int count);
extern void FUN_0200d064(void);
extern int FUN_0200d0f4(void);
#ifndef FA_SELF_0200D3F8
extern int FUN_0200d3f8(void *mgr);
#endif
#ifndef FA_SELF_0200D418
extern int FUN_0200d418(void *mgr);
#endif
extern void FUN_0200d4e8(void);
extern unsigned int FUN_0200a5ac(unsigned int dividend, unsigned int divisor);
extern void FUN_0200f0d0(void *heap);
extern void FUN_0200f364(void *heap);
extern void FUN_0200f3a0(void);
extern void FUN_0200fb3c(u32 base, u32 arg2, u32 arg3);
extern void FUN_020697f0(u32 start, u32 end);
extern void FUN_02011ac0(void *list, void *obj);
extern void *FUN_02011b38(void *list, void *obj);
extern void FUN_02012504(u32 heap, int level);
extern void FUN_020124b4(u32 heap, u16 count);
extern void FUN_0206557c(u32 data, void *dest, u32 size);
extern void FUN_02067484(void);
extern void FUN_02067d1c(void);
extern void FUN_0205cb8c(void);
extern void FUN_02056a88(void);
extern void FUN_02068a60(void);
extern void FUN_02067f48(void);
extern unsigned int FUN_02055bcc(unsigned int thresh);
extern void FUN_0205ce08(void);
extern void FUN_0205ce44(void);
extern void FUN_0205ce8c(u32 disp_mode, u32 bg_mode, u32 bg0_3d);
extern void FUN_0205cef4(u32 bank);
extern void FUN_0205cdd4(int enable);
extern void FUN_0205cc88(void);
extern void FUN_0205dfa0(void);
extern void FUN_0205e5a4(void);
extern void FUN_0205e744(void);
extern void FUN_02065c30(u32 mask, void (*handler)(void));
extern void FUN_02065e00(u32 mask);
extern void FUN_02068450(void);
#ifdef FA_SELF_0200D064
#pragma thumb off
extern unsigned long long FUN_02067e0c(void);
#pragma thumb reset
#else
extern unsigned long long FUN_02067e0c(void);
#endif
extern void FUN_02067f88(void);
extern void FUN_0206b90c(int *top_out, int *bottom_out);
extern int FUN_0206b768(int target, int state, int arg2, int arg3);
extern void FUN_0206b994(int trigger, int logic, int key_pattern);
extern void FUN_0201cbf0(void);
extern void FUN_02051c60(void);
extern void FUN_02051d60(int val);
extern void FUN_02050cac(void *ctx);
extern void FUN_02050db4(void);
extern unsigned int FUN_0205a45c(unsigned int mask);
extern void FUN_020c2d5c(void);
extern void FUN_020c2d90(void);
extern void FUN_020c2e5c(void);
extern void FUN_020c308c(void);
extern void FUN_020c31b4(void);
extern void FUN_020c31ec(void);
extern void FUN_020c1450(unsigned int lo, unsigned int hi);
extern void FUN_020ba784(void);
extern void FUN_020ba7e8(void);
extern void *FUN_020ba918(unsigned int size);
extern void *FUN_020ba088(void);
extern void FUN_020ba0a4(void);
extern void FUN_020ba258(void);
extern void FUN_020bbe44(void);
extern void FUN_020bbea4(void);
extern int FUN_020bbf60(void);
extern void FUN_020bc0bc(void);
extern void FUN_020bc120(void);
extern void FUN_020bc150(void);
extern void *FUN_020c1624(unsigned int heap_size);
extern void FUN_020c163c(void);
extern void FUN_020c1654(void);
extern void FUN_020c16e8(int count, const unsigned int *sizes);
extern void FUN_020c1828(void);
extern void FUN_020c19b0(const void *path);
extern void FUN_020c1a08(const void *path, unsigned int bank);
extern unsigned int FUN_020c1a78(unsigned int ch, int param);
extern void FUN_020c1b6c(int muted);
extern void FUN_020c1b8c(int vol);
extern int FUN_020c1ba4(void);
extern void FUN_020c1bb4(unsigned int a, unsigned int b);
extern void **FUN_020c3a1c(void);
extern void *FUN_020c3a28(void);
extern void FUN_020c3a50(void);
extern int FUN_020c3968(void *mgr, const void *path);
extern void FUN_020c39c8(void **mgr);
extern void FUN_020c3b04(void);
extern void FUN_020c3b28(void);
extern void FUN_0208f044(void);
extern void FUN_0208f074(void);
extern int FUN_020c4848(void);
extern unsigned int FUN_020c4eb4(void);
extern void *FUN_020b9cf4(void *obj, void *arg);
extern void FUN_020b9ebc(int receiver);
extern void FUN_02031a2c(void);
extern void FUN_02031a4c(void);
extern void *FUN_02031a74(void);
extern void FUN_02031bf8(void *mgr);
extern void FUN_02032468(void);
extern void FUN_02032488(void);
extern void FUN_020334a8(void);
extern void FUN_020334b0(void);
extern void FUN_02033e98(void);
extern void FUN_0203401c(void);
extern void FUN_020343fc(void);
extern void FUN_02034464(void);
extern int FUN_0203522c(void);
extern void FUN_02035250(void);
extern void FUN_02042744(void);
extern void FUN_0204276c(void);
extern void *FUN_0206e9ac(void);
extern void FUN_0206e9dc(void);
extern void FUN_02072e10(void);
extern void FUN_02072fc0(void);
extern void FUN_02077958(void);
extern void FUN_0207793c(void);
extern void FUN_020780b4(void);
extern void FUN_020780d0(void);
extern void FUN_0207820c(void);
extern void FUN_02084370(void);
extern void FUN_020844b0(void);
extern int FUN_02084bdc(void *ctx);
extern int FUN_02084bf8(int *flag);
extern void *FUN_02084d48(void);
extern void FUN_02084d78(void);
extern void FUN_02086db4(void);
extern void FUN_02086e14(void);
extern void *FUN_02086e3c(void);
extern int FUN_020872c4(void *mgr);
extern void FUN_020874b8(void *mgr);
extern void FUN_02095f90(void);
extern int FUN_020963d8(void);
extern void FUN_0209643c(void);
extern void FUN_02096460(void);
extern void FUN_0209c9b0(void);
extern void FUN_0209c9d8(void);
extern void FUN_0209debc(void);
extern void FUN_0209df38(void);
extern void FUN_020b77a4(void);
extern void FUN_020b77c8(void);
extern void *FUN_020c1fc8(void);
extern void FUN_020c1fe0(void);
extern void FUN_020c2080(void);

/* ============================================================================
 * Cluster 4: NitroWiFi CPS / TLS X.509 / WCM
 * ========================================================================== */

typedef int (*FaCpsLinkCheckFn)(void);
typedef void (*FaCpsFreeFn)(void *);
typedef void (*FaCpsHookFn)(void);
typedef void (*FaWcmCallbackFn)(void *);

typedef struct FaCpsSockState {
    void *owner_thread;       /* +0x00 */
    int wait_state;           /* +0x04 */
    u8 tcp_state;             /* +0x08 */
    u8 pad09[7];
    u32 last_tick;            /* +0x10 */
    u32 pad14;                /* +0x14 */
    u16 cur_window;           /* +0x18 */
    u16 saved_window;         /* +0x1a */
    u32 cur_seq;              /* +0x1c */
    u32 saved_seq;            /* +0x20 */
} FaCpsSockState;

typedef struct FaOsThreadNode {
    u8 pad00[0x68];
    struct FaOsThreadNode *next; /* +0x68 */
    u8 pad6c[0x38];
    FaCpsSockState *sock;     /* +0xa4 */
} FaOsThreadNode;

typedef struct FaCpsFragSlot {
    u32 src_ip;               /* +0x00 */
    u16 active_flag;          /* +0x04 */
    u8 pad06[0x26];
    u32 timestamp;            /* +0x2c */
    u32 pad30;                /* +0x30 */
    void *buf_ptr;            /* +0x34 */
} FaCpsFragSlot;              /* 0x38 bytes */

typedef struct FaCpsArpEntry {
    u32 ip_addr;              /* +0x00 */
    u8 mac[6];                /* +0x04 */
    u16 timestamp;            /* +0x0a */
} FaCpsArpEntry;              /* 0x0c bytes */

typedef struct FaCpsGlobalState {
    u8 pad00[12];
    u32 dhcp_state;           /* +0x0c (12) */
    u32 mode_flags;           /* +0x10 (16) */
    u8 pad14[24];
    u32 gateway_ip;           /* +0x2c (44) */
    u8 pad30[12];
    FaCpsHookFn tick_hook;    /* +0x3c (60) */
    FaCpsFreeFn free_fn;      /* +0x40 (64) */
    u32 stop_requested;       /* +0x44 (68) */
    FaCpsLinkCheckFn link_up; /* +0x48 (72) */
    u8 pad4c[52];
    FaCpsArpEntry arp_cache[8]; /* +0x80 (128) */
    u8 dhcp_sock_ctx[100];    /* +0xe0 (224..323) */
    u8 pad144[484];
    FaCpsFragSlot frag_table[8]; /* +0x328 (808) */
    u8 pad4e8[68];
    u8 dhcp_in_buf[384];      /* +0x52c (1324) */
    u8 dhcp_out_buf[384];     /* +0x6ac (1708) */
} FaCpsGlobalState;

#define FA_CPS_SOCK_CTX_IN_LEN(g)   FA_U32_AT((g), 284)
#define FA_CPS_SOCK_CTX_IN_PTR(g)   FA_U32_AT((g), 288)
#define FA_CPS_SOCK_CTX_OUT_LEN(g)  FA_U32_AT((g), 296)
#define FA_CPS_SOCK_CTX_OUT_PTR(g)  FA_U32_AT((g), 300)

#define FA_BE16(p)                  FA_U16((FA_U32((p)[0]) << 8) | (p)[1])
#define FA_SWAP16(v)                FA_U16((FA_INT(v) >> 8) | (FA_INT(v) << 8))
#define FA_DNS_PKT_U16(buf, off)    FA_U16_AT((buf), (off))

typedef struct FaX509CertCtx {
    u8 pad0[0x458];
    u32 sig_alg_oid_idx;      /* +0x458 */
    u32 key_alg_oid_idx;      /* +0x45c */
    u32 tbs_start;            /* +0x460 */
    u32 tbs_end;              /* +0x464 */
    u8 pad1[0x1c];
    u32 ca_mod_len;           /* +0x484 */
    u32 ca_mod_ptr;           /* +0x488 */
    u32 ca_exp_len;           /* +0x48c */
    u32 ca_exp_ptr;           /* +0x490 */
    u8 pub_mod_buf[0x100];    /* +0x494 */
    u32 pub_mod_len;          /* +0x594 */
    u8 pub_exp_buf[8];        /* +0x598 */
    u32 pub_exp_len;          /* +0x5a0 */
    u32 sig_ptr;              /* +0x5a4 */
    u32 sig_len;              /* +0x5a8 */
    u8 in_subject_phase;      /* +0x5ac */
    u8 reading_pubkey;        /* +0x5ad */
    u8 attr_oid_idx;          /* +0x5ae */
    u8 validity_ok;           /* +0x5af */
    u8 issuer_name[0x100];    /* +0x5b0 */
    u8 subject_name[0x100];   /* +0x6b0 */
    u8 common_name[0x5c];     /* +0x7b0 */
    u32 current_date;         /* +0x80c */
} FaX509CertCtx;

typedef struct FaWcmControl {
    u8 pad0[8512];
    u8 bss_desc_buf[48];      /* +0x2140 */
    u16 bss_flags;            /* +0x2170 */
    u8 pad1[238];
    u32 phase;                /* +0x2260 */
    u32 option_flags;         /* +0x2264 */
    u8 pad2[3];
    u8 reset_pending;         /* +0x226b */
    u8 pad3[22];
    u16 auth_state;           /* +0x2282 */
    u8 pad4[116];
    u16 disconnect_reason;    /* +0x22f8 */
} FaWcmControl;

#ifdef FA_SELF_02020F6C
int _b00, _b04, _b08, _b09;
int CPSNoIpReason;
int _b10, _b14, _b18;
int CPSNetMask;
int CPSDhcpIp;
int _b24, _b28;
int CPSGatewayIp;
int _b30, _b34, _b38, _b3c;
void (*CPSFree)(void *);
int _b44, _b48, _b4c;
int CPSMyIp;
int _b54, _b58, _b5c;
int CPSDnsIp0;
int CPSDnsIp1;
int *_bss_anchor[] = {
    &_b00, &_b04, &_b08, &_b09, &_b10, &_b14, &_b18, &_b24, &_b28,
    &_b30, &_b34, &_b38, &_b3c, &_b44, &_b48, &_b4c, &_b54, &_b58, &_b5c
};
extern int DAT_021070d4[];
extern FaOsThreadNode *DAT_021181a0[];
extern FaCpsFragSlot DAT_0210737c[];
#define g_FaCpsArpTableRaw              DAT_021070d4
#define g_FaOsThreadTable               DAT_021181a0
#define g_FaCpsFragTable                DAT_0210737c
#endif

#ifdef FA_SELF_02024A78
extern FaCpsGlobalState DAT_02107054;
extern FaOsThreadNode *DAT_021181a0[];
#define g_FaCpsState                    (&DAT_02107054)
#define g_FaCpsRawState                 ((u8 *)&DAT_02107054)
#define g_FaOsThreadTable               DAT_021181a0
#endif

#ifdef FA_SELF_020256B4
extern unsigned char UNK_02107054[];
#define FA_CPS_LINK_CHECK_FN            (*(FaCpsLinkCheckFn *)(UNK_02107054 + 0x48))
#endif

#ifdef FA_SELF_02025A90
extern int DAT_021070b4[];
extern unsigned long long DAT_02107054[];
#define g_FaDnsServers                  DAT_021070b4
static inline unsigned int FaCps_NextRandU32(void)
{
    DAT_02107054[13] = DAT_02107054[14] * DAT_02107054[13] + DAT_02107054[15];
    return FA_UINT(DAT_02107054[13] >> 32);
}
static inline unsigned short FaCps_NextRandPort(void)
{
    return FA_USHORT(((unsigned long long)FaCps_NextRandU32() * 0x10000ULL) >> 32);
}
extern int FUN_02025a2c(void *host, int server_ip, unsigned short src_port);
static inline void FaCps_ProbeDnsServers(void *host_name, unsigned short *src_ports, unsigned char *server_active, int *out_ip)
{
    int round_idx, server_idx;
    for (round_idx = 0; round_idx < 3; round_idx++) {
        for (server_idx = 0; server_idx < 2; server_idx++) {
            if (server_active[server_idx]) {
                *out_ip = FUN_02025a2c(host_name, g_FaDnsServers[server_idx], src_ports[server_idx]);
                if (*out_ip && *out_ip != -1)
                    return;
                if (*out_ip == -1)
                    server_active[server_idx] = 0;
            }
        }
    }
}
#endif

extern const char *UNK_020f69d4[];
#define g_FaX509OidTable                UNK_020f69d4
extern FaWcmControl *DAT_02108c0c;
#define g_FaWcmCtrl                     DAT_02108c0c

/* Cluster 4 function bridges */
#define FaCps_ClearIpConfig             FUN_02020f6c
#define FaCps_MainTimerLoop             FUN_02024a78
#define FaCps_DnsQuery                  FUN_020256b4
#define FaCps_ResolveHostWithRetry      FUN_02025a90
#define FaX509_ParseAsn1Element         FUN_02028d04
#define FaWcm_OnWmResetCallback         FUN_0202f5c8

/* Cluster 4 callees */
#define FaOs_WakeupThreadDirect         FUN_02066a94
#define FaOs_SleepMs                    FUN_02066c68
#define FaCps_Yield                     FUN_02021070
#define FaCps_SendArpRequest            FUN_02021ad8
#define FaCps_SocketOpen                FUN_02023f70
#define FaCps_SocketClose               FUN_02023f84
#define FaCps_SocketPeek                FUN_02024388
#define FaCps_SocketConsume             FUN_0202447c
#define FaCps_SocketSend                FUN_02024890
#define FaCps_SocketHasData             FUN_02024928
#define FaCps_DhcpApplyStatic           FUN_020249d8
#define FaCps_DhcpDiscover              FUN_020254c4
#define FaCps_DhcpRequest               FUN_0202551c
#define FaCps_DhcpRelease               FUN_02025618
#define FaCps_DnsSkipName               FUN_02025684
#define FaCps_DnsCheckCache             FUN_02025990
#define FaCps_DnsQueryServer            FUN_02025a2c
#define FaCps_NotifyLinkTick            FUN_0202b88c
#define FaCps_OnIpLostNotify            FUN_0202b96c
#define FaX509_ReadDerLength            FUN_02028bc8
#define FaX509_AppendDnComponent        FUN_02028c18
#define FaX509_ParseAsn1Time            FUN_02028c84
#define FaMsl_Memcmp                    FUN_020015ac
#define FaMsl_Strlen                    FUN_02003c70
#define FaWcm_NotifyEvent               FUN_0202e79c
#define FaWcm_SetPhase                  FUN_0202e834
#define FaWcm_OnEndCallback             FUN_0202ea58
#define FaWcm_OnConnectCallback         FUN_0202f070
#define FaWm_End                        FUN_02053cd4
#define FaWm_StartConnectEx             FUN_02054250

extern void FUN_02020f6c(int reason);
extern void FUN_02066a94(void *thread);
extern void FUN_02066c68(u32 msec);
extern void FUN_02021070(void);
extern void FUN_02021ad8(u32 ip_addr);
extern void FUN_02023f70(void *sock);
extern void FUN_02023f84(void);
extern u8 *FUN_02024388(u32 *out_len);
extern void FUN_0202447c(u32 len);
extern void FUN_02024890(void *buf, u32 len);
extern int FUN_02024928(void);
extern void FUN_020249d8(void);
extern int FUN_020254c4(void);
extern int FUN_0202551c(u32 *lease_out, u32 req_type);
extern void FUN_02025618(void);
extern u8 *FUN_02025684(u8 *cursor);
extern int FUN_02025990(void *host, int *out_ip);
extern int FUN_02025a2c(void *host, int server_ip, unsigned short src_port);
extern void FUN_0202b88c(u32 tick);
extern void FUN_0202b96c(void);
extern int FUN_02028bc8(const u8 **cursor);
extern u32 FUN_02028c18(void *dst, const void *src, u32 len);
extern u32 FUN_02028c84(const u8 *src, u32 tag);
extern int FUN_020015ac(const void *a, const void *b, u32 len);
extern u32 FUN_02003c70(const char *str);
extern void FUN_0202e79c(int result, void *param, u32 arg2, u32 line);
extern void FUN_0202e834(int next_phase);
extern void FUN_0202ea58(void *arg);
extern void FUN_0202f070(void *arg);
extern int FUN_02053cd4(FaWcmCallbackFn cb);
extern int FUN_02054250(FaWcmCallbackFn cb, void *bss_desc, void *ssid, int power_save, u16 auth_mode);

/* ============================================================================
 * Cluster 1: MSL_C I/O, Printf/Scanf, String, Decimal, & IEEE-754 Math
 * ========================================================================== */

typedef struct FaStreamMode {
    u32 open_mode : 2;
    u32 io_mode : 3;
    u32 buffer_mode : 2;
    u32 file_kind : 3;
    u32 file_orientation : 2;
    u32 binary_io : 1;
} FaStreamMode;

typedef struct FaStreamState {
    u32 io_state : 3;
    u32 free_buffer : 1;
    u32 eof : 1;
    u32 error : 1;
} FaStreamState;

typedef struct FaFileStream {
    u32 handle;               /* +0x00 */
    FaStreamMode mode;        /* +0x04 */
    FaStreamState state;      /* +0x08 */
    unsigned char status[4];  /* +0x0c */
    u32 reserved[3];          /* +0x10 */
    unsigned char *base;      /* +0x1c */
    u32 capacity;             /* +0x20 */
    unsigned char *current;   /* +0x24 */
    u32 available;            /* +0x28 */
} FaFileStream;

typedef struct FaPrintFormat {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} FaPrintFormat;

typedef struct FaDecForm {
    char style;
    char unused;
    short digits;
} FaDecForm;

typedef struct FaDecimal32 {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
    } sig;
} FaDecimal32;

typedef struct FaDecimal32Signed {
    signed char sgn;
    unsigned char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
    } sig;
} FaDecimal32Signed;

typedef struct FaDecimal32Pad {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} FaDecimal32Pad;

typedef struct FaDecimal33 {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[33];
    } sig;
} FaDecimal33;

typedef struct FaDecimal33Signed {
    signed char sign;
    unsigned char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[33];
    } sig;
} FaDecimal33Signed;

typedef struct FaDecimal36 {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[36];
    } sig;
} FaDecimal36;

typedef struct FaDecimalRaw {
    char sign;
    short exp;
    unsigned char len;
    unsigned char digits[32];
} FaDecimalRaw;

typedef int (*FaScanReadProc)(void *arg, int ch, int action);

extern const unsigned short DAT_020eba58[];
extern const unsigned char DAT_020eb9d8[];
extern const float DAT_020f621c;
extern const float DAT_020f6220;
extern const double DAT_020f6224;
extern const char DAT_020f6448[];
extern const char DAT_020f6450[];
extern const char DAT_020f6458[];
extern const char DAT_020f6460[];
extern const char DAT_020f6464[];
extern const char DAT_020f6468[];
extern const char DAT_020f6470[];
extern const char DAT_020f6478[];
extern const char DAT_020f647c[];
extern const double DAT_020f648c[];
extern const char DAT_020f65a0[];
extern const double DAT_020ebb68[];
extern const double DAT_020ebb78[];
extern const double DAT_020ebb88[];
extern int DAT_02101db0;

#define g_FaCtypeTable                  DAT_020eba58
#define g_FaToUpperTable                DAT_020eb9d8
#define g_FaFloatInf                    DAT_020f621c
#define g_FaFloatNanDomain              DAT_020f6220
#define g_FaDoubleHugeVal               DAT_020f6224
#define g_FaHexZeroStr                  DAT_020f6448
#define g_FaNegInfUpperStr              DAT_020f6450
#define g_FaNegInfLowerStr              DAT_020f6458
#define g_FaPosInfUpperStr              DAT_020f6460
#define g_FaPosInfLowerStr              DAT_020f6464
#define g_FaNegNanUpperStr              DAT_020f6468
#define g_FaNegNanLowerStr              DAT_020f6470
#define g_FaPosNanUpperStr              DAT_020f6478
#define g_FaPosNanLowerStr              DAT_020f647c
#define g_FaPow10Table                  DAT_020f648c
#define g_FaMaxDoubleDecStr             DAT_020f65a0
#define g_FaPowDpHigh                   DAT_020ebb68
#define g_FaPowBp                       DAT_020ebb78
#define g_FaPowDpLow                    DAT_020ebb88
#define g_FaErrno                       DAT_02101db0

#define FA_VA_ARG_INT(ap)               (*(((int *)(*(char **)(ap) += 4)) - 1))
#define FA_DBL_HI(x)                    (((int *)&(x))[1])
#define FA_DBL_LO(x)                    (((unsigned *)&(x))[0])
#define FA_DBL_U64(x)                   (*(u64 *)&(x))
#define FA_DBL_U64_PTR(x)               ((u64 *)&(x))
#define FA_DBL_FROM_BYTES(p)            (*(double *)(p))
#define FA_COPY_BYTES(dst, src, n)      __memcpy((dst), (src), (n))
#define FA_ULONG_PTR(p)                 ((unsigned long *)(p))
#define FA_CUCHAR_PTR(p)                ((const unsigned char *)(p))
#define FA_UCHAR_PTR(p)                 ((unsigned char *)(p))
#define FA_STRCMP_HAS_ZERO_BYTE(w)      (((w) + 0xfefefefful) & ~(w) & 0x80808080ul)
#define FA_STRCMP_HAS_ZERO_FAST(w)      (((w) + 0xfefefefful) & 0x80808080ul)
#define FA_POW_HALF_MANT_BIAS           0x00080000

static inline int FaCtype_IsSpace(int ch) { return (ch < 0 || ch >= 128) ? 0 : (g_FaCtypeTable[ch] & 0x100); }
static inline int FaCtype_IsDigit(int ch) { return (ch < 0 || ch >= 128) ? 0 : (g_FaCtypeTable[ch] & 0x008); }
static inline int FaCtype_IsAlpha(int ch) { return (ch < 0 || ch >= 128) ? 0 : (g_FaCtypeTable[ch] & 0x001); }
static inline int FaCtype_IsXDigit(int ch) { return (ch < 0 || ch >= 128) ? 0 : (g_FaCtypeTable[ch] & 0x400); }
static inline int FaCtype_IsUpper(int ch) { return (ch < 0 || ch >= 0x80) ? 0 : (int)(g_FaCtypeTable[ch] & 0x200); }
static inline int FaCtype_ToUpper(int ch) { return (ch < 0 || ch >= 128) ? ch : g_FaToUpperTable[ch]; }

enum {
    FA_SCAN_START              = 0x0001,
    FA_SCAN_SIG_START          = 0x0002,
    FA_SCAN_LEADING_SIG_ZEROES = 0x0004,
    FA_SCAN_INT_DIGIT_LOOP     = 0x0008,
    FA_SCAN_FRAC_START         = 0x0010,
    FA_SCAN_FRAC_DIGIT_LOOP    = 0x0020,
    FA_SCAN_SIG_END            = 0x0040,
    FA_SCAN_EXP_START          = 0x0080,
    FA_SCAN_LEADING_EXP_DIGIT  = 0x0100,
    FA_SCAN_LEADING_EXP_ZEROES = 0x0200,
    FA_SCAN_EXP_DIGIT_LOOP     = 0x0400,
    FA_SCAN_FINISHED           = 0x0800,
    FA_SCAN_FAILURE            = 0x1000,
    FA_SCAN_NAN_STATE          = 0x2000,
    FA_SCAN_INFIN_STATE        = 0x4000,
    FA_SCAN_HEX_STATE          = 0x8000
};

enum {
    FA_HEX_START               = 0x0001,
    FA_HEX_LEADING_SIG_ZEROES  = 0x0002,
    FA_HEX_INT_DIGIT_LOOP      = 0x0004,
    FA_HEX_FRAC_DIGIT_LOOP     = 0x0008,
    FA_HEX_SIG_END             = 0x0010,
    FA_HEX_EXP_START           = 0x0020,
    FA_HEX_LEADING_EXP_DIGIT   = 0x0040,
    FA_HEX_LEADING_EXP_ZEROES  = 0x0080,
    FA_HEX_EXP_DIGIT_LOOP      = 0x0100
};

#define FA_SCAN_FINAL_STATE \
    (FA_SCAN_LEADING_SIG_ZEROES | FA_SCAN_INT_DIGIT_LOOP | FA_SCAN_FRAC_DIGIT_LOOP \
     | FA_SCAN_LEADING_EXP_ZEROES | FA_SCAN_EXP_DIGIT_LOOP | FA_SCAN_FINISHED)
#define FA_HEX_FINAL_STATE \
    (FA_HEX_LEADING_SIG_ZEROES | FA_HEX_INT_DIGIT_LOOP | FA_HEX_FRAC_DIGIT_LOOP \
     | FA_HEX_LEADING_EXP_ZEROES | FA_HEX_EXP_DIGIT_LOOP)

#ifdef FA_SELF_0200593C
static const double
    fa_pow_zero    =  0.0,
    fa_pow_one     =  1.0,
    fa_pow_two     =  2.0,
    fa_pow_two53   =  9007199254740992.0,
    fa_pow_huge    =  1.0e300,
    fa_pow_tiny    =  1.0e-300,
    fa_pow_L1      =  5.99999999999994648725e-01,
    fa_pow_L2      =  4.28571428578550184252e-01,
    fa_pow_L3      =  3.33333329818377432918e-01,
    fa_pow_L4      =  2.72728123808534006489e-01,
    fa_pow_L5      =  2.30660745775561754067e-01,
    fa_pow_L6      =  2.06975017800338417784e-01,
    fa_pow_P1      =  1.66666666666666019037e-01,
    fa_pow_P2      = -2.77777777770155933842e-03,
    fa_pow_P3      =  6.61375632143793436117e-05,
    fa_pow_P4      = -1.65339022054652515390e-06,
    fa_pow_P5      =  4.13813679705723846039e-08,
    fa_pow_lg2     =  6.93147180559945286227e-01,
    fa_pow_lg2_h   =  6.93147182464599609375e-01,
    fa_pow_lg2_l   = -1.90465429995776804525e-09,
    fa_pow_ovt     =  8.0085662595372944372e-0017,
    fa_pow_cp      =  9.61796693925975554329e-01,
    fa_pow_cp_h    =  9.61796700954437255859e-01,
    fa_pow_cp_l    = -7.02846165095275826516e-09,
    fa_pow_ivln2   =  1.44269504088896338700e+00,
    fa_pow_ivln2_h =  1.44269502162933349609e+00,
    fa_pow_ivln2_l =  1.92596299112661746887e-08;
#endif

/* Cluster 1 function bridges */
#define FaMsl_Fwrite                    FUN_02000fd4
#define FaMsl_ParsePrintfFormat         FUN_0200169c
#define FaMsl_FloatToHexStr             FUN_02002174
#define FaMsl_RoundDecimal              FUN_02002650
#define FaMsl_FloatToDecStr             FUN_02002774
#define FaMsl_Strcmp                    FUN_02003e24
#define FaMsl_StrToDouble               FUN_02004014
#define FaMsl_StrToUlong                FUN_02005350
#define FaMath_Pow                      FUN_0200593c
#define FaDec_Multiply                  FUN_02006fe8
#define FaDec_FromAscii                 FUN_0200716c
#define FaDec_Subtract                  FUN_0200774c
#define FaDec_ToDouble                  FUN_02007c18

/* Cluster 1 callees */
#define FaMsl_NanFromStr                FUN_02000e44
#define FaMsl_PrepBuffer                FUN_02000f1c
#define FaMsl_FlushBuffer               FUN_02000f4c
#define FaMsl_Memcpy                    FUN_020014d4
#define FaMsl_Memchr                    FUN_02001580
#define FaMsl_LongToStr                 FUN_02001c2c
#define FaMsl_Fwide                     FUN_020058ac
#define FaMath_Copysign                 FUN_02006ac4
#define FaMath_Fabs                     FUN_02006aec
#define FaMath_Ldexp                    FUN_02006bc8
#define FaMath_Pow5                     FUN_02006e14
#define FaDec_RoundUp                   FUN_02006e8c
#define FaDec_Equal                     FUN_0200758c
#define FaDec_Less                      FUN_0200766c
#define FaDec_FromDouble                FUN_020079f0
#define FaDec_NumToDec                  FUN_02007b70
#define FaMath_Scalbn                   FUN_02008354
#define FaMath_Sqrt                     FUN_02008cd4

extern double FUN_02000e44(const char *tagp);
extern void FUN_02000f1c(FaFileStream *stream);
extern int FUN_02000f4c(FaFileStream *stream, u32 *bytes_flushed);
extern void *FUN_020014d4(void *dst, const void *src, u32 len);
extern unsigned char *FUN_02001580(const unsigned char *buf, u32 ch, u32 len);
extern char *FUN_02001c2c(u32 value, char *buff, FaPrintFormat format);
extern int FUN_020058ac(FaFileStream *stream, int mode);
extern double FUN_02006ac4(double x, double y);
extern double FUN_02006aec(double x);
extern double FUN_02006bc8(double x, int exp);
extern double FUN_02006e14(double base, double exp);
extern void FUN_02006e8c(void *dec, unsigned char len);
extern int FUN_0200758c(const void *a, const void *b);
extern int FUN_0200766c(const void *a, const void *b);
extern void FUN_020079f0(void *dec, double x);
extern void FUN_02007b70(const FaDecForm *form, double x, void *dec);
extern double FUN_02008354(double x, int n);
extern double FUN_02008cd4(double x);
#ifndef FA_SELF_02002650
extern void FUN_02002650(void *dec, int new_length);
#endif
#ifndef FA_SELF_0200716C
extern void FUN_0200716c(void *dec, const char *str, short exp);
#endif
#ifndef FA_SELF_0200774C
extern void FUN_0200774c(void *out, const void *lhs, const void *rhs);
#endif
#ifndef FA_SELF_02007C18
extern double FUN_02007c18(const void *dec);
#endif
extern int __fpclassifyd(double x);
extern void *__memcpy(void *dst, const void *src, unsigned long len);

/* ============================================================================
 * Cluster 3A: NitroSystem (NNS_SndStrm, NNS_G2d, NNS_G3d)
 * ========================================================================== */

#define FA_REG_GXFIFO                   FA_REG32(0x04000400u)
#define FA_REG_GXFIFO_PTR               FA_PTR(0x04000400u)
#define FA_REG_MTX_MODE                 FA_REG32(0x04000440u)
#define FA_REG_MTX_STORE                FA_REG32(0x0400044cu)
#define FA_REG_MTX_RESTORE              FA_REG32(0x04000450u)
#define FA_REG_MTX_IDENTITY             FA_REG32(0x04000454u)
#define FA_REG_TEXIMAGE_PARAM           FA_REG32(0x040004a8u)
#define FA_REG_TEXPLTT_BASE             FA_REG32(0x040004acu)
#define FA_VEC3_PTR(p)                  ((VecFx32 *)(p))
#define FA_CVEC3_PTR(p)                 ((const VecFx32 *)(p))
#define FA_MTX44_PTR(p)                 ((MtxFx44 *)(p))
#define FA_CMTX44_PTR(p)                ((const MtxFx44 *)(p))
#define FA_CS16_PTR(p)                  ((const s16 *)(p))
#define FA_CS32_PTR(p)                  ((const s32 *)(p))

/* --- NNS_SndStrm (FUN_02010e80) --- */
typedef enum { FA_STRM_FMT_PCM8 = 0, FA_STRM_FMT_PCM16 = 1 } FaStrmNotifyFmt;

typedef struct FaAdpcmState {
    s16 yn;
    u8 index;
    u8 pad;
} FaAdpcmState;

typedef struct FaStrmPlayer {
    u8 pad00[0xc0];
    u8 format;
    u8 loop_flag;
    u8 num_channels;
    u8 padc3;
    u16 sample_rate;
    u16 padc6;
    unsigned long loop_start;
    unsigned long loop_end;
    unsigned long data_offset;
    unsigned long num_blocks;
    unsigned long block_len;
    unsigned long block_samples;
    unsigned long last_block_len;
    unsigned long last_block_samples;
    u8 pade8[0x10];
    FaAdpcmState adpcm[6];
    int active_flag : 1;
    int play_flag : 1;
    int start_flag : 1;
    int pause_flag : 1;
    int prepare_flag : 1;
    int finish_flag : 1;
    int mono_flag : 1;
    volatile int finish_counter;
    int alloc_flag;
    u8 pad11c[0x18];
    void (*strm_callback)(unsigned long, int, void **, unsigned long, int, void *);
    void *strm_callback_arg;
    void *next_callback;
    u8 pad140[0x20];
    unsigned long cur_sample;
    unsigned long pad164;
    unsigned long pad168;
    unsigned long (*read_func)(struct FaStrmPlayer *, void *, unsigned long, unsigned long);
} FaStrmPlayer;

typedef struct FaStrmTask {
    unsigned long link_prev;
    unsigned long link_next;
    FaStrmPlayer *player;
    unsigned long status;
    int num_channels;
    void *buffer[6];
    unsigned long buf_len;
} FaStrmTask;

typedef struct FaStrmThread {
    unsigned long pad00;
    unsigned long pad04;
    u8 *adpcm_buf;
} FaStrmThread;

extern const s8 DAT_020ebd38[];
extern const s16 DAT_020ebd48[];
extern u8 DAT_021028cc[];
extern FaStrmThread DAT_021028b4;
#define g_FaAdpcmIndexTable             DAT_020ebd38
#define g_FaAdpcmStepTable              DAT_020ebd48
#define g_FaStrmAdpcmMutex              DAT_021028cc
#define g_FaStrmThread                  DAT_021028b4
#define FA_ADPCM_STATE_PTR(p)           ((FaAdpcmState *)(p))

static inline s16 FaStrm_DecodeAdpcmSample(FaAdpcmState *state, int code)
{
    int step, sample, index, delta;
    sample = state->yn;
    index = state->index;
    step = g_FaAdpcmStepTable[index];
    delta = step >> 3;
    if (code & 4) delta += step;
    if (code & 2) delta += step >> 1;
    if (code & 1) delta += step >> 2;
    if (code & 8) {
        sample -= delta;
        if (sample < -32768) sample = -32768;
    } else {
        sample += delta;
        if (sample > 32767) sample = 32767;
    }
    index += g_FaAdpcmIndexTable[code];
    if (index < 0) index = 0;
    else if (index > 88) index = 88;
    state->yn = FA_S16(sample);
    state->index = FA_U8(index);
    return FA_S16(sample);
}

/* --- NNS_G2d (FUN_02013e0c, FUN_02014b98, FUN_020160bc) --- */
enum { FA_G2D_FALSE = 0, FA_G2D_TRUE = 1 };

typedef struct FaG2dMtxSlot {
    u32 m00, m01, m10, m11, tx, ty;
} FaG2dMtxSlot;

typedef struct FaG2dRndSurfaceNode {
    u8 pad00[0x10];
    u32 active_flag;          /* +0x10 */
    u32 is_software_sprite;   /* +0x14 */
    u8 pad18[0x10];
    u32 sprite_z_ofs;         /* +0x28 */
    u32 sprite_param;         /* +0x2c */
    struct FaG2dRndSurfaceNode *next; /* +0x30 */
} FaG2dRndSurfaceNode;

typedef struct FaG2dRenderer {
    u8 pad00[0x70];
    FaG2dRndSurfaceNode *surface_list; /* +0x70 */
    FaG2dRndSurfaceNode *cur_surface;  /* +0x74 */
    u32 pad78;                         /* +0x78 */
    u32 opt_flags;                     /* +0x7c */
} FaG2dRenderer;

typedef struct FaG2dRndStackState {
    u32 pad00;
    u32 flip_enabled;
    FaG2dRenderer *renderer;
    u32 stack_pos;
} FaG2dRndStackState;

typedef struct FaG2dFlipMtxBlock {
    u16 affine_idx;
    u16 pad02;
    u32 draw_slot;
    u32 m00, m01, m10, m11, tx, ty;
} FaG2dFlipMtxBlock;

typedef struct FaG2dMtxCacheTable {
    u16 cur_idx;
    u16 pad02;
    void *ptrs[256];
    u32 enabled;
} FaG2dMtxCacheTable;

typedef struct FaG2dMtxSlotMap {
    u16 cache_idx;
    u16 pad[3];
} FaG2dMtxSlotMap;

typedef struct FaG2dMtxCacheElem {
    u32 words[8];
} FaG2dMtxCacheElem;

extern FaG2dRndStackState DAT_02104754;
extern u32 DAT_02104764[];
extern FaG2dMtxSlotMap DAT_021047e4[];
extern FaG2dMtxSlot DAT_021048e4[];
extern FaG2dMtxCacheElem DAT_02104ee4[];
extern FaG2dMtxCacheTable DAT_021052e4;
extern FaG2dFlipMtxBlock DAT_020f66d4;
#define g_FaG2dStack                    DAT_02104754
#define g_FaG2dFlipFlags                DAT_02104764
#define g_FaG2dSlotMap                  DAT_021047e4
#define g_FaG2dMtxStack                 DAT_021048e4
#define g_FaG2dCachePool                DAT_02104ee4
#define g_FaG2dCacheTable               DAT_021052e4
#define g_FaG2dFlipBlock                DAT_020f66d4

typedef struct FaG2dVec2 {
    s32 x;
    s32 y;
} FaG2dVec2;

typedef struct FaG2dMtx22 {
    s32 m00, m01;
    s32 m10, m11;
} FaG2dMtx22;

typedef struct FaG2dMtx32 {
    FaG2dMtx22 mtx;
    FaG2dVec2 trans;
} FaG2dMtx32;

typedef struct FaG2dOamMtxCache {
    FaG2dMtx22 mtx;
    u16 affine_idx[4][2];
} FaG2dOamMtxCache;

typedef union FaGxOamAttr {
    struct {
        u32 y : 8;
        u32 rs_mode : 2;
        u32 obj_mode : 2;
        u32 mosaic : 1;
        u32 color_mode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rs_param : 3;
        u32 flip_h : 1;
        u32 flip_v : 1;
        u32 size : 2;
        u32 char_no : 10;
        u32 priority : 2;
        u32 color_param : 4;
        u32 pad16 : 16;
    };
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 attr3;
    };
    struct {
        u32 attr01;
        u32 attr23;
    };
} FaGxOamAttr;

typedef struct FaG2dTexAttr {
    u32 tex_size_s;
    u32 tex_size_t;
    u32 fmt;
    u32 pltt_use;
    u32 pltt_color0;
    u32 mapping_type;
} FaG2dTexAttr;

typedef struct FaG2dSpriteUvOut {
    s32 u0, v0, u1, v1;
    s32 sx, sy;
} FaG2dSpriteUvOut;

typedef struct FaG2dRndCore {
    u8 pad00[0x10];
    u32 base_tex;
    u8 pad14[0x08];
    int (*register_oam)(FaGxOamAttr *, u32, int);
    u32 (*register_affine)(const FaG2dMtx22 *);
    u32 flip_flag;
    FaG2dOamMtxCache *mtx_cache;
    FaG2dMtx32 *mtx32;
    u32 draw_enable;
    u32 pad34;
    FaGxOamAttr temp_oam;
} FaG2dRndCore;

typedef struct FaG2dCoreSurface {
    FaG2dVec2 view_pos;
    u8 pad08[0x0c];
    u32 surface_type;
    u8 pad18[0x08];
    void (*before_draw_oam)(FaG2dRndCore *, const void *, u16);
    void (*after_draw_oam)(FaG2dRndCore *, const void *, u16);
} FaG2dCoreSurface;

typedef struct FaG2dCellOam {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} FaG2dCellOam;

typedef struct FaG2dCellData {
    u16 num_oam_attrs;
    u16 cell_attr;
    FaG2dCellOam *oam_array;
} FaG2dCellData;

typedef void (*FaG2dUvAdjustFn)(s32 *, s32 *, s32 *, s32 *, u32, u32);
extern const u16 UNK_020ebe34[3][4];
extern const u16 UNK_020ebe1c[3][4];
extern const u32 UNK_020ebe5c[];
extern const u32 UNK_020ebe7c[3][4];
extern const u32 UNK_020ebeac[3][4];
extern const u32 UNK_020ebe54[];
extern FaG2dUvAdjustFn UNK_021056f8;
extern FaG2dRndCore *DAT_02105718;
extern FaG2dMtx32 DAT_020ebf7c;
extern const u16 DAT_020ebe34[3][4];
extern const u16 DAT_020ebe1c[3][4];

#define g_FaOamWidthTblUnk              UNK_020ebe34
#define g_FaOamHeightTblUnk             UNK_020ebe1c
#define g_FaTexWidthBlocks              UNK_020ebe5c
#define g_FaTexSizeSTbl                 UNK_020ebe7c
#define g_FaTexSizeTTbl                 UNK_020ebeac
#define g_FaOamColorFmtTbl              UNK_020ebe54
#define g_FaG2dUvAdjustHook             UNK_021056f8
#define g_FaG2dRndCore                  DAT_02105718
#define g_FaG2dIdentityMtx32            DAT_020ebf7c
#define g_FaOamWidthTbl                 DAT_020ebe34
#define g_FaOamHeightTbl                DAT_020ebe1c

#define FA_OAM_SHAPE(oam)               ((oam)->attr01 & 0xc000c000u)
#define FA_OAM_WIDTH(shape)             (g_FaOamWidthTbl[(s32)((shape) & 0xc000) >> 14][((shape) & 0xc0000000u) >> 30])
#define FA_OAM_HEIGHT(shape)            (g_FaOamHeightTbl[(s32)((shape) & 0xc000) >> 14][((shape) & 0xc0000000u) >> 30])
static inline u32 FaG2d_GetOamShape(const FaGxOamAttr *oam) { return oam->attr01 & 0xc000c000u; }
static inline s32 FaG2d_GetOamSizeXUnk(u32 shape) { return g_FaOamWidthTblUnk[(s32)(shape & 0x0000c000u) >> 14][(shape & 0xc0000000u) >> 30]; }
static inline s32 FaG2d_GetOamSizeYUnk(u32 shape) { return g_FaOamHeightTblUnk[(s32)(shape & 0x0000c000u) >> 14][(shape & 0xc0000000u) >> 30]; }
static inline int FaG2d_CoreIsAffine(const FaG2dRndCore *core) { return (!core->flip_flag && core->mtx_cache) ? 1 : 0; }

/* --- NNS_G3d (FUN_02019ab8, FUN_0201a4ec..FUN_0201c5fc) --- */
typedef struct FaG3dJntAnmResult {
    u32 flag;
    int scale[3];
    int scale_ex0[3];
    int scale_ex1[3];
    int rot[9];
    int trans[3];
} FaG3dJntAnmResult;

typedef struct FaG3dAnmObj {
    u32 header;
    int ratio;
    u32 pad08;
    void (*calc_jnt)(void *, struct FaG3dAnmObj *, u32);
    struct FaG3dAnmObj *next;
    u32 pad14;
    u8 priority;
    u8 num_map_data;
    u16 map_data[1];
} FaG3dAnmObj;

typedef struct FaG3dMatAnmResult {
    u32 flag;
    u32 prm_mat_color0;
    u32 prm_mat_color1;
    u32 prm_polygon_attr;
    u32 prm_tex_image;
    u32 prm_tex_pltt;
    s32 scale_s;
    s32 scale_t;
    s16 sin_r;
    s16 cos_r;
    s32 trans_s;
    s32 trans_t;
    u16 orig_width;
    u16 orig_height;
    s32 mag_w;
    s32 mag_h;
} FaG3dMatAnmResult;

typedef struct FaG3dResDict {
    u8 revision;
    u8 num_entry;
    u16 size_dict_blk;
    u16 dummy_;
    u16 ofs_entry;
} FaG3dResDict;

typedef struct FaG3dResDictEntryHdr {
    u16 size_unit;
    u16 ofs_name;
} FaG3dResDictEntryHdr;

typedef struct FaG3dResMat {
    u16 ofs_tex_pltt_to_mat_list;
    u8 num_mat;
    u8 dummy;
    FaG3dResDict dict;
} FaG3dResMat;

typedef struct FaG3dResShp {
    FaG3dResDict dict;
} FaG3dResShp;

typedef struct FaG3dResMatData {
    u16 item_tag;
    u16 size;
    u32 diff_amb;
    u32 spec_emi;
    u32 poly_attr;
    u32 poly_attr_mask;
    u32 tex_image_param;
    u32 tex_image_param_mask;
    u16 tex_pltt_base;
    u16 flag;
    u16 orig_width;
    u16 orig_height;
    s32 mag_w;
    s32 mag_h;
} FaG3dResMatData;

typedef struct FaG3dResShpData {
    u16 item_tag;
    u16 size;
    u32 flag;
    u32 ofs_dl;
    u32 size_dl;
} FaG3dResShpData;

typedef struct FaG3dResMdl {
    u32 size;
    u32 ofs_sbc;
    u32 ofs_mat;
    u32 ofs_shp;
    u32 ofs_evp_mtx;
    u8 sbc_type;
    u8 scaling_rule;
    u8 tex_mtx_mode;
    u8 num_node;
    u8 num_mat;
    u8 num_shp;
    u8 first_unused_mtx_stack_id;
    u8 dummy_;
    s32 pos_scale;
    s32 inv_pos_scale;
} FaG3dResMdl;

typedef struct FaG3dRenderObj {
    u32 flag;
    FaG3dResMdl *res_mdl;
    void *anm_mat;
    void (*func_blend_mat)(FaG3dMatAnmResult *, void *, u32);
    void *anm_jnt;
    int (*func_blend_jnt)(FaG3dJntAnmResult *, void *, u32);
    u32 pad18[7];
    FaG3dJntAnmResult *rec_jnt_anm;
    FaG3dMatAnmResult *rec_mat_anm;
    u32 flag_mat_anm[2];
} FaG3dRenderObj;

typedef struct FaMtxFx43 {
    s32 _00, _01, _02;
    s32 _10, _11, _12;
    s32 _20, _21, _22;
    s32 _30, _31, _32;
} FaMtxFx43;

typedef struct FaMtxFx44 {
    s32 _00, _01, _02, _03;
    s32 _10, _11, _12, _13;
    s32 _20, _21, _22, _23;
    s32 _30, _31, _32, _33;
} FaMtxFx44;

typedef struct FaMtxFx33 {
    s32 _00, _01, _02;
    s32 _10, _11, _12;
    s32 _20, _21, _22;
} FaMtxFx33;

typedef struct FaG3dEvpMtx {
    FaMtxFx43 inv_m;
    FaMtxFx33 inv_n;
} FaG3dEvpMtx;

typedef struct FaG3dEvpCache {
    FaMtxFx44 m;
    FaMtxFx33 n;
} FaG3dEvpCache;

typedef void (*FaG3dSbcCallback)(void *);
typedef void (*FaG3dJntScaleFn)(FaG3dJntAnmResult *, const void *, const void *, u32);
typedef void (*FaG3dSendTexSrtFn)(const FaG3dMatAnmResult *);

typedef struct FaG3dRS {
    u8 *cmd;                                /* +0x00 */
    FaG3dRenderObj *render_obj;             /* +0x04 */
    u32 flag;                               /* +0x08 */
    u32 pad0c[4];                           /* +0x0c..+0x1b */
    FaG3dSbcCallback cb_mat;                /* +0x1c */
    FaG3dSbcCallback pad20;                 /* +0x20 */
    FaG3dSbcCallback cb_nodedesc;           /* +0x24 */
    FaG3dSbcCallback cb_bb;                 /* +0x28 */
    FaG3dSbcCallback cb_bby;                /* +0x2c */
    FaG3dSbcCallback pad30[3];              /* +0x30..+0x3b */
    FaG3dSbcCallback cb_envmap;             /* +0x3c */
    FaG3dSbcCallback cb_prjmap;             /* +0x40 */
    u32 pad44[19];                          /* +0x44..+0x8f */
    u8 cb_mat_timing;                       /* +0x90 */
    u8 pad91;                               /* +0x91 */
    u8 cb_nodedesc_timing;                  /* +0x92 */
    u8 cb_bb_timing;                        /* +0x93 */
    u8 cb_bby_timing;                       /* +0x94 */
    u8 pad95[3];                            /* +0x95..+0x97 */
    u8 cb_envmap_timing;                    /* +0x98 */
    u8 cb_prjmap_timing;                    /* +0x99 */
    u8 pad9a[0x13];                         /* +0x9a..+0xac */
    u8 current_mat;                         /* +0xad */
    u8 current_node_desc;                   /* +0xae */
    u8 padaf;                               /* +0xaf */
    FaG3dMatAnmResult *mat_anm_result;      /* +0xb0 */
    FaG3dJntAnmResult *jnt_anm_result;      /* +0xb4 */
    u32 padb8;                              /* +0xb8 */
    u32 is_mat_cached[2];                   /* +0xbc..+0xc3 */
    u32 padc4;                              /* +0xc4 */
    u8 *res_node_info;                      /* +0xc8 */
    FaG3dResMat *res_mat;                   /* +0xcc */
    u32 padd0[3];                           /* +0xd0..+0xdb */
    FaG3dJntScaleFn func_jnt_scale;         /* +0xdc */
    FaG3dSbcCallback func_jnt_sr;           /* +0xe0 */
    void (*func_tex_srt)(FaG3dMatAnmResult *); /* +0xe4 */
    FaG3dMatAnmResult tmp_mat_anm_result;   /* +0xe8..+0x11f */
    FaG3dJntAnmResult tmp_jnt_anm_result;   /* +0x120 */
} FaG3dRS;

typedef struct FaG3dEvpRS {
    u8 *cmd;                                /* +0x00 */
    FaG3dRenderObj *render_obj;             /* +0x04 */
    u8 pad[0xbc];                           /* +0x08..+0xc3 */
    volatile u32 is_evp_mtx_cached[8];      /* +0xc4..+0xe3 */
} FaG3dEvpRS;

typedef struct FaG3dGlb {
    u32 pad[0x25];
    u32 prm_mat_color0;
    u32 prm_mat_color1;
    u32 prm_polygon_attr;
} FaG3dGlb;

#ifdef FA_SELF_0201A4EC
extern FaG3dGlb UNK_0210571c;
extern u32 UNK_020ec044[];
extern FaG3dMatAnmResult UNK_02105984[];
#define g_FaG3dGlb                      UNK_0210571c
#define g_FaG3dMatColorMaskTbl          UNK_020ec044
#define g_FaG3dMatCache                 UNK_02105984
#endif

#if defined(FA_SELF_0201AFF8) || defined(FA_SELF_0201B300)
extern int DAT_0210571c[], DAT_02105768[];
extern int DAT_020f6834[], DAT_020f6840[];
extern char DAT_020f6808[], DAT_020f6810[], DAT_020f6804[];
extern int DAT_020f687c[], DAT_020f6888[], DAT_020f6858[];
extern char DAT_020f6850[], DAT_020f684c[];
#define g_FaG3dGlbWords                 DAT_0210571c
#define g_FaG3dGlbCamMtx                DAT_02105768
#define g_FaBbCmdTrans                  DAT_020f6834
#define g_FaBbCmdScale                  DAT_020f6840
#define g_FaBbCmdHdr                    DAT_020f6808
#define g_FaBbCmdBody                   DAT_020f6810
#define g_FaBbCmdFull                   DAT_020f6804
#define g_FaBbyCmdTrans                 DAT_020f687c
#define g_FaBbyCmdScale                 DAT_020f6888
#define g_FaBbyCmdRot                   DAT_020f6858
#define g_FaBbyCmdHdr                   DAT_020f6850
#define g_FaBbyCmdFull                  DAT_020f684c
#endif

#if defined(FA_SELF_0201BF0C) || defined(FA_SELF_0201C250)
extern u32 UNK_020f6794[];
extern u32 UNK_020f6798[];
extern u32 UNK_020f67a0[];
extern u32 UNK_020f67c4[];
extern u32 UNK_0210571c[];
extern u32 UNK_02105768[];
extern u32 UNK_021057d8[];
extern u32 UNK_021057fc[];
#define g_FaEnvMapCmdHdr                UNK_020f6794
#define g_FaPrjMapCmdParam              UNK_020f6798
#define g_FaEnvMapCmdParam              UNK_020f67a0
#define g_FaPrjMapTexMtx                UNK_020f67c4
#define g_FaG3dGlbU32                   UNK_0210571c
#define g_FaG3dGlbCamMtxU32             UNK_02105768
#define g_FaG3dGlbEffectMtxU32          UNK_021057d8
#define g_FaG3dGlbCamPosU32             UNK_021057fc
#endif

extern const u8 DAT_020ec064[9][4];
extern FaG3dEvpCache DAT_02106384[];
extern FaG3dSendTexSrtFn UNK_020f6784[];
#define g_FaG3dPivotAxisTbl             DAT_020ec064
#define g_FaG3dEvpCache                 DAT_02106384
#define g_FaG3dSendTexSrtTbl            UNK_020f6784
#define FA_EVP_MTX_PTR(mdl)             ((FaG3dEvpMtx *)((u8 *)(mdl) + (mdl)->ofs_evp_mtx))
#define FA_EVP_CACHE_M_AT(off)          ((FaMtxFx44 *)((u8 *)g_FaG3dEvpCache + (off)))
#define FA_EVP_CACHE_N_AT(off)          ((FaMtxFx33 *)((u8 *)&g_FaG3dEvpCache[0].n + (off)))

/* Cluster 3A function bridges */
#define FaStrm_ExecLoadTask             FUN_02010e80
#define FaG2d_DrawRendererCell          FUN_02013e0c
#define FaG2d_CalcOamTexUv              FUN_02014b98
#define FaG2d_DrawCellToOam             FUN_020160bc
#define FaG3d_BlendJntAnm               FUN_02019ab8
#define FaG3d_SbcCmdMat                 FUN_0201a4ec
#define FaG3d_SbcCmdNodeDesc            FUN_0201ab98
#define FaG3d_SbcCmdBillboard           FUN_0201aff8
#define FaG3d_SbcCmdBillboardY          FUN_0201b300
#define FaG3d_SbcCmdEvpMtx              FUN_0201b664
#define FaG3d_SbcCmdEnvMap              FUN_0201bf0c
#define FaG3d_DrawResMdlSimple          FUN_0201c5fc

/* Cluster 3A callees */
#define FaOs_LockMutex                  FUN_0206719c
#define FaOs_UnlockMutex                FUN_02067220
#define FaStrm_NotifyNext               FUN_02010d3c
#define FaG2d_FlushMtxCache             FUN_020138b0
#define FaG2d_SetupSoftwareSprite       FUN_02016830
#define FaG2d_SetCoreMtx32              FUN_0201683c
#define FaG2d_SetCoreMtxAndCache        FUN_020168a4
#define FaG2d_SetCoreFlip               FUN_020168bc
#define FaG2d_SetCoreSurface            FUN_020168c4
#define FaG2d_CoreIsFlipH               FUN_020168cc
#define FaG2d_CoreIsFlipV               FUN_020168e0
#define FaG2d_BeginCoreRender           FUN_020168f4
#define FaG2d_EndCoreRender             FUN_02016a00
#define FaG2d_CoreDrawCellFast          FUN_02016a64
#define FaG2d_CoreDrawCellSlot          FUN_02016b18
#define FaG2d_TransformOamAffine        FUN_02015dfc
#define FaG3d_GetInvCamMtx              FUN_0201985c
#define FaG3d_GetInvSrtMtx              FUN_020198f8
#define FaG3d_GetSrtMtx                 FUN_02019930
#define FaG3d_AccumJntScale             FUN_02019a48
#define FaG3d_GeFlushBuffer             FUN_0201c8a0
#define FaG3d_GeSendDL                  FUN_0201c920
#define FaG3d_GeBufferOpN               FUN_0201c9d4
#define FaG3d_GeGetMtx                  FUN_0201cab8
#define FaMtx_Copy43To44                FUN_0205b194
#define FaG3_LoadMtx43Or33              FUN_0205e550
#define FaG3_MultMtx43                  FUN_0205e56c
#define FaG3_MultMtx33                  FUN_0205e588
#define FaG3x_GetClipMtx                FUN_0205e8c4
#define FaG3x_GetVectorMtx              FUN_0205e8f4

extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern void FUN_02010d3c(FaStrmPlayer *player);
extern void FUN_020138b0(void);
extern void FUN_02016830(void *rnd, u32 a, u32 b);
extern void FUN_0201683c(void *mtx);
extern void FUN_020168a4(void *mtx, void *cache);
extern void FUN_020168bc(void *rnd, u32 flip);
extern void FUN_020168c4(void *rnd, void *surf);
extern u32 FUN_020168cc(FaG2dRndCore *core);
extern u32 FUN_020168e0(FaG2dRndCore *core);
extern void FUN_020168f4(void *rnd);
extern void FUN_02016a00(void);
extern void FUN_02016a64(u32 cell_ptr);
extern void FUN_02016b18(u32 cell_ptr, u32 slot);
extern void FUN_02015dfc(const FaG2dMtx22 *mtx, FaGxOamAttr *oam, const FaG2dVec2 *pos);
extern void *FUN_0201985c(void);
extern void *FUN_020198f8(void);
extern void *FUN_02019930(void);
extern void FUN_02019a48(void *dst, const void *src, int weight, u32 is_one);
extern void FUN_0201c8a0(void);
extern void FUN_0201c920(const void *dl, u32 size);
extern void FUN_0201c9d4(u32 op, const void *args, u32 count);
extern void FUN_0201cab8(void *mtx43, void *mtx33);
extern void FUN_0205b194(const void *src, void *dst);
extern void FUN_0205e550(const void *mtx);
extern void FUN_0205e56c(const FaMtxFx43 *mtx);
extern void FUN_0205e588(const FaMtxFx33 *mtx);
extern int FUN_0205e8c4(void *out_mtx);
extern int FUN_0205e8f4(void *out_mtx);
#ifdef FA_SELF_0201AB98
#pragma thumb on
extern void *FUN_020658f4(void *dest);
#pragma thumb off
#endif
#ifdef FA_SELF_02010E80
extern void FUN_020656b8(void *dest, int data, unsigned long size);
extern void FUN_02065774(void *src, void *dest, unsigned long size);
extern void FUN_0206740c(void *start_addr, unsigned long nbytes);
#endif

static inline void *FaG2d_GetRndCache(void)
{
    void *extra = 0;
    if (((!g_FaG2dStack.flip_enabled && g_FaG2dFlipBlock.affine_idx != 0xfffe) ? FA_G2D_TRUE : FA_G2D_FALSE) != 0) {
        if (g_FaG2dCacheTable.enabled) {
            extra = g_FaG2dCacheTable.ptrs[g_FaG2dCacheTable.cur_idx];
            if (!extra) {
                FaG2d_FlushMtxCache();
                extra = &g_FaG2dCachePool[g_FaG2dSlotMap[(u16)g_FaG2dStack.stack_pos].cache_idx];
                g_FaG2dCacheTable.ptrs[g_FaG2dCacheTable.cur_idx] = extra;
            }
        } else {
            FaG2d_FlushMtxCache();
            extra = &g_FaG2dCachePool[g_FaG2dSlotMap[(u16)g_FaG2dStack.stack_pos].cache_idx];
        }
    }
    return extra;
}

static inline void *FaG2d_GetRndMtx(void)
{
    if (g_FaG2dStack.flip_enabled) {
        g_FaG2dFlipBlock.tx = g_FaG2dMtxStack[g_FaG2dStack.stack_pos].tx;
        g_FaG2dFlipBlock.ty = g_FaG2dMtxStack[g_FaG2dStack.stack_pos].ty;
        return &g_FaG2dFlipBlock.m00;
    }
    return &g_FaG2dMtxStack[g_FaG2dStack.stack_pos];
}

static inline void FaG2d_DispatchCellDraw(u32 cell_ptr)
{
    u32 slot = g_FaG2dFlipBlock.draw_slot;
    if (((slot != ~0u) ? FA_G2D_TRUE : FA_G2D_FALSE) != 0)
        FaG2d_CoreDrawCellSlot(cell_ptr, slot);
    else
        FaG2d_CoreDrawCellFast(cell_ptr);
}

static inline void *FaG3d_GetDictDataByIdx(const FaG3dResDict *dict, u32 idx)
{
    if (dict && idx < dict->num_entry) {
        const FaG3dResDictEntryHdr *entry = (const FaG3dResDictEntryHdr *)((const u8 *)dict + dict->ofs_entry);
        return (void *)((const u8 *)entry + 4 + entry->size_unit * idx);
    }
    return 0;
}

static inline FaG3dResMat *FaG3d_GetResMat(const FaG3dResMdl *mdl)
{
    if (mdl && mdl->ofs_mat)
        return (FaG3dResMat *)((const u8 *)mdl + mdl->ofs_mat);
    return 0;
}

static inline FaG3dResShp *FaG3d_GetResShp(const FaG3dResMdl *mdl)
{
    if (mdl && mdl->ofs_shp)
        return (FaG3dResShp *)((const u8 *)mdl + mdl->ofs_shp);
    return 0;
}

static inline FaG3dResMatData *FaG3d_GetMatDataByIdx(const FaG3dResMat *mat, u32 idx)
{
    if (mat) {
        u32 *ofs = (u32 *)FaG3d_GetDictDataByIdx(&mat->dict, idx);
        if (ofs)
            return (FaG3dResMatData *)((const u8 *)mat + *ofs);
    }
    return 0;
}

static inline FaG3dResShpData *FaG3d_GetShpDataByIdx(const FaG3dResShp *shp, u32 idx)
{
    if (shp) {
        u32 *ofs = (u32 *)FaG3d_GetDictDataByIdx(&shp->dict, idx);
        if (ofs)
            return (FaG3dResShpData *)((const u8 *)shp + *ofs);
    }
    return 0;
}

static inline u8 *FaG3d_GetNodeDataByIdx(u8 *node_info, u32 idx)
{
    if (node_info) {
        u8 *entry = (u8 *)FaG3d_GetDictDataByIdx((const FaG3dResDict *)node_info, idx);
        if (entry)
            return node_info + *(int *)entry;
    }
    return 0;
}

static inline void FaG3d_GeMtxMode(u32 mode) { FaG3d_GeBufferOpN(0x10, &mode, 1); }

static inline void FaG3d_GeScale(s32 x, s32 y, s32 z)
{
    s32 vec[3];
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
    FaG3d_GeBufferOpN(0x1b, vec, 3);
}

static inline void FaG3d_GeTexCoord(s32 s, s32 t)
{
    u32 param = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
    FaG3d_GeBufferOpN(0x22, &param, 1);
}

static inline int FaG3d_CheckMatCb(FaG3dRS *rs) { return rs->cb_mat ? rs->cb_mat_timing : 0; }
static inline int FaG3d_RunMatCbStage(FaG3dRS *rs, int *timing, int target)
{
    if (*timing == target) {
        rs->flag &= ~0x40;
        rs->cb_mat(rs);
        if (target != 3)
            *timing = FaG3d_CheckMatCb(rs);
        return (int)(rs->flag & 0x40);
    }
    return 0;
}

static inline int FaG3d_RunEnvCbStage(FaG3dRS *rs, int *timing, int target)
{
    if (*timing == target) {
        rs->flag &= ~0x40;
        rs->cb_envmap(rs);
        if (target != 3)
            *timing = rs->cb_envmap ? rs->cb_envmap_timing : 0;
        return (int)(rs->flag & 0x40);
    }
    return 0;
}

/* ============================================================================
 * Cluster 3B: NitroSystem NNS_G3d PrjMap & Keyframe Animation Decoders
 * ========================================================================== */

#define FA_REG_MTX_PUSH                 FA_REG32(0x04000444u)
#define FA_REG_MTX_POP                  FA_REG32(0x04000448u)

typedef struct FaG3dResJntAnm {
    u32 pad0;
    u16 num_frame;
    u16 pad6;
    u32 flag;
    u32 ofs_array_rot3;
    u32 ofs_array_rot5;
    u16 ofs_tag[1];
} FaG3dResJntAnm;

typedef struct FaG3dFx16Pair {
    s16 a, b;
} FaG3dFx16Pair;

typedef struct FaG3dFx32Pair {
    s32 a, b;
} FaG3dFx32Pair;

typedef struct FaG3dJntAnmOut {
    u32 flag;
    u32 pad[9];
    s32 m00, m01, m02;
    s32 m10, m11, m12;
    s32 m20, m21, m22;
    s32 tx, ty, tz;
} FaG3dJntAnmOut;

typedef struct FaG3dActiveRS {
    void *cmd;
    u32 pad[54];
    void (*func_jnt_scale)(void *, void *, void *, u32);
} FaG3dActiveRS;

extern FaG3dActiveRS *DAT_02105980;
#define g_FaG3dActiveRS                 DAT_02105980
#define FA_CFX16_PTR(p)                 ((const s16 *)(p))
#define FA_CFX32_PTR(p)                 ((const s32 *)(p))
#define FA_CFX16_PAIR_PTR(p)            ((const FaG3dFx16Pair *)(p))
#define FA_CFX32_PAIR_PTR(p)            ((const FaG3dFx32Pair *)(p))
#define FA_RES_JNT_TAG_PTR(base, node)  ((u32 *)((char *)(base) + (base)->ofs_tag[(node)]))
#define FA_RES_JNT_ROT3_PTR(base)       ((void *)((char *)(base) + (base)->ofs_array_rot3))
#define FA_RES_JNT_ROT5_PTR(base)       ((void *)((char *)(base) + (base)->ofs_array_rot5))
#define FA_ANM_TRACK_SAMPLES(anm, ofs)  ((const u16 *)((anm) + (ofs)))
#define FA_ANM_PIVOT_PTR(anm)           ((const void *)((anm) + *(const u32 *)((anm) + 12)))
#define FA_ANM_PACKED_PTR(anm)          ((const void *)((anm) + *(const u32 *)((anm) + 16)))
#define FA_ANM_NUM_FRAME(anm)           (*(const u16 *)((anm) + 4))
#define FA_ANM_FLAG(anm)                (*(const u32 *)((anm) + 8))

/* Cluster 3B function bridges */
#define FaG3d_SbcCmdPrjMap              FUN_0201c250
#define FaG3d_CalcJntAnm                FUN_0201dc70
#define FaG3d_GetTransData              FUN_0201e024
#define FaG3d_GetTransDataInterp        FUN_0201e17c
#define FaG3d_GetScaleData              FUN_0201e2d8
#define FaG3d_GetScaleDataInterp        FUN_0201e4c0
#define FaG3d_GetRotData                FUN_0201e654
#define FaG3d_GetRotDataInterp          FUN_0201ea6c
#define FaG3d_SampleMatColorTrack       FUN_0201ef1c
#define FaG3d_SampleTexSrtTrack         FUN_0201f334
#define FaG3d_SampleTexRotTrack         FUN_0201f434

/* Cluster 3B callees */
#define FaG3d_SetDefaultTrans           FUN_0201d9c8
#define FaG3d_SetDefaultScale           FUN_0201da60
#define FaG3d_SetDefaultRot             FUN_0201daf0
#define FaG3d_DecodePackedRot           FUN_0201edb0

extern void FUN_0201d9c8(void *out);
extern void FUN_0201da60(void *out);
extern void FUN_0201daf0(void *out);
extern int FUN_0201edb0(int *out_rot, const void *pivot_tbl, const void *packed_tbl, u32 code);
#ifndef FA_SELF_0201E024
extern void FUN_0201e024(void *out_val, int frame, const void *track, const void *anm);
#endif
#ifndef FA_SELF_0201E17C
extern void FUN_0201e17c(void *out_val, int frame, const void *track, const void *anm);
#endif
#ifndef FA_SELF_0201E2D8
extern void FUN_0201e2d8(void *out_val, int frame, const void *track, const void *anm);
#endif
#ifndef FA_SELF_0201E4C0
extern void FUN_0201e4c0(void *out_val, int frame, const void *track, const void *anm);
#endif
#ifndef FA_SELF_0201E654
extern void FUN_0201e654(void *out_rot, int frame, const void *track, const void *anm);
#endif
#ifndef FA_SELF_0201EA6C
extern void FUN_0201ea6c(void *out_rot, int frame, const void *track, const void *anm);
#endif

static inline u32 FaG3d_PackTexCoord(int s, int t)
{
    s16 st = (s16)(s >> 8);
    s16 tt = (s16)(t >> 8);
    return ((u16)st) | (((u32)(u16)tt) << 16);
}

static inline void FaG3d_CrossRotRow2(int *rot)
{
    int x = (rot[1] * rot[5] - rot[2] * rot[4]) >> 12;
    int y = (rot[2] * rot[3] - rot[0] * rot[5]) >> 12;
    int z = (rot[0] * rot[4] - rot[1] * rot[3]) >> 12;
    rot[6] = x;
    rot[7] = y;
    rot[8] = z;
}

static inline void FaG3d_CrossVec3Fx(const int *a, const int *b, int *c)
{
    int x = (int)((a[1] * b[2] - a[2] * b[1]) >> 12);
    int y = (int)((a[2] * b[0] - a[0] * b[2]) >> 12);
    int z = (int)((a[0] * b[1] - a[1] * b[0]) >> 12);
    c[0] = x;
    c[1] = y;
    c[2] = z;
}

#ifdef FA_SELF_0201DC70
static inline void FaG3d_LoadTransTrack(s32 *out_val, int frame, u32 *track, FaG3dResJntAnm *anm, int interp)
{
    if (interp)
        FUN_0201e17c(out_val, frame, track, anm);
    else
        FUN_0201e024(out_val, frame, track, anm);
}

static inline void FaG3d_LoadScaleTrack(s32 *out_scale, s32 *out_inv, int frame, u32 *track, FaG3dResJntAnm *anm, int interp)
{
    s32 pair[2];
    if (interp)
        FUN_0201e4c0(pair, frame, track, anm);
    else
        FUN_0201e2d8(pair, frame, track, anm);
    *out_scale = pair[0];
    *out_inv = pair[1];
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ARM9_FINAL_A_H */
