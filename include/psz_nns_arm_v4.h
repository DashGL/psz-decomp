/* Clean-room structs, constants, codegen-neutral helpers, and symbol bridges
 * for Phantasy Star Zero Batch 19B ARM-mode NitroSystem & NitroWiFi subsystems
 * (0x02020024..0x0202ff1c):
 *   - NNS_G3d / NNS_Gfd: Texture SRT command submission, VRAM transfer task
 *     queue, and linked-list texture/palette VRAM allocators (10 functions)
 *   - CPS Core / IP / ARP / ICMP / TCP / UDP / DHCP: RX ring, ARP cache,
 *     Ethernet/IPv4/ICMP/TCP/UDP send & receive, and DHCP (34 functions)
 *   - SOCL / SOC: Stack init, pipe threads, socket connect/bind/read/write/
 *     close/shutdown, UDP receive queue, status, and BSD API (26 functions)
 *   - CPS SSL / X.509 / Crypto / BigInt: Session cache, X.509 verification,
 *     SSLv3 handshake, key derivation & record I/O, MD5, SHA-1, BigInt (35 functions)
 *   - WCM: Wireless Connection Manager lifecycle, AP scan/list management,
 *     DCF callbacks, and DCF frame transmission (15 functions)
 */
#ifndef PSZ_NNS_ARM_V4_H
#define PSZ_NNS_ARM_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4/W7-free)
 * ========================================================================== */

#define NNS4_S8(x)                      ((s8)(x))
#define NNS4_U8(x)                      ((u8)(x))
#define NNS4_S16(x)                     ((s16)(x))
#define NNS4_U16(x)                     ((u16)(x))
#define NNS4_S32(x)                     ((s32)(x))
#define NNS4_U32(x)                     ((u32)(x))
#define NNS4_U64(x)                     ((u64)(x))
#define NNS4_S64(x)                     ((s64)(x))
#define NNS4_PTR(x)                     ((void *)(x))
#define NNS4_CPTR(x)                    ((const void *)(x))
#define NNS4_U8_PTR(x)                  ((u8 *)(x))
#define NNS4_CU8_PTR(x)                 ((const u8 *)(x))
#define NNS4_U16_PTR(x)                 ((u16 *)(x))
#define NNS4_U32_PTR(x)                 ((u32 *)(x))
#define NNS4_FN_PTR(fn)                 ((void *)(fn))
#define NNS4_VOLATILE_U32(lval)         (*(volatile u32 *)&(lval))
#define NNS4_VOLATILE_S16(lval)         (*(volatile s16 *)&(lval))
#define NNS4_VOLATILE_PTR(type, lval)   (*(type * volatile *)&(lval))

/* Endianness & network byte-order helpers */
#define NNS4_SWAP16(v)                  ((u16)(((s32)(u16)(v) >> 8) | ((u16)(v) << 8)))
#define NNS4_SWAP16_S(v)                ((u16)(((s32)(v) >> 8) | ((v) << 8)))
#define NNS4_SWAP16_U(v)                ((u16)(((u16)(v) >> 8) | ((u16)(v) << 8)))
#define NNS4_SWAP32(v)                  ((((v) >> 24) & 0xffu) | (((v) >> 8) & 0xff00u) | \
                                         (((v) << 8) & 0xff0000u) | (((v) << 24) & 0xff000000u))
#define NNS4_READ_BE16_BYTES(p, i)      (((p)[(i)] << 8) + (p)[(i) + 1])
#define NNS4_READ_BE16_AT(p, i)         (((p)[(i)] << 8) + ((p) + (i))[1])
#define NNS4_READ_BE16_BYTES_U(p, i)    (((u32)(p)[(i)] << 8) + (p)[(i) + 1])
#define NNS4_READ_BE24_BYTES(p, i)      (((((u32)(p)[(i)] << 8) + (p)[(i) + 1]) << 8) + (p)[(i) + 2])
#define NNS4_READ_BE24_SHIFT(p, i)      (((u32)(p)[(i)] << 16) + ((u32)(p)[(i) + 1] << 8) + (p)[(i) + 2])
#define NNS4_READ_BE32_U16PAIR(hi, lo)  (((u32)NNS4_SWAP16_S(hi) << 16) | NNS4_SWAP16_S(lo))
#define NNS4_READ_BE32_U16PAIR_U(hi, lo) (((u32)NNS4_SWAP16_U(hi) << 16) | NNS4_SWAP16_U(lo))
#define NNS4_READ_BE32_PAIR_RAW(hi, lo) (((NNS4_SWAP16_S(hi)) << 16) | NNS4_SWAP16_S(lo))
#define NNS4_READ_BE32_BYTES(p)         ((((u32)(u16)(((p)[0] << 8) | (p)[1])) << 16) | \
                                         (u16)(((p)[2] << 8) | (p)[3]))
#define NNS4_HI16(v)                    ((u16)((v) >> 16))
#define NNS4_LO16(v)                    ((u16)(v))
#define NNS4_HI16_HI8(v)                ((s32)(u16)((v) >> 16) >> 8)
#define NNS4_LO16_HI8(v)                ((s32)(u16)(v) >> 8)
#define NNS4_U32_BYTE3(v)               ((u8)((v) >> 24))
#define NNS4_U32_BYTE2(v)               ((u8)((v) >> 16))
#define NNS4_U32_BYTE1(v)               ((u8)((v) >> 8))
#define NNS4_U32_BYTE0(v)               ((u8)(v))
#define NNS4_TICK_TO_CPS(t)             ((u32)((t) >> 16))
#define NNS4_TICK_TO_CPS_U16(t)         ((u16)((t) >> 16))

/* Fixed-point, alignment, and address helpers */
#define NNS4_FX_MUL(a, b)               ((s32)((u64)((s64)(s32)(a) * (b)) >> 12))
#define NNS4_ALIGN_UP_4(v)              (((v) + 3u) & ~3u)
#define NNS4_ALIGN_PAD_4(v)             ((4u - ((v) & 3u)) & 3u)
#define NNS4_ALIGN_UP_8(v)              (((v) + 7u) & ~7u)
#define NNS4_ALIGN_DOWN_2(v)            ((v) & ~1u)
#define NNS4_ALIGN_UP_2(v)              (((v) + 1u) & ~1u)
#define NNS4_IS_MISALIGNED_32(p)        ((u32)(p) & 0x1fu)
#define NNS4_PACK_PLTT_KEY(addr, sz)    ((((sz) >> 3) << 16) | (((addr) << 13) >> 16))
#define NNS4_PTR_SUB(p, off)            ((u8 *)(p) - (off))
#define NNS4_PTR_ADD(p, off)            ((u8 *)(p) + (off))
#define NNS4_PTR_DIFF(hi, lo)           ((s32)((hi) - (lo)))
#define NNS4_PKT_DATA_PTR(pkt)          (((u32 *)(u32)(u64)(u32)&(pkt)) + 1)

/* Codegen-neutral boolean / predicate helpers (keeps E4/W9 out of .c bodies) */
#define NNS4_SOCL_IS_OPEN(s)            ((s) != 0 && ((s)->state_flags & SOCL_FLAG_OPEN))
#define NNS4_SOCL_IS_STREAM(s)          ((s)->flag_mode == SOCL_MODE_TCP || (s)->flag_mode == SOCL_MODE_SSL)
#define NNS4_SOCL_IS_NOT_STREAM(s)      ((s)->flag_mode != SOCL_MODE_TCP && (s)->flag_mode != SOCL_MODE_SSL)
#define NNS4_SOCL_CONNECT_ERR_OR_BUSY(s, fallback) \
                                        ((NNS4_VOLATILE_S16((s)->state_flags) & SOCL_FLAG_ERROR) ? (s)->last_result : (fallback))
#define NNS4_SOCL_SELECT_BLOCK_ERR(s, err) ((s)->flag_block == 1 ? (err) : 0)
#define NNS4_SOCL_SELECT_CONNECT_RET(s, r) ((s)->flag_block == 1 ? (r) : SOCL_ERR_EINPROGRESS_V4)
#define NNS4_SOCL_PEEK_FLAG(flags, pipe) (((flags) & SOCL_MSG_PEEK) && (pipe) != 0 ? 1 : 0)
#define NNS4_SOCL_SELECT_CTRL_PIPE(s)   ((s)->flag_mode == SOCL_MODE_SEND_ONLY ? (void *)(s)->send_pipe : (void *)(s)->recv_pipe)
#define NNS4_SOCL_EOF_OR_EINVAL(avail)  ((avail) == 0 ? 0 : SOCL_ERR_EINVAL)
#define NNS4_SOCL_HDR_SIZE(is_stream)   ((is_stream) ? SOCL_TCP_HDR_OFFSET : SOCL_UDP_HDR_OFFSET)
#define NNS4_SOC_USE_DHCP(flag)         ((flag) == 1 ? 1 : 0)
#define NNS4_SSL_CERT_TIME_ERR(ok)      ((ok) != 0 ? 0 : CPS_X509_ERR_EXPIRED)
#define NNS4_SSL_NEEDS_DECRYPT(st, ty, ln) \
                                        (((u8)((st) + 0xf9) <= 1 && (ty) != CPS_SSL_REC_ALERT) || \
                                         ((ty) == CPS_SSL_REC_ALERT && (ln) > CPS_SSL_PLAIN_ALERT_LEN))
#define NNS4_WCM_ACTIVE_SCAN_MODE(opt)  ((u16)((((opt) & WCM_OPT_SCAN_TYPE_MASK) != WCM_OPT_SCAN_TYPE_MASK)))
#define NNS4_RNG_PORT_U16(v)            ((u16)(((u64)(v) * 0x10000ULL) >> 32))
#define NNS4_BIGINT_BIT_TEST(arr, cnt, bit) \
                                        ((arr)[(cnt) - ((s32)(bit) >> 4) - 1] & (0x8000u >> ((bit) & 0xf)))
#define NNS4_BIGINT_EXP_SQUARE_SENTINEL ((const u16 *)1)
#define NNS4_MD5_F(b, c, d)             ((d) ^ ((b) & ((c) ^ (d))))
#define NNS4_MD5_G(b, c, d)             ((c) ^ ((d) & ((b) ^ (c))))
#define NNS4_MD5_H(b, c, d)             ((b) ^ (c) ^ (d))
#define NNS4_MD5_I(b, c, d)             ((c) ^ ((b) | ~(d)))
#define NNS4_ROTL32(x, s)               (((x) << (s)) | ((x) >> (32 - (s))))
#define NNS4_MD5_STEP(fn, a, b, c, d, k, s) \
    (a) += fn(b, c, d) + block_words[k_CpsMd5WordOrder[k]] + k_CpsMd5SineTable[k]; \
    (a) = (b) + NNS4_ROTL32(a, s);
#define NNS4_CPS_TCP_SYN_MSS_OPT(mss)   ((u32)(mss) + 0x02040000u)
#define NNS4_CPS_IP_HDR_LEN(ver_ihl)    (((ver_ihl) & 0x0f) * 4)
#define NNS4_CPS_TCP_HDR_LEN(off_byte)  (((s32)((off_byte) & 0xf0)) / 4)
#define NNS4_CPS_RX_RING_LEN_AT(buf, pos) (*(u16 *)((buf) + (pos)))
#define NNS4_WCM_RSSI_BYTE(buf)         (((s32)*(const u16 *)((const u8 *)(buf) + 14) >> 8) & 0xff)
#define NNS4_ETH_DST_BYTE(p, i)         (((u8 *)(p))[(i) - 14])
#define NNS4_NEG_U16(p, off)            (*(u16 *)((u8 *)(p) - (off)))
#define NNS4_POS_U16(p, off)            (*(u16 *)((u8 *)(p) + (off)))
#define NNS4_NEG_U8(p, off)             (((u8 *)(p))[-(off)])
#define NNS4_PTR_ADD_U32(p, off)        ((const u8 *)((u32)(p) + (off)))
#define NNS4_IP_MULTICAST_BYTE3(ip)     ((u8)(((u32)(ip) >> 16) & 0x7fu))
#define NNS4_SSL_CLIENT_HELLO_PKT_ADV(p) ((const u8 *)(((s32)(p) + 0x23) & 0xffffffffffffffffULL))
#define NNS4_SSL_TMP_MD5_CTX(s)         ((CpsMd5Ctx4 *)((u32)(s) + 0x3fc))

/* ============================================================================
 * Domain Constants
 * ========================================================================== */

/* NitroSystem G3D / GFD constants */
#define NNS_G3D_CMD_TEX_MTX_LOAD44      0x00101610u
#define NNS_G3D_CMD_TEX_MTX_MULT44      0x00101810u
#define NNS_G3D_TEX_SRT_FLAG_LOAD       8u
#define NNS_G3D_TEX_SRT_MODE_MASK       7u
#define NNS_G3D_MTX_MODE_TEXTURE        3u
#define NNS_G3D_MTX_MODE_POS_VEC        2u
#define NNS_G3D_FX32_ONE                0x1000
#define NNS_G3D_TEX_SRT_PKT_WORDS       18u

#define NNS_GFD_PLTT_MIN_SIZE           8u
#define NNS_GFD_PLTT_MAX_SIZE           0x7fff8u
#define NNS_GFD_PLTT_4COLOR_LIMIT       0x10000u
#define NNS_GFD_PLTT_ALIGN_4COLOR       8u
#define NNS_GFD_PLTT_ALIGN_DEFAULT      16u
#define NNS_GFD_LNK_BLOCK_SIZE_SHIFT    4u

/* CPS IPv4 / Ethernet / ARP / ICMP / TCP / UDP / DHCP / DNS constants */
#define CPS_IPV4_LOOPBACK_V4            0x7f000001u
#define CPS_IPV4_BROADCAST_V4           0xffffffffu
#define CPS_IPV4_VER_IHL_20             0x45u
#define CPS_IPV4_DEFAULT_TTL            128u
#define CPS_IPV4_HDR_LEN                20
#define CPS_IPV4_MAX_PAYLOAD            1480u
#define CPS_IPV4_FRAG_MORE_BIT          0x2000u
#define CPS_IPV4_FRAG_UNIT_1480         185u
#define CPS_IPV4_PROTO_ICMP             1u
#define CPS_IPV4_PROTO_TCP              6u
#define CPS_IPV4_PROTO_UDP              17u

#define CPS_ETH_HDR_BYTES               14
#define CPS_ETH_SRC_MAC_BACK            8
#define CPS_ETH_TYPE_BACK               2
#define CPS_ETH_MAC_BYTES               6
#define CPS_ETH_SNAP_HDR_BYTES          8
#define CPS_ETH_TYPE_IPV4               0x0800u
#define CPS_ETH_TYPE_ARP_BE             0x0608u
#define CPS_ETH_MULTICAST_OUI0          0x01u
#define CPS_ETH_MULTICAST_OUI1          0x00u
#define CPS_ETH_MULTICAST_OUI2          0x5eu

#define CPS_ARP_PKT_MIN_LEN             0x1cu
#define CPS_ARP_FRAME_LEN               0x2a
#define CPS_ARP_HTYPE_ETH_BE            0x0100u
#define CPS_ARP_PTYPE_IPV4_BE           0x0008u
#define CPS_ARP_HLEN_PLEN_BE            0x0406u
#define CPS_ARP_OP_REQUEST              1u
#define CPS_ARP_OP_REPLY                2u
#define CPS_ARP_OP_REPLY_BE             0x0200u
#define CPS_ARP_CACHE_SLOTS             8u
#define CPS_ARP_CACHE_BYTES             0x60
#define CPS_ARP_PROBE_TIMEOUT_TICKS     0x17
#define CPS_ARP_PROBE_SLEEP_MS          100
#define CPS_ARP_CONFLICT_REASON         4
#define CPS_ARP_MAC_ADDR_LEN            10

#define CPS_RX_RING_MIN_FRAME           8u
#define CPS_RX_RING_MAX_FRAME           1508u
#define CPS_RX_RING_ETHERTYPE_HI        8u
#define CPS_RX_RING_ETHERTYPE_LO_IP     0u
#define CPS_RX_RING_ETHERTYPE_LO_ARP    6u
#define CPS_RX_RING_STRIDE_OVERHEAD     9u
#define CPS_RX_RING_LEN_FIELD_BYTES     2u

#define CPS_IP_FRAG_SLOTS               8
#define CPS_ICMP_TYPE_ECHO_REPLY        0
#define CPS_ICMP_TYPE_ECHO_REQ          8
#define CPS_ICMP_HDR_LEN                8u
#define CPS_UDP_HDR_LEN                 8u
#define CPS_UDP_PROTO_BE                0x1100u
#define CPS_UDP_PSEUDO_AND_HDR_LEN      0x14

#define CPS_TCP_STATE_CLOSED_V4         0
#define CPS_TCP_STATE_LISTEN_V4         1
#define CPS_TCP_STATE_SYN_SENT_V4       2
#define CPS_TCP_STATE_ESTABLISHED_V4    4
#define CPS_TCP_STATE_CLOSE_WAIT_V4     6
#define CPS_TCP_STATE_FIN_WAIT1_V4      7
#define CPS_TCP_STATE_FIN_WAIT2_V4      8
#define CPS_TCP_STATE_TIME_WAIT_V4      9
#define CPS_UDP_STATE_OPEN_V4           10
#define CPS_UDP_STATE_PING_V4           11

#define CPS_BLOCK_NONE_V4               0
#define CPS_BLOCK_TCP_CONNECT_V4        1
#define CPS_BLOCK_TCP_READ_V4           2
#define CPS_BLOCK_UDP_READ_V4           3

#define CPS_TCP_FLAG_FIN                0x01u
#define CPS_TCP_FLAG_SYN                0x02u
#define CPS_TCP_FLAG_SYN_FIN_MASK       0x03u
#define CPS_TCP_FLAG_RST                0x04u
#define CPS_TCP_FLAG_ACK                0x10u
#define CPS_TCP_FLAG_FIN_ACK            0x11u
#define CPS_TCP_FLAG_SYN_ACK            0x12u
#define CPS_TCP_FLAG_RST_ACK            0x14u
#define CPS_TCP_FLAG_PSH_ACK            0x18u
#define CPS_TCP_FLAG_CTRL_MASK          0x17
#define CPS_TCP_FLAG_PSH_URG_MASK       0x28u
#define CPS_TCP_PROTO_BE                0x0600u
#define CPS_TCP_HDR_BASE_LEN            20u
#define CPS_TCP_HDR_SYN_LEN             24u
#define CPS_TCP_PSEUDO_HDR_LEN          12u
#define CPS_TCP_CONNECT_MAX_RETRIES     3u
#define CPS_TCP_CONNECT_OPT_SYN         0x18
#define CPS_TCP_ACK_REASON_CONSUME      0x1b
#define CPS_TCP_SEND_TIMEOUT_TICKS      159
#define CPS_TCP_ACK_WAIT_TICKS          15
#define CPS_TCP_SOC_STRUCT_SIZE         0x64
#define CPS_EPHEMERAL_PORT_MIN          1024u
#define CPS_EPHEMERAL_PORT_MAX          5000u
#define CPS_CHECKSUM_VALID              0xffffu

#define CPS_DHCP_BOOT_REQUEST_ETHER_BE  0x0101u
#define CPS_DHCP_FIXED_HDR_SIZE         0xec
#define CPS_DHCP_MAGIC_HI_BE            0x8263u
#define CPS_DHCP_MAGIC_LO_BE            0x6353u
#define CPS_DHCP_OPT_MSGTYPE_LEN_BE     0x0135u
#define CPS_DHCP_MSG_DISCOVER           1
#define CPS_DHCP_MSG_REQUEST            3
#define CPS_DHCP_OPT_REQ_IP             0x32u
#define CPS_DHCP_OPT_SERVER_ID          0x36u
#define CPS_DHCP_OPT_CLIENT_ID          0x3du
#define CPS_DHCP_OPT_CLIENT_ID_LEN      7u
#define CPS_DHCP_OPT_HOSTNAME           0x0cu
#define CPS_DHCP_OPT_HOSTNAME_LEN       0x0au
#define CPS_DHCP_OPT_PARAM_REQ          0x37u
#define CPS_DHCP_OPT_SUBNET_MASK        1u
#define CPS_DHCP_OPT_ROUTER             3u
#define CPS_DHCP_OPT_DNS                6u
#define CPS_DHCP_OPT_END_V4             0xffu
#define CPS_DHCP_MIN_PACKET_LEN         0x12c
#define CPS_DHCP_HDR_END_OFFSET         0x10d
#define CPS_DHCP_CLIENT_PORT_V4         68
#define CPS_DHCP_SERVER_PORT_V4         67
#define CPS_DHCP_RENEW_TRIES            4
#define CPS_DHCP_RENEW_ACK              2
#define CPS_DHCP_RENEW_MIN_WAIT_SEC     0x3cu
#define CPS_DHCP_STATE_RENEW            1
#define CPS_DHCP_STATE_REBIND           2
#define CPS_DNS_RETRY_PASSES            3
#define CPS_DNS_SERVER_COUNT            2

/* SOCL / SOC constants */
#define SOCL_ERR_EAGAIN_V4              (-6)
#define SOCL_ERR_ECANCELED              (-11)
#define SOCL_ERR_ECONNRESET             (-15)
#define SOCL_ERR_EINPROGRESS_V4         (-0x1a)
#define SOCL_ERR_EINVAL                 (-0x1c)
#define SOCL_ERR_EISCONN                (-0x1e)
#define SOCL_ERR_ENOBUFS_V4             (-0x21)
#define SOCL_ERR_EMSGSIZE               (-0x23)
#define SOCL_ERR_ENETRESET_V4           (-0x27)
#define SOCL_ERR_ENOTCONN               (-0x38)
#define SOCL_ERR_ECONNREFUSED           (-0x4c)

#define SOCL_FLAG_OPEN                  0x01
#define SOCL_FLAG_CONNECTING            0x02
#define SOCL_FLAG_CONNECTED             0x04
#define SOCL_FLAG_CLOSING_WRITE         0x08
#define SOCL_FLAG_CLOSING               0x10
#define SOCL_FLAG_CLOSED                0x20
#define SOCL_FLAG_ERROR                 0x40
#define SOCL_FLAG_RESET                 0x80
#define SOCL_FLAG_CONN_MASK             0x06
#define SOCL_FLAG_ACTIVE_MASK           0x0e
#define SOCL_FLAG_CLOSE_MASK            0x18

#define SOCL_MODE_TCP                   0
#define SOCL_MODE_UDP                   1
#define SOCL_MODE_SEND_ONLY             2
#define SOCL_MODE_SSL                   4

#define SOCL_MSG_PEEK                   2
#define SOCL_MSG_DONTWAIT               4
#define SOCL_BLOCK_FLAG_WAIT            1
#define SOCL_SEND_BLOCK_MODE_STREAM     3
#define SOCL_TCP_HDR_OFFSET             0x36
#define SOCL_UDP_HDR_OFFSET             0x2a
#define SOCL_UDP_NODE_HDR_SIZE          0x0c
#define SOCL_READ_POLL_SLEEP_MS         10
#define SOCL_STATUS_READABLE            0x01
#define SOCL_STATUS_WRITABLE            0x08
#define SOCL_STATUS_ERROR               0x20
#define SOCL_STATUS_HUP                 0x40
#define SOCL_STATUS_INVALID             0x80
#define SOCL_CPS_DEFAULT_LAN_BUF        0x4000u
#define SOCL_CPS_DEFAULT_MTU            0x240
#define SOCL_CPS_DEFAULT_RWIN           0x10c0
#define SOCL_CPS_MTU_HDR_OVERHEAD       0x28
#define SOCL_CPS_DEFAULT_PRIO           11u
#define SOCL_CPS_CONFIG_BYTES           0x30u
#define SOCL_CMD_POOL_DEFAULT_MAX       0x40
#define SOCL_SOCKET_BASE_SIZE           0x80
#define SOCL_RECV_PIPE_SIZE             0x114
#define SOCL_SEND_PIPE_SIZE             0x110
#define SOC_HOST_NAME_BUF_SIZE          0x101
#define SOC_AF_INET_V4                  2
#define SOC_IPV4_ADDR_LEN               4
#define OS_PROCMODE_IRQ                 0x12

/* CPS SSL / X.509 / Crypto / BigInt constants */
#define CPS_SSL_VERSION_MAJOR_V4        3
#define CPS_SSL_VERSION_MINOR_V4        0
#define CPS_SSL_REC_CHANGE_CIPHER       0x14
#define CPS_SSL_REC_ALERT               0x15
#define CPS_SSL_REC_HANDSHAKE           0x16
#define CPS_SSL_REC_APPDATA             0x17
#define CPS_SSL_REC_HDR_LEN             5
#define CPS_SSL_MAX_RECORD_LEN          0x4805u
#define CPS_SSL_MAX_FRAGMENT_LEN        0xb4f
#define CPS_SSL_ENCRYPT_OVERHEAD        25
#define CPS_SSL_PLAIN_ALERT_LEN         7u
#define CPS_SSL_ALERT_FATAL             2
#define CPS_SSL_V2_HELLO_TAG            0x80u
#define CPS_SSL_HS_HDR_LEN              4
#define CPS_SSL_HS_CLIENT_HELLO         1
#define CPS_SSL_HS_SERVER_HELLO         2
#define CPS_SSL_HS_CERTIFICATE          11
#define CPS_SSL_HS_CERT_REQUEST         13
#define CPS_SSL_HS_SERVER_HELLO_DONE    14
#define CPS_SSL_HS_CLIENT_KEY_EXCHANGE  16
#define CPS_SSL_HS_FINISHED             20
#define CPS_SSL_FINISHED_MSG_LEN        0x28
#define CPS_SSL_FINISHED_BODY_LEN       0x24
#define CPS_SSL_CHANGE_AND_FIN_ALLOC    0x83
#define CPS_SSL_CLIENT_HELLO_ALLOC      0x98u
#define CPS_SSL_RANDOM_LEN              0x20
#define CPS_SSL_RANDOM_BYTES_LEN        0x1c
#define CPS_SSL_SESSION_ID_BYTES        0x20
#define CPS_SSL_MASTER_SECRET_BYTES     0x30
#define CPS_SSL_SEQ_NUM_BYTES           8
#define CPS_SSL_PAD_INNER               0x36
#define CPS_SSL_PAD_OUTER               0x5c
#define CPS_SSL_MD5_PAD_LEN             0x30
#define CPS_SSL_SHA1_PAD_LEN            0x28
#define CPS_SSL_MD5_DIGEST_BYTES        0x10
#define CPS_SSL_SHA1_DIGEST_BYTES       0x14
#define CPS_SSL_MD5_CTX_BYTES           0x58
#define CPS_SSL_SHA1_CTX_BYTES          0x5c
#define CPS_SSL_CIPHER_RC4_MD5_V4       4
#define CPS_SSL_CIPHER_RC4_SHA1_V4      5
#define CPS_SSL_CIPHER_SUITE_COUNT      2u
#define CPS_SSL_SESSION_SLOTS           4
#define CPS_SSL_SESSION_TIMEOUT_TICKS   0x3bd
#define CPS_SSL_HS_TIMEOUT_TICKS        0xef
#define CPS_SSL_STATE_INIT              0
#define CPS_SSL_STATE_CLIENT_HELLO      1
#define CPS_SSL_STATE_SERVER_HELLO      2
#define CPS_SSL_STATE_CERT_OK           3
#define CPS_SSL_STATE_SERVER_DONE       4
#define CPS_SSL_STATE_FINISHED          6
#define CPS_SSL_STATE_CHANGE_CIPHER     7
#define CPS_SSL_STATE_ACTIVE_V4         8
#define CPS_SSL_STATE_ERROR             9
#define CPS_SSL_V3_HELLO_SESSION_OFF    0x22
#define CPS_SSL_V2_HELLO_CIPHER_OFF     8
#define CPS_SSL_V2_CIPHER_STRIDE        3
#define CPS_SSL_V3_CIPHER_STRIDE        2
#define CPS_SSL_FIN_HASH_LABEL_LEN      4

#define CPS_X509_HASH_MD5               3
#define CPS_X509_HASH_SHA1              4
#define CPS_X509_ERR_NO_ROOT_CA         1u
#define CPS_X509_ERR_BAD_SIG            2u
#define CPS_X509_ERR_BAD_ALG            3u
#define CPS_X509_ERR_BAD_CERT           4u
#define CPS_X509_ERR_HOST_MISMATCH      0x4000u
#define CPS_X509_ERR_EXPIRED            0x8000u
#define CPS_X509_MIN_MODULUS_LEN        0x33u
#define CPS_X509_ASN1_SEQ_TAG           0x30u
#define CPS_X509_PKCS1_PAD_BYTE         0xffu
#define CPS_X509_RTC_YEAR_BASE          2000

#define CPS_MD5_BLOCK_BYTES             0x40u
#define CPS_MD5_BLOCK_MASK              0x3fu
#define CPS_SHA1_BLOCK_BYTES            0x40u
#define CPS_SHA1_BLOCK_MASK             0x3fu
#define CPS_BIGINT_HALF_MAX_PROD        0x7fff8000u
#define CPS_BIGINT_LIMB_MAX             0xffffu
#define CPS_BIGINT_CRT_OUTPUT_BYTES     48
#define CPS_BIGINT_CRT_WORK_MULT        20u
#define CPS_BIGINT_MONT_WORK_MULT       22u

/* WCM constants */
#define WCM_WORK_MIN_SIZE               0x2300u
#define WCM_WORK_BUF_OFFSET_SCAN        0x1500
#define WCM_SCAN_BUF_SIZE               0x400u
#define WCM_DCF_RECV_CACHE_BYTES        0x620u
#define WCM_BSS_DESC_BYTES              0xc0
#define WCM_WEP_KEY_BYTES               80u
#define WCM_WEP_BLOCK_BYTES             82u
#define WCM_SSID_MAX_LEN                0x20
#define WCM_MAC_ADDR_LEN                6
#define WCM_AP_LIST_HDR_BYTES           0x0cu
#define WCM_AP_LIST_ENTRY_BYTES         0xd0u
#define WCM_AP_LIST_MIN_BUF             12u

#define WCM_PHASE_WAIT                  1
#define WCM_PHASE_WAIT_TO_IDLE          2
#define WCM_PHASE_IDLE_V4               3
#define WCM_PHASE_IDLE_TO_WAIT          4
#define WCM_PHASE_IDLE_TO_SEARCH        5
#define WCM_PHASE_SEARCHING_V4          6
#define WCM_PHASE_IDLE_TO_DCF           8
#define WCM_PHASE_DCF_ACTIVE_V4         9
#define WCM_PHASE_DCF_TO_IDLE           10
#define WCM_PHASE_FATAL_V4              11
#define WCM_PHASE_IRREGULAR             12
#define WCM_PHASE_TERMINATING           13

#define WCM_NOTIFY_NONE                 0
#define WCM_NOTIFY_STARTUP              1
#define WCM_NOTIFY_CLEANUP              2
#define WCM_NOTIFY_BEGIN_SEARCH         3
#define WCM_NOTIFY_CONNECT              5
#define WCM_NOTIFY_DISCONNECT           6
#define WCM_NOTIFY_TERMINATE            9

#define WCM_RES_SUCCESS_V4              0
#define WCM_RES_FAILURE_V4              1
#define WCM_RES_PROGRESS_V4             2
#define WCM_RES_ACCEPT_V4               3
#define WCM_RES_REJECT                  4
#define WCM_RES_WMDISABLE               5
#define WCM_RES_NOT_ENOUGH_MEM          6
#define WCM_RES_FATAL_ERROR             7

#define WCM_WM_ERR_SUCCESS              0
#define WCM_WM_ERR_OPERATING            2
#define WCM_WM_ERR_ILLEGAL_STATE        3
#define WCM_WM_ERR_WM_DISABLE           4
#define WCM_WM_ERR_INVALID_PARAM        6
#define WCM_WM_ERR_FIFO_ERROR           8
#define WCM_WM_STATE_READY              0
#define WCM_WM_STATE_STOP               1
#define WCM_WM_STATE_IDLE               2
#define WCM_WM_DCF_STATE_START          14
#define WCM_WM_DCF_STATE_RECV           15
#define WCM_WM_LIFETIME_DEFAULT_FRAME   80u
#define WCM_WM_LIFETIME_NONE            0xffffu

#define WCM_OPT_CHANNEL_UPDATE          0x00008000u
#define WCM_OPT_CHANNEL_MASK            0x00003ffeu
#define WCM_OPT_CHANNEL_DEFAULT         0x0000a082u
#define WCM_OPT_POWER_UPDATE            0x00020000u
#define WCM_OPT_POWER_MASK              0x00010000u
#define WCM_OPT_AUTH_UPDATE             0x00080000u
#define WCM_OPT_AUTH_MASK               0x00040000u
#define WCM_OPT_SCAN_UPDATE             0x00200000u
#define WCM_OPT_SCAN_MASK               0x00100000u
#define WCM_OPT_SCAN_TYPE_MASK          0x00300000u
#define WCM_OPT_ROUNDSCAN_UPDATE        0x00800000u
#define WCM_OPT_ROUNDSCAN_MASK          0x00400000u
#define WCM_NOTIFY_CODE_DCF_START_OK    0x872
#define WCM_NOTIFY_CODE_DCF_BAD_STATE   0x881
#define WCM_NOTIFY_CODE_DCF_BAD_ERR     0x88c
#define WCM_DCF_ERR_NOT_INIT            (-1)
#define WCM_DCF_ERR_NOT_CONNECTED       (-4)
#define WCM_DCF_ERR_SEND_FAILED         (-5)

/* ============================================================================
 * Subsystem 1: NitroSystem G3D & GFD Types
 * ========================================================================== */

typedef struct NnsG3dMatData4 {
    u32 flags;                          /* +0x00 */
    u32 _unk04[11];                     /* +0x04..+0x2f */
    s32 scale_s;                        /* +0x30 ([12]) */
    s32 scale_t;                        /* +0x34 ([13]) */
} NnsG3dMatData4;

typedef struct NnsG3dTexSrtPacket4 {
    u32 cmd;                            /* +0x00 */
    u32 mtx_mode_tex;                   /* +0x04 */
    s32 mtx[16];                        /* +0x08..+0x47 */
    u32 mtx_mode_pos;                   /* +0x48 */
} NnsG3dTexSrtPacket4;

typedef struct NnsGfdVramTransferTask4 {
    u32 type;                           /* +0x00 */
    u32 dst_addr;                       /* +0x04 */
    u32 src_addr;                       /* +0x08 */
    u32 byte_size;                      /* +0x0c */
} NnsGfdVramTransferTask4;              /* 0x10 bytes */

typedef struct NnsGfdVramTransferQueue4 {
    u32 task_array_addr;                /* +0x00 */
    u32 max_tasks;                      /* +0x04 */
    u16 front_idx;                      /* +0x08 */
    u16 rear_idx;                       /* +0x0a */
    u16 task_count;                     /* +0x0c */
    u16 _pad0e;                         /* +0x0e */
    u32 total_bytes;                    /* +0x10 */
} NnsGfdVramTransferQueue4;

typedef struct NnsGfdLnkVramBlock4 {
    u32 addr;                           /* +0x00 */
    u32 size;                           /* +0x04 */
    struct NnsGfdLnkVramBlock4 *prev;   /* +0x08 */
    struct NnsGfdLnkVramBlock4 *next;   /* +0x0c */
} NnsGfdLnkVramBlock4;

/* ============================================================================
 * Subsystem 2: NitroWiFi CPS / TCP / IP / ARP / DHCP / DNS Types
 * ========================================================================== */

struct CpsOsThread4;
struct CpsSslConnection4;

typedef struct CpsArpEntry4 {
    u32 ip;                             /* +0x00 */
    u8 mac[6];                          /* +0x04..+0x09 */
    u16 timestamp;                      /* +0x0a */
} CpsArpEntry4;                         /* 0x0c bytes */

typedef struct CpsIpFragSlot4 {
    u32 _unk00;                         /* +0x00 */
    u16 active_flag;                    /* +0x04 */
    u8 _pad06[0x2e];                    /* +0x06..+0x33 */
    void *packet_buf;                   /* +0x34 */
} CpsIpFragSlot4;                       /* 0x38 bytes */

typedef struct CpsRngState4 {
    u64 seed;                           /* +0x00 */
    u64 mult;                           /* +0x08 */
    u64 add;                            /* +0x10 */
} CpsRngState4;

typedef struct CpsGlobalState4 {
    u8 tx_error_flag;                   /* +0x00 */
    u8 ip_conflict_flag;                /* +0x01 */
    u16 mss_limit;                      /* +0x02 */
    u16 _unk04;                         /* +0x04 */
    u16 ip_id_counter;                  /* +0x06 */
    u16 ephemeral_port;                 /* +0x08 */
    u16 _unk0a;                         /* +0x0a */
    s32 no_ip_reason;                   /* +0x0c */
    u32 _unk10;                         /* +0x10 */
    u32 _unk14;                         /* +0x14 */
    void (*dhcp_hook_fn)(void);         /* +0x18 */
    u32 net_mask;                       /* +0x1c ([7]) */
    u32 dhcp_server_ip;                 /* +0x20 ([8]) */
    s32 yield_sleep_ms;                 /* +0x24 ([9]) */
    volatile u32 rx_write_pos;          /* +0x28 ([10]) */
    u32 gateway_ip;                     /* +0x2c ([11]) */
    volatile u32 rx_read_pos;           /* +0x30 ([12]) */
    u32 dhcp_offered_ip;                /* +0x34 ([13]) */
    u32 dhcp_renew_interval;            /* +0x38 ([14]) */
    s32 host_config;                    /* +0x3c ([15]) */
    void (*free_fn)(void *ptr);         /* +0x40 ([16]) */
    s32 cleanup_requested;              /* +0x44 ([17]) */
    s32 (*link_is_up_fn)(void);         /* +0x48 ([18]) */
    u32 dhcp_lease_sec;                 /* +0x4c ([19]) */
    u32 my_ip;                          /* +0x50 ([20]) */
    struct CpsOsThread4 *rx_wait_thread;/* +0x54 ([21]) */
    u8 *rx_buf_base;                    /* +0x58 ([22]) */
    u32 rx_buf_size;                    /* +0x5c ([23]) */
    u32 dns_ip0;                        /* +0x60 ([24]) */
    u32 dns_ip1;                        /* +0x64 ([25]) */
    u64 rng_state;                      /* +0x68 ([13] u64) */
    u64 rng_mul;                        /* +0x70 ([14] u64) */
    u64 rng_add;                        /* +0x78 ([15] u64) */
    u8 _pad80[0xe0];                    /* +0x80..+0x15f */
    u32 reset_soc_remote_ip;            /* +0x160 (0x021071b4) */
} CpsGlobalState4;

typedef struct CpsResetSocAlias4 {
    u8 _pad00[0x4e];                    /* +0x00..+0x4d */
    u16 local_port;                     /* +0x4e (0x021071a2) */
    u8 _pad50[0x0c];                    /* +0x50..+0x5b */
    u16 remote_port;                    /* +0x5c (0x021071b0) */
} CpsResetSocAlias4;

typedef struct CpsSoc4 {
    struct CpsOsThread4 *owner_thread;  /* +0x00 */
    s32 block_type;                     /* +0x04 */
    u8 state;                           /* +0x08 */
    u8 is_ssl;                          /* +0x09 */
    u16 local_port;                     /* +0x0a */
    struct CpsSslConnection4 *ssl_ctx;  /* +0x0c */
    u32 timer_tick;                     /* +0x10 */
    u32 local_ip;                       /* +0x14 */
    u16 remote_port;                    /* +0x18 */
    u16 remote_port_bound;              /* +0x1a */
    u32 remote_ip;                      /* +0x1c */
    u32 remote_ip_bound;                /* +0x20 */
    u32 rcv_nxt;                        /* +0x24 */
    u32 snd_nxt;                        /* +0x28 */
    u16 peer_window;                    /* +0x2c */
    u16 peer_mss;                       /* +0x2e */
    u32 snd_una;                        /* +0x30 */
    s32 ack_count;                      /* +0x34 */
    s32 (*udp_recv_cb)(void *buf, u32 len, struct CpsSoc4 *soc); /* +0x38 */
    u32 rcvbuf_size;                    /* +0x3c */
    u8 *rcvbuf_data;                    /* +0x40 */
    u32 rcvbuf_len;                     /* +0x44 */
    u32 sndbuf_size;                    /* +0x48 */
    u8 *sndbuf_data;                    /* +0x4c */
    u32 _unk50[3];                      /* +0x50..+0x5b */
    u8 *pending_buf;                    /* +0x5c */
    u32 pending_len;                    /* +0x60 */
} CpsSoc4;                              /* 0x64 bytes */

typedef struct CpsOsThread4 {
    u8 _pad00[0x68];                    /* +0x00..+0x67 */
    struct CpsOsThread4 *next;          /* +0x68 */
    u8 _pad6c[0x38];                    /* +0x6c..+0xa3 */
    CpsSoc4 *cps_soc;                   /* +0xa4 */
} CpsOsThread4;

typedef struct CpsOsThreadInfo4 {
    u32 need_resched;                   /* +0x00 */
    CpsOsThread4 *current;              /* +0x04 */
    CpsOsThread4 *list;                 /* +0x08 */
} CpsOsThreadInfo4;

typedef struct CpsIpv4Hdr4 {
    u8 ver_ihl;                         /* +0x00 */
    u8 tos;                             /* +0x01 */
    u16 total_len;                      /* +0x02 */
    u16 ident;                          /* +0x04 */
    u16 flags_frag;                     /* +0x06 */
    u8 ttl;                             /* +0x08 */
    u8 protocol;                        /* +0x09 */
    u16 checksum;                       /* +0x0a */
    u16 src_ip_hi;                      /* +0x0c */
    u16 src_ip_lo;                      /* +0x0e */
    u16 dst_ip_hi;                      /* +0x10 */
    u16 dst_ip_lo;                      /* +0x12 */
} CpsIpv4Hdr4;

typedef struct CpsTcpHdr4 {
    u16 src_port;                       /* +0x00 */
    u16 dst_port;                       /* +0x02 */
    u16 seq_hi;                         /* +0x04 */
    u16 seq_lo;                         /* +0x06 */
    u16 ack_hi;                         /* +0x08 */
    u16 ack_lo;                         /* +0x0a */
    u8 data_off;                        /* +0x0c */
    u8 flags;                           /* +0x0d */
    u16 window;                         /* +0x0e */
    u16 checksum;                       /* +0x10 */
    u16 urgent;                         /* +0x12 */
    u16 opt_hi;                         /* +0x14 */
    u16 opt_lo;                         /* +0x16 */
} CpsTcpHdr4;

typedef struct CpsUdpHdr4 {
    u16 src_port;                       /* +0x00 */
    u16 dst_port;                       /* +0x02 */
    u16 length;                         /* +0x04 */
    u16 checksum;                       /* +0x06 */
    u8 payload[4];                      /* +0x08 */
} CpsUdpHdr4;

typedef struct CpsIcmpHdr4 {
    u8 type;                            /* +0x00 */
    u8 code;                            /* +0x01 */
    u16 checksum;                       /* +0x02 */
    u16 ident;                          /* +0x04 */
    u16 seq_num;                        /* +0x06 */
    u8 payload[4];                      /* +0x08 */
} CpsIcmpHdr4;

typedef struct CpsArpFrame4 {
    u8 dst_mac[6];                      /* +0x00..+0x05 */
    u8 src_mac[6];                      /* +0x06..+0x0b */
    u16 ethertype;                      /* +0x0c */
    u8 htype_hi;                        /* +0x0e */
    u8 htype_lo;                        /* +0x0f */
    u8 ptype_hi;                        /* +0x10 */
    u8 ptype_lo;                        /* +0x11 */
    u16 hlen_plen;                      /* +0x12 */
    u8 oper_hi;                         /* +0x14 */
    u8 oper_lo;                         /* +0x15 */
    u8 sender_mac[6];                   /* +0x16..+0x1b */
    u16 sender_ip_hi;                   /* +0x1c */
    u16 sender_ip_lo;                   /* +0x1e */
    u8 target_mac[6];                   /* +0x20..+0x25 */
    u16 target_ip_hi;                   /* +0x26 */
    u16 target_ip_lo;                   /* +0x28 */
} CpsArpFrame4;                         /* 0x2a bytes */

typedef struct CpsArpPayload4 {
    u16 htype;                          /* +0x00 */
    u16 ptype;                          /* +0x02 */
    u16 hlen_plen;                      /* +0x04 */
    u16 oper;                           /* +0x06 */
    u8 sender_mac[6];                   /* +0x08..+0x0d */
    u16 sender_ip_hi;                   /* +0x0e */
    u16 sender_ip_lo;                   /* +0x10 */
    u8 target_mac[6];                   /* +0x12..+0x17 */
    u16 target_ip_hi;                   /* +0x18 */
    u16 target_ip_lo;                   /* +0x1a */
} CpsArpPayload4;

typedef struct CpsDhcpPacket4 {
    u16 op_htype;                       /* +0x00 */
    u8 hlen;                            /* +0x02 */
    u8 hops;                            /* +0x03 */
    u16 xid_hi;                         /* +0x04 */
    u16 xid_lo;                         /* +0x06 */
    u16 secs;                           /* +0x08 */
    u16 flags;                          /* +0x0a */
    u16 ciaddr_hi;                      /* +0x0c */
    u16 ciaddr_lo;                      /* +0x0e */
    u8 _pad10[0x0c];                    /* +0x10..+0x1b */
    u8 chaddr[0xd0];                    /* +0x1c..+0xeb */
    u16 magic_hi;                       /* +0xec */
    u16 magic_lo;                       /* +0xee */
    u16 opt_msgtype_len;                /* +0xf0 */
    u8 opt_msgtype;                     /* +0xf2 */
    u8 opt_client_id;                   /* +0xf3 */
    u8 opt_client_len;                  /* +0xf4 */
    u8 opt_client_hwtype;               /* +0xf5 */
    u8 opt_client_mac[6];               /* +0xf6..+0xfb */
    u8 opt_hostname;                    /* +0xfc */
    u8 opt_hostname_len;                /* +0xfd */
    u8 opt_hostname_val[10];            /* +0xfe..+0x107 */
    u8 opt_param_req;                   /* +0x108 */
    u8 opt_param_len;                   /* +0x109 */
    u8 opt_param_subnet;                /* +0x10a */
    u8 opt_param_router;                /* +0x10b */
    u8 opt_param_dns;                   /* +0x10c */
    u8 opt_tail[1];                     /* +0x10d */
} CpsDhcpPacket4;

/* ============================================================================
 * Subsystem 3: NitroWiFi SOCL / SOC Types
 * ========================================================================== */

struct SoclSocket4;

typedef struct SoclConfig4 {
    u32 use_dhcp;                       /* +0x00 ([0]) */
    u32 ip_addr;                        /* +0x04 ([1]) */
    u32 netmask;                        /* +0x08 ([2]) */
    u32 gateway;                        /* +0x0c ([3]) */
    u32 dns1;                           /* +0x10 ([4]) */
    u32 dns2;                           /* +0x14 ([5]) */
    void *(*alloc_fn)(u32 size);        /* +0x18 ([6]) */
    void (*free_fn)(void *ptr);         /* +0x1c ([7]) */
    s32 cmd_packet_max;                 /* +0x20 ([8]) */
    u32 lan_buf_size;                   /* +0x24 ([9]) */
    u32 lan_buf_ptr;                    /* +0x28 ([10]) */
    u32 cps_thread_prio;                /* +0x2c ([11]) */
    s32 mtu;                            /* +0x30 ([12]) */
    s32 rwin;                           /* +0x34 ([13]) */
} SoclConfig4;

typedef struct SoclCpsInitConfig4 {
    volatile u32 mode;                  /* +0x00 ([0]) */
    volatile u32 _unk04[2];             /* +0x04..+0x0b */
    volatile u32 dhcp_cb;               /* +0x0c ([3]) */
    volatile u32 _unk10[3];             /* +0x10..+0x1b */
    volatile u32 lan_buf;               /* +0x1c ([7]) */
    volatile u32 lan_buf_size;          /* +0x20 ([8]) */
    volatile s32 mss;                   /* +0x24 ([9]) */
    volatile u32 host_ip_ref;           /* +0x28 ([10]) */
    volatile u32 _unk2c;                /* +0x2c ([11]) */
} SoclCpsInitConfig4;

typedef struct SoclSystemState4 {
    volatile u32 host_id_init;          /* +0x00 ([0]) */
    volatile u32 host_ip_cached;        /* +0x04 ([1]) */
    volatile u32 use_static_ip;         /* +0x08 ([2]) */
    volatile u32 _unk0c[2];             /* +0x0c..+0x13 */
    volatile u32 alloc_fn;              /* +0x14 ([5]) */
    volatile u32 free_fn;               /* +0x18 ([6]) */
    volatile u32 _unk1c;                /* +0x1c ([7]) */
    volatile u32 link_up_fn;            /* +0x20 ([8]) */
    volatile u32 _unk24;                /* +0x24 ([9]) */
    volatile u32 _unk28;                /* +0x28 ([10]) */
    volatile u32 _unk2c[4];             /* +0x2c..+0x3b */
    volatile u32 cps_host_id;           /* +0x3c ([15]) */
} SoclSystemState4;

typedef struct SoclUdpDropStats4 {
    s32 alloc_fail_count;               /* +0x00 */
    s32 overflow_count;                 /* +0x04 */
} SoclUdpDropStats4;

typedef struct SoclPipeParam4 {
    u16 stack_size;                     /* +0x00 */
    u8 priority;                        /* +0x02 */
    u8 queue_max;                       /* +0x03 */
} SoclPipeParam4;

typedef struct SoclSocketParam4 {
    s8 flag_mode;                       /* +0x00 */
    s8 flag_block;                      /* +0x01 */
    u16 rcv_buf_size;                   /* +0x02 */
    u16 consume_min;                    /* +0x04 */
    u16 snd_buf_size;                   /* +0x06 */
    u16 rcv_lin_size;                   /* +0x08 */
    u16 snd_lin_size;                   /* +0x0a */
    u16 snd_wrt_size;                   /* +0x0c */
    u16 udp_queue_max;                  /* +0x0e */
    SoclPipeParam4 recv_thread;         /* +0x10..+0x13 */
    SoclPipeParam4 send_thread;         /* +0x14..+0x17 */
} SoclSocketParam4;

typedef struct SoclUdpNode4 {
    struct SoclUdpNode4 *next;          /* +0x00 */
    u16 len;                            /* +0x04 */
    u16 remote_port;                    /* +0x06 */
    s32 remote_ip;                      /* +0x08 */
    u8 data[1];                         /* +0x0c */
} SoclUdpNode4;

typedef struct SoclRecvPipe4 {
    u8 msg_queue[0x20];                 /* +0x00..+0x1f */
    u8 thread[0xc0];                    /* +0x20..+0xdf */
    u8 mutex[0x18];                     /* +0xe0..+0xf7 */
    s32 consumed;                       /* +0xf8 ([0x3e]) */
    u16 consume_min;                    /* +0xfc */
    s8 peek_mode;                       /* +0xfe */
    u8 _padff;                          /* +0xff */
    SoclUdpNode4 *udp_tail;             /* +0x100 */
    SoclUdpNode4 *udp_head;             /* +0x104 */
    u16 udp_queued_bytes;               /* +0x108 */
    u16 udp_max_bytes;                  /* +0x10a */
    u32 udp_wait_queue[2];              /* +0x10c..+0x113 */
} SoclRecvPipe4;                        /* 0x114 bytes */

typedef struct SoclSendPipe4 {
    u8 msg_queue[0x20];                 /* +0x00..+0x1f */
    u8 thread[0xc0];                    /* +0x20..+0xdf */
    u8 mutex[0x18];                     /* +0xe0..+0xf7 */
    u32 wrt_buf_size;                   /* +0xf8 */
    u8 *wrt_buf_data;                   /* +0xfc */
    u16 wrt_write_pos;                  /* +0x100 */
    u16 wrt_read_pos;                   /* +0x102 */
    u32 wait_queue[2];                  /* +0x104..+0x10b */
    struct SoclSocket4 *owner_socket;   /* +0x10c */
} SoclSendPipe4;                        /* 0x110 bytes */

typedef struct SoclSocket4 {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    u8 cps_state;                       /* +0x08 */
    u8 _pad09;                          /* +0x09 */
    u16 cps_local_port;                 /* +0x0a */
    u8 _pad0c[0x0c];                    /* +0x0c..+0x17 */
    u16 cps_remote_port;                /* +0x18 */
    u16 cps_remote_port_bound;          /* +0x1a */
    u32 cps_remote_ip;                  /* +0x1c */
    u32 cps_remote_ip_bound;            /* +0x20 */
    u8 _pad24[0x18];                    /* +0x24..+0x3b */
    u32 cps_rcvbuf_desc[2];             /* +0x3c..+0x43 */
    u32 _unk44;                         /* +0x44 */
    s32 cps_sndbuf_size;                /* +0x48 ([0x12]) */
    u8 *cps_sndbuf_data;                /* +0x4c */
    u32 cps_rcvlin_desc[2];             /* +0x50..+0x57 */
    u32 cps_sndlin_desc[2];             /* +0x58..+0x5f */
    u32 _unk60;                         /* +0x60 */
    SoclRecvPipe4 *recv_pipe;           /* +0x64 */
    SoclSendPipe4 *send_pipe;           /* +0x68 */
    s32 last_result;                    /* +0x6c */
    s16 state_flags;                    /* +0x70 */
    s8 flag_block;                      /* +0x72 */
    s8 flag_mode;                       /* +0x73 */
    u16 local_port;                     /* +0x74 */
    u16 remote_port;                    /* +0x76 */
    u32 remote_ip;                      /* +0x78 */
    struct SoclSocket4 *next;           /* +0x7c ([0x1f]) */
} SoclSocket4;                          /* 0x80 bytes */

static inline s32 nns4_socl_check_open(SoclSocket4 *sock)
{
    s32 open_flag = 0;

    if (sock) {
        s16 flags = NNS4_VOLATILE_S16(sock->state_flags);

        if (flags & SOCL_FLAG_OPEN)
            open_flag = 1;
    }
    return open_flag;
}

static inline s32 nns4_socl_check_open_plain(const SoclSocket4 *sock)
{
    s32 open_flag = 0;

    if (sock)
        open_flag = (sock->state_flags & SOCL_FLAG_OPEN) != 0;
    return open_flag;
}

static inline s32 nns4_socl_is_stream_inline(SoclSocket4 *sock)
{
    return sock->flag_mode == SOCL_MODE_TCP || sock->flag_mode == SOCL_MODE_SSL;
}

static inline s32 nns4_socl_is_stream(const SoclSocket4 *sock)
{
    s32 stream_flag = 1;
    s8 mode = sock->flag_mode;

    if (mode != SOCL_MODE_TCP && mode != SOCL_MODE_SSL)
        stream_flag = 0;
    return stream_flag;
}

typedef struct SoclCmdPacket4 {
    s32 (*handler)(struct SoclCmdPacket4 *pkt); /* +0x00 */
    SoclSocket4 *socket;                /* +0x04 */
    void *reply_queue;                  /* +0x08 */
    s8 flag_mode;                       /* +0x0c */
    u8 flag_block;                      /* +0x0d */
    u16 _pad0e;                         /* +0x0e */
    u16 local_port;                     /* +0x10 */
    u16 remote_port;                    /* +0x12 */
    u32 remote_ip;                      /* +0x14 */
} SoclCmdPacket4;

typedef struct SoclReadPacket4 {
    void *handler;                      /* +0x00 */
    SoclSocket4 *socket;                /* +0x04 */
    void *reply_queue;                  /* +0x08 */
    s32 flags;                          /* +0x0c */
    void *dst_buf;                      /* +0x10 */
    u32 max_len;                        /* +0x14 */
    u16 *out_port;                      /* +0x18 */
    u32 *out_ip;                        /* +0x1c */
} SoclReadPacket4;

typedef struct SoclWritePacket4 {
    void *handler;                      /* +0x00 */
    SoclSocket4 *socket;                /* +0x04 */
    void *reply_queue;                  /* +0x08 */
    s8 flag_mode;                       /* +0x0c */
    u8 flag_block;                      /* +0x0d */
    u16 _pad0e;                         /* +0x0e */
    void *seg1_ptr;                     /* +0x10 */
    s32 seg1_len;                       /* +0x14 */
    void *seg2_ptr;                     /* +0x18 */
    s32 seg2_len;                       /* +0x1c */
    u16 next_read_pos;                  /* +0x20 */
    u16 _pad22;                         /* +0x22 */
    u16 local_port;                     /* +0x24 */
    u16 remote_port;                    /* +0x26 */
    u32 remote_ip;                      /* +0x28 */
} SoclWritePacket4;

typedef struct SocStartupConfig4 {
    s32 _unk00;                         /* +0x00 */
    s32 alloc_fn;                       /* +0x04 */
    s32 free_fn;                        /* +0x08 */
    s32 use_dhcp;                       /* +0x0c */
    u32 ip_addr;                        /* +0x10 */
    u32 netmask;                        /* +0x14 */
    u32 gateway;                        /* +0x18 */
    u32 dns1;                           /* +0x1c */
    u32 dns2;                           /* +0x20 */
    s32 _unk24;                         /* +0x24 */
    s32 _unk28;                         /* +0x28 */
    s32 mtu;                            /* +0x2c */
    s32 rwin;                           /* +0x30 */
} SocStartupConfig4;

typedef struct SocGlobalWork4 {
    u32 hostent_ip_be;                  /* +0x00 */
    s32 free_cb;                        /* +0x04 */
    s32 _unk08;                         /* +0x08 */
    s32 alloc_cb;                       /* +0x0c */
    s32 _unk10[2];                      /* +0x10..+0x17 */
    void *addr_list_first;              /* +0x18 */
    s32 addr_list_null;                 /* +0x1c */
    void *h_name;                       /* +0x20 */
    s32 h_aliases;                      /* +0x24 */
    s16 h_addrtype;                     /* +0x28 */
    s16 h_length;                       /* +0x2a */
    void *h_addr_list;                  /* +0x2c */
    s32 _unk30[4];                      /* +0x30..+0x3f */
    s32 use_dhcp;                       /* +0x40 */
    u32 ip_addr;                        /* +0x44 */
    u32 netmask;                        /* +0x48 */
    u32 gateway;                        /* +0x4c */
    u32 dns1;                           /* +0x50 */
    u32 dns2;                           /* +0x54 */
    void (*alloc_wrapper)(void);        /* +0x58 */
    void (*free_wrapper)(void);         /* +0x5c */
    s32 cmd_packet_max;                 /* +0x60 */
    s32 _unk64;                         /* +0x64 */
    s32 _unk68;                         /* +0x68 */
    s32 _unk6c;                         /* +0x6c */
    s32 mtu;                            /* +0x70 */
    s32 rwin;                           /* +0x74 */
} SocGlobalWork4;

/* ============================================================================
 * Subsystem 4: NitroWiFi CPS SSL / X.509 / Crypto / BigInt Types
 * ========================================================================== */

typedef struct CpsMd5Ctx4 {
    u32 state[4];                       /* +0x00..+0x0f */
    u32 count[2];                       /* +0x10..+0x17 */
    u8 buf[64];                         /* +0x18..+0x57 */
} CpsMd5Ctx4;                           /* 0x58 bytes */

typedef struct CpsSha1Ctx4 {
    u32 state[5];                       /* +0x00..+0x13 */
    u32 count_hi;                       /* +0x14 */
    u32 count_lo;                       /* +0x18 */
    u8 buf[64];                         /* +0x1c..+0x5b */
} CpsSha1Ctx4;                          /* 0x5c bytes */

typedef struct CpsSslSessionEntry4 {
    u8 session_id[32];                  /* +0x00..+0x1f */
    u8 master_secret[48];               /* +0x20..+0x4f */
    u32 last_used_tick;                 /* +0x50 */
    s32 remote_ip;                      /* +0x54 */
    u16 remote_port;                    /* +0x58 */
    u8 valid;                           /* +0x5a */
    u8 _pad5b;                          /* +0x5b */
} CpsSslSessionEntry4;                  /* 0x5c bytes */

typedef struct CpsX509KeyInfo4 {
    u32 _unk00;                         /* +0x00 */
    u32 modulus_len;                    /* +0x04 ([1]) */
    u8 *modulus_data;                   /* +0x08 ([2]) */
    u32 exponent_len;                   /* +0x0c ([3]) */
    u8 *exponent_data;                  /* +0x10 ([4]) */
} CpsX509KeyInfo4;

typedef struct CpsRsaCrtKey4 {
    u32 n_len;                          /* +0x00 ([0]) */
    u8 *n_data;                         /* +0x04 ([1]) */
    u32 p_len;                          /* +0x08 ([2]) */
    u8 *p_data;                         /* +0x0c ([3]) */
    u32 q_len;                          /* +0x10 ([4]) */
    u8 *q_data;                         /* +0x14 ([5]) */
    u32 dp_len;                         /* +0x18 ([6]) */
    u8 *dp_data;                        /* +0x1c ([7]) */
    u32 dq_len;                         /* +0x20 ([8]) */
    u8 *dq_data;                        /* +0x24 ([9]) */
    u32 qinv_len;                       /* +0x28 ([10]) */
    u8 *qinv_data;                      /* +0x2c ([11]) */
} CpsRsaCrtKey4;

typedef u32 (*CpsSslCertCallback4)(u32 verify_result, void *ssl_ctx, u32 cert_depth);

typedef struct CpsSslConnection4 {
    u8 master_secret[48];               /* +0x00..+0x2f */
    u8 session_id_valid;                /* +0x30 */
    u8 session_resumed;                 /* +0x31 */
    u16 cipher_suite;                   /* +0x32 */
    u8 client_random[32];               /* +0x34..+0x53 */
    u8 server_random[32];               /* +0x54..+0x73 */
    u8 session_id[32];                  /* +0x74..+0x93 */
    u8 key_block[0x28];                 /* +0x94..+0xbb */
    void *write_mac_secret;             /* +0xbc (188) */
    void *write_key;                    /* +0xc0 */
    u32 _unkc4;                         /* +0xc4 */
    u8 write_rc4_ctx[0x104];            /* +0xc8 (200)..+0x1cb */
    u8 write_seq_num[8];                /* +0x1cc (460)..+0x1d3 */
    void *read_mac_secret;              /* +0x1d4 (468) */
    void *read_key;                     /* +0x1d8 */
    u32 _unk1dc;                        /* +0x1dc */
    u8 read_rc4_ctx[0x104];             /* +0x1e0..+0x2e3 */
    u8 read_seq_num[8];                 /* +0x2e4 (740)..+0x2eb */
    CpsSha1Ctx4 hs_sha1_ctx;            /* +0x2ec..+0x347 */
    CpsSha1Ctx4 tmp_sha1_ctx;           /* +0x348 (840)..+0x3a3 */
    CpsMd5Ctx4 hs_md5_ctx;              /* +0x3a4..+0x3fb */
    CpsMd5Ctx4 tmp_md5_ctx;             /* +0x3fc (1020)..+0x453 */
    u8 is_server;                       /* +0x454 (1108) */
    u8 ssl_state;                       /* +0x455 (1109) */
    u8 rx_ready;                        /* +0x456 (1110) */
    u8 _pad457;                         /* +0x457 */
    s32 cert_sig_alg;                   /* +0x458 */
    s32 cert_parse_err;                 /* +0x45c */
    u32 cert_tbs_start;                 /* +0x460 */
    u32 cert_tbs_end;                   /* +0x464 */
    u8 cert_digest[20];                 /* +0x468..+0x47b */
    u32 cert_digest_len;                /* +0x47c */
    u8 issuer_key_info[0x14];           /* +0x480..+0x493 */
    u8 server_modulus[0x100];           /* +0x494..+0x593 */
    u32 server_modulus_len;             /* +0x594 */
    u8 server_exponent[8];              /* +0x598..+0x59f */
    u32 server_exponent_len;            /* +0x5a0 */
    u8 *cert_signature;                 /* +0x5a4 */
    s32 cert_signature_len;             /* +0x5a8 */
    u8 cert_requested;                  /* +0x5ac (1452) */
    u8 cert_key_parsed;                 /* +0x5ad */
    u8 _pad5ae;                         /* +0x5ae */
    u8 cert_time_valid;                 /* +0x5af */
    s8 issuer_dn[0x100];                /* +0x5b0..+0x6af */
    s8 subject_dn[0x100];               /* +0x6b0..+0x7af */
    s8 common_name[0x50];               /* +0x7b0..+0x7ff */
    s8 *expected_host;                  /* +0x800 */
    u32 cert_der_ptr;                   /* +0x804 */
    u32 cert_der_len;                   /* +0x808 */
    u32 current_ymd;                    /* +0x80c */
    CpsSslCertCallback4 cert_callback;  /* +0x810 */
    s32 **ca_list;                      /* +0x814 */
    s32 ca_count;                       /* +0x818 */
    s32 key_exchange_len;               /* +0x81c */
    u32 _unk820;                        /* +0x820 */
    u8 *rx_buf;                         /* +0x824 (2084) */
    u32 rx_len;                         /* +0x828 (2088) */
    u32 rx_offset;                      /* +0x82c (2092) */
} CpsSslConnection4;

typedef struct CpsRtcDate4 {
    s32 year;                           /* +0x00 */
    s32 month;                          /* +0x04 */
    s32 day;                            /* +0x08 */
    s32 week;                           /* +0x0c */
} CpsRtcDate4;

/* ============================================================================
 * Subsystem 5: NitroWiFi WCM Types
 * ========================================================================== */

typedef struct WcmConfig4 {
    u32 dmano;                          /* +0x00 */
    u32 pbdbuffer;                      /* +0x04 */
    u32 nbdbuffer;                      /* +0x08 */
    u32 nbdmode;                        /* +0x0c */
} WcmConfig4;

typedef struct WcmBssDesc4 {
    u32 _unk00;                         /* +0x00 */
    u32 bssid_head;                     /* +0x04 */
    u8 _pad08[0x34];                    /* +0x08..+0x3b */
    u16 game_info_len;                  /* +0x3c (60) */
} WcmBssDesc4;

typedef struct WcmSecurityParam4 {
    u8 mode;                            /* +0x00 */
    u8 key_id;                          /* +0x01 */
    u8 key_data[80];                    /* +0x02..+0x51 */
} WcmSecurityParam4;

typedef struct WcmApListNode4 {
    u8 state;                           /* +0x00 */
    u8 _pad01;                          /* +0x01 */
    u16 link_level;                     /* +0x02 */
    s32 index;                          /* +0x04 */
    struct WcmApListNode4 *prev;        /* +0x08 */
    struct WcmApListNode4 *next;        /* +0x0c */
    u8 bss_desc[0xc0];                  /* +0x10..+0xcf */
} WcmApListNode4;                       /* 0xd0 bytes */

typedef struct WcmApListPool4 {
    u32 count;                          /* +0x00 */
    WcmApListNode4 *head;               /* +0x04 */
    WcmApListNode4 *tail;               /* +0x08 */
    WcmApListNode4 entries[1];          /* +0x0c */
} WcmApListPool4;

typedef struct WcmWmEvent4 {
    u16 api_id;                         /* +0x00 */
    u16 err_code;                       /* +0x02 */
    u16 state;                          /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    void *recv_buf;                     /* +0x08 */
} WcmWmEvent4;

typedef struct WcmDcfState4 {
    u8 _pad00[0x24];                    /* +0x00..+0x23 */
    s32 send_result;                    /* +0x24 */
} WcmDcfState4;

typedef struct WcmWork4 {
    u8 _pad0000[0x0f00];                /* +0x0000..+0x0eff */
    u8 dcf_send_buf[0x0600];            /* +0x0f00..+0x14ff */
    u8 scan_buf[0x0c40];                /* +0x1500..+0x213f */
    u8 bss_desc[0x2e];                  /* +0x2140 (8512)..+0x216d */
    u16 bss_rate_set;                   /* +0x216e (8558) */
    u16 bss_rate_mask;                  /* +0x2170 (8560) */
    u8 bss_desc_tail[0x8e];             /* +0x2172..+0x21ff */
    u8 wep_key_buf[0x50];               /* +0x2200 (8704)..+0x224f */
    u8 wep_mode;                        /* +0x2250 (8784) */
    u8 wep_key_id;                      /* +0x2251 (8785) */
    u8 _pad2252[0x0e];                  /* +0x2252..+0x225f */
    s32 phase;                          /* +0x2260 (8800) */
    u32 option;                         /* +0x2264 */
    u16 max_scan_time;                  /* +0x2268 */
    u8 ap_list_locked;                  /* +0x226a */
    u8 reset_requested;                 /* +0x226b (8811) */
    u32 dmano;                          /* +0x226c (8812) */
    WcmApListPool4 *ap_list_pool;       /* +0x2270 */
    u32 ap_list_buf_size;               /* +0x2274 */
    u32 ap_list_mode;                   /* +0x2278 */
    s32 notify_cb;                      /* +0x227c */
    u16 notify_id;                      /* +0x2280 (8832) */
    u16 auth_id;                        /* +0x2282 */
    u32 scan_count;                     /* +0x2284 */
    u8 *scan_param_buf;                 /* +0x2288 */
    u16 scan_param_buf_size;            /* +0x228c */
    u16 scan_param_channel_list;        /* +0x228e */
    u16 scan_param_max_time;            /* +0x2290 */
    u8 scan_param_bssid[6];             /* +0x2292..+0x2297 */
    u16 scan_param_scan_type;           /* +0x2298 */
    u16 scan_param_ssid_len;            /* +0x229a */
    u8 scan_param_ssid[32];             /* +0x229c..+0x22bb */
    u8 _pad22bc[0x10];                  /* +0x22bc..+0x22cb */
    u8 keepalive_alarm[0x2c];           /* +0x22cc..+0x22f7 */
    u16 keepalive_count;                /* +0x22f8 */
} WcmWork4;

/* ============================================================================
 * Global Symbol Bridges (exact twin relocation symbol names preserved)
 * ========================================================================== */

/* NNS_G3d / NNS_Gfd globals */
#define g_NnsG3dTexSrtModeTable         DAT_020f6914
#define g_NnsGfdVramTransferQueue       DAT_02107010
#define g_NnsGfdPlttVramFreeHead        DAT_02107040
#define g_NnsGfdPlttVramPoolHead        DAT_02107044

extern void (*DAT_020f6914[])(s32 *mtx, NnsG3dMatData4 *mat);
extern NnsGfdVramTransferQueue4 DAT_02107010;
extern NnsGfdLnkVramBlock4 *DAT_02107040;
extern NnsGfdLnkVramBlock4 *DAT_02107044;

/* CPS globals */
#define k_CpsBroadcastMac               DAT_020f6948
#define k_CpsSnapHeader                 DAT_020f6950
#define k_CpsDhcpHostName               DAT_020f695c
#define g_CpsState4                     DAT_02107054
#define g_CpsState4Unk                  UNK_02107054
#define g_CpsAllocFn                    DAT_02107068
#define g_CpsAllocFnUnk                 UNK_02107068
#define g_CpsFreeFn4                    DAT_02107094
#define g_CpsFreeFn4Unk                 UNK_02107094
#define g_CpsMyIp4                      DAT_021070a4
#define g_CpsDnsServers                 DAT_021070b4
#define g_CpsRngState                   DAT_021070bc
#define g_CpsArpCache                   DAT_021070d4
#define g_CpsResetSocAlias              DAT_02107154
#define g_CpsResetSoc                   DAT_02107198
#define g_CpsTxThread4                  UNK_021072bc
#define g_CpsIpFragTable                DAT_0210737c
#define g_CpsLocalMac                   DAT_0210753c
#define g_CpsLocalMacUnk                UNK_0210753c
#define g_CpsTxScratchHdr               UNK_02107566
#define g_CpsDhcpPktBuf4                DAT_021075aa
#define g_OsThreadInfo4                 DAT_021181a0
#define g_OsThreadInfo4Unk              UNK_021181a0

extern const u8 DAT_020f6948[];
extern const u8 DAT_020f6950[];
extern const u8 DAT_020f695c[];
extern CpsGlobalState4 DAT_02107054;
extern CpsGlobalState4 UNK_02107054;

static inline u32 nns4_cps_rng_u32(void)
{
    DAT_02107054.rng_state = DAT_02107054.rng_mul * DAT_02107054.rng_state + DAT_02107054.rng_add;
    return (u32)(DAT_02107054.rng_state >> 32);
}
extern void *(*DAT_02107068)(u32 size);
extern void *(*UNK_02107068)(u32 size);
extern void (*DAT_02107094)(void *ptr);
extern void (*UNK_02107094)(void *ptr);
extern u32 DAT_021070a4;
extern u32 DAT_021070b4[];
extern CpsRngState4 DAT_021070bc;
extern CpsArpEntry4 DAT_021070d4[8];
extern CpsResetSocAlias4 DAT_02107154;
extern CpsSoc4 DAT_02107198;
extern u8 UNK_021072bc[];
extern CpsIpFragSlot4 DAT_0210737c[8];
extern u8 DAT_0210753c[];
extern u8 UNK_0210753c[];
extern u8 UNK_02107566[];
extern u8 DAT_021075aa[];
extern CpsOsThreadInfo4 DAT_021181a0;
extern CpsOsThreadInfo4 UNK_021181a0;

/* SOCL / SOC globals */
#define g_SoclConfig4                   DAT_020f6968
#define g_SoclConnectBusyErr            DAT_020f696c
#define g_SoclTcpSockParam              DAT_020f6988
#define g_SoclSystemState4              DAT_02108880
#define g_SoclDhcpSocket4               DAT_0210888c
#define g_SoclCpsInitCfg                DAT_02108890
#define g_SoclUdpDropStats              DAT_021088e4
#define g_SoclActiveList                DAT_021088ec
#define g_SoclTrashList                 DAT_021088f0
#define g_SocGlobalWork                 DAT_021088f4
#define g_SocHostEntIpPtr               D_021088f4
#define g_SocHostEntAddrList            DAT_0210890c
#define g_SocHostEntPtr                 DAT_02108914
#define g_SocHostNameBuf                DAT_0210897c

extern SoclConfig4 *DAT_020f6968;
extern s32 DAT_020f696c;
extern u16 DAT_020f6988[];
extern SoclSystemState4 DAT_02108880;
extern SoclSocket4 *DAT_0210888c;
extern SoclCpsInitConfig4 DAT_02108890;
extern SoclUdpDropStats4 DAT_021088e4;
extern SoclSocket4 *DAT_021088ec;
extern SoclSocket4 *DAT_021088f0;
extern SocGlobalWork4 DAT_021088f4;
extern u8 D_021088f4[];
extern u8 DAT_0210890c[];
extern u8 DAT_02108914[];
extern char DAT_0210897c[];

/* CPS SSL / Crypto globals */
#define g_CpsSslCipherList              DAT_020f69cc
#define k_CpsSslServerLabel             DAT_020f6a24
#define k_CpsSslClientLabel             DAT_020f6a2c
#define k_CpsMd5WordOrder               UNK_020f6a34
#define k_CpsMd5SineTable               UNK_020f6ab4
#define g_CpsSslRandSeeded4             DAT_02108a80
#define g_CpsSslSessionCache4           DAT_02108a88
#define g_CpsSslRandPool4               DAT_02108bf8

extern volatile u16 DAT_020f69cc[];
extern const char DAT_020f6a24[];
extern const char DAT_020f6a2c[];
extern const u8 UNK_020f6a34[];
extern const u32 UNK_020f6ab4[];
extern u8 DAT_02108a80;
extern CpsSslSessionEntry4 DAT_02108a88[4];
extern u8 DAT_02108bf8[];

/* WCM globals */
#define k_WcmWmCommonCallbackSym        DAT_0202ea58
#define k_WcmAnyBssid                   DAT_020ec174
#define k_WcmAnySsid                    DAT_020ec17c
#define g_WcmWork4                      DAT_02108c0c
#define g_WcmWork4Unk                   UNK_02108c0c
#define g_WcmDcfState                   DAT_02108c10
#define g_WcmDcfWaitQueue               DAT_02108c14
#define g_WcmDcfMutex4                  DAT_02108c1c

extern u8 DAT_0202ea58[];
extern const u8 DAT_020ec174[];
extern const u8 DAT_020ec17c[];
extern WcmWork4 *DAT_02108c0c;
extern WcmWork4 *UNK_02108c0c;
extern WcmDcfState4 DAT_02108c10;
extern u32 DAT_02108c14;
extern u32 DAT_02108c1c;

/* ============================================================================
 * Function Bridges & Prototypes — Batch 19B Owned Functions (120)
 * ========================================================================== */

/* --- Group 1: NitroSystem G3D & GFD (10 functions) --- */
#define NNSi_G3dSendTexSRT                   FUN_02020024
#define NNSi_GfdPeekVramTransferTaskQueue    FUN_020204fc
#define NNSi_GfdGetBackVramTransferTaskQueue FUN_0202050c
#define NNS_GfdRegisterNewVramTransferTask   FUN_020205dc
#define NNSi_GfdMergeFreeBlockRange          FUN_02020644
#define NNSi_GfdAllocLnkVramAligned          FUN_020207f0
#define NNSi_GfdFreeLnkVram                  FUN_020209b4
#define NNS_GfdGetLnkTexVramManagerWorkSize  FUN_02020a44
#define NNS_GfdGetLnkPlttVramManagerWorkSize FUN_02020da4
#define NNS_GfdAllocLnkPlttVram              FUN_02020e00

extern void FUN_02020024(NnsG3dMatData4 *material);
extern u32 FUN_020204fc(const NnsGfdVramTransferQueue4 *queue);
extern u32 FUN_0202050c(const NnsGfdVramTransferQueue4 *queue);
extern u32 FUN_020205dc(u32 type, u32 src_addr, u32 dst_addr, u32 byte_size);
extern u32 FUN_02020644(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 *range);
extern u32 FUN_020207f0(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 *out_addr, u32 byte_size, u32 alignment);
extern u32 FUN_020209b4(NnsGfdLnkVramBlock4 **head, NnsGfdLnkVramBlock4 **free_head, u32 start_addr, u32 byte_size);
extern u32 FUN_02020a44(u32 block_count);
extern u32 FUN_02020da4(u32 block_count);
extern u32 FUN_02020e00(u32 byte_size, u32 is_4color);

/* --- Group 2: NitroWiFi CPS Core / IP / ARP / ICMP / TCP / UDP / DHCP / DNS (37 functions) --- */
#define CPSi_ClearIpConfig                   FUN_02020f6c
#define CPSi_PushRxRingFrame                 FUN_020216b8
#define CPSi_PeekRxRingFrame                 FUN_02021904
#define CPSi_LookupArpCache                  FUN_02021a08
#define CPSi_SendArpRequest                  FUN_02021ad8
#define CPSi_UpdateArpCache                  FUN_02021c44
#define CPSi_SendEthernetFrame               FUN_02021d80
#define CPSi_SendIpv4Fragment                FUN_02021e50
#define CPSi_SendIpv4Packet                  FUN_02021f78
#define CPSi_SendUdpDatagram                 FUN_02022220
#define CPSi_TransmitTcpSegment              FUN_0202235c
#define CPSi_SendArpReply                    FUN_020225d0
#define CPSi_HandleArpPacket                 FUN_02022678
#define CPSi_HandleIcmpEchoRequest           FUN_020227bc
#define CPSi_HandleIcmpEchoReply             FUN_020228a0
#define CPSi_HandleIcmpPacket                FUN_020229c0
#define CPSi_FindListeningTcpSocket          FUN_02022a90
#define CPSi_SendTcpReset                    FUN_02022db8
#define CPSi_ProcessTcpSyn                   FUN_02023068
#define CPSi_HandleTcpSynAck                 FUN_02023140
#define CPSi_HandleTcpFin                    FUN_02023550
#define CPSi_HandleTcpPacket                 FUN_02023658
#define CPSi_HandleUdpPacket                 FUN_02023778
#define CPSi_HandleIpv4Packet                FUN_02023c50
#define CPSi_AllocEphemeralPort              FUN_02023e84
#define CPSi_TcpConnect                      FUN_020240b0
#define CPSi_TcpConsume                      FUN_020243ec
#define CPSi_TcpSendChunk                    FUN_020244b4
#define CPSi_TcpSendRaw                      FUN_020245b4
#define CPSi_SocWriteTwoPart                 FUN_020247bc
#define CPS_SocWrite                         FUN_02024890
#define CPSi_DhcpProbeAddress                FUN_020249d8
#define CPSi_DhcpBuildMessage                FUN_02024de8
#define CPSi_DhcpBuildDiscover               FUN_02024fa8
#define CPSi_DhcpBuildRequest                FUN_0202506c
#define CPSi_DhcpRenewLease                  FUN_0202551c
#define CPS_Resolve                          FUN_02025a90

extern void FUN_02020f6c(s32 reason);
extern void FUN_020216b8(const void *src_mac, const void *dst_mac, const u8 *llc_payload, u32 payload_len, const void *extra_data, u32 extra_len);
extern u8 *FUN_02021904(s32 *out_len);
extern void *FUN_02021a08(u32 target_ip);
extern void FUN_02021ad8(u32 target_ip);
extern void FUN_02021c44(const void *mac_addr, u32 ip_addr, s32 allow_insert);
extern void FUN_02021d80(void *payload_buf, s32 payload_len, const void *extra_buf, s32 extra_len, u32 dst_ip, u16 ethertype);
extern void FUN_02021e50(u8 *payload_buf, s32 first_len, const void *second_buf, s32 second_len, u32 dst_ip, u32 frag_field);
extern void FUN_02021f78(u8 *payload_buf, u32 first_len, const u8 *second_buf, u32 second_len, u32 dst_ip, u8 protocol);
extern void FUN_02022220(const void *payload_buf, s32 payload_len, CpsSoc4 *soc);
extern void FUN_0202235c(const void *payload_buf, u32 payload_len, CpsSoc4 *soc, u32 tcp_flags, s32 opt_flag);
extern s32 FUN_020225d0(CpsArpPayload4 *arp_pkt);
extern void FUN_02022678(CpsArpPayload4 *arp_pkt, u32 pkt_len);
extern void FUN_020227bc(const CpsIpv4Hdr4 *ip_hdr, CpsIcmpHdr4 *icmp_hdr, s32 icmp_len);
extern void FUN_020228a0(const CpsIpv4Hdr4 *ip_hdr, const CpsIcmpHdr4 *icmp_hdr, s32 icmp_len);
extern void FUN_020229c0(const CpsIpv4Hdr4 *ip_hdr, CpsIcmpHdr4 *icmp_hdr, s32 icmp_len);
extern CpsSoc4 *FUN_02022a90(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr);
extern void FUN_02022db8(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len, s32 opt_flag);
extern void FUN_02023068(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_02023140(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_02023550(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_02023658(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_02023778(const CpsIpv4Hdr4 *ip_hdr, const CpsUdpHdr4 *udp_hdr, u32 udp_len);
extern void FUN_02023c50(CpsIpv4Hdr4 *ip_hdr, u32 avail_bytes);
extern u16 FUN_02023e84(void);
extern s32 FUN_020240b0(CpsSoc4 *soc);
extern void FUN_020243ec(u32 byte_count, CpsSoc4 *soc);
extern u32 FUN_020244b4(const u8 *src_buf, u32 byte_len, CpsSoc4 *soc, s32 probe_mode);
extern u32 FUN_020245b4(const u8 *first_buf, u32 first_len, const u8 *second_buf, u32 second_len, CpsSoc4 *soc);
extern s32 FUN_020247bc(const void *first_buf, s32 first_len, const void *second_buf, s32 second_len);
extern s32 FUN_02024890(const void *src_buf, s32 byte_len);
extern void FUN_020249d8(void);
extern u8 *FUN_02024de8(CpsDhcpPacket4 *pkt_buf, u8 msg_type, u32 *out_xid);
extern u32 FUN_02024fa8(void);
extern u32 FUN_0202506c(s32 renew_mode);
extern s32 FUN_0202551c(u32 *out_wait_sec, s32 renew_state);
extern s32 FUN_02025a90(const char *host_name);

/* --- Group 3: NitroWiFi SOCL / SOC (25 functions) --- */
#define SOCLi_InitCpsStack                   FUN_02025c44
#define SOCLi_CommandPipeThread              FUN_020260c0
#define SOCLi_InitSocketPipes                FUN_02026330
#define SOCL_Connect                         FUN_02026538
#define SOCLi_BindCallBack                   FUN_02026678
#define SOCL_ReadFromEx                      FUN_020266fc
#define SOCLi_ReadFromCore                   FUN_02026844
#define SOCLi_ReadNoBlock                    FUN_02026954
#define SOCLi_ReadCallBack                   FUN_02026b1c
#define SOCLi_ReadUdpQueue                   FUN_02026d04
#define SOCLi_UdpRecvCallback                FUN_02026e48
#define SOCL_WriteTo                         FUN_02026f5c
#define SOCLi_WriteToPipe                    FUN_02027070
#define SOCLi_WaitSendBufferSpace            FUN_02027174
#define SOCLi_WriteBufferToPipe              FUN_0202721c
#define SOCLi_WriteCallBack                  FUN_02027390
#define SOCLi_AlignSendChunkSize             FUN_020274c0
#define SOCL_Shutdown                        FUN_020275fc
#define SOCL_Close                           FUN_0202770c
#define SOCLi_CloseSocketCallBack            FUN_020277dc
#define SOCLi_FreeSocket                     FUN_02027874
#define SOCLi_DrainAndJoinPipe               FUN_02027974
#define SOCLi_CloseAllUserSockets            FUN_02027af4
#define SOCL_GetStatus                       FUN_02027db0
#define SOC_GetHostByName                    FUN_0202820c
#define SOC_Startup                          FUN_020284ac

extern void FUN_02025c44(void);
extern void FUN_020260c0(void *msg_queue);
extern u8 *FUN_02026330(SoclSocket4 *sock, const SoclSocketParam4 *param);
extern s32 FUN_02026538(SoclSocket4 *sock, u16 remote_port, u32 remote_ip);
extern s32 FUN_02026678(SoclCmdPacket4 *pkt);
extern s32 FUN_020266fc(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 flags);
extern s32 FUN_02026844(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 block_flag, s32 flags);
extern s32 FUN_02026954(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip);
extern s32 FUN_02026b1c(SoclReadPacket4 *pkt);
extern s32 FUN_02026d04(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 block_flag);
extern s32 FUN_02026e48(const void *src_buf, u32 byte_len, SoclSocket4 *sock);
extern s32 FUN_02026f5c(SoclSocket4 *sock, const void *src_buf, s32 byte_len, u16 remote_port, u32 remote_ip, s32 flags);
extern s32 FUN_02027070(SoclSocket4 *sock, const u8 *src_buf, s32 byte_len, u16 remote_port, u32 remote_ip, s32 block_flag);
extern s32 FUN_02027174(SoclSocket4 *sock, s32 req_len, s32 min_len, s32 *out_write_pos, s32 block_flag);
extern s32 FUN_02027390(SoclWritePacket4 *pkt);
extern s32 FUN_020274c0(s32 max_bytes);
extern s32 FUN_020275fc(SoclSocket4 *sock);
extern s32 FUN_0202770c(SoclSocket4 *sock);
extern s32 FUN_020277dc(SoclCmdPacket4 *pkt);
extern void FUN_02027874(SoclSocket4 *sock);
extern void FUN_02027974(SoclRecvPipe4 *pipe);
extern s32 FUN_02027af4(void);
extern s32 FUN_02027db0(SoclSocket4 *sock);
extern void *FUN_0202820c(const char *host_name);
extern s32 FUN_020284ac(const SocStartupConfig4 *cfg);

/* --- Group 4: NitroWiFi CPS SSL / X.509 / Crypto / BigInt (33 functions) --- */
#define CPSi_SslFindSessionCache             FUN_02028898
#define CPSi_SslStoreSessionCache            FUN_02028938
#define CPSi_X509VerifySignature             FUN_020291f4
#define CPSi_X509VerifyCertChain             FUN_0202939c
#define CPSi_SslHandleCertificate            FUN_02029510
#define CPSi_SslHandleServerHello            FUN_02029734
#define CPSi_SslHandleClientHelloV2          FUN_020298a4
#define CPSi_SslHandleClientHelloV3          FUN_0202996c
#define CPSi_SslRsaPrivateDecryptCrt         FUN_02029a08
#define CPSi_SslMasterHashBlock              FUN_02029c48
#define CPSi_SslDeriveKeyMaterial            FUN_02029d44
#define CPSi_SslFinishedMd5                  FUN_02029f4c
#define CPSi_SslFinishedSha1                 FUN_0202a028
#define CPSi_SslHandleFinished               FUN_0202a104
#define CPSi_SslDecryptRecord                FUN_0202a200
#define CPSi_SslEncryptRecord                FUN_0202a430
#define CPSi_SslProcessRecord                FUN_0202a6cc
#define CPSi_SslReadHandshakeMsg             FUN_0202a94c
#define CPSi_SslGenerateRandomNonZero        FUN_0202aaec
#define CPSi_SslSendChangeCipherAndFinished  FUN_0202ac8c
#define CPSi_SslSendClientHello              FUN_0202ade4
#define CPSi_SslRunHandshake                 FUN_0202b268
#define CPSi_SslReadWait                     FUN_0202b388
#define CPSi_SslPumpRecord                   FUN_0202b4b0
#define CPSi_SslWriteTwoPart                 FUN_0202b670
#define CPSi_SslTickTimeouts                 FUN_0202b88c
#define CPSi_Md5Transform                    FUN_0202b9b8
#define CPSi_Md5Update                       FUN_0202be1c
#define CPSi_Sha1Update                      FUN_0202c6e8
#define CPSi_BigIntSquare                    FUN_0202cd50
#define CPSi_BigIntDivMod                    FUN_0202ced0
#define CPSi_BigIntModExp                    FUN_0202d0b0
#define CPSi_BigIntModInverse                FUN_0202d244
#define CPSi_BigIntMontStep                  FUN_0202d390
#define CPSi_BigIntMontModExp                FUN_0202d4b8

extern void FUN_02028898(CpsSslConnection4 *ssl, s32 remote_ip, u16 remote_port);
extern void FUN_02028938(CpsSslConnection4 *ssl, s32 remote_ip, u16 remote_port);
extern s32 FUN_020291f4(CpsSslConnection4 *ssl, const CpsX509KeyInfo4 *pub_key);
extern u32 FUN_0202939c(CpsSslConnection4 *ssl);
extern void FUN_02029510(CpsSslConnection4 *ssl, const u8 *msg_cursor);
extern void FUN_02029734(CpsSslConnection4 *ssl, const u8 *msg_body);
extern void FUN_020298a4(CpsSslConnection4 *ssl, const u8 *msg_body);
extern void FUN_0202996c(CpsSslConnection4 *ssl, const u8 *msg_body);
extern void FUN_02029a08(void *out_secret, const void *ciphertext, const CpsRsaCrtKey4 *priv_key);
extern void FUN_02029c48(u8 *out_digest, const char *label, CpsSslConnection4 *ssl);
extern void FUN_02029f4c(CpsSslConnection4 *ssl, void *out_digest, s32 is_peer);
extern void FUN_0202a028(CpsSslConnection4 *ssl, void *out_digest, s32 is_peer);
extern void FUN_0202a104(CpsSslConnection4 *ssl, const u8 *peer_digest);
extern s32 FUN_0202a430(CpsSslConnection4 *ssl, u8 *record_buf);
extern void FUN_0202a6cc(CpsSslConnection4 *ssl, u8 *record_buf);
extern s32 FUN_0202a94c(CpsSoc4 *soc);
extern void FUN_0202aaec(u8 *out_buf, s32 byte_len);
extern void FUN_0202ac8c(CpsSoc4 *soc);
extern void FUN_0202ade4(CpsSoc4 *soc);
extern s32 FUN_0202b268(CpsSoc4 *soc);
extern u8 *FUN_0202b388(u32 *out_len, CpsSoc4 *soc);
extern void FUN_0202b4b0(CpsSoc4 *soc);
extern s32 FUN_0202b670(const u8 *first_buf, u32 first_len, const u8 *second_buf, u32 second_len, CpsSoc4 *soc);
extern void FUN_0202b88c(s32 cur_tick);
extern void FUN_0202b9b8(u32 *state, const void *block_data);
extern void FUN_0202be1c(CpsMd5Ctx4 *ctx, const u8 *input_data, u32 byte_len);
extern void FUN_0202c6e8(CpsSha1Ctx4 *ctx, const u8 *input_data, u32 byte_len);
extern void FUN_0202cd50(u16 *dst_limbs, const u16 *src_limbs, s32 limb_count);
extern void FUN_0202ced0(u16 *quotient, const u16 *numerator, const u16 *denominator, u16 *remainder, s32 limb_count, u16 *workspace);
extern void FUN_0202d0b0(u16 *out_limbs, const void *base_limbs, const u16 *exp_limbs, u32 limb_count, const void *mod_limbs);
extern void FUN_0202d244(u16 *out_inv, const u16 *val_limbs, const u16 *mod_limbs, s32 limb_count, u16 *workspace);
extern void FUN_0202d390(u16 *acc_limbs, u16 *copy_buf, const u16 *mul_operand, s32 limb_count, s32 shift_limbs, const u16 *mod_limbs, const u16 *mont_inv, u16 *tmp1, u16 *tmp2);
extern void FUN_0202d4b8(u16 *out_limbs, const u16 *base_limbs, const u16 *exp_limbs, s32 limb_count, const u16 *mod_limbs);

/* --- Group 5: NitroWiFi WCM (15 functions) --- */
#define WCM_Init                             FUN_0202d788
#define WCM_StartupAsync                     FUN_0202d8f8
#define WCM_CleanupAsync                     FUN_0202dafc
#define WCM_SearchAsync                      FUN_0202dc0c
#define WCM_ConnectAsync                     FUN_0202de28
#define WCM_DisconnectAsync                  FUN_0202e02c
#define WCM_TerminateAsync                   FUN_0202e148
#define WCM_UpdateOption                     FUN_0202e388
#define WCMi_InitConfig                      FUN_0202e434
#define WCMi_InitScanParam                   FUN_0202e554
#define WCMi_WmStartDcfCallback              FUN_0202f39c
#define WCMi_EntryApList                     FUN_0202fa74
#define WCMi_AllocApListSlot                 FUN_0202fb00
#define WCMi_TouchApListNode                 FUN_0202fcb8
#define WCMi_DcfSend                         FUN_0202ff1c

extern s32 FUN_0202d788(WcmWork4 *work_buf, u32 work_size);
extern s32 FUN_0202d8f8(const WcmConfig4 *cfg, s32 notify_cb);
extern s32 FUN_0202dafc(void);
extern s32 FUN_0202dc0c(const void *bssid, const u8 *ssid, u32 option);
extern s32 FUN_0202de28(const WcmBssDesc4 *bss_desc, const WcmSecurityParam4 *wep_param, u32 option);
extern s32 FUN_0202e02c(void);
extern s32 FUN_0202e148(void);
extern u32 FUN_0202e388(u32 option);
extern void FUN_0202e434(const WcmConfig4 *cfg, s32 notify_cb);
extern void FUN_0202e554(const void *bssid, const u8 *ssid, u32 option);
extern void FUN_0202f39c(const WcmWmEvent4 *event);
extern void FUN_0202fa74(const WcmBssDesc4 *bss_desc, u16 link_level);
extern WcmApListNode4 *FUN_0202fb00(void);
extern void FUN_0202fcb8(WcmApListNode4 *node);
extern s32 FUN_0202ff1c(const void *dst_mac, const void *first_buf, s32 first_len, const void *second_buf, s32 second_len);

/* ============================================================================
 * External Callee Bridges & Prototypes (not defined in Batch 19B)
 * ========================================================================== */

/* MSL / CRT */
#define MSL_MemMove4                         FUN_020014f4
#define MSL_MemCmp4                          FUN_020015ac
#define MSL_StrLen4                          FUN_02003c70

extern void *FUN_020014f4(void *dst, const void *src, u32 byte_len);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 byte_len);
extern s32 FUN_02003c70(const char *str);

/* NitroSystem G3D / GFD */
#define NNS_G3dGeBufferOP_N4                 FUN_0201c9d4
#define NNSi_GfdIsVramTransferTaskQueueFull4 FUN_020201ac
#define NNSi_GfdPushVramTransferTaskQueue4   FUN_020204c0

extern u32 FUN_0201c9d4(u32 cmd, const void *args, u32 word_count);
extern u32 FUN_020201ac(const NnsGfdVramTransferQueue4 *queue);
extern u32 FUN_020204c0(NnsGfdVramTransferQueue4 *queue);

/* NitroWiFi CPS / SOCL / SSL / Crypto external callees */
#define CPSi_YieldOrSleep4                   FUN_02021070
#define CPS_Startup4                         FUN_020210a4
#define CPSi_SetHostConfigFlag4              FUN_02021330
#define CPS_SetThreadPriority4               FUN_02021388
#define CPSi_CalcChecksum4                   FUN_020213c0
#define CPSi_FinalizeChecksum4               FUN_02021474
#define CPSi_CalcIpChecksum4                 FUN_02021490
#define CPSi_VerifyPseudoHeaderChecksum4     FUN_020214ac
#define CPSi_IsLocalSubnetIp4                FUN_020214fc
#define CPSi_ResolveNextHopIp4               FUN_0202153c
#define CPSi_IsSubnetBroadcastIp4            FUN_02021560
#define CPSi_IsMulticastIp4                  FUN_0202159c
#define CPSi_IsAcceptedDestIp4               FUN_020215b0
#define CPSi_CompareMacAddr4                 FUN_02021630
#define CPSi_SendLinkFrame4                  FUN_0202165c
#define CPSi_QueueRxPacket4                  FUN_020218ac
#define CPSi_ResolveArpWait4                 FUN_02021bd4
#define CPSi_SendIcmpEcho4                   FUN_02022170
#define CPSi_IsValidIpPair4                  FUN_020229a0
#define CPSi_FindTcpSocket4                  FUN_02022c18
#define CPSi_ParseTcpOptions4                FUN_02022c7c
#define CPSi_SendTcpControlOrArp4            FUN_02022d1c
#define CPSi_SendTcpAck4                     FUN_02022d90
#define CPSi_SendTcpFinAck4                  FUN_02022da4
#define CPSi_AcceptTcpSyn4                   FUN_02022ef4
#define CPSi_HandleTcpSyn4                   FUN_02022fe0
#define CPSi_HandleTcpDataAck4               FUN_02023238
#define CPSi_HandleTcpReset4                 FUN_0202361c
#define CPSi_ReassembleIpv44                 FUN_02023984
#define CPSi_NextRandomU324                  FUN_02023f2c
#define CPS_SocUnRegister4                   FUN_02023f84
#define CPS_SocUse4                          FUN_02023f9c
#define CPS_SocBind4                         FUN_02023fc8
#define CPS_SocReset4                        FUN_02024028
#define CPS_SocRelease4                      FUN_0202405c
#define CPS_SocConnect4                      FUN_02024164
#define CPS_SocClose4                        FUN_020241f4
#define CPS_SocShutdownWait4                 FUN_02024230
#define CPSi_TcpReadWait4                    FUN_0202430c
#define CPS_SocRead4                         FUN_02024388
#define CPS_SocConsume4                      FUN_0202447c
#define CPSi_TcpSendTwoPart4                 FUN_02024578
#define CPS_SocGetLength4                    FUN_02024928
#define CPSi_PadPacketBuffer4                FUN_02024f74
#define CPSi_DhcpExchange4                   FUN_02025174
#define CPS_ParseIpv4String4                 FUN_02025990
#define CPSi_DnsQueryServer4                 FUN_02025a2c
#define SOCL_Startup4                        FUN_02025bc8
#define SOCLi_DhcpCallback4                  FUN_02025da0
#define SOCLi_StaticIpCallback4              FUN_02025e0c
#define SOCLi_LinkIsUpCallback4              FUN_02025e24
#define SOCLi_CreateCommandPacket4           FUN_02025f40
#define SOCLi_FreeCommandPacket4             FUN_02025f80
#define SOCLi_SendCommandPacket4             FUN_02025fb4
#define SOCLi_SendCommandPacketToCtrlPipe4   FUN_02026000
#define SOCLi_ExecCommandPacketInSendPipe4   FUN_02026098
#define SOCLi_CarveBuffer4                   FUN_0202642c
#define SOCLi_InitPipeThread4                FUN_02026454
#define SOCL_Bind4                           FUN_02026620
#define SOCL_ReadFrom4                       FUN_020268e0
#define SOCLi_PeekRecvBuffer4                FUN_02026a5c
#define SOCLi_ConsumeBuffer4                 FUN_02026c6c
#define SOCLi_ConsumeBufferNow4              FUN_02026cc8
#define SOCLi_GetSendBufferFreeSpace4        FUN_020271f8
#define SOCLi_WriteBufferToPipe4             FUN_0202721c
#define SOCLi_CopyRingToLinear4              FUN_02027564
#define SOCLi_ShutdownCallBack4              FUN_020276a8
#define SOCL_ClearTrashList4                 FUN_02027a14
#define SOCL_GetHostByName4                  FUN_02027c18
#define SOCL_GetRecvBufferLength4            FUN_02027e80
#define SOCLi_SocketRegisterTrash4           FUN_02027efc
#define SOCLi_SocketUnregister4              FUN_02027f14
#define SOCLi_SocketUnregisterTrash4         FUN_02027f74
#define SOCL_SocketIsInvalid4                FUN_02027f8c
#define SOCL_SocketIsInTrash4                FUN_02027fc0
#define SOCi_Alloc4                          FUN_02028454
#define SOCi_Free4                           FUN_02028480
#define CPSi_SslLookupSessionCache4          FUN_02028804
#define CPSi_SslInvalidateSession4           FUN_02028a24
#define CPSi_SslGetUnixTime4                 FUN_02028a8c
#define CPSi_SslEnterPriority4               FUN_02028ae4
#define CPSi_SslRestorePriority4             FUN_02028b30
#define CPSi_SslFindRootCa4                  FUN_02028b7c
#define CPSi_X509ParseCert4                  FUN_02028d04
#define CPSi_MatchCertHostname4              FUN_020294a4
#define CPSi_SslSelectCipherSuite4           FUN_02029834
#define CPSi_SslIsSupportedCipher4           FUN_02029894
#define CPSi_SslDeriveMasterSecret4          FUN_02029ce4
#define CPSi_SslDeriveKeyMaterial4           FUN_02029d44
#define CPSi_SslCompleteKeyExchange4         FUN_02029f10
#define CPSi_SslIncrementSeqNum4             FUN_0202a1c4
#define CPSi_SslRc4CryptRecord4              FUN_0202a1e8
#define CPSi_SslDecryptRecord4               FUN_0202a200
#define CPSi_SslReadExact4                   FUN_0202a634
#define CPSi_SslUpdateHandshakeHashes4       FUN_0202a6a0
#define CPS_SslAddRandomSeed4                FUN_0202ac1c
#define CPSi_SslSendClientKeyExchange4       FUN_0202af78
#define CPSi_SslVerifyFinished4              FUN_0202b238
#define CPS_ClearSslSessionCache4            FUN_0202b96c
#define CPSi_Md5CopyBlock4                   FUN_0202b9a0
#define CPSi_Md5Init4                        FUN_0202bdd4
#define CPSi_Md5Final4                       FUN_0202bed4
#define CPSi_Sha1Transform4                  FUN_0202c00c
#define CPSi_Sha1Init4                       FUN_0202c694
#define CPSi_Sha1Final4                      FUN_0202c7a0
#define CPSi_Sha1FinalSslPad4                FUN_0202c808
#define CPSi_Rc4Init4                        FUN_0202c838
#define CPSi_Rc4Crypt4                       FUN_0202c8ac
#define CPSi_BigIntNormLen4                  FUN_0202c918
#define CPSi_BigIntSign4                     FUN_0202c940
#define CPSi_BigIntAdd4                      FUN_0202c970
#define CPSi_BigIntNegate4                   FUN_0202ca70
#define CPSi_BigIntSub4                      FUN_0202cab0
#define CPSi_BigIntSubBorrow4                FUN_0202cb58
#define CPSi_BigIntCompare4                  FUN_0202cbc0
#define CPSi_BigIntAddCarryAt4               FUN_0202cbf8
#define CPSi_BigIntMul4                      FUN_0202cc2c
#define CPSi_BigIntMulU164                   FUN_0202ccd8
#define CPSi_BigIntLoad1LimbHigh64           FUN_0202ce84
#define CPSi_BigIntLoad2LimbsHigh64          FUN_0202ce90
#define CPSi_BigIntLoad3LimbsHigh64          FUN_0202cea0
#define CPSi_BigIntLoad4LimbsHigh64          FUN_0202ceb4
#define CPSi_BigIntFromBEBytes4              FUN_0202d6c4
#define CPSi_BigIntToBEBytes4                FUN_0202d720

/* WCM external callees */
#define WCMi_GetSystemWork4                  FUN_0202e424
#define WCMi_ResetChannelMask4               FUN_0202e6ec
#define WCMi_SelectNextChannel4              FUN_0202e70c
#define WCMi_NotifyAsyncResult4              FUN_0202e79c
#define WCMi_SetPhase4                       FUN_0202e834
#define WCMi_RequestReset4                   FUN_0202e984
#define WCMi_HandleWmIndication4             FUN_0202e9e0
#define WCMi_WmCommonCallback4               FUN_0202ea58
#define WCMi_WmStartScanExCallback4          FUN_0202ed14
#define WCMi_WmEndDcfCallback4               FUN_0202f4ac
#define WCMi_WmResetCallback4                FUN_0202f5c8
#define WCMi_GetApListHead4                  FUN_0202fbcc
#define WCMi_FindApListByBssid4              FUN_0202fbfc
#define WCMi_DcfInit4                        FUN_0202fd74
#define WCMi_DcfRecvCallback4                FUN_0202fdb4
#define WCMi_SetDcfRecvCallback4             FUN_0202fefc
#define WCMi_DcfSendDoneCallback4            FUN_020300a4
#define WCMi_UpdateLinkLevel4                FUN_020301ac

/* NitroSDK WM / OS / DC / RTC / STD external callees */
#define WM_Init4                             FUN_02052b64
#define WM_End4                              FUN_02052d74
#define WM_GetStatusBuf4                     FUN_02053440
#define WM_SetIndCallback4                   FUN_020534c4
#define WM_GetAllowedChannel4                FUN_02053840
#define WM_GetDispersionScanPeriod4          FUN_02053980
#define WM_Enable4                           FUN_02053be0
#define WM_Disable4                          FUN_02053c54
#define WM_PowerOff4                         FUN_02053cd4
#define WM_Reset4                            FUN_02053d84
#define WM_StartScanEx4                      FUN_020540c0
#define WM_SetDCFData4                       FUN_020548c0
#define WM_EndDCF4                           FUN_0205498c
#define WM_SetLifeTime4                      FUN_02055798
#define OS_JoinThread4                       FUN_02066998
#define OS_SleepThread4                      FUN_020669dc
#define OS_WakeupThread4                     FUN_02066a2c
#define OS_WakeupThreadDirect4               FUN_02066a94
#define OS_RescheduleThread4                 FUN_02066ae4
#define OS_YieldThread4                      FUN_02066b00
#define OS_Sleep4                            FUN_02066c68
#define OS_DisableScheduler4                 FUN_02066d68
#define OS_EnableScheduler4                  FUN_02066d9c
#define OS_SendMessage4                      FUN_02066f34
#define OS_ReceiveMessage4                   FUN_02066fc8
#define OS_ReadMessage4                      FUN_02067108
#define OS_LockMutex4                        FUN_0206719c
#define OS_UnlockMutex4                      FUN_02067220
#define OS_TryLockMutex4                     FUN_020672b8
#define DC_InvalidateRange4                  FUN_020673d4
#define OS_InitTick4                         FUN_02067d1c
#define OS_IsTickAvailable4                  FUN_02067d94
#define OS_GetTick4                          FUN_02067e0c
#define OS_InitAlarm4                        FUN_02067f48
#define OS_IsAlarmAvailable4                 FUN_02067fc8
#define OS_CreateAlarm4                      FUN_02067fd8
#define OS_GetProcMode4                      FUN_02068438
#define RTC_GetDate4                         FUN_02068b3c
#define STD_CopyLString4                     FUN_0206bf18

extern void FUN_02021070(void);
extern void FUN_020210a4(void *cps_cfg);
extern void FUN_02021330(void *config_cb);
extern void FUN_02021388(u32 priority);
extern u32 FUN_020213c0(const void *buf, u32 byte_len, u32 init_sum);
extern u16 FUN_02021474(u16 sum);
extern s32 FUN_02021490(const void *buf, u32 byte_len);
extern s32 FUN_020214ac(const void *payload, u32 payload_len, const void *ip_hdr, u32 proto);
extern s32 FUN_020214fc(u32 ip_addr);
extern u32 FUN_0202153c(u32 ip_addr);
extern s32 FUN_02021560(u32 ip_addr);
extern s32 FUN_0202159c(u32 ip_addr);
extern s32 FUN_020215b0(u32 ip_addr);
extern s32 FUN_02021630(const void *mac_a, const void *mac_b);
extern s32 FUN_0202165c(const void *frame, s32 frame_len, const void *extra_buf, s32 extra_len);
extern void FUN_020218ac(void);
extern void *FUN_02021bd4(u32 target_ip);
extern void FUN_02022170(const void *payload, s32 payload_len, CpsSoc4 *soc);
extern s32 FUN_020229a0(u32 src_ip, u32 dst_ip);
extern CpsSoc4 *FUN_02022c18(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr);
extern void FUN_02022c7c(const CpsTcpHdr4 *tcp_hdr, CpsSoc4 *soc);
extern void FUN_02022d1c(CpsSoc4 *soc, s32 tcp_flags, s32 opt_flag);
extern void FUN_02022d90(CpsSoc4 *soc, s32 opt_flag);
extern void FUN_02022da4(CpsSoc4 *soc, s32 opt_flag);
extern void FUN_02022ef4(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, CpsSoc4 *soc);
extern s32 FUN_02022fe0(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_02023238(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr, s32 seg_len);
extern void FUN_0202361c(const CpsIpv4Hdr4 *ip_hdr, const CpsTcpHdr4 *tcp_hdr);
extern CpsIpv4Hdr4 *FUN_02023984(CpsIpv4Hdr4 *ip_hdr, u32 *out_owned);
extern u32 FUN_02023f2c(void);
extern void FUN_02023f84(void);
extern void FUN_02023f9c(void);
extern void FUN_02023fc8(u16 local_port, u16 remote_port, u32 remote_ip);
extern void FUN_02024028(void);
extern void FUN_0202405c(void);
extern s32 FUN_02024164(void);
extern void FUN_020241f4(void);
extern void FUN_02024230(void);
extern u8 *FUN_0202430c(u32 *out_len, CpsSoc4 *soc);
extern u8 *FUN_02024388(s32 *out_len);
extern void FUN_0202447c(u32 byte_count);
extern s32 FUN_02024578(const void *first_buf, u32 first_len, const void *second_buf, u32 second_len, CpsSoc4 *soc, u32 probe_flag);
extern s32 FUN_02024928(void);
extern u8 *FUN_02024f74(s32 fill_byte, s32 min_len, u8 *cursor, s32 cur_len);
extern s32 FUN_02025174(u32 xid, s32 retry_idx);
extern s32 FUN_02025990(const char *ip_str, s32 *out_ip);
extern s32 FUN_02025a2c(const char *host_name, u32 dns_ip, u16 src_port);
extern s32 FUN_02025bc8(void *socl_cfg);
extern void FUN_02025da0(void);
extern void FUN_02025e0c(void);
extern void FUN_02025e24(void);
extern void *FUN_02025f40(void *handler, SoclSocket4 *sock, s32 block_flag);
extern void FUN_02025f80(void *pkt);
extern void FUN_02025fb4(void *pipe, void *pkt);
extern void FUN_02026000(SoclSocket4 *sock, void *pkt);
extern s32 FUN_02026098(SoclSocket4 *sock, void *pkt);
extern u8 *FUN_0202642c(u8 *arena_ptr, void *out_desc, u16 byte_len);
extern u8 *FUN_02026454(u8 *arena_ptr, void *pipe, const SoclPipeParam4 *param);
extern s32 FUN_02026620(SoclSocket4 *sock);
extern s32 FUN_020268e0(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 block_flag);
extern void *FUN_02026a5c(SoclSocket4 *sock, s32 *out_avail, u16 *out_local_port, u16 *out_remote_port, u32 *out_remote_ip);
extern void FUN_02026c6c(SoclSocket4 *sock);
extern void FUN_02026cc8(SoclSocket4 *sock);
extern s32 FUN_020271f8(SoclSocket4 *sock);
extern s32 FUN_0202721c(SoclSocket4 *sock, const u8 *src_buf, s32 chunk_len, s32 write_pos, u16 remote_port, u32 remote_ip, s32 block_flag);
extern s32 FUN_02027564(u8 *dst_buf, s32 max_len, SoclWritePacket4 *pkt);
extern void FUN_020276a8(void);
extern void FUN_02027a14(void);
extern u32 FUN_02027c18(const char *host_name);
extern s32 FUN_02027e80(SoclSocket4 *sock);
extern void FUN_02027efc(SoclSocket4 *sock);
extern void FUN_02027f14(SoclSocket4 *sock);
extern void FUN_02027f74(SoclSocket4 *sock);
extern s32 FUN_02027f8c(SoclSocket4 *sock);
extern s32 FUN_02027fc0(SoclSocket4 *sock);
extern void FUN_02028454(void);
extern void FUN_02028480(void);
extern void FUN_02028804(CpsSslConnection4 *ssl);
extern void FUN_02028a24(CpsSslConnection4 *ssl);
extern u32 FUN_02028a8c(void);
extern u32 FUN_02028ae4(void);
extern void FUN_02028b30(u32 old_prio);
extern const CpsX509KeyInfo4 *FUN_02028b7c(CpsSslConnection4 *ssl, const s8 *issuer_dn);
extern s32 FUN_02028d04(CpsSslConnection4 *ssl, const u8 **cursor, u32 depth, u32 flags, u32 mode);
extern s32 FUN_020294a4(const s8 *expected_host, const s8 *common_name);
extern s32 FUN_02029834(const void *cipher_list, s32 count, s32 stride);
extern s32 FUN_02029894(s32 major, s32 minor);
extern void FUN_02029ce4(CpsSslConnection4 *ssl);
extern void FUN_02029d44(CpsSslConnection4 *ssl);
extern void FUN_02029f10(CpsSslConnection4 *ssl, const u8 *msg_body);
extern void FUN_0202a1c4(u8 *seq_end);
extern s32 FUN_0202a1e8(CpsSslConnection4 *ssl, u8 *payload, s32 length);
extern s32 FUN_0202a200(CpsSslConnection4 *ssl, u8 *record_buf);
extern s32 FUN_0202a634(void *dst_buf, u32 byte_len, CpsSoc4 *soc);
extern void FUN_0202a6a0(CpsSslConnection4 *ssl, const void *msg_data, u32 msg_len);
extern void FUN_0202ac1c(const void *entropy, s32 byte_len);
extern void FUN_0202af78(CpsSoc4 *soc);
extern s32 FUN_0202b238(CpsSoc4 *soc);
extern void FUN_0202b96c(void);
extern void FUN_0202b9a0(u32 *dst_words, const void *src_bytes, u32 byte_len);
extern void FUN_0202bdd4(CpsMd5Ctx4 *ctx);
extern void FUN_0202bed4(CpsMd5Ctx4 *ctx, void *out_digest);
extern void FUN_0202c00c(CpsSha1Ctx4 *ctx, const void *block_data);
extern void FUN_0202c694(CpsSha1Ctx4 *ctx);
extern void FUN_0202c7a0(CpsSha1Ctx4 *ctx, void *out_digest);
extern void FUN_0202c808(CpsSha1Ctx4 *ctx, void *out_digest);
extern void FUN_0202c838(void *rc4_ctx, const void *key_data, s32 key_len);
extern void FUN_0202c8ac(void *rc4_ctx, void *data, s32 byte_len);
extern s32 FUN_0202c918(const u16 *limbs, s32 limb_count);
extern s32 FUN_0202c940(const u16 *limbs, s32 limb_count);
extern void FUN_0202c970(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count);
extern void FUN_0202ca70(u16 *limbs, s32 limb_count);
extern void FUN_0202cab0(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count);
extern u16 *FUN_0202cb58(u16 *dst, const u16 *src, u32 subtrahend, s32 limb_count);
extern s32 FUN_0202cbc0(const u16 *lhs, const u16 *rhs, s32 limb_count);
extern void FUN_0202cbf8(u16 *dst, u32 add_val, s32 offset, s32 limb_count);
extern void FUN_0202cc2c(u16 *dst, const u16 *lhs, const u16 *rhs, s32 limb_count);
extern void FUN_0202ccd8(u16 *dst, const u16 *lhs, u32 mul_u16, s32 limb_count);
extern u64 FUN_0202ce84(const u16 *limb_top);
extern u64 FUN_0202ce90(const u16 *limb_top);
extern u64 FUN_0202cea0(const u16 *limb_top);
extern u64 FUN_0202ceb4(const u16 *limb_top);
extern void FUN_0202d6c4(u16 *dst_limbs, const void *src_bytes, s32 byte_len, u32 limb_count);
extern void FUN_0202d720(void *dst_bytes, const u16 *src_limbs, s32 byte_len, u32 limb_count);

extern WcmWork4 *FUN_0202e424(void);
extern void FUN_0202e6ec(void);
extern s32 FUN_0202e70c(s32 cur_channel);
extern void FUN_0202e79c(s32 result, void *bss_desc, s32 extra0, s32 code);
extern void FUN_0202e834(s32 next_phase);
extern void FUN_0202e984(void);
extern void FUN_0202e9e0(void *ind_arg);
extern void FUN_0202ea58(void *cb_arg);
extern void FUN_0202ed14(void *cb_arg);
extern void FUN_0202f4ac(void *cb_arg);
extern void FUN_0202f5c8(void *cb_arg);
extern WcmApListNode4 *FUN_0202fbcc(void);
extern WcmApListNode4 *FUN_0202fbfc(const u32 *bssid_head);
extern void FUN_0202fd74(void);
extern void FUN_0202fdb4(void *recv_buf);
extern void FUN_0202fefc(void *callback);
extern void FUN_020300a4(void);
extern void FUN_020301ac(s32 rssi_level);

extern s32 FUN_02052b64(void *wm_buf, u16 dma_no);
extern s32 FUN_02052d74(void);
extern u16 *FUN_02053440(void);
extern s32 FUN_020534c4(void (*callback)(void *));
extern u16 FUN_02053840(void);
extern u16 FUN_02053980(void);
extern s32 FUN_02053be0(void (*callback)(void *));
extern s32 FUN_02053c54(void (*callback)(void *));
extern s32 FUN_02053cd4(void *callback);
extern s32 FUN_02053d84(void (*callback)(void *));
extern s32 FUN_020540c0(void (*callback)(void *), void *scan_param);
extern s32 FUN_020548c0(void *callback, const void *dst_mac, void *send_buf, u16 send_len);
extern s32 FUN_0205498c(void *callback);
extern s32 FUN_02055798(void (*callback)(void *), u32 table_num, u32 cam_lifetime, u32 frame_lifetime, u16 mp_lifetime);

extern void FUN_02066998(void *thread);
extern void FUN_020669dc(void *queue);
extern void FUN_02066a2c(void *queue);
extern void FUN_02066a94(void *thread);
extern void FUN_02066ae4(void);
extern void FUN_02066b00(void);
extern void FUN_02066c68(s32 msec);
extern void FUN_02066d68(void);
extern void FUN_02066d9c(void);
extern s32 FUN_02066f34(void *queue, void *msg, s32 flags);
extern s32 FUN_02066fc8(void *queue, void *out_msg, s32 flags);
extern s32 FUN_02067108(void *queue, void *out_msg, s32 flags);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern s32 FUN_020672b8(void *mutex);
extern void FUN_020673d4(void *start_addr, u32 byte_len);
extern void FUN_02067d1c(void);
extern s32 FUN_02067d94(void);
extern u64 FUN_02067e0c(void);
extern void FUN_02067f48(void);
extern s32 FUN_02067fc8(void);
extern void FUN_02067fd8(void *alarm);
extern s32 FUN_02068438(void);
extern s32 FUN_02068b3c(CpsRtcDate4 *date);
extern s32 FUN_0206bf18(char *dst, const char *src, s32 max_len);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NNS_ARM_V4_H */
