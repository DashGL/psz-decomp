/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 16B ARM-mode NitroSystem & NitroWiFi subsystems
 * (0x02020780..0x0202fde8):
 *   - NNS_Gfd: Linked-list VRAM free-block insertion (1 function)
 *   - CPS Core / IP / ARP / TCP / UDP / DHCP / DNS: checksums, routing,
 *     Ethernet/ARP/TCP/UDP stack, socket API, DHCP, and DNS (57 functions)
 *   - SOCL / SOC: startup/cleanup, command packet pool, pipe worker threads,
 *     socket creation/binding, ring buffer copy, DNS, and poll (28 functions)
 *   - CPS SSL / X.509 / Crypto / BigInt: session cache, RTC epoch, priority,
 *     ASN.1/X.509 parsing, cipher selection, handshake, record I/O, and
 *     multi-precision BigInt add/sub (31 functions)
 *   - WCM: search stop, phase transition alarm control, and DCF keep-alive (3 functions)
 */
#ifndef PSZ_NNS_ARM_V3_H
#define PSZ_NNS_ARM_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free)
 * ========================================================================== */

#define NNS3_S8(x)                      ((s8)(x))
#define NNS3_U8(x)                      ((u8)(x))
#define NNS3_U16(x)                     ((u16)(x))
#define NNS3_S16(x)                     ((s16)(x))
#define NNS3_U32(x)                     ((u32)(x))
#define NNS3_S32(x)                     ((s32)(x))
#define NNS3_PTR(x)                     ((void *)(x))
#define NNS3_FN_PTR(fn)                 ((void *)(fn))
#define NNS3_VOLATILE_U8_PTR(p)         ((u8 *)(u8 * volatile)(p))

#define NNS3_SWAP16(v)                  ((u16)(((v) >> 8) | ((v) << 8)))
#define NNS3_SWAP16_MASKED(v)           ((u16)((((s32)(v) >> 8) & 0xff) | (((v) << 8) & 0xff00)))
#define NNS3_SWAP32(v)                  ((((v) >> 24) & 0xffu) | (((v) >> 8) & 0xff00u) | \
                                         (((v) << 8) & 0xff0000u) | (((v) << 24) & 0xff000000u))
#define NNS3_SWAP32_HALVES(v)           ((((v) >> 8) & 0x00ff00ffu) | (((v) << 8) & 0xff00ff00u))
#define NNS3_ROT16_32(v)                (((v) >> 16) | ((v) << 16))

#define NNS3_READ_U8(addr)              (*(const u8 *)(addr))
#define NNS3_READ_U16(addr)             (*(const u16 *)(addr))
#define NNS3_READ_BE16(addr)            ((u16)((*(const u8 *)(addr) << 8) | *(const u8 *)((addr) + 1)))
#define NNS3_READ_BE16_FROM_HDR(p, off) NNS3_SWAP16(*(const u16 *)((const u8 *)(p) + (off)))
#define NNS3_READ_BE32_FROM_HDR(p, off) (((u32)NNS3_READ_BE16_FROM_HDR(p, off) << 16) | \
                                         NNS3_READ_BE16_FROM_HDR(p, (off) + 2))
#define NNS3_READ_BE32_PAIR(hi, lo)     (((u32)NNS3_SWAP16(hi) << 16) | NNS3_SWAP16(lo))
#define NNS3_PTR_DIFF(hi, lo)           ((u32)(hi) - (u32)(lo))
#define NNS3_TICK_TO_CPS_TIME(t)        ((s32)((t) >> 16))
#define NNS3_TICK_TO_CPS_TIME_U32(t)    ((u32)((t) >> 16))
#define NNS3_ROUND_UP_4(n)              (((n) + 3) & ~3)

#define NNS3_CPS_STATE_IN_SYN_OR_EST(s) ((u8)((s) + 0xfd) <= 1)
#define NNS3_CPS_STATE_IS_UDP(s)        ((u8)((s) + 0xf6) <= 1)
#define NNS3_CPS_CHECKSUM_MISMATCH(s)   ((s) != 0xffff ? 1 : 0)
#define NNS3_SOCL_MSG_FLAGS(pkt)        (((pkt) == 0 || ((pkt)->flag_block & 1)) ? NNS3_MSG_BLOCK : NNS3_MSG_NOBLOCK)
#define NNS3_SOCL_SEND_RESULT(ok)       ((ok) != 0 ? 0 : SOCL_ERR_EAGAIN)
#define NNS3_SOCL_LOCAL_PORT(s)         ((s) != 0 ? (s)->local_port : 0)
#define NNS3_SSL_DIGEST_SLOT(buf, idx)  ((buf) + (idx) * CPS_MD5_DIGEST_SIZE)
#define NNS3_ASN1_TWO_DIGITS(a, b)      ((a) * 10 + (b) - 0x210)
#define NNS3_SSL_CA_NAME(entry)         (*(const char * const *)(entry))

enum {
    NNS3_MSG_NOBLOCK = 0,
    NNS3_MSG_BLOCK   = 1
};

/* ============================================================================
 * Domain Constants
 * ========================================================================== */

/* IPv4 / Ethernet / TCP / UDP / DHCP / DNS constants */
#define CPS_IPV4_ANY                    0x00000000u
#define CPS_IPV4_LOOPBACK               0x7f000001u
#define CPS_IPV4_BROADCAST              0xffffffffu
#define CPS_IPV4_MULTICAST_MASK         0xf0000000u
#define CPS_IPV4_MULTICAST_PREFIX       0xe0000000u

#define CPS_ETH_HDR_LEN                 14u
#define CPS_ETH_MIN_FRAME_LEN           0x22u
#define CPS_ETH_MAC_LEN                 6
#define CPS_ETH_MAC_HALF_WORDS          3
#define CPS_ETHERTYPE_IPV4              0x0800u
#define CPS_ETHERTYPE_ARP               0x0806u

#define CPS_CHECKSUM_ONES_COMP_MASK     0xffffu
#define CPS_CHECKSUM_CARRY_BIT          0x10000

#define CPS_TCP_STATE_CLOSED            0
#define CPS_TCP_STATE_LISTEN            1
#define CPS_TCP_STATE_SYN_RCVD          3
#define CPS_TCP_STATE_ESTABLISHED       4
#define CPS_TCP_STATE_FIN_WAIT          7
#define CPS_UDP_STATE_OPEN              10
#define CPS_UDP_STATE_BOUND             11

#define CPS_BLOCK_NONE                  0
#define CPS_BLOCK_TCP_READ              2
#define CPS_BLOCK_UDP_READ              3

#define CPS_TCP_HDR_MIN_LEN             20
#define CPS_TCP_DEFAULT_MSS             536
#define CPS_TCP_OPT_EOL                 0
#define CPS_TCP_OPT_NOP                 1
#define CPS_TCP_OPT_MSS                 2
#define CPS_TCP_FLAG_ACK                16
#define CPS_TCP_FLAG_FIN_ACK            17
#define CPS_TCP_FLAG_SYN_ACK            18
#define CPS_TCP_ACK_REASON_FIN          0x19
#define CPS_TCP_ACK_REASON_CLOSE        0x1a

#define CPS_ARP_MAX_RETRIES             8u
#define CPS_ARP_POLL_ITERS              20u
#define CPS_ARP_POLL_SLEEP_MS           100
#define CPS_SHUTDOWN_TIMEOUT_TICKS      0x27

#define CPS_DHCP_CLIENT_PORT            68
#define CPS_DHCP_SERVER_PORT            67
#define CPS_DHCP_MAX_RETRIES            4
#define CPS_DHCP_MSG_RELEASE            7
#define CPS_DHCP_OPT_END                0xff
#define CPS_DHCP_MIN_PKT_LEN            0x12c

#define CPS_DNS_PORT                    53
#define CPS_DNS_TYPE_A                  1
#define CPS_DNS_PTR_MASK                0xc0u

/* SOCL / SOC constants */
#define SOCL_ERR_EINPROGRESS            (-26)
#define SOCL_ERR_ENOBUFS                (-0x21)
#define SOCL_ERR_ENETRESET              (-39)
#define SOCL_ERR_EAGAIN                 (-0x2a)
#define SOCL_ERR_ENOMEM                 (-0x31)
#define SOCL_CLEANUP_SLEEP_MS           100
#define SOCL_SOCKET_STRUCT_SIZE         0x80
#define SOCL_RECV_PIPE_STRUCT_SIZE      0x114
#define SOCL_SEND_PIPE_STRUCT_SIZE      0x110
#define SOCL_CMD_PACKET_SIZE            0x2c
#define SOCL_SOCK_FLAG_BOUND            2
#define SOCL_DNS_WORK_SIZE              0xfd0
#define SOCL_DNS_RCVBUF_SIZE            0xb68
#define SOCL_DNS_SNDBUF_SIZE            0x466
#define SOC_SOCKADDR_LEN                8
#define SOC_AF_INET_V3                  2
#define SOC_POLL_ERR_EVENTS             0xe0
#define SOC_POLL_TICK_STEP              0x20b

/* CPS SSL / X.509 / ASN.1 constants */
#define CPS_SSL_SESSION_CACHE_SLOTS     4
#define CPS_SSL_SESSION_ID_LEN          32
#define CPS_SSL_MASTER_SECRET_LEN       48
#define CPS_MD5_DIGEST_SIZE             16
#define CPS_SHA1_DIGEST_SIZE            20
#define CPS_SHA1_CTX_SIZE               0x5c
#define CPS_SSL_UNIX_EPOCH_2000_OFFSET  0x386d4380
#define CPS_SSL_MAX_THREAD_PRIO         0x20u
#define CPS_SSL_CIPHER_COUNT            2u
#define CPS_SSL_CIPHER_RC4_MD5          3u
#define CPS_SSL_STATE_NONE              0
#define CPS_SSL_STATE_KEY_EXCHANGED     5
#define CPS_SSL_STATE_ACTIVE            8
#define CPS_SSL_STATE_CLOSED            9
#define CPS_SSL_RECORD_ALERT            0x15
#define CPS_SSL_VERSION_MAJOR           3
#define CPS_SSL_VERSION_MINOR           0
#define CPS_SSL_ALERT_WARNING           1
#define CPS_SSL_ALERT_CLOSE_NOTIFY      0
#define CPS_SSL_HS_CHANGE_CIPHER        7
#define CPS_SSL_HS_FINISHED             6
#define CPS_ASN1_LEN_LONG_BIT           0x80u
#define CPS_ASN1_LEN_COUNT_MASK         0x7fu
#define CPS_ASN1_LEN_OVERFLOW_MASK      0xff000000u
#define CPS_ASN1_LEN_INVALID            0xffffffffu
#define CPS_ASN1_TAG_UTCTIME            0x17
#define CPS_X509_DN_MAX_LEN             255

/* WCM constants */
#define WCM_PHASE_IDLE                  3
#define WCM_PHASE_SEARCHING             6
#define WCM_PHASE_SEARCH_STOPPING       7
#define WCM_PHASE_DCF_ACTIVE            9
#define WCM_PHASE_FATAL                 11
#define WCM_NOTIFY_END_SEARCH           4
#define WCM_RES_SUCCESS                 0
#define WCM_RES_FAILURE                 1
#define WCM_RES_PROGRESS                2
#define WCM_RES_ACCEPT                  3
#define WCM_WM_ERR_OPERATING_V3         2
#define WCM_KEEPALIVE_TICKS             0x022f5341ULL

/* ============================================================================
 * Subsystem 1: NitroSystem GFD Types
 * ========================================================================== */

typedef struct NnsGfdLnkVramBlock3 {
    u32 addr;                           /* +0x00 */
    u32 size;                           /* +0x04 */
    struct NnsGfdLnkVramBlock3 *prev;   /* +0x08 */
    struct NnsGfdLnkVramBlock3 *next;   /* +0x0c */
} NnsGfdLnkVramBlock3;

/* ============================================================================
 * Subsystem 2: NitroWiFi CPS / TCP / IP / SSL Types
 * ========================================================================== */

struct CpsOsThread;
struct CpsSslConnection;

typedef struct CpsGlobalState {
    u8 tx_error_flag;                   /* +0x00 */
    u8 _pad01[15];                      /* +0x01..+0x0f */
    s32 no_ip_reason;                   /* +0x10 */
    u32 _unk14[2];                      /* +0x14..+0x1b */
    u32 net_mask;                       /* +0x1c ([7]) */
    u32 dhcp_ip;                        /* +0x20 ([8]) */
    s32 yield_sleep_ms;                 /* +0x24 ([9]) */
    u32 _unk28;                         /* +0x28 */
    u32 gateway_ip;                     /* +0x2c ([11]) */
    volatile u32 rx_read_pos;           /* +0x30 ([12]) */
    u32 _unk34[2];                      /* +0x34..+0x3b */
    s32 host_config;                    /* +0x3c ([15]) */
    void (*free_fn)(void *ptr);         /* +0x40 ([16]) */
    s32 cleanup_requested;              /* +0x44 ([17]) */
    s32 (*link_is_up_fn)(void);         /* +0x48 ([18]) */
    u32 _unk4c;                         /* +0x4c */
    u32 my_ip;                          /* +0x50 ([20]) */
    void * volatile rx_thread;          /* +0x54 ([21]) */
    u8 *rx_buf_base;                    /* +0x58 ([22]) */
    u32 rx_buf_size;                    /* +0x5c ([23]) */
    u32 dns_ip0;                        /* +0x60 */
    u32 dns_ip1;                        /* +0x64 */
    u64 rng_state;                      /* +0x68 */
    u64 rng_mul;                        /* +0x70 */
    u64 rng_add;                        /* +0x78 */
} CpsGlobalState;

typedef struct CpsSslConnection {
    u8 master_secret[48];               /* +0x00..+0x2f */
    u8 session_resumed;                 /* +0x30 */
    u8 _pad31[0x43];                    /* +0x31..+0x73 */
    u8 session_id[32];                  /* +0x74..+0x93 */
    u8 _pad94[0x140];                   /* +0x94..+0x1d3 */
    s32 handshake_flag;                 /* +0x1d4 */
    u8 _pad1d8[8];                      /* +0x1d8..+0x1df */
    u8 rc4_ctx[0x10c];                  /* +0x1e0..+0x2eb */
    u8 sha1_ctx[0xb8];                  /* +0x2ec..+0x3a3 */
    u8 md5_ctx[0xb0];                   /* +0x3a4..+0x453 */
    u8 record_pending;                  /* +0x454 */
    u8 ssl_state;                       /* +0x455 */
    u8 rx_ready;                        /* +0x456 */
    u8 _pad457[0x3bd];                  /* +0x457..+0x813 */
    s32 **ca_list;                      /* +0x814 */
    s32 ca_count;                       /* +0x818 */
    s32 key_exchange_len;               /* +0x81c */
    u32 _unk820;                        /* +0x820 */
    void *rx_buf;                       /* +0x824 */
    u32 rx_len;                         /* +0x828 */
    u32 rx_offset;                      /* +0x82c */
} CpsSslConnection;

typedef struct CpsSslSessionEntry {
    u8 session_id[32];                  /* +0x00..+0x1f */
    u8 master_secret[48];               /* +0x20..+0x4f */
    u32 _unk50;                         /* +0x50 */
    s32 remote_ip;                      /* +0x54 */
    u16 remote_port;                    /* +0x58 */
    u8 valid;                           /* +0x5a */
    u8 _pad5b;                          /* +0x5b */
} CpsSslSessionEntry;                   /* 0x5c bytes */

typedef struct CpsSoc {
    struct CpsOsThread *thread;         /* +0x00 */
    s32 block_type;                     /* +0x04 */
    u8 state;                           /* +0x08 */
    u8 is_ssl;                          /* +0x09 */
    u16 local_port;                     /* +0x0a */
    CpsSslConnection *ssl_ctx;          /* +0x0c */
    u32 timer_tick;                     /* +0x10 */
    u32 local_ip;                       /* +0x14 */
    u16 remote_port;                    /* +0x18 */
    u16 remote_port_bound;              /* +0x1a */
    u32 remote_ip;                      /* +0x1c */
    u32 remote_ip_bound;                /* +0x20 */
    u32 rcv_nxt;                        /* +0x24 */
    u32 snd_nxt;                        /* +0x28 */
    u16 _unk2c;                         /* +0x2c */
    u16 mss;                            /* +0x2e (46) */
    u32 _unk30;                         /* +0x30 */
    u32 _unk34;                         /* +0x34 */
    u32 option_val;                     /* +0x38 */
    u32 rcvbuf_size;                    /* +0x3c */
    u8 *rcvbuf_data;                    /* +0x40 */
    s32 rcvbuf_len;                     /* +0x44 */
    u32 sndbuf_size;                    /* +0x48 */
    u8 *sndbuf_data;                    /* +0x4c */
    u32 _unk50[4];                      /* +0x50..+0x5f */
    u32 pending_len;                    /* +0x60 */
} CpsSoc;                               /* 0x64 bytes */

typedef struct CpsOsThread {
    u8 _pad00[0x68];                    /* +0x00..+0x67 */
    struct CpsOsThread *next;           /* +0x68 */
    u8 _pad6c[0x38];                    /* +0x6c..+0xa3 */
    CpsSoc *cps_soc;                    /* +0xa4 */
} CpsOsThread;

typedef struct CpsOsThreadInfo {
    u32 need_resched;                   /* +0x00 */
    CpsOsThread *current;               /* +0x04 */
    CpsOsThread *list;                  /* +0x08 */
} CpsOsThreadInfo;

typedef struct CpsIpv4Hdr {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    u16 src_ip_hi;                      /* +0x0c */
    u16 src_ip_lo;                      /* +0x0e */
    u16 dst_ip_hi;                      /* +0x10 */
    u16 dst_ip_lo;                      /* +0x12 */
} CpsIpv4Hdr;

typedef struct CpsTcpHdr {
    u16 src_port;                       /* +0x00 */
    u16 dst_port;                       /* +0x02 */
    u16 seq_hi;                         /* +0x04 */
    u16 seq_lo;                         /* +0x06 */
    u8 _pad08[4];                       /* +0x08..+0x0b */
    u8 data_off_flags;                  /* +0x0c */
    u8 _pad0d[7];                       /* +0x0d..+0x13 */
    u8 options[4];                      /* +0x14 */
} CpsTcpHdr;

typedef struct CpsEthFrame {
    u8 dst_mac[6];                      /* +0x00..+0x05 */
    u8 src_mac[6];                      /* +0x06..+0x0b */
    u16 ethertype;                      /* +0x0c */
    u8 payload[2];                      /* +0x0e */
} CpsEthFrame;

typedef struct CpsSslGlobalCfg {
    u16 ciphers[2];                     /* +0x00..+0x03 */
    u32 thread_priority;                /* +0x04 */
} CpsSslGlobalCfg;

/* ============================================================================
 * Subsystem 3: NitroWiFi SOCL / SOC Types
 * ========================================================================== */

typedef struct SoclConfig {
    u32 _unk00[6];                      /* +0x00..+0x17 */
    void *(*alloc_fn)(s32 size);        /* +0x18 */
    void (*free_fn)(void *ptr);         /* +0x1c */
    s32 cmd_packet_max;                 /* +0x20 */
    u32 _unk24;                         /* +0x24 */
    s32 use_external_lan_buf;           /* +0x28 */
} SoclConfig;

typedef struct SoclCommandPoolState {
    void *buffer;                       /* +0x00 */
    s32 queue_meta[5];                  /* +0x04..+0x17 */
    s32 capacity;                       /* +0x18 */
    s32 first_idx;                      /* +0x1c */
    s32 available;                      /* +0x20 */
} SoclCommandPoolState;

typedef struct SoclPipeThreadParam {
    u16 stack_size;                     /* +0x00 */
    u8 priority;                        /* +0x02 */
    u8 queue_max;                       /* +0x03 */
} SoclPipeThreadParam;

typedef struct SoclSocketParam {
    u16 flags;                          /* +0x00 */
    u16 rcv_buf_size;                   /* +0x02 */
    u16 _unk04;                         /* +0x04 */
    u16 snd_buf_size;                   /* +0x06 */
    u16 rcv_lin_size;                   /* +0x08 */
    u16 snd_lin_size;                   /* +0x0a */
    u16 snd_wrt_size;                   /* +0x0c */
    u16 _unk0e;                         /* +0x0e */
    SoclPipeThreadParam recv_thread;    /* +0x10..+0x13 */
    SoclPipeThreadParam send_thread;    /* +0x14..+0x17 */
} SoclSocketParam;

typedef struct SoclBufferDesc {
    u32 size;                           /* +0x00 */
    u32 ptr;                            /* +0x04 */
} SoclBufferDesc;

typedef struct SoclCommandPipe {
    u8 msg_queue[0x20];                 /* +0x00..+0x1f: OSMessageQueue */
    u8 thread_head[0xa4];               /* +0x20..+0xc3: OSThread header */
    CpsSoc *cps_soc;                    /* +0xc4 (196): thread->cps_soc */
    u8 thread_tail[0x18];               /* +0xc8..+0xdf: OSThread tail */
    u8 mutex[0x18];                     /* +0xe0..+0xf7: OSMutex */
    u32 consumed;                       /* +0xf8 (248) */
} SoclCommandPipe;

typedef struct SoclSocket3 {
    u8 _pad00[0x64];                    /* +0x00..+0x63 */
    SoclCommandPipe *recv_pipe;         /* +0x64 (100) */
    SoclCommandPipe *send_pipe;         /* +0x68 (104) */
    u32 _unk6c;                         /* +0x6c */
    s16 state_flags;                    /* +0x70 */
    s8 flag_block;                      /* +0x72 */
    s8 flag_mode;                       /* +0x73 */
    u16 local_port;                     /* +0x74 */
    u16 remote_port;                    /* +0x76 */
    u32 remote_ip;                      /* +0x78 */
    struct SoclSocket3 *next;           /* +0x7c */
} SoclSocket3;

typedef struct SoclCmdPacket3 {
    void *handler;                      /* +0x00 */
    SoclSocket3 *socket;                /* +0x04 */
    void *reply_queue;                  /* +0x08 */
    s8 flag_mode;                       /* +0x0c */
    s8 flag_block;                      /* +0x0d */
    u16 _pad0e;                         /* +0x0e */
    u16 local_port;                     /* +0x10 */
    u16 remote_port;                    /* +0x12 */
    u32 remote_ip;                      /* +0x14 */
} SoclCmdPacket3;

typedef struct SoclRingCopyDesc {
    u32 _unk00[4];                      /* +0x00..+0x0f */
    u8 *seg1_ptr;                       /* +0x10 */
    s32 seg1_len;                       /* +0x14 */
    u8 *seg2_ptr;                       /* +0x18 */
    s32 seg2_len;                       /* +0x1c */
} SoclRingCopyDesc;

typedef struct SocSockAddrIn3 {
    u8 len;                             /* +0x00 */
    u8 family;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    u32 addr;                           /* +0x04 */
} SocSockAddrIn3;

typedef struct SocPollFd {
    s32 fd;                             /* +0x00 */
    s16 events;                         /* +0x04 */
    s16 revents;                        /* +0x06 */
} SocPollFd;

/* ============================================================================
 * Subsystem 4: NitroWiFi WCM Types
 * ========================================================================== */

typedef struct WcmWork3 {
    u8 _pad0000[0x0f00];                /* +0x0000..+0x0eff */
    u8 dcf_send_buf[0x1244];            /* +0x0f00..+0x2143 */
    u8 bss_mac[0x11c];                  /* +0x2144..+0x225f */
    s32 phase;                          /* +0x2260 */
    u8 _pad2264[7];                     /* +0x2264..+0x226a */
    u8 reset_requested;                 /* +0x226b */
    u8 _pad226c[0x14];                  /* +0x226c..+0x227f */
    u16 notify_id;                      /* +0x2280 */
    u8 _pad2282[0x4a];                  /* +0x2282..+0x22cb */
    u8 keepalive_alarm[0x2c];           /* +0x22cc */
} WcmWork3;

/* ============================================================================
 * Global Symbol Bridges (exact twin relocation symbol names preserved)
 * ========================================================================== */

/* CPS globals */
#define g_CpsThreadPriority             D_020f6944
#define k_CpsLocalMacAddr               D_020f6950
#define g_CpsState                      D_02107054
#define g_CpsStateDat                   DAT_02107054
#define g_CpsStateCfg                   G_02107054
#define g_CpsFreeFn                     D_02107094
#define g_CpsFreeFnUnk                  UNK_02107094
#define g_CpsMyIpV3                     DAT_021070a4
#define g_CpsRxThread                   D_021071fc
#define g_CpsTxThread                   D_021072bc
#define g_CpsTxThreadDat                DAT_021072bc
#define g_CpsDhcpPktBuf                 DAT_021075aa

extern s32 D_020f6944;
extern const u8 D_020f6950[];
extern CpsGlobalState D_02107054;
extern CpsGlobalState DAT_02107054;
extern CpsGlobalState G_02107054;
extern void (*D_02107094)(void *ptr);
extern void (*UNK_02107094)(void *ptr);
extern u32 DAT_021070a4;
extern u8 D_021071fc[];
extern u8 D_021072bc[];
extern u8 DAT_021072bc[];
extern u8 DAT_021075aa[];

/* OSThreadInfo globals (exact symbol spellings preserved) */
#define g_OsThreadInfo                  DAT_021181a0
#define g_OsThreadInfoD                 D_021181a0
#define g_OsThreadInfoData              data_021181a0

extern CpsOsThreadInfo DAT_021181a0;
extern CpsOsThreadInfo D_021181a0;
extern CpsOsThreadInfo data_021181a0;

/* SOCL globals */
#define g_SoclConfig                    DAT_020f6968
#define g_SoclConfigD                   D_020f6968
#define g_SoclConfigUnk                 UNK_020f6968
#define k_SoclDhcpSocketParam           D_020f69a0
#define g_SoclSystemState               D_02108880
#define g_SoclCachedHostIpV3            DAT_02108884
#define g_SoclDhcpSocket                DAT_0210888c
#define g_SoclLanWork                   DAT_02108890
#define g_SoclCmdPoolBuf                DAT_021088c0
#define g_SoclCmdPoolState              UNK_021088c0
#define g_SoclCmdPoolQueue              DAT_021088c4
#define g_SoclCmdPoolQueueD             D_021088c4

extern SoclConfig *DAT_020f6968;
extern SoclConfig *D_020f6968;
extern SoclConfig *UNK_020f6968;
extern SoclSocketParam D_020f69a0;
extern s32 D_02108880[];
extern u32 DAT_02108884;
extern s32 DAT_0210888c;
extern void *DAT_02108890[];
extern void *DAT_021088c0;
extern SoclCommandPoolState UNK_021088c0;
extern u8 DAT_021088c4[];
extern u8 D_021088c4[];

/* CPS SSL globals */
#define g_CpsSslGlobalCfg               D_020f69cc
#define g_CpsSslGlobalCfgDat            DAT_020f69cc
#define g_CpsSslGlobalCfgG              G_020F69CC
#define k_SslMasterLabelA               D_020f6a18
#define k_SslMasterLabelBB              D_020f6a1c
#define k_SslMasterLabelCCC             D_020f6a20
#define g_CpsSslRandSeeded              DAT_02108a80
#define g_CpsSslSessionCache            DAT_02108a88
#define g_CpsSslRandPool                DAT_02108bf8

extern CpsSslGlobalCfg D_020f69cc;
extern CpsSslGlobalCfg DAT_020f69cc;
extern CpsSslGlobalCfg G_020F69CC;
extern const char D_020f6a18[];
extern const char D_020f6a1c[];
extern const char D_020f6a20[];
extern u8 DAT_02108a80;
extern CpsSslSessionEntry DAT_02108a88[];
extern u8 DAT_02108bf8[];

/* WCM globals */
#define g_WcmWorkV3                     DAT_02108c0c
#define g_WcmDcfMutexV3                 DAT_02108c1c

extern WcmWork3 *DAT_02108c0c;
extern u8 DAT_02108c1c[];

/* ============================================================================
 * Function Bridges & Prototypes — Batch 16B Owned Functions (120)
 * ========================================================================== */

/* --- Group 1: NitroSystem GFD (1 function) --- */
#define NNSi_GfdAddNewFreeBlock              FUN_02020780
extern s32 FUN_02020780(NnsGfdLnkVramBlock3 **head, NnsGfdLnkVramBlock3 **free_head, u32 addr, u32 size);

/* --- Group 2: NitroWiFi CPS Core / IP / ARP / TCP / UDP / DHCP / DNS (57 functions) --- */
#define CPSi_YieldOrSleep                    FUN_02021070
#define CPS_TryCleanup                       FUN_020212e0
#define CPSi_SetHostConfigFlag               FUN_02021330
#define CPS_Cleanup                          FUN_02021340
#define CPS_SetThreadPriority                FUN_02021388
#define CPSi_CalcChecksum                    FUN_020213c0
#define CPSi_FinalizeChecksum                FUN_02021474
#define CPSi_CalcIpChecksum                  FUN_02021490
#define CPSi_VerifyPseudoHeaderChecksum      FUN_020214ac
#define CPSi_IsLocalSubnetIp                 FUN_020214fc
#define CPSi_ResolveNextHopIp                FUN_0202153c
#define CPSi_IsSubnetBroadcastIp             FUN_02021560
#define CPSi_IsMulticastIp                   FUN_0202159c
#define CPSi_IsAcceptedDestIp                FUN_020215b0
#define CPSi_CompareMacAddr                  FUN_02021630
#define CPSi_SendLinkFrame                   FUN_0202165c
#define CPSi_QueueRxPacket                   FUN_020218ac
#define CPSi_ConsumeRxRingPacket             FUN_020219c4
#define CPSi_ResolveArpWait                  FUN_02021bd4
#define CPSi_IsValidIpPair                   FUN_020229a0
#define CPSi_MatchTcpSocket                  FUN_02022b64
#define CPSi_FindTcpSocket                   FUN_02022c18
#define CPSi_ParseTcpOptions                 FUN_02022c7c
#define CPSi_HasArpForRoute                  FUN_02022d00
#define CPSi_SendTcpControlOrArp             FUN_02022d1c
#define CPSi_SendTcpAck                      FUN_02022d90
#define CPSi_SendTcpFinAck                   FUN_02022da4
#define CPSi_AcceptTcpSyn                    FUN_02022ef4
#define CPSi_HandleTcpSyn                    FUN_02022fe0
#define CPSi_HandleTcpReset                  FUN_0202361c
#define CPSi_RxThreadMain                    FUN_02023e14
#define CPSi_NextRandomU32                   FUN_02023f2c
#define CPS_SocRegister                      FUN_02023f70
#define CPS_SocUnRegister                    FUN_02023f84
#define CPS_SocUse                           FUN_02023f9c
#define CPS_SocBind                          FUN_02023fc8
#define CPS_SocReset                         FUN_02024028
#define CPS_SocRelease                       FUN_0202405c
#define CPS_SocDup                           FUN_0202407c
#define CPS_SocSetOption                     FUN_02024094
#define CPS_SocConnect                       FUN_02024164
#define CPSi_TcpClose                        FUN_020241a4
#define CPS_SocClose                         FUN_020241f4
#define CPS_SocShutdownWait                  FUN_02024230
#define CPSi_UdpReadWait                     FUN_020242b8
#define CPSi_TcpReadWait                     FUN_0202430c
#define CPS_SocRead                          FUN_02024388
#define CPS_SocConsume                       FUN_0202447c
#define CPSi_TcpSendTwoPart                  FUN_02024578
#define CPS_SocGetLength                     FUN_02024928
#define CPSi_PadPacketBuffer                 FUN_02024f74
#define CPSi_DhcpNegotiate                   FUN_020254c4
#define CPSi_DhcpRelease                     FUN_02025618
#define CPSi_DnsSkipName                     FUN_02025684
#define CPSi_ParseDecU32                     FUN_0202595c
#define CPS_ParseIpv4String                  FUN_02025990
#define CPSi_DnsQueryServer                  FUN_02025a2c

extern void FUN_02021070(void);
extern s32 FUN_020212e0(void);
extern void FUN_02021330(s32 config_val);
extern void FUN_02021340(void);
extern void FUN_02021388(s32 priority);
extern u32 FUN_020213c0(u32 buf_addr, u32 byte_len, u32 init_sum);
extern u32 FUN_02021474(u32 sum);
extern u32 FUN_02021490(u32 buf_addr, u32 byte_len);
extern s32 FUN_020214ac(const void *payload, s32 payload_len, const CpsIpv4Hdr *ip_hdr, s32 proto);
extern s32 FUN_020214fc(u32 ip_addr);
extern u32 FUN_0202153c(u32 ip_addr);
extern s32 FUN_02021560(u32 ip_addr);
extern s32 FUN_0202159c(u32 ip_addr);
extern s32 FUN_020215b0(u32 ip_addr);
extern s32 FUN_02021630(const u16 *mac_a, const u16 *mac_b);
extern void FUN_0202165c(CpsEthFrame *frame, s32 frame_len, s32 tx_opt0, s32 tx_opt1);
extern void FUN_020218ac(s32 src_mac, s32 dst_mac, s32 payload, s32 payload_len);
extern void FUN_020219c4(void);
extern s32 FUN_02021bd4(u32 target_ip);
extern s32 FUN_020229a0(u32 ip_a, u32 ip_b);
extern s32 FUN_02022b64(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, const CpsSoc *soc);
extern CpsSoc *FUN_02022c18(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr);
extern void FUN_02022c7c(const u8 *tcp_hdr, CpsSoc *soc);
extern s32 FUN_02022d00(u32 dst_ip);
extern void FUN_02022d1c(CpsSoc *soc, s32 tcp_flags, s32 opt_flag);
extern void FUN_02022d90(CpsSoc *soc, u32 opt_flag);
extern void FUN_02022da4(CpsSoc *soc, u32 opt_flag);
extern void FUN_02022ef4(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, CpsSoc *soc);
extern s32 FUN_02022fe0(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, s32 seg_len);
extern void FUN_0202361c(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr);
extern void FUN_02023e14(void);
extern u32 FUN_02023f2c(void);
extern void FUN_02023f70(CpsSoc *soc);
extern void FUN_02023f84(void);
extern void FUN_02023f9c(void);
extern void FUN_02023fc8(u16 local_port, u16 remote_port, u32 remote_ip);
extern void FUN_02024028(void);
extern void FUN_0202405c(void);
extern void FUN_0202407c(CpsOsThread *dst_thread);
extern void FUN_02024094(u32 option_val);
extern s32 FUN_02024164(void);
extern void FUN_020241a4(CpsSoc *soc);
extern void FUN_020241f4(void);
extern void FUN_02024230(void);
extern u8 *FUN_020242b8(s32 *out_len, CpsSoc *soc);
extern u8 *FUN_0202430c(s32 *out_len, CpsSoc *soc);
extern u8 *FUN_02024388(s32 *out_len);
extern void FUN_0202447c(u32 byte_count);
extern s32 FUN_02024578(s32 hdr_buf, s32 hdr_len, s32 body_buf, s32 body_len, s32 flags, s32 timeout);
extern s32 FUN_02024928(void);
extern u8 *FUN_02024f74(u8 fill_byte, u32 min_len, u8 *cursor, u32 cur_len);
extern s32 FUN_020254c4(void);
extern void FUN_02025618(void);
extern u8 *FUN_02025684(u8 *name_ptr);
extern u32 FUN_0202595c(const u8 *str, const u8 **out_end);
extern s32 FUN_02025990(const u8 *ip_str, u32 *out_ip);
extern s32 FUN_02025a2c(s32 host_name, u32 dns_server_ip, s32 out_buf);

/* --- Group 3: NitroWiFi SOCL / SOC (28 functions) --- */
#define SOCL_Startup                         FUN_02025bc8
#define SOCLi_StartupCommandPackets          FUN_02025c04
#define SOCLi_InitCommandPacketPool          FUN_02025e3c
#define SOCLi_CleanupCommandPacketPool       FUN_02025ed0
#define SOCLi_AllocCommandPacket             FUN_02025f18
#define SOCLi_CreateCommandPacket            FUN_02025f40
#define SOCLi_FreeCommandPacket              FUN_02025f80
#define SOCLi_GetPrimaryPipe                 FUN_02025fa0
#define SOCLi_SendCommandPacket              FUN_02025fb4
#define SOCLi_SendCommandPacketToCtrlPipe    FUN_02026000
#define SOCLi_ExecCommandPacket              FUN_02026018
#define SOCLi_ExecCommandPacketInRecvPipe    FUN_02026088
#define SOCLi_ExecCommandPacketInSendPipe    FUN_02026098
#define SOCLi_ExecCommandPacketInCtrlPipe    FUN_020260a8
#define SOCL_CreateSocket                    FUN_02026170
#define SOCLi_AllocSocket                    FUN_02026220
#define SOCLi_CalcSocketSize                 FUN_02026288
#define SOCLi_CalcPipeThreadSize             FUN_02026308
#define SOCLi_CarveBuffer                    FUN_0202642c
#define SOCLi_InitPipeThread                 FUN_02026454
#define SOCL_Bind                            FUN_02026620
#define SOCLi_PeekRecvBuffer                 FUN_02026a5c
#define SOCLi_CopyRingToLinear               FUN_02027564
#define SOCL_Cleanup                         FUN_02027a50
#define SOCLi_CleanupStep                    FUN_02027b9c
#define SOCL_GetHostByName                   FUN_02027c18
#define SOC_GetSockName                      FUN_020282cc
#define SOC_Poll                             FUN_02028750

extern s32 FUN_02025bc8(SoclConfig *config);
extern s32 FUN_02025c04(void);
extern s32 FUN_02025e3c(s32 packet_count);
extern s32 FUN_02025ed0(void);
extern SoclCmdPacket3 *FUN_02025f18(s32 block_flag);
extern SoclCmdPacket3 *FUN_02025f40(void *handler, SoclSocket3 *sock, s32 block_flag);
extern void FUN_02025f80(SoclCmdPacket3 *pkt);
extern SoclCommandPipe *FUN_02025fa0(SoclSocket3 *sock);
extern s32 FUN_02025fb4(SoclCommandPipe *pipe, SoclCmdPacket3 *pkt);
extern s32 FUN_02026000(SoclSocket3 *sock, SoclCmdPacket3 *pkt);
extern s32 FUN_02026018(SoclCommandPipe *pipe, SoclCmdPacket3 *pkt);
extern s32 FUN_02026088(SoclSocket3 *sock, SoclCmdPacket3 *pkt);
extern s32 FUN_02026098(SoclSocket3 *sock, SoclCmdPacket3 *pkt);
extern s32 FUN_020260a8(SoclSocket3 *sock, SoclCmdPacket3 *pkt);
extern s32 FUN_02026170(const SoclSocketParam *param);
extern SoclSocket3 *FUN_02026220(const SoclSocketParam *param);
extern s32 FUN_02026288(const SoclSocketParam *param);
extern u32 FUN_02026308(const SoclPipeThreadParam *param);
extern u32 FUN_0202642c(u32 arena_ptr, SoclBufferDesc *out_desc, u32 byte_len);
extern u32 FUN_02026454(u32 arena_ptr, SoclCommandPipe *pipe, const SoclPipeThreadParam *param);
extern s32 FUN_02026620(SoclSocket3 *sock);
extern u8 *FUN_02026a5c(SoclSocket3 *sock, u32 *out_remaining, u16 *out_local_port, u16 *out_remote_port, u32 *out_remote_ip);
extern s32 FUN_02027564(u8 *dst_buf, s32 max_bytes, SoclRingCopyDesc *ring);
extern s32 FUN_02027a50(void);
extern s32 FUN_02027b9c(void);
extern u32 FUN_02027c18(const char *host_name);
extern s32 FUN_020282cc(SoclSocket3 *sock, SocSockAddrIn3 *out_addr);
extern s32 FUN_02028750(SocPollFd *fds, u32 nfds, s64 timeout_ticks);

/* --- Group 4: NitroWiFi CPS SSL / X.509 / Crypto / BigInt (31 functions) --- */
#define CPSi_SslLookupSessionCache           FUN_02028804
#define CPSi_SslInvalidateSession            FUN_02028a24
#define CPSi_SslGetUnixTime                  FUN_02028a8c
#define CPS_GetSslPriority                   FUN_02028ac4
#define CPS_SetSslPriority                   FUN_02028ad4
#define CPSi_SslEnterPriority                FUN_02028ae4
#define CPSi_SslRestorePriority              FUN_02028b30
#define CPSi_SslFindRootCa                   FUN_02028b7c
#define CPSi_Asn1ReadLength                  FUN_02028bc8
#define CPSi_X509AppendNameAttr              FUN_02028c18
#define CPSi_Asn1ParseTimeYmd                FUN_02028c84
#define CPSi_HostnameLabelLen                FUN_02029480
#define CPSi_MatchCertHostname               FUN_020294a4
#define CPSi_SslFindCipherInList             FUN_020297e8
#define CPSi_SslSelectCipherSuite            FUN_02029834
#define CPSi_SslIsSupportedCipher            FUN_02029894
#define CPSi_SslDeriveMasterSecret           FUN_02029ce4
#define CPSi_SslCompleteKeyExchange          FUN_02029f10
#define CPSi_SslIncrementSeqNum              FUN_0202a1c4
#define CPSi_SslRc4CryptRecord               FUN_0202a1e8
#define CPSi_SslReadExact                    FUN_0202a634
#define CPSi_SslUpdateHandshakeHashes        FUN_0202a6a0
#define CPS_SslAddRandomSeed                 FUN_0202ac1c
#define CPSi_SslVerifyFinished               FUN_0202b238
#define CPSi_SslConnect                      FUN_0202b334
#define CPSi_SslConsume                      FUN_0202b460
#define CPSi_SslGetLength                    FUN_0202b5f4
#define CPSi_SslClose                        FUN_0202b7a4
#define CPSi_SslShutdownCleanup              FUN_0202b824
#define CPSi_BigIntAdd                       FUN_0202c970
#define CPSi_BigIntSub                       FUN_0202cab0

extern void FUN_02028804(CpsSslConnection *ssl);
extern void FUN_02028a24(CpsSslConnection *ssl);
extern s32 FUN_02028a8c(void);
extern s32 FUN_02028ac4(void);
extern void FUN_02028ad4(s32 priority);
extern s32 FUN_02028ae4(void);
extern void FUN_02028b30(u32 priority);
extern s32 *FUN_02028b7c(CpsSslConnection *ssl, const char *ca_name);
extern u32 FUN_02028bc8(const u8 **cursor);
extern s8 *FUN_02028c18(s8 *dst_buf, const s8 *attr_src, u32 attr_len);
extern u32 FUN_02028c84(const u8 *time_str, s32 asn1_tag);
extern u32 FUN_02029480(const s8 *label);
extern s32 FUN_020294a4(const s8 *host_name, const s8 *pattern);
extern u32 FUN_020297e8(u32 list_addr, s32 count, u32 stride, u32 target_id);
extern u16 FUN_02029834(u32 list_addr, s32 count, u32 stride);
extern s32 FUN_02029894(u32 cipher_id);
extern void FUN_02029ce4(CpsSslConnection *ssl);
extern void FUN_02029f10(CpsSslConnection *ssl, s32 peer_key);
extern void FUN_0202a1c4(u8 *seq_end);
extern s32 FUN_0202a1e8(CpsSslConnection *ssl, u8 *payload, s32 length);
extern s32 FUN_0202a634(u8 *dst_buf, u32 byte_len, CpsSoc *soc);
extern void FUN_0202a6a0(CpsSslConnection *ssl, const void *msg, s32 msg_len);
extern void FUN_0202ac1c(const void *entropy, s32 byte_len);
extern s32 FUN_0202b238(CpsSoc *soc);
extern s32 FUN_0202b334(CpsSoc *soc);
extern void FUN_0202b460(u32 byte_count, CpsSoc *soc);
extern s32 FUN_0202b5f4(CpsSoc *soc);
extern void FUN_0202b7a4(CpsSoc *soc);
extern void FUN_0202b824(CpsSoc *soc);
extern void FUN_0202c970(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count);
extern void FUN_0202cab0(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count);

/* --- Group 5: NitroWiFi WCM (3 functions) --- */
#define WCM_EndSearchAsync                   FUN_0202dd84
#define WCMi_SetPhase                        FUN_0202e834
#define WCMi_SendKeepAliveNullPacket         FUN_0202fde8

extern s32 FUN_0202dd84(void);
extern void FUN_0202e834(s32 next_phase);
extern void FUN_0202fde8(void);

/* ============================================================================
 * External Callee Bridges & Prototypes (not defined in Batch 16B)
 * ========================================================================== */

/* CRT / SDK Init */
#define SDK_RegisterVersionHook              FUN_02000b9c
#define SDK_VersionHookSentinel              FUN_02000bdc
#define CRT_MemCmp                           FUN_020015ac
#define CRT_StrCmp                           FUN_02003e24

extern void FUN_02000b9c(void *hook);
extern void FUN_02000bdc(void);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 byte_len);
extern s32 FUN_02003e24(const char *lhs, const char *rhs);

/* NitroWiFi CPS / SOCL / SSL external callees */
#define CPSi_ClearIpConfig                   FUN_02020f6c
#define CPSi_PushRxRingFrame                 FUN_020216b8
#define CPSi_PeekRxRingFrame                 FUN_02021904
#define CPSi_LookupArpCache                  FUN_02021a08
#define CPSi_SendArpRequest                  FUN_02021ad8
#define CPSi_TransmitTcpSegment              FUN_0202235c
#define CPSi_HandleArpPacket                 FUN_02022678
#define CPSi_SendTcpReset                    FUN_02022db8
#define CPSi_HandleIpv4Packet                FUN_02023c50
#define CPSi_AllocEphemeralPort              FUN_02023e84
#define CPSi_TcpConnect                      FUN_020240b0
#define CPSi_TcpConsume                      FUN_020243ec
#define CPSi_TcpSendChunk                    FUN_020244b4
#define CPSi_TcpSendRaw                      FUN_020245b4
#define CPSi_UdpSendPacket                   FUN_02024890
#define CPSi_DhcpBuildMessage                FUN_02024de8
#define CPSi_DhcpBuildDiscover               FUN_02024fa8
#define CPSi_DhcpExchange                    FUN_02025174
#define CPSi_DnsExchange                     FUN_020256b4
#define CPS_Resolve                          FUN_02025a90
#define SOCLi_InitCpsStack                   FUN_02025c44
#define SOCLi_CommandPipeThread              FUN_020260c0
#define SOCLi_CreateSocketCallBack           FUN_020261ac
#define SOCLi_InitSocketPipes                FUN_02026330
#define SOCLi_BindCallBack                   FUN_02026678
#define SOCL_IsClosed                        FUN_020276d8
#define SOCL_Close                           FUN_0202770c
#define SOCL_ClearTrashList                  FUN_02027a14
#define SOCLi_CheckSocketState               FUN_02027af4
#define SOCL_GetHostID                       FUN_02027d48
#define SOCL_GetStatus                       FUN_02027db0
#define SOCLi_RoundUp4                       FUN_02027ec8
#define SOCLi_SocketRegister                 FUN_02027ed4
#define CPSi_SslStoreSessionCache            FUN_02028938
#define CPSi_SslProcessKeyExchange           FUN_02029a08
#define CPSi_SslMasterHashBlock              FUN_02029c48
#define CPSi_SslDeriveKeyMaterial            FUN_02029d44
#define CPSi_SslEncryptAlert                 FUN_0202a430
#define CPSi_SslReadHandshakeMsg             FUN_0202a94c
#define CPSi_SslRunHandshake                 FUN_0202b268
#define CPSi_SslReadWait                     FUN_0202b388
#define CPSi_SslPumpRecord                   FUN_0202b4b0
#define CPSi_Md5Init                         FUN_0202bdd4
#define CPSi_Md5Update                       FUN_0202be1c
#define CPSi_Sha1Init                        FUN_0202c694
#define CPSi_Sha1Update                      FUN_0202c6e8
#define CPSi_Sha1Final                       FUN_0202c7a0
#define CPSi_Rc4Crypt                        FUN_0202c8ac
#define CPSi_BigIntNormLen                   FUN_0202c918
#define WCMi_GetSystemWork                   FUN_0202e424
#define WCMi_KeepAliveAlarmHandler           FUN_0202e940
#define WCMi_SetDcfRecvCallback              FUN_0202fefc
#define WCMi_DcfSend                         FUN_0202ff1c
#define WCMi_DcfKeepAliveCallback            FUN_020300e4
#define WCMi_TryLockDcfMutex                 FUN_020300f8
#define WCMi_UnlockDcfMutex                  FUN_02030148
#define WM_SetDCFData                        FUN_020548c0

extern void FUN_02020f6c(s32 reason);
extern void FUN_020216b8(s32 src_mac, s32 dst_mac, s32 payload, s32 payload_len, s32 opt0, s32 opt1);
extern CpsEthFrame *FUN_02021904(u32 *out_len);
extern s32 FUN_02021a08(u32 target_ip);
extern void FUN_02021ad8(u32 target_ip);
extern void FUN_0202235c(s32 data, s32 len, CpsSoc *soc, s32 flags, s32 opt_flag);
extern void FUN_02022678(u8 *payload, u32 payload_len);
extern void FUN_02022db8(const CpsIpv4Hdr *ip_hdr, const CpsTcpHdr *tcp_hdr, s32 seg_len, s32 opt);
extern void FUN_02023c50(u8 *payload, u32 payload_len);
extern u16 FUN_02023e84(void);
extern s32 FUN_020240b0(CpsSoc *soc);
extern void FUN_020243ec(u32 byte_count, CpsSoc *soc);
extern s32 FUN_020244b4(s32 buf, s32 len, s32 flags, s32 timeout);
extern void FUN_020245b4(const u8 *buf, s32 len, s32 opt0, s32 opt1, CpsSoc *soc);
extern void FUN_02024890(const u8 *buf, s32 len);
extern u8 *FUN_02024de8(u8 *buf, s32 msg_type, s32 opt);
extern s32 FUN_02024fa8(void);
extern s32 FUN_02025174(s32 discover_len, s32 retry_idx);
extern s32 FUN_020256b4(s32 host_name, s32 query_type, s32 out_buf, s32 opt0, s32 opt1);
extern u32 FUN_02025a90(const char *host_name);
extern void FUN_02025c44(void);
extern void FUN_020260c0(void *arg);
extern void FUN_020261ac(void);
extern void FUN_02026330(SoclSocket3 *sock, const SoclSocketParam *param);
extern void FUN_02026678(void);
extern s32 FUN_020276d8(s32 sock_fd);
extern void FUN_0202770c(s32 sock_fd);
extern void FUN_02027a14(void);
extern s32 FUN_02027af4(s32 sock_fd);
extern u32 FUN_02027d48(SoclSocket3 *sock);
extern s32 FUN_02027db0(s32 sock_fd);
extern u32 FUN_02027ec8(u32 byte_len);
extern void FUN_02027ed4(SoclSocket3 *sock);
extern void FUN_02028938(CpsSslConnection *ssl, s32 opt0, s32 opt1);
extern void FUN_02029a08(CpsSslConnection *ssl, s32 peer_key, s32 key_len);
extern void FUN_02029c48(u8 *out_digest, const char *label, CpsSslConnection *ssl);
extern void FUN_02029d44(CpsSslConnection *ssl);
extern s32 FUN_0202a430(CpsSslConnection *ssl, u8 *record_buf);
extern s32 FUN_0202a94c(CpsSoc *soc);
extern s32 FUN_0202b268(CpsSoc *soc);
extern u8 *FUN_0202b388(s32 *out_len, CpsSoc *soc);
extern void FUN_0202b4b0(CpsSoc *soc);
extern void FUN_0202bdd4(void *ctx);
extern void FUN_0202be1c(void *ctx, const void *data, s32 byte_len);
extern void FUN_0202c694(void *ctx);
extern void FUN_0202c6e8(void *ctx, const void *data, s32 byte_len);
extern void FUN_0202c7a0(void *ctx, void *out_digest);
extern void FUN_0202c8ac(void *ctx, u8 *data, s32 byte_len);
extern s32 FUN_0202c918(const u16 *limbs, s32 limb_count);
extern WcmWork3 *FUN_0202e424(void);
extern void FUN_0202e940(void *arg);
extern void FUN_0202fefc(void *callback);
extern s32 FUN_0202ff1c(void *dst_mac, void *src_mac, s32 payload_len, s32 opt0, s32 opt1);
extern void FUN_020300e4(void);
extern s32 FUN_020300f8(void *mutex);
extern void FUN_02030148(void *mutex);
extern s32 FUN_020548c0(void *callback, u8 *dst_mac, u8 *send_buf, s32 send_len);

/* NitroSDK OS / RTC external callees (MI_CpuFill8, MI_CpuCopy8,
 * OS_DisableInterrupts, OS_RestoreInterrupts come from <nitro_sdk.h>) */
#define OS_CreateThread                      FUN_020666f8
#define OS_DestroyThread                     FUN_02066904
#define OS_JoinThread                        FUN_02066998
#define OS_IsThreadTerminated                FUN_020669c8
#define OS_SleepThread                       FUN_020669dc
#define OS_WakeupThreadDirect                FUN_02066a94
#define OS_YieldThread                       FUN_02066b00
#define OS_SetThreadPriority                 FUN_02066bb8
#define OS_GetThreadPriority                 FUN_02066c60
#define OS_Sleep                             FUN_02066c68
#define OS_InitMessageQueue                  FUN_02066f0c
#define OS_SendMessage                       FUN_02066f34
#define OS_ReceiveMessage                    FUN_02066fc8
#define OS_InitMutex                         FUN_02067184
#define OS_GetTick                           FUN_02067e0c
#define OS_SetAlarm                          FUN_02068114
#define OS_CancelAlarm                       FUN_020681f0
#define RTC_GetDate                          FUN_02068b3c
#define RTC_GetTime                          FUN_02068be8
#define RTC_ConvertDateTimeToSecond          FUN_020693d0

extern void FUN_020666f8(void *thread, void *func, void *arg, u32 stack_top, u32 stack_size, u32 prio);
extern void FUN_02066904(void *thread);
extern void FUN_02066998(void *thread);
extern s32 FUN_020669c8(void *thread);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a94(void *thread);
extern void FUN_02066b00(void);
extern void FUN_02066bb8(void *thread, u32 priority);
extern s32 FUN_02066c60(void *thread);
extern void FUN_02066c68(s32 msec);
extern void FUN_02066f0c(void *queue, void *msg_array, s32 msg_count);
extern s32 FUN_02066f34(void *queue, void *msg, s32 flags);
extern s32 FUN_02066fc8(void *queue, void *out_msg, s32 flags);
extern void FUN_02067184(void *mutex);
extern u64 FUN_02067e0c(void);
extern void FUN_02068114(void *alarm, u64 tick, void *handler, void *arg);
extern void FUN_020681f0(void *alarm);
extern void FUN_02068b3c(void *date);
extern void FUN_02068be8(void *time);
extern s32 FUN_020693d0(const void *date, const void *time);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NNS_ARM_V3_H */
