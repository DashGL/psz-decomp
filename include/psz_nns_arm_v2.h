/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 15B ARM-mode NitroSystem & NitroWiFi subsystems
 * (0x0202016c..0x0202fefc):
 *   - NNS_Gfd: VRAM transfer task queue, GX transfer wrappers, and linked-list
 *     texture & palette VRAM allocators (30 functions)
 *   - SOCL / SOC: Socket operations, active/trash socket lists, and public
 *     BSD-style socket/address/DNS API (39 functions)
 *   - CPS Crypto & BigInt: SSL session cache, MD5, SHA-1, RC4, 16-bit limb
 *     multi-precision RSA arithmetic, and MATH MD5 veneers (28 functions)
 *   - WCM: Wireless Connection Manager lifecycle, channel selection, notify &
 *     indication dispatch, AP list queries, and DCF receive hooks (23 functions)
 */
#ifndef PSZ_NNS_ARM_V2_H
#define PSZ_NNS_ARM_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free)
 * ========================================================================== */

#define NNS2_U8(x)                      ((u8)(x))
#define NNS2_U16(x)                     ((u16)(x))
#define NNS2_U32(x)                     ((u32)(x))
#define NNS2_S32(x)                     ((s32)(x))
#define NNS2_U64(x)                     ((u64)(x))
#define NNS2_PTR(x)                     ((void *)(x))
#define NNS2_FN_PTR(fn)                 ((void *)(fn))

#define NNS2_SWAP16(v)                  ((u16)((((v) >> 8) & 0xffu) | (((v) << 8) & 0xff00u)))
#define NNS2_SWAP32(v)                  ((((v) >> 24) & 0xffu) | (((v) >> 8) & 0xff00u) | \
                                         (((v) << 8) & 0xff0000u) | (((v) << 24) & 0xff000000u))

#define NNS2_PACK_TEX_KEY(addr, aligned, is4x4) \
    ((((aligned) >> 4) << 16) | (((addr) << 13) >> 16) | ((is4x4) << 31))
#define NNS2_TEX_KEY_ADDR(key)          (((key) & 0xffffu) << 3)
#define NNS2_TEX_KEY_SIZE(key)          ((((key) & 0x7fff0000u) >> 16) << 4)
#define NNS2_TEX_KEY_IS4X4(key)         (((key) & 0x80000000u) >> 31)
#define NNS2_PLTT_KEY_ADDR(key)         (((u32)(u16)(key)) << 3)
#define NNS2_PLTT_KEY_SIZE(key)         ((((key) & 0xffff0000u) >> 16) << 3)
#define NNS2_LAST_BLOCK_NEXT_PTR(base, cnt) (*(NnsGfdLnkVramBlock **)((char *)((base) + (cnt)) - 4))
#define NNS2_BOOL_INV_ENUM(cond)        ((cond) ? NNS2_BOOL_TRUE : NNS2_BOOL_FALSE)
#define NNS2_BOOL_ENUM(cond)            ((cond) ? NNS2_BOOL_TRUE : NNS2_BOOL_FALSE)
#define NNS2_ROTATE_LEFT_1(x)           (((x) << 1) | ((x) >> 31))
#define NNS2_READ_BE32(src, off)        (((u32)(src)[(off)] << 24) | ((u32)(src)[(off) + 1] << 16) | \
                                         ((u32)(src)[(off) + 2] << 8) | (u32)(src)[(off) + 3])
#define NNS2_SHIFT_LIMB_HIGH64(limb)    ((u64)(limb) << 32)
#define NNS2_SOCK_IS_VALID_HANDLE(h)    ((s32)(h) >= 0)
#define NNS2_SOC_IS_NONPOS_HANDLE(h)    ((s32)(h) <= 0)
#define NNS2_SOCK_HANDLE_TO_PTR(h)      ((SoclSocket *)(h))
#define NNS2_SOC_FREE_ERR(ok)           ((ok) ? 0 : 1)
#define NNS2_SOC_FCNTL_FLAG_VAL(b)      ((b) ? 0 : SOC_O_NONBLOCK)
#define NNS2_WCM_FLAG_TO_BOOL(v)        ((v) != 0 ? 1 : 0)
#define NNS2_SOCKADDR_PTR(p)            ((SocSockAddrIn *)(p))

enum {
    NNS2_BOOL_FALSE = 0,
    NNS2_BOOL_TRUE  = 1
};

/* ============================================================================
 * Domain Constants
 * ========================================================================== */

/* NNS_Gfd linked-list VRAM manager constants */
#define NNS_GFD_TEX_ALLOC_MIN_BYTES     16u
#define NNS_GFD_TEX_ALLOC_ALIGN_MASK    15u
#define NNS_GFD_TEX_ALLOC_MAX_BYTES     0x7fff0u
#define NNS_GFD_FREE_OK                 0
#define NNS_GFD_FREE_ERR_FAILED         1
#define NNS_GFD_FREE_ERR_INVALID_KEY    2
#define NNS_GFD_BLOCK_SIZE_SHIFT        4

/* NitroWiFi SOCL / SOC constants */
#define SOC_AF_INET                     2
#define SOC_SOCK_STREAM                 1
#define SOC_F_GETFL                     3
#define SOC_F_SETFL                     4
#define SOC_O_NONBLOCK                  4
#define SOC_INET_ADDRSTRLEN             0x10
#define SOC_EWOULDBLOCK                 (-6)
#define SOC_ENOBUFS                     (-0x21)
#define SOC_ENETRESET                   (-39)
#define SOC_EINVAL                      (-1)
#define SOCL_FLAGMODE_TCP               0
#define SOCL_FLAGMODE_UDP               1
#define SOCL_FLAGMODE_UDPSEND           2
#define SOCL_FLAGMODE_ICMP              3
#define SOCL_FLAGMODE_SSL               4
#define SOCL_FLAGBLOCK_NOBLOCK          0
#define SOCL_FLAGBLOCK_BLOCK            1
#define SOCL_FLAGBLOCK_NORESULT         2
#define SOCL_READ_NOBLOCK_BIT           1
#define SOCL_HOSTID_POLL_MS             10
#define SOCL_STATE_MASK                 3
#define SOCL_STATE_CONNECTING           1
#define OS_PROCMODE_IRQ                 0x12

/* NitroWiFi CPS Crypto constants */
#define CPS_SSL_SESSION_CACHE_PTR       ((void *)0x02108a88u)
#define CPS_SSL_SESSION_CACHE_BYTES     368
#define CPS_MD5_CTX_BYTES               0x58
#define CPS_MD5_DIGEST_BYTES            0x10
#define CPS_MD5_PAD_THRESHOLD           0x38
#define CPS_MD5_PAD_BLOCK_EXT           0x78
#define CPS_MD5_IV_A                    0x67452301u
#define CPS_MD5_IV_B                    0xefcdab89u
#define CPS_MD5_IV_C                    0x98badcfeu
#define CPS_MD5_IV_D                    0x10325476u
#define CPS_SHA1_CTX_BYTES              0x5c
#define CPS_SHA1_DIGEST_BYTES           0x14
#define CPS_SHA1_SSL_PAD_BYTES          0x2c
#define CPS_SHA1_IV_A                   0x67452301u
#define CPS_SHA1_IV_B                   0xefcdab89u
#define CPS_SHA1_IV_C                   0x98badcfeu
#define CPS_SHA1_IV_D                   0x10325476u
#define CPS_SHA1_IV_E                   0xc3d2e1f0u
#define CPS_RC4_SBOX_SIZE               256
#define CPS_BIGINT_SIGN_BIT             0x8000u

/* NitroWiFi WCM constants */
#define WCM_PHASE_NULL                  0
#define WCM_PHASE_WAIT                  1
#define WCM_PHASE_DCF_PRE               8
#define WCM_PHASE_DCF                   9
#define WCM_PHASE_IRREGULAR             10
#define WCM_PHASE_FATAL_ERROR           11
#define WCM_PHASE_TERMINATING           12
#define WCM_DEFAULT_CHANNEL_MASK        0x00aaa082u
#define WCM_CHANNEL_COUNT               13
#define WCM_KEEPALIVE_ALARM_TICKS       0x022f5341
#define WCM_WM_ERR_OPERATING            2
#define WCM_NOTIFY_RESULT_FAILURE       7
#define WCM_NOTIFY_ERR_RESET            0x610
#define WCM_IND_TYPE_BEACON_LOST        8
#define WCM_IND_STATE_DISCONNECTED      0x16
#define WCM_IND_REASON_LINK_LOST        0x25
#define WCM_APLIST_HEADER_BYTES         0x0cu
#define WCM_RESULT_SUCCESS              0
#define WCM_RESULT_FAILURE              1

/* ============================================================================
 * Subsystem 1: NitroSystem GFD (NNS_Gfd) Types
 * ========================================================================== */

typedef void (*NnsGfdVramTransferFn)(const void *src, u32 dst_addr, u32 byte_len);

typedef struct NnsGfdVramTransferTask {
    u32 transfer_type;                  /* +0x00: index into transfer dispatch table */
    const void *src_addr;               /* +0x04: source main-memory address */
    u32 dst_addr;                       /* +0x08: destination VRAM offset */
    u32 byte_len;                       /* +0x0c: byte count to transfer */
} NnsGfdVramTransferTask;               /* 0x10 bytes */

typedef struct NnsGfdVramTransferTaskQueue {
    NnsGfdVramTransferTask *tasks;      /* +0x00: ring buffer base */
    u32 capacity;                       /* +0x04: max tasks in ring */
    u16 front_idx;                      /* +0x08: dequeue index */
    u16 rear_idx;                       /* +0x0a: enqueue index */
    u16 count;                          /* +0x0c: active queued tasks */
    u16 _pad0e;                         /* +0x0e */
} NnsGfdVramTransferTaskQueue;          /* 0x10 bytes */

typedef struct NnsGfdVramTransferManager {
    NnsGfdVramTransferTaskQueue queue;  /* +0x00..+0x0f */
    u32 total_bytes;                    /* +0x10: sum of pending task byte_len */
} NnsGfdVramTransferManager;            /* 0x14 bytes */

typedef struct NnsGfdLnkVramBlock {
    u32 addr;                           /* +0x00: start offset in VRAM */
    u32 size;                           /* +0x04: block byte size */
    struct NnsGfdLnkVramBlock *prev;    /* +0x08 */
    struct NnsGfdLnkVramBlock *next;    /* +0x0c */
} NnsGfdLnkVramBlock;                   /* 0x10 bytes */

typedef u32 (*NnsGfdFuncAllocTexVram)(u32 byte_len, u32 is_4x4);
typedef s32 (*NnsGfdFuncFreeTexVram)(u32 tex_key);
typedef u32 (*NnsGfdFuncAllocPlttVram)(u32 byte_len, u32 is_4pltt, u32 opt);
typedef u32 (*NnsGfdFuncFreePlttVram)(u32 pltt_key);

typedef struct NnsGfdLnkTexVramManager {
    NnsGfdLnkVramBlock *free_list_normal; /* +0x00 */
    NnsGfdLnkVramBlock *free_list_4x4;    /* +0x04 */
    NnsGfdLnkVramBlock *node_pool_head;   /* +0x08 */
    u32 sz_byte;                          /* +0x0c */
    u32 sz_byte_for_4x4;                  /* +0x10 */
    u32 work_buf;                         /* +0x14 */
    u32 work_buf_size;                    /* +0x18 */
} NnsGfdLnkTexVramManager;

typedef struct NnsGfdLnkPlttVramManager {
    NnsGfdLnkVramBlock *free_list;        /* +0x00 */
    NnsGfdLnkVramBlock *node_pool_head;   /* +0x04 */
    u32 sz_byte;                          /* +0x08 */
    u32 work_buf;                         /* +0x0c */
    u32 work_buf_size;                    /* +0x10 */
} NnsGfdLnkPlttVramManager;

/* ============================================================================
 * Subsystem 2: NitroWiFi SOCL / SOC Types
 * ========================================================================== */

typedef struct SoclCmdPacket {
    void *handler;                      /* +0x00 */
    void *socket;                       /* +0x04 */
    void *reply_queue;                  /* +0x08 */
    s8 flag_mode;                       /* +0x0c */
    u8 flag_block;                      /* +0x0d */
    u16 _pad0e;                         /* +0x0e */
    s32 buffer;                         /* +0x10 */
    s32 buffer_len;                     /* +0x14 */
    s32 remote_port;                    /* +0x18 */
    s32 remote_ip;                      /* +0x1c */
} SoclCmdPacket;

typedef struct SoclRecvBuf {
    u32 _unk00;                         /* +0x00 */
    u16 data_len;                       /* +0x04 */
    u16 _pad06;                         /* +0x06 */
} SoclRecvBuf;

typedef struct SoclRecvPipe {
    u8 _pad00[0xf8];                    /* +0x00..+0xf7 */
    s32 consumed;                       /* +0xf8: bytes read but not yet acknowledged to CPS */
    u16 consumed_min;                   /* +0xfc: threshold to trigger async consume */
    u16 _padfe;                         /* +0xfe */
    u32 _unk100;                        /* +0x100 */
    SoclRecvBuf *udp_head;              /* +0x104: queued UDP datagram buffer */
} SoclRecvPipe;

typedef struct SoclSendPipe {
    u8 _pad00[0xf8];                    /* +0x00..+0xf7 */
    s32 ring_size;                      /* +0xf8 */
    void *ring_buf;                     /* +0xfc */
    volatile u16 write_idx;             /* +0x100 */
    volatile u16 read_idx;              /* +0x102 */
} SoclSendPipe;

typedef struct SoclSocket {
    u8 _pad00[0x44];                    /* +0x00..+0x43 */
    u32 cps_recv_len;                   /* +0x44 */
    u8 _pad48[0x1c];                    /* +0x48..+0x63 */
    SoclRecvPipe *recv_pipe;            /* +0x64 */
    SoclSendPipe *send_pipe;            /* +0x68 */
    u8 _pad6c[6];                       /* +0x6c..+0x71 */
    s8 flag_block;                      /* +0x72: 1 = blocking, 0 = non-blocking */
    s8 flag_mode;                       /* +0x73: SOCL_FLAGMODE_* */
    u8 _pad74[8];                       /* +0x74..+0x7b */
    struct SoclSocket *next;            /* +0x7c: intrusive list link */
} SoclSocket;

typedef struct SoclCmdCloseArg {
    void *handler;                      /* +0x00 */
    SoclSocket *socket;                 /* +0x04 */
} SoclCmdCloseArg;

typedef struct SocSockAddrIn {
    u16 family;                         /* +0x00 */
    u16 port;                           /* +0x02: network byte order */
    u32 addr;                           /* +0x04: network byte order */
} SocSockAddrIn;

typedef struct SocInAddr {
    u32 addr;                           /* +0x00: network byte order */
    u32 _pad04;
    u32 _pad08;
    u32 _pad0c;
} SocInAddr;

typedef struct SocResolverPair {
    u32 dns1;                           /* +0x00 */
    u32 dns2;                           /* +0x04 */
} SocResolverPair;

typedef struct SocMemAllocTable {
    u32 _pad00;                         /* +0x00 */
    void (*free_fn)(s32 id, void *ptr, u32 size);  /* +0x04 */
    u32 _pad08;                         /* +0x08 */
    u32 *(*alloc_fn)(s32 id, u32 size); /* +0x0c */
} SocMemAllocTable;

/* ============================================================================
 * Subsystem 3: NitroWiFi CPS Crypto Types (MD5 / SHA-1 / RC4)
 * ========================================================================== */

typedef struct CpsMd5Context {
    u32 state[4];                       /* +0x00..+0x0f */
    u32 bit_count[2];                   /* +0x10..+0x17 */
    u8 buffer[64];                      /* +0x18..+0x57 */
} CpsMd5Context;                        /* 0x58 bytes */

typedef struct CpsSha1Context {
    u32 state[5];                       /* +0x00..+0x13 */
    u32 count_hi;                       /* +0x14 */
    u32 count_lo;                       /* +0x18 */
    u8 buffer[64];                      /* +0x1c..+0x5b */
} CpsSha1Context;                       /* 0x5c bytes */

typedef struct CpsRc4Context {
    u8 x;                               /* +0x00 */
    u8 y;                               /* +0x01 */
    u8 sbox[CPS_RC4_SBOX_SIZE];         /* +0x02..+0x101 */
} CpsRc4Context;

/* ============================================================================
 * Subsystem 4: NitroWiFi WCM Types
 * ========================================================================== */

typedef struct WcmNotifyParam {
    u16 notify_id;                      /* +0x00 */
    u16 result;                         /* +0x02 */
    s32 extra0;                         /* +0x04 */
    s32 extra1;                         /* +0x08 */
    s32 extra2;                         /* +0x0c */
} WcmNotifyParam;

typedef void (*WcmNotifyCallback)(WcmNotifyParam *param);
typedef void (*WcmDcfRecvHook)(void *dst_mac, void *src_mac, void *payload, u32 len);

typedef struct WcmApListNode {
    u32 state;                          /* +0x00 */
    s32 index;                          /* +0x04 */
    struct WcmApListNode *prev;         /* +0x08 */
    struct WcmApListNode *next;         /* +0x0c */
    u8 bss_desc[4];                     /* +0x10: start of WMBssDesc */
    u8 bssid[6];                        /* +0x14: BSSID inside WMBssDesc */
} WcmApListNode;

typedef struct WcmApListHeader {
    s32 count;                          /* +0x00 */
    WcmApListNode *head;                /* +0x04 */
} WcmApListHeader;

typedef struct WcmWork {
    u8 _pad0000[0x2144];                /* +0x0000..+0x2143 */
    u8 bss_desc[6];                     /* +0x2144..+0x2149 */
    u16 ssid_len;                       /* +0x214a */
    u8 ssid[32];                        /* +0x214c..+0x216b */
    u8 _pad216c[0xf4];                  /* +0x216c..+0x225f */
    s32 phase;                          /* +0x2260: WCM_PHASE_* */
    u32 channel_mask;                   /* +0x2264 */
    u8 _pad2268[2];                     /* +0x2268..+0x2269 */
    u8 ap_list_locked;                  /* +0x226a */
    u8 reset_requested;                 /* +0x226b */
    u32 _unk226c;                       /* +0x226c */
    WcmApListHeader *ap_list_buf;       /* +0x2270 */
    s32 ap_list_size;                   /* +0x2274 */
    u32 _unk2278;                       /* +0x2278 */
    WcmNotifyCallback notify_cb;        /* +0x227c */
    s16 notify_id;                      /* +0x2280 */
    u16 _pad2282;                       /* +0x2282 */
    u8 _pad2284[0x48];                  /* +0x2284..+0x22cb */
    u8 keepalive_alarm[0x2c];           /* +0x22cc: OSAlarm */
} WcmWork;

typedef struct WcmWmIndication {
    u16 api_id;                         /* +0x00 */
    u16 err_code;                       /* +0x02 */
    u16 state;                          /* +0x04 */
    u16 reason;                         /* +0x06 */
} WcmWmIndication;

typedef struct WcmDcfState {
    u8 initialized;                     /* +0x00 */
    u8 _pad01[3];                       /* +0x01..+0x03 */
    u32 rx_count;                       /* +0x04 */
    u32 tx_count;                       /* +0x08 */
    u8 mutex[0x18];                     /* +0x0c..+0x23: OSMutex */
    u32 pending_flag;                   /* +0x24 */
    WcmDcfRecvHook recv_hook;           /* +0x28 */
} WcmDcfState;

typedef struct WcmDcfRxFrame {
    u8 _pad00[6];                       /* +0x00..+0x05 */
    u16 payload_len;                    /* +0x06 */
    u8 _pad08[16];                      /* +0x08..+0x17 */
    u8 src_mac[6];                      /* +0x18..+0x1d */
    u8 dst_mac[6];                      /* +0x1e..+0x23 */
    u8 _pad24[8];                       /* +0x24..+0x2b */
    u8 payload[4];                      /* +0x2c */
} WcmDcfRxFrame;

/* ============================================================================
 * Global Symbol Bridges (exact twin relocation symbol names preserved)
 * ========================================================================== */

/* NNS_Gfd globals */
#define k_GfdVramTransferTable          D_020ec0ac
#define g_GfdFuncAllocTexVram           DAT_020f6934
#define g_GfdFuncFreeTexVram            DAT_020f6938
#define g_GfdFuncAllocPlttVram          DAT_020f693c
#define g_GfdFuncFreePlttVram           DAT_020f6940
#define g_GfdVramTransferMgr            DAT_02107010
#define g_GfdVramTransferMgrInit        DAT_a_02107010
#define g_GfdTexVramMgr                 DAT_02107024
#define g_GfdTex4x4FreeList             DAT_02107028
#define g_GfdTexNodePool                DAT_0210702c
#define g_GfdPlttVramMgr                DAT_02107040
#define g_GfdPlttFreeListSlot           UNK_02107040
#define g_GfdPlttNodePool               DAT_02107044

extern NnsGfdVramTransferFn D_020ec0ac[];
extern NnsGfdFuncAllocTexVram DAT_020f6934;
extern NnsGfdFuncFreeTexVram DAT_020f6938;
extern NnsGfdFuncAllocPlttVram DAT_020f693c;
extern NnsGfdFuncFreePlttVram DAT_020f6940;
extern NnsGfdVramTransferManager DAT_02107010;
extern NnsGfdVramTransferManager DAT_a_02107010[];
extern NnsGfdLnkTexVramManager DAT_02107024;
extern NnsGfdLnkVramBlock *DAT_02107028;
extern NnsGfdLnkVramBlock *DAT_0210702c;
extern NnsGfdLnkPlttVramManager DAT_02107040;
extern NnsGfdLnkVramBlock *UNK_02107040;
extern NnsGfdLnkVramBlock *DAT_02107044;

/* SOCL / SOC globals */
#define k_SoclReadCallHandler           D_02026b1c
#define k_SoclConsumeCallHandler        D_02026cb8
#define k_SoclParamDefaultUdp           DAT_020f6970
#define k_SoclParamDefaultTcp           DAT_020f6988
#define k_SocIpv4FormatStr              DAT_020f69b8
#define g_CpsMyIpAddr                   DAT_021070a4
#define g_CpsDnsResolvers               D_021070b4
#define g_SoclCachedHostIp              DAT_02108884
#define g_SoclLinkState                 DAT_02108888
#define g_SoclActiveSocketList          DAT_021088ec
#define g_SoclTrashSocketList           DAT_021088f0
#define g_SoclTrashSocketHead           D_021088f0
#define g_SocMemAllocTable              DAT_021088f4
#define g_SocInetNtoABuf                D_0210896c

extern s32 D_02026b1c;
extern s32 D_02026cb8;
extern const char DAT_020f6970[];
extern const char DAT_020f6988[];
extern const char DAT_020f69b8[];
extern u32 DAT_021070a4;
extern SocResolverPair D_021070b4;
extern u32 DAT_02108884;
extern u32 DAT_02108888;
extern SoclSocket *DAT_021088ec[];
extern SoclSocket *DAT_021088f0[];
extern SoclSocket *D_021088f0;
extern SocMemAllocTable DAT_021088f4;
extern char D_0210896c[];

/* CPS Crypto globals */
#define k_Md5Padding                    DAT_020f6a74
#define k_Sha1Padding                   DAT_020f6bb4
#define k_Sha1SslPadding                FUN_020f6bb4

extern u8 DAT_020f6a74[];
extern u8 DAT_020f6bb4[];
extern const u8 FUN_020f6bb4[];

/* WCM globals */
#define g_WcmWork                       DAT_02108c0c
#define g_WcmWorkPtr                    D_02108c0c
#define g_WcmDcfState                   DAT_02108c10
#define g_WcmDcfStateRef                D_02108c10
#define g_WcmDcfMutex                   DAT_02108c1c

extern WcmWork *DAT_02108c0c;
extern WcmWork *D_02108c0c;
extern WcmDcfState DAT_02108c10;
extern WcmDcfState D_02108c10;
extern u8 DAT_02108c1c;

/* ============================================================================
 * Function Bridges & Prototypes — Batch 15B Owned Functions (120)
 * ========================================================================== */

/* --- Group 1: NitroSystem GFD (30 functions) --- */
#define NNSi_GfdDefaultAllocTexVram          FUN_0202016c
#define NNSi_GfdDefaultFreeTexVram           FUN_02020174
#define NNSi_GfdDefaultAllocPlttVram         FUN_0202017c
#define NNSi_GfdDefaultFreePlttVram          FUN_02020184
#define NNSi_GfdGetNextVramTransferTaskIdx   FUN_0202018c
#define NNSi_GfdIsVramTransferTaskQueueFull  FUN_020201ac
#define NNSi_GfdIsVramTransferTaskQueueEmpty FUN_020201c4
#define NNSi_GfdDoVramTransferTex            FUN_020201d8
#define NNSi_GfdDoVramTransferTexPltt        FUN_02020204
#define NNSi_GfdDoVramTransferClearImageColor FUN_02020230
#define NNSi_GfdDoVramTransferClearImageDepth FUN_02020254
#define NNSi_GfdDoVramTransferMainObjExtPltt FUN_02020308
#define NNSi_GfdDoVramTransferMainBgExtPltt  FUN_02020334
#define NNSi_GfdDoVramTransferSubObjExtPltt  FUN_02020408
#define NNSi_GfdDoVramTransferSubBgExtPltt   FUN_02020434
#define NNSi_GfdDoVramTransferTask           FUN_02020478
#define NNSi_GfdPushVramTransferTaskQueue    FUN_020204c0
#define NNSi_GfdPopVramTransferTaskQueue     FUN_0202051c
#define NNS_GfdInitVramTransferManager       FUN_02020558
#define NNS_GfdDoVramTransfer                FUN_0202057c
#define NNSi_GfdInitLnkVramMan               FUN_02020728
#define NNSi_GfdInitLnkVramBlockPool         FUN_02020734
#define NNSi_GfdAllocLnkVram                 FUN_020207dc
#define NNSi_GfdMergeAllFreeBlocks           FUN_02020930
#define NNS_GfdInitLnkTexVramManager         FUN_02020a4c
#define NNS_GfdAllocLnkTexVram               FUN_02020aa4
#define NNS_GfdFreeLnkTexVram                FUN_02020b34
#define NNS_GfdInitLnkPlttVramManager        FUN_02020dac
#define NNS_GfdFreeLnkPlttVram               FUN_02020ecc
#define NNS_GfdResetLnkPlttVramState         FUN_02020f10

extern s32 FUN_0202016c(void);
extern s32 FUN_02020174(void);
extern s32 FUN_0202017c(void);
extern s32 FUN_02020184(void);
extern u16 FUN_0202018c(NnsGfdVramTransferTaskQueue *queue, u32 idx);
extern s32 FUN_020201ac(NnsGfdVramTransferTaskQueue *queue);
extern s32 FUN_020201c4(NnsGfdVramTransferTaskQueue *queue);
extern void FUN_020201d8(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020204(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020230(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020254(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020308(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020334(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020408(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020434(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_02020478(NnsGfdVramTransferTask *task);
extern s32 FUN_020204c0(NnsGfdVramTransferTaskQueue *queue);
extern s32 FUN_0202051c(NnsGfdVramTransferTaskQueue *queue);
extern void FUN_02020558(NnsGfdVramTransferTask *tasks, u32 capacity);
extern void FUN_0202057c(void);
extern void FUN_02020728(NnsGfdLnkVramBlock **free_list);
extern NnsGfdLnkVramBlock *FUN_02020734(NnsGfdLnkVramBlock *pool, u32 block_count);
extern s32 FUN_020207dc(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 *out_addr, u32 byte_len);
extern void FUN_02020930(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool);
extern void FUN_02020a4c(u32 sz_byte, u32 sz_byte_4x4, u32 work_buf, u32 work_buf_size, s32 install_default);
extern u32 FUN_02020aa4(u32 byte_len, u32 is_4x4);
extern s32 FUN_02020b34(u32 tex_key);
extern void FUN_02020dac(u32 sz_byte, u32 work_buf, u32 work_buf_size, u32 install_default);
extern u32 FUN_02020ecc(u32 pltt_key);
extern void FUN_02020f10(void);

/* --- Group 2: NitroWiFi SOCL / SOC (39 functions) --- */
#define SOCL_ReadFrom                        FUN_020268e0
#define SOCLi_ReadCall                       FUN_02026ad0
#define SOCLi_ConsumeBuffer                  FUN_02026c6c
#define SOCLi_ConsumeBufferNow               FUN_02026cc8
#define SOCLi_GetSendBufferFreeSpace         FUN_020271f8
#define SOCLi_CloseCallBack                  FUN_020276a8
#define SOCL_IsClosed                        FUN_020276d8
#define SOCL_ClearTrashList                  FUN_02027a14
#define SOCL_GetHostByNameRaw                FUN_02027cc8
#define SOCL_SetResolver                     FUN_02027d14
#define SOCL_GetHostID                       FUN_02027d48
#define SOCL_GetRecvBufferLength             FUN_02027e80
#define SOCLi_RoundUp4                       FUN_02027ec8
#define SOCLi_SocketRegister                 FUN_02027ed4
#define SOCLi_SocketRegisterTrash            FUN_02027efc
#define SOCLi_SocketUnregister               FUN_02027f14
#define SOCLi_SocketFindInList               FUN_02027f48
#define SOCLi_SocketUnregisterTrash          FUN_02027f74
#define SOCL_SocketIsInvalid                 FUN_02027f8c
#define SOCL_SocketIsInTrash                 FUN_02027fc0
#define SOC_Socket                           FUN_02027fe4
#define SOC_Bind                             FUN_02028010
#define SOC_Connect                          FUN_0202803c
#define SOC_Recv                             FUN_02028098
#define SOC_RecvFrom                         FUN_020280bc
#define SOC_Send                             FUN_0202814c
#define SOC_SendTo                           FUN_02028170
#define SOC_Shutdown                         FUN_020281f4
#define SOC_Close                            FUN_02028200
#define SOC_GetHostID                        FUN_02028360
#define SOC_SetResolver                      FUN_02028398
#define SOC_Fcntl                            FUN_02028404
#define SOCi_Alloc                           FUN_02028454
#define SOCi_Free                            FUN_02028480
#define SOC_Cleanup                          FUN_02028620
#define SOC_InetNtoA                         FUN_0202862c
#define SOC_InetAtoN                         FUN_0202865c
#define SOC_InetNtoP                         FUN_020286ac
#define SOC_U32to4U8                         FUN_02028730

extern s32 FUN_020268e0(SoclSocket *sock, s32 buf, s32 len, s32 out_port, s32 out_ip, s32 flags);
extern s32 FUN_02026ad0(SoclSocket *sock, s32 buf, s32 len, s32 out_port, s32 out_ip);
extern s32 FUN_02026c6c(SoclSocket *sock);
extern s32 FUN_02026cc8(SoclSocket *sock);
extern s32 FUN_020271f8(SoclSocket *sock);
extern s32 FUN_020276a8(SoclCmdCloseArg *cmd);
extern s32 FUN_020276d8(SoclSocket *sock);
extern void FUN_02027a14(void);
extern u32 FUN_02027cc8(const void *host_name);
extern s32 FUN_02027d14(u32 dns1, u32 dns2);
extern u32 FUN_02027d48(void);
extern u32 FUN_02027e80(SoclSocket *sock);
extern u32 FUN_02027ec8(u32 byte_len);
extern void FUN_02027ed4(SoclSocket *sock);
extern void FUN_02027efc(SoclSocket *sock);
extern void FUN_02027f14(SoclSocket *sock);
extern SoclSocket **FUN_02027f48(SoclSocket **list_head, SoclSocket *target);
extern void FUN_02027f74(SoclSocket *sock);
extern s32 FUN_02027f8c(SoclSocket *sock);
extern s32 FUN_02027fc0(SoclSocket *sock);
extern s32 FUN_02027fe4(s32 domain, s32 sock_type);
extern s32 FUN_02028010(s32 sock_fd, SocSockAddrIn *addr);
extern s32 FUN_0202803c(s32 sock_fd, SocSockAddrIn *addr);
extern s32 FUN_02028098(s32 sock_fd, s32 buf, s32 len, s32 flags);
extern s32 FUN_020280bc(s32 sock_fd, s32 buf, s32 len, s32 flags, void *from_addr);
extern s32 FUN_0202814c(s32 sock_fd, s32 buf, s32 len, s32 flags);
extern s32 FUN_02028170(s32 sock_fd, s32 buf, s32 len, s32 flags, SocSockAddrIn *to_addr);
extern s32 FUN_020281f4(SoclSocket *sock);
extern s32 FUN_02028200(SoclSocket *sock);
extern u32 FUN_02028360(void);
extern s32 FUN_02028398(const u32 *dns1_net, const u32 *dns2_net);
extern s32 FUN_02028404(SoclSocket *sock, u32 cmd, u32 flags);
extern void *FUN_02028454(u32 size);
extern void FUN_02028480(u32 *user_ptr);
extern s32 FUN_02028620(void);
extern char *FUN_0202862c(SocInAddr in_addr);
extern s32 FUN_0202865c(const char *host_str, u32 *out_net_ip);
extern char *FUN_020286ac(s32 addr_family, const void *src_addr, char *dst_buf, u32 dst_len);
extern void FUN_02028730(u32 word, u8 *out_bytes);

/* --- Group 3: NitroWiFi CPS Crypto & BigInt (28 functions) --- */
#define CPS_ClearSslSessionCache             FUN_0202b96c
#define CPSi_Md5CopyBytes                    FUN_0202b988
#define CPSi_Md5CopyBlock                    FUN_0202b9a0
#define CPSi_Md5Init                         FUN_0202bdd4
#define CPSi_Md5Final                        FUN_0202bed4
#define CPSi_Sha1ExpandWord                  FUN_0202bf3c
#define CPSi_Sha1EncodeBE32                  FUN_0202bf80
#define CPSi_Sha1DecodeBE32                  FUN_0202bfc4
#define CPSi_Sha1Init                        FUN_0202c694
#define CPSi_Sha1Final                       FUN_0202c7a0
#define CPSi_Sha1FinalSslPad                 FUN_0202c808
#define CPSi_Rc4Init                         FUN_0202c838
#define CPSi_Rc4Crypt                        FUN_0202c8ac
#define CPSi_BigIntNormLen                   FUN_0202c918
#define CPSi_BigIntSign                      FUN_0202c940
#define CPSi_BigIntAddCarry                  FUN_0202ca0c
#define CPSi_BigIntNegate                    FUN_0202ca70
#define CPSi_BigIntSubBorrow                 FUN_0202cb58
#define CPSi_BigIntCompare                   FUN_0202cbc0
#define CPSi_BigIntAddCarryAt                FUN_0202cbf8
#define CPSi_BigIntMul                       FUN_0202cc2c
#define CPSi_BigIntMulU16                    FUN_0202ccd8
#define CPSi_BigIntLimbToHighU64             FUN_0202ce84
#define CPSi_BigIntFromBEBytes               FUN_0202d6c4
#define CPSi_BigIntToBEBytes                 FUN_0202d720
#define CPS_MathMd5Init                      FUN_0202d764
#define CPS_MathMd5Update                    FUN_0202d770
#define CPS_MathMd5GetHash                   FUN_0202d77c

extern void FUN_0202b96c(void);
extern void FUN_0202b988(void *dst, const void *src, u32 byte_len);
extern void FUN_0202b9a0(void *dst, const void *src, u32 byte_len);
extern void FUN_0202bdd4(CpsMd5Context *ctx);
extern void FUN_0202bed4(CpsMd5Context *ctx, void *out_digest);
extern u32 FUN_0202bf3c(u32 slot, u32 *schedule);
extern void FUN_0202bf80(u8 *out_bytes, const u32 *in_words, u32 byte_len);
extern u32 *FUN_0202bfc4(u32 *out_words, const u8 *in_bytes, u32 byte_len);
extern void FUN_0202c694(CpsSha1Context *ctx);
extern void FUN_0202c7a0(CpsSha1Context *ctx, void *out_digest);
extern void FUN_0202c808(CpsSha1Context *ctx, void *out_digest);
extern void FUN_0202c838(CpsRc4Context *ctx, const u8 *key, s32 key_len);
extern void FUN_0202c8ac(CpsRc4Context *ctx, u8 *data, s32 data_len);
extern u32 FUN_0202c918(const u16 *limbs, u32 limb_count);
extern s32 FUN_0202c940(const u16 *limbs, u32 limb_count);
extern void FUN_0202ca0c(u16 *dst, const u16 *src, u32 carry, s32 limb_count);
extern void FUN_0202ca70(u16 *limbs, s32 limb_count);
extern u16 *FUN_0202cb58(u16 *dst, const u16 *src, u32 borrow, s32 limb_count);
extern s32 FUN_0202cbc0(const u16 *lhs, const u16 *rhs, u32 limb_count);
extern u16 *FUN_0202cbf8(u16 *limbs, u32 carry, s32 start_idx, s32 limb_count);
extern void FUN_0202cc2c(u16 *dst, u16 *lhs, u16 *rhs, s32 limb_count);
extern void FUN_0202ccd8(u16 *dst, const u16 *src, u32 factor, s32 limb_count);
extern u64 FUN_0202ce84(const u16 *limb_ptr);
extern void FUN_0202d6c4(u16 *dst_limbs, const u8 *src_bytes, s32 byte_len, u32 limb_count);
extern void FUN_0202d720(u8 *dst_bytes, const u16 *src_limbs, s32 byte_len);
extern u32 *FUN_0202d764(u32 *ctx);
extern void FUN_0202d770(void *ctx, const void *data, u32 byte_len);
extern void FUN_0202d77c(void *digest, void *ctx);

/* --- Group 4: NitroWiFi WCM (23 functions) --- */
#define WCM_Finish                           FUN_0202d8a0
#define WCM_SearchIndexed                    FUN_0202dbec
#define WCM_GetPhase                         FUN_0202e358
#define WCMi_GetSystemWork                   FUN_0202e424
#define WCMi_ResetChannelMask                FUN_0202e6ec
#define WCMi_SelectNextChannel               FUN_0202e70c
#define WCMi_NotifyAsyncResult               FUN_0202e79c
#define WCMi_InvokeNotifyCallback            FUN_0202e7e0
#define WCMi_ResetKeepAliveAlarm             FUN_0202e8cc
#define WCMi_RequestReset                    FUN_0202e984
#define WCMi_HandleWmIndication              FUN_0202e9e0
#define WCM_ClearApList                      FUN_0202f8f4
#define WCM_CountApList                      FUN_0202f948
#define WCM_LockApList                       FUN_0202f9a0
#define WCM_PointApList                      FUN_0202fa1c
#define WCMi_GetApListHead                   FUN_0202fbcc
#define WCMi_FindApListByBssid               FUN_0202fbfc
#define WCMi_FindApListByIndex               FUN_0202fc68
#define WCMi_DcfInit                         FUN_0202fd74
#define WCMi_DcfRecvCallback                 FUN_0202fdb4
#define WCMi_GetConnectedBssDesc             FUN_0202fe58
#define WCMi_GetConnectedSsid                FUN_0202fe9c
#define WCMi_SetDcfRecvCallback              FUN_0202fefc

extern s32 FUN_0202d8a0(void);
extern s32 FUN_0202dbec(s32 bssid, s32 ssid, u32 option);
extern s32 FUN_0202e358(void);
extern WcmWork *FUN_0202e424(void);
extern void FUN_0202e6ec(void);
extern u16 FUN_0202e70c(s32 start_ch);
extern void FUN_0202e79c(s32 result, s32 extra0, s32 extra1, s32 extra2);
extern void FUN_0202e7e0(s32 notify_id, s32 result, s32 extra0, s32 extra1, s32 extra2);
extern void FUN_0202e8cc(void);
extern void FUN_0202e984(void);
extern void FUN_0202e9e0(WcmWmIndication *ind);
extern void FUN_0202f8f4(void);
extern s32 FUN_0202f948(void);
extern s32 FUN_0202f9a0(s32 lock_mode);
extern void *FUN_0202fa1c(s32 index);
extern WcmApListNode *FUN_0202fbcc(void);
extern WcmApListNode *FUN_0202fbfc(void *bssid);
extern WcmApListNode *FUN_0202fc68(s32 index);
extern void FUN_0202fd74(void);
extern void FUN_0202fdb4(WcmDcfRxFrame *frame);
extern void *FUN_0202fe58(void);
extern void *FUN_0202fe9c(u16 *out_len);
extern void FUN_0202fefc(WcmDcfRecvHook hook);

/* ============================================================================
 * External Callee Bridges & Prototypes (not defined in Batch 15B)
 * ========================================================================== */

/* NNS_Gfd external helpers */
#define NNSi_GfdResetVramTransferTaskQueue   FUN_020204a8
#define NNSi_GfdPeekVramTransferTaskQueue    FUN_020204fc
#define NNSi_GfdMergeFreeBlockRange          FUN_02020644
#define NNSi_GfdAddNewFreeBlock              FUN_02020780
#define NNSi_GfdAllocLnkVramAligned          FUN_020207f0
#define NNSi_GfdFreeLnkVram                  FUN_020209b4
#define NNS_GfdResetLnkTexVramState          FUN_02020ba8
#define NNS_GfdAllocLnkPlttVram              FUN_02020e00

extern void FUN_020204a8(NnsGfdVramTransferManager *mgr);
extern NnsGfdVramTransferTask *FUN_020204fc(NnsGfdVramTransferManager *mgr);
extern s32 FUN_02020644(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 *range);
extern void FUN_02020780(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 addr, u32 size);
extern s32 FUN_020207f0(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 *out_addr, u32 byte_len, u32 align);
extern u32 FUN_020209b4(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 addr, u32 size);
extern void FUN_02020ba8(void);
extern u32 FUN_02020e00(u32 byte_len, u32 is_4pltt, u32 opt);

/* NitroSDK GX VRAM transfer helpers */
#define GX_BeginLoadBGExtPltt                FUN_0205f41c
#define GX_LoadBGExtPltt                     FUN_0205f4bc
#define GX_EndLoadBGExtPltt                  FUN_0205f52c
#define GX_BeginLoadOBJExtPltt               FUN_0205f574
#define GX_LoadOBJExtPltt                    FUN_0205f5bc
#define GX_EndLoadOBJExtPltt                 FUN_0205f628
#define GXS_BeginLoadBGExtPltt               FUN_0205f66c
#define GXS_LoadBGExtPltt                    FUN_0205f684
#define GXS_EndLoadBGExtPltt                 FUN_0205f6e8
#define GXS_BeginLoadOBJExtPltt              FUN_0205f728
#define GXS_LoadOBJExtPltt                   FUN_0205f740
#define GXS_EndLoadOBJExtPltt                FUN_0205f7a4
#define GX_BeginLoadTex                      FUN_0205f7e4
#define GX_LoadTex                           FUN_0205f840
#define GX_EndLoadTex                        FUN_0205f980
#define GX_BeginLoadTexPltt                  FUN_0205f9cc
#define GX_LoadTexPltt                       FUN_0205fa00
#define GX_EndLoadTexPltt                    FUN_0205fa6c
#define GX_BeginLoadClearImageRaw            FUN_0205fab0
#define GX_LoadClearImageColor               FUN_0205fb40
#define GX_LoadClearImageDepth               FUN_0205fba8
#define GX_EndLoadClearImage                 FUN_0205fc14

extern void FUN_0205f41c(void);
extern void FUN_0205f4bc(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205f52c(void);
extern void FUN_0205f574(void);
extern void FUN_0205f5bc(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205f628(void);
extern void FUN_0205f66c(void);
extern void FUN_0205f684(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205f6e8(void);
extern void FUN_0205f728(void);
extern void FUN_0205f740(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205f7a4(void);
extern void FUN_0205f7e4(void);
extern void FUN_0205f840(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205f980(void);
extern void FUN_0205f9cc(void);
extern void FUN_0205fa00(const void *src, u32 dst_addr, u32 byte_len);
extern void FUN_0205fa6c(void);
extern void FUN_0205fab0(const void *src, u32 dst_addr);
extern void FUN_0205fb40(const void *src, u32 byte_len);
extern void FUN_0205fba8(const void *src, u32 byte_len);
extern void FUN_0205fc14(void);

/* NitroWiFi CPS / SOCL / WCM external callees */
#define CPS_SocClose                         FUN_020241f4
#define CPS_SocConsume                       FUN_0202447c
#define CPS_Resolve                          FUN_02025a90
#define SOCLi_CreateCommandPacket            FUN_02025f40
#define SOCLi_ExecCommandPacketInRecvPipe    FUN_02026088
#define SOCL_CreateSocket                    FUN_02026170
#define SOCL_Bind                            FUN_020264c8
#define SOCL_Connect                         FUN_02026538
#define SOCL_ReadFromEx                      FUN_020266fc
#define SOCLi_ReadNoBlock                    FUN_02026954
#define SOCL_WriteTo                         FUN_02026f5c
#define SOCL_Shutdown                        FUN_020275fc
#define SOCL_Close                           FUN_0202770c
#define SOCLi_FreeSocket                     FUN_02027874
#define SOCL_Cleanup                         FUN_02027a50
#define SOCLi_SocketRegisterToList           FUN_02027eec
#define SOCLi_SocketUnregisterFromList       FUN_02027f2c
#define CPSi_Md5Update                       FUN_0202be1c
#define CPSi_Sha1Update                      FUN_0202c6e8
#define WCMi_SearchStart                     FUN_0202dc0c
#define WCMi_SearchStop                      FUN_0202dd84
#define WCMi_SetPhase                        FUN_0202e834
#define WCMi_KeepAliveAlarmHandler           FUN_0202e940
#define WCMi_WmResetCallback                 FUN_0202f5c8
#define WCMi_CompareBssid                    FUN_02030180
#define WM_Reset                             FUN_02053d84
#define MATH_MD5Init                         FUN_020577bc
#define MATH_MD5Update                       FUN_020577fc
#define MATH_MD5GetHash                      FUN_020578c4
#define OS_Sleep                             FUN_02066c68
#define OS_InitMutex                         FUN_02067184
#define OS_SetAlarm                          FUN_02068114
#define OS_CancelAlarm                       FUN_020681f0
#define OS_GetProcMode                       FUN_02068438

extern void FUN_020241f4(void);
extern void FUN_0202447c(s32 len, s32 unused_flag);
extern u32 FUN_02025a90(const void *host_name);
extern SoclCmdPacket *FUN_02025f40(void *handler, SoclSocket *sock, s32 flag_block);
extern s32 FUN_02026088(SoclSocket *sock, SoclCmdPacket *cmd);
extern s32 FUN_02026170(const char *param_preset, s32 sock_type);
extern s32 FUN_020264c8(s32 sock_fd, u16 host_port);
extern s32 FUN_02026538(s32 sock_fd, u16 host_port, u32 host_ip);
extern s32 FUN_020266fc(s32 sock_fd, s32 buf, s32 len, u16 *out_port, u32 *out_ip, s32 flags);
extern s32 FUN_02026954(SoclSocket *sock, s32 buf, s32 len, s32 out_port, s32 out_ip);
extern s32 FUN_02026f5c(s32 sock_fd, s32 buf, s32 len, u16 host_port, u32 host_ip, s32 flags);
extern s32 FUN_020275fc(SoclSocket *sock);
extern s32 FUN_0202770c(SoclSocket *sock);
extern void FUN_02027874(SoclSocket *sock);
extern s32 FUN_02027a50(void);
extern void FUN_02027eec(SoclSocket **list_head, SoclSocket *sock);
extern void FUN_02027f2c(SoclSocket **list_head, SoclSocket *sock);
extern void FUN_0202be1c(CpsMd5Context *ctx, const void *data, s32 byte_len);
extern void FUN_0202c6e8(CpsSha1Context *ctx, const void *data, s32 byte_len);
extern s32 FUN_0202dc0c(s32 bssid, s32 ssid, u32 option);
extern s32 FUN_0202dd84(s32 bssid, s32 ssid, u32 option);
extern void FUN_0202e834(s32 next_phase);
extern void FUN_0202e940(void);
extern void FUN_0202f5c8(void);
extern s32 FUN_02030180(void *lhs_bssid, void *rhs_bssid);
extern s32 FUN_02053d84(void *callback);
extern u32 *FUN_020577bc(u32 *ctx);
extern void FUN_020577fc(void *ctx, const void *data, u32 byte_len);
extern void FUN_020578c4(void *digest, void *ctx);
extern void FUN_02066c68(u32 msec);
extern void FUN_02067184(void *mutex);
extern void FUN_02068114(void *alarm, s32 tick_lo, s32 tick_hi, void *handler, s32 arg);
extern void FUN_020681f0(void *alarm);
extern u32 FUN_02068438(void);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NNS_ARM_V2_H */
