/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 16D readable layer (0x020c6bd8..0x020eb948):
 *   - GameSpy Common / DArray / HashTable / Memory / Core (0x020c6bd8..0x020c830c)
 *   - GameSpy GP / GPI Presence & Messaging (0x020cb250..0x020d21ac)
 *   - GameSpy GT2 Transport & NATNeg (0x020d2ab4..0x020d5544)
 *   - GameSpy ServerBrowsing & GOA Crypt (0x020d6860..0x020d9d58)
 *   - DWC 3.1 Plus AC / BM / Account / Auth / NetCheck / Mem / Transport / Match (0x020dad30..0x020ea6c4)
 *   - ARM9 C++ Static Initializer Thunks (0x020eb410..0x020eb948)
 */
#ifndef PSZ_UPPER_V1_H
#define PSZ_UPPER_V1_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER_TO_S16(val)               ((s16)(val))
#define UPPER_ADDR_PTR(addr)            ((void *)(u32)(addr))

/* ---- Constants ---- */
#define GS_KEY16_BYTE_LEN               16u
#define GPI_ERROR_STRING_MAX_LEN        256u
#define GTI2_CONN_ALLOC_SIZE            160
#define GTI2_APP_MSG_KEEPALIVE_TYPE     7
#define GTI2_APP_MSG_KEEPALIVE_LEN      2
#define GTI2_TAGGED_PACKET_MAGIC        103
#define DWC_AC_ERR_UNSUPPORTED          (-6)
#define DWC_BM_WORK_BUFFER_SIZE         0x1ca0u
#define DWC_AUTH_STATE_STEP2            2
#define DWC_AUTH_STATE_STEP4            4
#define DWC_AUTH_STATE_STEP9            9
#define DWC_AUTH_STATE_STEP11           11
#define DWC_ACC_FLAG_SHIFT              11
#define DWC_ACC_FLAG_MASK               0x1fffffu
#define DWC_MEM_BLOCK_MAGIC             0x4457434du
#define DWC_MEM_DEFAULT_ALIGN           32
#define DWC_MEM_TYPE_DEFAULT            5
#define DWC_STATIC_CONFIG_ADDR          0x0211e5f4u
#define DWC_STATIC_CONFIG_SIZE          14u
#define STAGE_POS_DEFAULT_Y_FX32        1229u

/* ---- Shared struct layouts ---- */

typedef struct GsArray {
    s32 count;                          /* +0x00 */
} GsArray;

typedef struct GsAvailableCtx {
    u32 _pad00[11];                     /* +0x00..+0x2b */
    u32 ready;                          /* +0x2c */
} GsAvailableCtx;

typedef struct GsMemAllocatorTable {
    s32 reserved[2];                    /* +0x00..+0x07 */
    void *(*allocate)(u32);             /* +0x08 */
    void (*release)(void *);            /* +0x0c */
    void *(*resize)(void *, u32);       /* +0x10 */
} GsMemAllocatorTable;

typedef struct GsCoreContext {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    u32 state;                          /* +0x0c */
    u32 _pad10[4];                      /* +0x10..+0x1f */
    void *task_array;                   /* +0x20 */
} GsCoreContext;

typedef struct GpiConnection {
    u8 _pad00[0x5c8];                   /* +0x000..+0x5c7 */
    void *profile_table;                /* +0x5c8 */
} GpiConnection;

typedef struct Gti2Buffer {
    void *data;                         /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 len;                            /* +0x08 */
} Gti2Buffer;

typedef struct Gt2Socket {
    s32 handle;                         /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    u32 _pad08[6];                      /* +0x08..+0x1f */
    s32 user_data;                      /* +0x20 */
} Gt2Socket;

typedef struct Gt2Connection {
    s32 socket;                         /* +0x00 */
    s32 remote_ip;                      /* +0x04 */
    u16 remote_port;                    /* +0x08 */
    u16 _pad0a;                         /* +0x0a */
    u32 _pad0c[9];                      /* +0x0c..+0x2f */
    s32 user_data;                      /* +0x30 */
    u32 _pad34[8];                      /* +0x34..+0x53 */
    u32 in_buf_size;                    /* +0x54 */
    u32 in_buf_len;                     /* +0x58 */
} Gt2Connection;

typedef struct SbQueryQueue {
    s32 head;                           /* +0x00 */
    s32 tail;                           /* +0x04 */
    s32 count;                          /* +0x08 */
} SbQueryQueue;

typedef struct SbQueryEngine {
    u32 _pad00[10];                     /* +0x00..+0x27 */
    s32 user_data;                      /* +0x28 */
} SbQueryEngine;

typedef struct SbServer {
    s32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    u32 private_ip;                     /* +0x08 */
    u16 private_port;                   /* +0x0c */
    u16 _pad0e;                         /* +0x0e */
    s32 next;                           /* +0x10 */
    u8 flags;                           /* +0x14 */
    s8 split_num;                       /* +0x15 */
    u8 _pad16[6];                       /* +0x16..+0x1b */
    s32 ping;                           /* +0x1c */
    u32 _pad20;                         /* +0x20 */
    s32 user_data;                      /* +0x24 */
} SbServer;

typedef struct ServerBrowser {
    u8 _pad00[0x4c];                    /* +0x000..+0x04b */
    u8 server_list[0x6a4];              /* +0x04c..+0x6ef */
    u32 my_public_ip;                   /* +0x6f0 */
} ServerBrowser;

typedef struct SbServerList {
    u8 _pad00[0x6b0];                   /* +0x000..+0x6af */
    u32 user_data;                      /* +0x6b0 */
} SbServerList;

typedef struct DwcAcWork {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    u32 config_value;                   /* +0x0c */
} DwcAcWork;

typedef struct DwcBmRecord {
    u8 header[12];                      /* +0x00..+0x0b */
    u8 payload[4];                      /* +0x0c */
} DwcBmRecord;

typedef struct DwcAccData {
    u32 id_header;                      /* +0x00 */
    u32 low;                            /* +0x04 */
    u32 high;                           /* +0x08 */
} DwcAccData;

typedef struct DwcUserData {
    u8 _pad00[0x10];                    /* +0x00..+0x0f */
    DwcAccData login_id;                /* +0x10..+0x1b */
    u8 _pad1c[0x08];                    /* +0x1c..+0x23 */
    u32 gamecode;                       /* +0x24 */
} DwcUserData;

typedef struct DwcNetcheckWork {
    u8 _pad00[0x1004];                  /* +0x0000..+0x1003 */
    u32 status;                         /* +0x1004 */
} DwcNetcheckWork;

typedef struct DwcMemBlockHeader {
    u32 magic;                          /* +0x00 ('DWCM') */
    u32 size;                           /* +0x04 */
    u32 reserved[6];                    /* +0x08..+0x1f */
} DwcMemBlockHeader;

typedef struct DwcMemFuncPair {
    u32 free_fn;                        /* +0x00 */
    u32 alloc_fn;                       /* +0x04 */
} DwcMemFuncPair;

typedef struct DwcConnSlot {
    u8 bytes[8];                        /* +0x00..+0x07 */
} DwcConnSlot;

typedef struct DwcMatchWork {
    u32 _pad00[8];                      /* +0x00..+0x1f */
    u32 state_flag;                     /* +0x20 */
} DwcMatchWork;

/* ---- Global data bridges (preserve exact twin relocation symbols) ---- */
#define g_GsSocketState                 G_0211CEF4
#define g_GsAllocatorTable              DAT_0211cef4
#define g_GsCoreContext                 DAT_0211d048
#define g_GpiTempArgVal                 D_0211d084
#define g_GpiTempArgBuf                 DAT_0211d084
#define g_GpiTempPairBuf                data_0211d084
#define g_DwcAcStateTable               DAT_0211dbb4
#define g_DwcAuthCtrl                   G_0211DBCC
#define g_DwcAuthServer                 DAT_02100214
#define g_DwcNetcheckWork               DAT_0211dbfc
#define g_DwcMemFuncs                   DAT_0211dc94
#define g_DwcAidTable                   D_0211dcc4
#define g_DwcConnSlotTable              D_0211dd44
#define g_DwcGlobalState                G_0211DE50
#define g_DwcGlobalStatePtrs            DAT_0211de50
#define g_DwcTransportState             G_0211DE64
#define g_DwcStaticConfigBuf            DAT_0211e5f4
#define g_StaticCombatEffectReq         DAT_020f9220
#define g_StaticStagePosTuple           DAT_020faf54
#define g_StaticFieldChatSlot           DAT_0211a680
#define g_StaticFriendProfileCache      DAT_0211b3ec
#define g_StaticTagMessageSlot          DAT_020fcb70

extern s32 G_0211CEF4[];
extern GsMemAllocatorTable DAT_0211cef4;
extern GsCoreContext DAT_0211d048;
extern u32 D_0211d084;
extern u8 DAT_0211d084[];
extern u32 data_0211d084[];
extern DwcAcWork *DAT_0211dbb4[];
extern s32 G_0211DBCC[];
extern s32 DAT_02100214[];
extern DwcNetcheckWork *DAT_0211dbfc;
extern DwcMemFuncPair DAT_0211dc94;
extern s32 D_0211dcc4[];
extern DwcConnSlot D_0211dd44[];
extern s32 G_0211DE50[];
extern DwcMatchWork *DAT_0211de50[];
extern s32 G_0211DE64[];
extern u8 DAT_0211e5f4[];
extern u8 DAT_020f9220[];
extern u8 DAT_020faf54[];
extern u8 DAT_0211a680[];
extern u8 DAT_0211b3ec[];
extern u8 DAT_020fcb70[];

/* ---- External callee bridges ---- */
#define Upper_MemCmp                    FUN_020015ac
#define Upper_StrCaseCmp                FUN_020083f4
#define CombatEffectReq_Init            FUN_0204da50
#define Upper_OsSleep                   FUN_02066c68
#define StagePosTuple_InitY             FUN_02076c4c
#define FieldChatSlot_Clear             FUN_020963b0
#define FriendProfileCache_Clear        FUN_020c12fc
#define TagMessageSlot_Clear            FUN_020c4434
#define GsArray_Free                    FUN_020c6de0
#define GsTable_Lookup                  FUN_020c7290
#define GsSocket_CanReceive             FUN_020c7694
#define GsMem_Free                      FUN_020c7bec
#define Gpi_SetErrorStringLen           FUN_020d183c
#define Gti2_AcceptConnection           FUN_020d321c
#define Gti2_RejectConnection           FUN_020d3258
#define Gti2_SocketSendRaw              FUN_020d3288
#define Gti2_CloseConnection            FUN_020d33f0
#define Gti2_FreeConnection             FUN_020d3454
#define Gti2_DumpCallback               FUN_020d3600
#define Gti2_SendAppMessage             FUN_020d37d0
#define NatNeg_ProcessSocketInternal    FUN_020d5360
#define SbServer_TestFlags              FUN_020d85e8
#define SbServerList_GetCount           FUN_020d9024
#define SbServerList_GetServerAt        FUN_020d9030
#define DwcBm_ReadSection               FUN_020dc800
#define DwcAcc_TestFlagInternal         FUN_020dd244
#define DwcAcc_EncodeFriendKey          FUN_020dd528
#define DwcAcc_InitUserData             FUN_020dd588
#define DwcAcc_ValidateLoginId          FUN_020dd6a4
#define DwcAcc_IsValidFriendKey         FUN_020dd6c4
#define DwcAcc_QueryRecordInternal      func_020dd7d4
#define DwcAcc_ProcessRecordInternal    func_020dd7ec
#define DwcBase64_EncodeInternal        FUN_020e03ac
#define DwcMem_AllocAligned             FUN_020e05b8
#define DwcMatch_HandleEventInternal    FUN_020e8960
#define DwcTransport_SetDumpHandler     FUN_020e96ac
#define DwcTransport_SendPacket         FUN_020e9a10
#define DwcTransport_SetCallback        FUN_020e9a38

typedef s32 (*Gti2DumpCallbackFn)(void *, void *, u32, s32);

extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 count);
extern s32 FUN_020083f4(const char *lhs, const char *rhs);
extern u32 FUN_0204da50(void *req);
extern void FUN_02066c68(void *duration);
extern u32 FUN_02076c4c(void *pos, u32 y_value);
extern u32 FUN_020963b0(void *slot);
extern u32 FUN_020c12fc(void *cache);
extern u32 FUN_020c4434(void *slot);
extern void FUN_020c6de0(void *array);
extern s32 FUN_020c7290(void *table, void *key);
extern u32 FUN_020c7694(u32 descriptor);
extern void FUN_020c7bec(void *ptr);
extern void FUN_020d183c(void *conn, const char *message, u32 max_len);
extern s32 FUN_020d321c(void *conn, const void *callbacks);
extern void FUN_020d3258(void *conn, s32 reason, s32 len, ...);
extern s32 FUN_020d3288(void *conn, char *packet, u32 length);
extern void FUN_020d33f0(void *conn, s32 immediate);
extern void FUN_020d3454(void *conn);
extern s32 FUN_020d3600(void *conn, void *buf, u32 len, s32 send_flag);
extern s32 FUN_020d37d0(void *conn, s32 msg_type, s32 msg_len);
extern s32 FUN_020d5360(s32 sock, void *state);
extern u32 FUN_020d85e8(void *server, u32 flags);
extern s32 FUN_020d9024(void *server_list);
extern void *FUN_020d9030(void *server_list, s32 index);
extern u32 FUN_020dc800(const void *src, void *dst);
extern u32 FUN_020dd244(void *record);
extern u32 FUN_020dd528(u32 record, u32 gamecode, u32 output);
extern void FUN_020dd588(void *userdata, s32 gamecode);
extern u32 FUN_020dd6a4(const void *login_id);
extern u32 FUN_020dd6c4(void *key);
extern u32 func_020dd7d4(void *record);
extern void func_020dd7ec(void *record);
extern s32 FUN_020e03ac(const void *input, u32 length, void *output, u32 capacity);
extern void *FUN_020e05b8(s32 mem_type, u32 size, s32 alignment);
extern void FUN_020e8960(void *ctx);
extern s32 FUN_020e96ac(Gti2DumpCallbackFn callback);
extern void FUN_020e9a10(s32 aid, const void *data, s32 size, s32 flags);
extern void FUN_020e9a38(s32 aid, s32 callback);

/* ---- Batch 16D function symbol bridges (120 Thumb functions) ---- */

/* GameSpy Common / DArray / Memory / Core */
#define GsCommon_CheckInitialized       FUN_020c6bd8
#define GsArray_GetLength               FUN_020c6e0c
#define GsSocket_GetLastError           FUN_020c75a8
#define GsSocket_StartUp                FUN_020c781c
#define GsSocket_ShutDown               FUN_020c7820
#define GsThread_SleepMs                FUN_020c7864
#define GsMem_Alloc                     FUN_020c7bcc
#define GsMem_Realloc                   FUN_020c7bdc
#define GsCore_GetContext               FUN_020c7e54
#define GsCore_FreeTaskArray            FUN_020c7e5c
#define GsCommon_CompareKey16           FUN_020c7e68
#define GsCore_GetState                 FUN_020c830c

/* GameSpy GP / GPI */
#define Gpi_ParseNoOp                   FUN_020cb250
#define Gpi_ShutdownHookNoOp            FUN_020cf4c4
#define Gpi_CompareProfileId            FUN_020cf550
#define Gpi_FindProfileByKey            FUN_020cf8a0
#define Gpi_SetErrorString              FUN_020d1b74
#define Gpi_StoreTempArg                FUN_020d1ec4
#define Gpi_StoreTempPair               FUN_020d1ed4
#define Gpi_CanReceiveOnSocket          FUN_020d21ac

/* GameSpy GT2 & NATNeg */
#define Gti2_GetBufferFreeSpace         FUN_020d2ab4
#define Gt2_SetSocketData               FUN_020d34f4
#define Gt2_Accept                      FUN_020d34fc
#define Gt2_Reject                      FUN_020d3504
#define Gt2_CloseConnectionHard         FUN_020d36d4
#define Gt2_GetConnectionSocket         FUN_020d3730
#define Gt2_GetSocketPort               FUN_020d3734
#define Gt2_GetRemoteIP                 FUN_020d3738
#define Gt2_GetRemotePort               FUN_020d373c
#define Gt2_GetIncomingBufferSize       FUN_020d3740
#define Gt2_GetIncomingBufferFreeSpace  FUN_020d3744
#define Gt2_GetSocketHandle             FUN_020d374c
#define Gt2_SetConnectionData           FUN_020d3750
#define Gti2_WriteShortBE               FUN_020d37bc
#define Gti2_CompareSeqNum              FUN_020d37c8
#define Gti2_SendKeepAlive              FUN_020d3828
#define Gti2_SendUnreliablePacket       FUN_020d4078
#define Gti2_SendTaggedPacket           FUN_020d4aa4
#define Gti2_FreeConnectionSlot         FUN_020d4bb4
#define Gti2_SetSocketUserData          FUN_020d4d90
#define Gti2_AllocConnection            FUN_020d4d94
#define Gti2_SocketNoOp                 FUN_020d535c
#define NatNeg_ProcessSocket            FUN_020d5544

/* GameSpy ServerBrowsing & GOA Crypt */
#define GoaCrypt_SwapByte               FUN_020d6860
#define SbQueryQueue_Reset              FUN_020d7a44
#define SbQueryEngine_SetUserData       FUN_020d7c34
#define SbServer_GetDefaultKeyCompare   FUN_020d7e8c
#define SbKey_CompareIndirect           FUN_020d8078
#define SbKey_FreeIndirect              FUN_020d8084
#define SbServer_GetPublicAddress       FUN_020d8244
#define SbServer_GetPublicPort          FUN_020d8260
#define SbServer_GetPrivateAddress      FUN_020d8278
#define SbServer_SetUserData            FUN_020d8294
#define SbServer_GetUserData            FUN_020d8298
#define SbServer_CheckFlagsPtr          FUN_020d8640
#define SbServer_GetPing                FUN_020d8664
#define SbServer_SetSplitNum            FUN_020d86cc
#define SbServer_SetPrivateEndpoint     FUN_020d86d0
#define SbServer_SetNext                FUN_020d86d8
#define SbServer_SetFlags               FUN_020d86dc
#define SbServer_GetFlags               FUN_020d86e0
#define ServerBrowser_GetServer         FUN_020d8b30
#define ServerBrowser_Count             FUN_020d8b3c
#define ServerBrowser_GetMyPublicIP     FUN_020d8b84
#define SbServerList_SetUserData        FUN_020d9d58

/* DWC 3.1 Plus (AC, BM, Account, Auth, NetCheck, Mem, Transport, Match) */
#define DwcAc_GetConfigValue            FUN_020dad30
#define DwcAc_ReturnErrUnsupported      FUN_020db87c
#define DwcBm_ReadPayloadSection        FUN_020dc734
#define DwcBm_GetWorkSize               FUN_020dcc3c
#define DwcAuth_SetStateStep2           FUN_020dd118
#define DwcAuth_SetStateStep4           FUN_020dd124
#define DwcAuth_SetStateStep9           FUN_020dd13c
#define DwcAuth_SetStateStep11          FUN_020dd148
#define DwcAcc_GetDataHigh              FUN_020dd1f4
#define DwcAcc_GetDataLow               FUN_020dd208
#define DwcAcc_SetDataHigh              FUN_020dd224
#define DwcAcc_SetDataPair              FUN_020dd228
#define DwcAcc_SetDataLow               FUN_020dd230
#define DwcAcc_GetFlagBits              FUN_020dd234
#define DwcAcc_TestFlag                 FUN_020dd2c8
#define DwcAcc_ValidateUserData         FUN_020dd6b8
#define DwcAcc_CheckFriendKey           FUN_020dd6d8
#define DwcAcc_CreateUserData           FUN_020dd6e0
#define DwcAcc_QueryRecord              FUN_020dd7cc
#define DwcAcc_ProcessRecord            FUN_020dd7e4
#define DwcAcc_EncodeUserFriendKey      FUN_020dd910
#define DwcAuth_SetServer               FUN_020dd9b8
#define DwcNetcheck_GetStatus           FUN_020df6a0
#define DwcMem_GetBlockHeader           FUN_020e0580
#define DwcMem_InitBlockHeader          FUN_020e0584
#define DwcMem_SetFunctions             FUN_020e05a0
#define DwcMem_Alloc                    FUN_020e05ac
#define DwcMem_AllocDefault             FUN_020e0650
#define DwcMem_AllocAlignedDefault      FUN_020e0680
#define DwcTransport_GetAidSlot         FUN_020e1664
#define DwcTransport_GetConnSlot        FUN_020e16c0
#define DwcTransport_NoOpHook           FUN_020e1708
#define DwcTransport_Send               FUN_020e1af8
#define DwcTransport_RegisterCallback   FUN_020e1d6c
#define DwcBase64_Encode                FUN_020e26a8
#define DwcLogin_ClearWorkPtr           FUN_020e2b78
#define DwcMatch_GetStateFlag           FUN_020e33c0
#define DwcMatch_EnableFlag             FUN_020e33cc
#define DwcMatch_DisableFlag            FUN_020e33d8
#define DwcMatch_UnusedHook             FUN_020e8dd0
#define DwcMatch_EventHookA             FUN_020e9138
#define DwcMatch_EventHookB             FUN_020e913c
#define DwcMatch_ReturnZero             FUN_020e91a8
#define DwcMatch_HandleEvent            FUN_020e91ac
#define DwcMatch_CleanupHook            FUN_020e92f4
#define DwcTransport_SetFlag            FUN_020e9610
#define DwcTransport_GetFlag            FUN_020e961c
#define DwcTransport_InstallGt2Dump     FUN_020e969c
#define DwcConfig_CopyToStaticBuf       FUN_020ea130
#define DwcConfig_GetStaticBuf          FUN_020ea6c4

/* ARM9 C++ Static Initializer Thunks */
#define StaticInit_CombatEffectReq      FUN_020eb410
#define StaticInit_StagePosTuple        FUN_020eb634
#define StaticInit_FieldChatSlot        FUN_020eb828
#define StaticInit_FriendProfileCache   FUN_020eb8fc
#define StaticInit_TagMessageSlot       FUN_020eb948

/* ---- Internal cross-target prototypes ---- */
extern void *FUN_020c7bcc(u32 size);
extern GsCoreContext *FUN_020c7e54(void);
extern s32 FUN_020d4aa4(void *conn, char *packet, u32 length);
extern void FUN_020d4d90(Gt2Socket *sock, s32 user_data);
extern void *FUN_020e05ac(s32 mem_type, u32 size);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V1_H */
