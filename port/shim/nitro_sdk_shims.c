/* NitroSDK hardware, MI, MTX, OS, IRQ, Cache, VBlank, and DS-Protect shims. */
#include "port_host_api.h"

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);

/* Real SHA-1 message block compression (MATHi_SHA1ProcessMessageBlock) */
static inline u32 rol32(u32 x, int n) { return (x << n) | (x >> (32 - n)); }
void FUN_02058330(u32 *ctx, const u8 *data, u32 len) {
    while (len >= 64) {
        u32 w[80];
        u32 a = ctx[0], b = ctx[1], c = ctx[2], d = ctx[3], e = ctx[4];
        int i;
        for (i = 0; i < 16; i++) {
            w[i] = ((u32)data[i*4] << 24) | ((u32)data[i*4+1] << 16) |
                   ((u32)data[i*4+2] << 8) | (u32)data[i*4+3];
        }
        for (i = 16; i < 80; i++) {
            w[i] = rol32(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
        }
        for (i = 0; i < 80; i++) {
            u32 f, k, tmp;
            if (i < 20)      { f = (b & c) | ((~b) & d); k = 0x5a827999u; }
            else if (i < 40) { f = b ^ c ^ d;            k = 0x6ed9eba1u; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8f1bbcdcu; }
            else             { f = b ^ c ^ d;            k = 0xca62c1d6u; }
            tmp = rol32(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol32(b, 30); b = a; a = tmp;
        }
        ctx[0] += a; ctx[1] += b; ctx[2] += c; ctx[3] += d; ctx[4] += e;
        data += 64;
        len -= 64;
    }
}

/* ---- NitroSDK MTX fixed-point matrix assembly primitives ---- */
void FUN_0205aa80(s32 *m) { /* MTX_Identity33 */
    m[0]=0x1000; m[1]=0;      m[2]=0;
    m[3]=0;      m[4]=0x1000; m[5]=0;
    m[6]=0;      m[7]=0;      m[8]=0x1000;
}
void FUN_0205aaa4(const s32 *src, s32 *dst) { /* MTX_Copy33To43 */
    int i;
    for (i = 0; i < 9; i++) dst[i] = src[i];
    dst[9] = dst[10] = dst[11] = 0;
}
void FUN_0205abac(s32 *m, s32 sinv, s32 cosv) { /* MTX_RotY33 */
    m[0]=cosv;  m[1]=0;      m[2]=-sinv;
    m[3]=0;     m[4]=0x1000; m[5]=0;
    m[6]=sinv;  m[7]=0;      m[8]=cosv;
}
void FUN_0205abc8(s32 *m, s32 sinv, s32 cosv) { /* MTX_RotZ33 */
    m[0]=cosv;  m[1]=sinv; m[2]=0;
    m[3]=-sinv; m[4]=cosv; m[5]=0;
    m[6]=0;     m[7]=0;    m[8]=0x1000;
}
void FUN_0205b16c(s32 *m) { /* MTX_Identity43 */
    int i;
    for (i = 0; i < 12; i++) m[i] = 0;
    m[0] = m[4] = m[8] = 0x1000;
}
void FUN_0205b194(const s32 *src, s32 *dst) { /* MTX_Copy43To44 */
    dst[0]=src[0]; dst[1]=src[1]; dst[2]=src[2];   dst[3]=0;
    dst[4]=src[3]; dst[5]=src[4]; dst[6]=src[5];   dst[7]=0;
    dst[8]=src[6]; dst[9]=src[7]; dst[10]=src[8];  dst[11]=0;
    dst[12]=src[9]; dst[13]=src[10]; dst[14]=src[11]; dst[15]=0x1000;
}
void FUN_0205b2a8(s32 *m, s32 sinv, s32 cosv) { /* MTX_RotX43 */
    int i;
    for (i = 0; i < 12; i++) m[i] = 0;
    m[0]=0x1000; m[4]=cosv; m[5]=sinv; m[7]=-sinv; m[8]=cosv;
}
void FUN_0205b2c8(s32 *m, s32 sinv, s32 cosv) { /* MTX_RotY43 */
    int i;
    for (i = 0; i < 12; i++) m[i] = 0;
    m[0]=cosv; m[2]=-sinv; m[4]=0x1000; m[6]=sinv; m[8]=cosv;
}
void FUN_0205b2e4(s32 *m, s32 sinv, s32 cosv) { /* MTX_RotZ43 */
    int i;
    for (i = 0; i < 12; i++) m[i] = 0;
    m[0]=cosv; m[1]=sinv; m[3]=-sinv; m[4]=cosv; m[8]=0x1000;
}
void FUN_0205bb08(s32 *m) { /* MTX_Identity44 */
    int i;
    for (i = 0; i < 16; i++) m[i] = 0;
    m[0] = m[5] = m[10] = m[15] = 0x1000;
}
void FUN_0205bb34(const s32 *src, s32 *dst) { /* MTX_Copy44To43 */
    dst[0]=src[0]; dst[1]=src[1]; dst[2]=src[2];
    dst[3]=src[4]; dst[4]=src[5]; dst[5]=src[6];
    dst[6]=src[8]; dst[7]=src[9]; dst[8]=src[10];
    dst[9]=src[12]; dst[10]=src[13]; dst[11]=src[14];
}

/* ---- NitroSDK MI memory & decompression primitives ---- */
void FUN_020654b4(u32 val, void *dst, s32 sz) { /* MI_CpuFill16 */
    u16 *d = (u16 *)dst;
    s32 i;
    for (i = 0; i < sz; i += 2) d[i >> 1] = (u16)val;
}
void FUN_020654dc(const void *src, void *dst, s32 sz) { /* MI_CpuCopy16 */
    if (sz > 0) memcpy(dst, src, (u32)sz);
}
static void psz_fill32_raw(u32 val, void *dst, s32 sz) {
    u32 *d = (u32 *)dst;
    s32 i;
    for (i = 0; i < sz; i += 4) d[i >> 2] = val;
}
void FUN_02065510(u32 val, void *dst, s32 sz) { /* MI_CpuFill32 */
    psz_fill32_raw(val, dst, sz);
    /* On real NDS hardware, GX_SetBankForLCDC(ALL) aliases ALL 9 VRAM banks
     * (Main BG-A, Sub BG-B, Main OBJ-A, Sub OBJ-B, Tex, Pltt) at 0x06800000..0x068a4000.
     * Because our flat WASM memory map keeps those windows separate, mirror
     * full-LCDC VRAM wipes (e.g. FUN_02051ef8 on exiting shops/cutscenes back
     * to City/Field) into all four 2D BG/OBJ VRAM windows so stale shop BG3/OBJ
     * graphics never remain plastered over the 3D scene. */
    if (dst == (void *)0x06800000u && sz >= 0x80000) {
        psz_fill32_raw(val, (void *)0x06000000u, 0x80000); /* Main BG-A  (512 KiB) */
        psz_fill32_raw(val, (void *)0x06200000u, 0x20000); /* Sub  BG-B  (128 KiB) */
        psz_fill32_raw(val, (void *)0x06400000u, 0x40000); /* Main OBJ-A (256 KiB) */
        psz_fill32_raw(val, (void *)0x06600000u, 0x20000); /* Sub  OBJ-B (128 KiB) */
    }
}
void FUN_0206552c(const void *src, void *dst, s32 sz) { /* MI_CpuCopy32 */
    if (sz > 0) memcpy(dst, src, (u32)sz);
}
void FUN_02065554(const void *src, volatile u32 *dst, s32 sz) { /* MI_CpuSend32 */
    const u32 *s = (const u32 *)src;
    s32 i;
    for (i = 0; i < sz; i += 4) *dst = s[i >> 2];
}
void FUN_0206557c(u32 val, void *dst, s32 sz) { /* MI_CpuFillFast */
    FUN_02065510(val, dst, sz);
}
void FUN_020655d8(const void *src, void *dst, s32 sz) { /* MI_CpuCopyFast */
    if (sz > 0) memcpy(dst, src, (u32)sz);
}
void FUN_0206564c(const void *src, void *dst) { memcpy(dst, src, 36); }
void FUN_02065668(const void *src, void *dst) { memcpy(dst, src, 48); }
void FUN_0206568c(const void *src, void *dst) { memcpy(dst, src, 64); }
void FUN_020656b8(void *dst, u32 val, u32 sz) { memset(dst, (int)(val & 0xff), sz); }
void FUN_02065774(const void *src, void *dst, u32 sz) { memcpy(dst, src, sz); }
void FUN_020658f4(void *dst) { memset(dst, 0, 36); }
u32 FUN_02065904(u32 val, volatile u32 *ptr) { u32 old = *ptr; *ptr = val; return old; }

/* MI_UncompressLZ8/LZ16 (Nintendo DS LZ10 / LZ11 extended!) */
void FUN_0206590c(const u8 *src, u8 *dst) {
    u32 header = (u32)src[0] | ((u32)src[1] << 8) | ((u32)src[2] << 16) | ((u32)src[3] << 24);
    u32 out_len = header >> 8;
    u32 is_ext = (header & 0xfu) != 0;
    u32 out_pos = 0;
    src += 4;
    while (out_pos < out_len) {
        u8 flags = *src++;
        int bit;
        for (bit = 0; bit < 8 && out_pos < out_len; bit++) {
            if ((flags & 0x80u) == 0) {
                dst[out_pos++] = *src++;
            } else {
                u32 b0 = *src++;
                u32 len, disp;
                if (!is_ext) {
                    u32 b1 = *src++;
                    len = (b0 >> 4) + 3;
                    disp = (((b0 & 0xfu) << 8) | b1) + 1;
                } else {
                    u32 top = b0 >> 4;
                    if (top == 0) {
                        u32 b1 = *src++, b2 = *src++;
                        len = (((b0 & 0xfu) << 4) | (b1 >> 4)) + 0x11;
                        disp = (((b1 & 0xfu) << 8) | b2) + 1;
                    } else if (top == 1) {
                        u32 b1 = *src++, b2 = *src++, b3 = *src++;
                        len = (((b0 & 0xfu) << 12) | (b1 << 4) | (b2 >> 4)) + 0x111;
                        disp = (((b2 & 0xfu) << 8) | b3) + 1;
                    } else {
                        u32 b1 = *src++;
                        len = top + 1;
                        disp = (((b0 & 0xfu) << 8) | b1) + 1;
                    }
                }
                while (len-- && out_pos < out_len) {
                    dst[out_pos] = dst[out_pos - disp];
                    out_pos++;
                }
            }
            flags <<= 1;
        }
    }
}

extern void FUN_020660d8(void);
void FUN_020660f8(void) { FUN_020660d8(); }

/* OS_GetLockID: allocate non-zero lock ID (0x40..0x7f) */
static u32 g_next_lock_id = 0x40u;
u32 FUN_020661c4(void) {
    u32 id = g_next_lock_id++;
    if (g_next_lock_id >= 0x80u) g_next_lock_id = 0x40u;
    return id;
}

/* GX FIFO 128-word zero burst (stmia r0, {0,0,0,0} x 32) */
void FUN_0205ea38(volatile u32 *dst) {
    int i;
    if (!dst) return;
    for (i = 0; i < 128; i++) *dst = 0;
}

/* GXi_DisableBank: clear VRAM bank control regs for each bit in *bank_ptr and return old mask */
extern u8 DAT_0211259c[];
static u16 *translate_vram_bank_ptr(u16 *bank_ptr) {
    u32 a = (u32)(unsigned long)bank_ptr;
    if (a >= 0x0211259cu && a < 0x021125c0u) {
        return (u16 *)(DAT_0211259c + (a - 0x0211259cu));
    }
    return bank_ptr;
}

u32 FUN_0205de00(u16 *bank_ptr) {
    static const u32 vramcnt_addrs[9] = {
        0x04000240u, 0x04000241u, 0x04000242u, 0x04000243u,
        0x04000244u, 0x04000245u, 0x04000246u, 0x04000248u, 0x04000249u
    };
    u16 m;
    int i;
    bank_ptr = translate_vram_bank_ptr(bank_ptr);
    if (!bank_ptr) return 0;
    m = *bank_ptr;
    *bank_ptr = 0;
    for (i = 0; i < 9; i++) {
        if (m & (1u << i)) *(volatile u8 *)vramcnt_addrs[i] = 0;
    }
    return (u32)m;
}
u32 func_0205de00(u16 *bank_ptr) { return FUN_0205de00(bank_ptr); }

/* GXi_ResetBankToLCDC: move VRAM banks to LCDC mode and return old bank mask */
extern void FUN_0205cfdc(u32);
u32 FUN_0205dcf8(u16 *bank_ptr) {
    u16 m;
    bank_ptr = translate_vram_bank_ptr(bank_ptr);
    if (!bank_ptr) return 0;
    m = *bank_ptr;
    *bank_ptr = 0;
    *(u16 *)DAT_0211259c |= m;
    FUN_0205cfdc((u32)m);
    return (u32)m;
}
u32 func_0205dcf8(u16 *bank_ptr) { return FUN_0205dcf8(bank_ptr); }

/* ---- NitroSDK CP15 cache / MPU / IRQ / SWI primitives ---- */
static u32 g_cpsr_irq = 0;

void FUN_02067374(void) {} /* DC_StoreAll */
void FUN_020673a0(void) {} /* DC_FlushAll */
void FUN_020673d4(u32 a, u32 b) { (void)a; (void)b; } /* DC_InvalidateRange */
void FUN_020673f0(u32 a, u32 b) { (void)a; (void)b; } /* DC_StoreRange */
void FUN_0206740c(u32 a, u32 b) { (void)a; (void)b; } /* DC_FlushRange */
void FUN_02067430(void) {} /* DC_WaitWriteBufferEmpty */
void FUN_0206743c(void) {} /* IC_InvalidateAll */
void FUN_02067448(u32 a, u32 b) { (void)a; (void)b; } /* IC_InvalidateRange */
void FUN_02067464(void) { psz_host_vblank_wait(); } /* OS_WaitVBlank */
u32 FUN_02067a74(void) { return 0x027e0000u; } /* OS_GetDTCMAddress */
void FUN_02067a88(void) {}
void FUN_02067a98(void) {}
void FUN_02067aa8(u32 a, u32 b) { (void)a; (void)b; }
void FUN_02067abc(u32 a) { (void)a; }
void FUN_02067ac4(u32 a) { (void)a; }
void FUN_02067bc0(void) {}
void FUN_02067bd4(void) {}
void FUN_02067c64(void) {}

u32 FUN_020683c0(void) { u32 old = g_cpsr_irq; g_cpsr_irq = 0; return old; }
u32 FUN_020683d4(void) { u32 old = g_cpsr_irq; g_cpsr_irq = 0x80; return old; }
u32 FUN_020683e8(u32 v) { u32 old = g_cpsr_irq; g_cpsr_irq = v & 0x80; return old; }
u32 FUN_02068400(void) { u32 old = g_cpsr_irq; g_cpsr_irq = 0xc0; return old; }
u32 FUN_02068414(u32 v) { u32 old = g_cpsr_irq; g_cpsr_irq = v & 0xc0; return old; }
u32 FUN_0206842c(void) { return g_cpsr_irq & 0x80; }
u32 FUN_02068438(void) { return 0x1f; } /* SYS mode */
void FUN_02068444(u32 n) { (void)n; } /* OS_SpinWait */
u32 FUN_02068594(u32 x) { return x ? (u32)__builtin_clz(x) : 32u; }
void FUN_02068738(void) {} /* OS_Halt */
void FUN_020692a4(void) {} /* OS_WaitIrq / PXI wait */

/* Thread context save/load (cooperative single-thread on native port) */
void FUN_02066dd8(void *ctx, u32 fn, u32 stack) { (void)ctx; (void)fn; (void)stack; }
s32 FUN_02066e5c(void *ctx) { (void)ctx; return 0; }
void FUN_02066ea8(void *ctx) { (void)ctx; }

/* CP hardware divider save/restore */
void FUN_02056f40(void *ctx) { (void)ctx; }
void FUN_02056f80(void *ctx) { (void)ctx; }

/* Hardware CLZ / bit-ops */
u32 FUN_0202ce90(u32 x) { return x ? (u32)__builtin_clz(x) : 32u; }
u32 FUN_0202cea0(u32 x) { return x ? (u32)__builtin_clz(x) : 32u; }
u32 FUN_0202ceb4(u32 x) { return x ? (u32)__builtin_clz(x) : 32u; }

/* DS Protect v1.20 anti-piracy entry points (two opposite-polarity pairs):
 * - FUN_020c5b1c / FUN_020c5cec = DSProtect_IsFlashcart(cb):
 *     genuine DS -> returns 0 and does NOT invoke cb;
 *     flashcart  -> invokes punishment cb and returns 1.
 * - FUN_020c5c04 / FUN_020c5dd4 = DSProtect_IsGenuine(cb):
 *     genuine DS -> invokes cb (if non-null) and returns 1;
 *     flashcart  -> does NOT invoke cb and returns 0.
 * Returning 0 from FUN_020c5c04 left DAT_0211a50c[0x45] at 31 instead of 15,
 * triggering PSZ's AP loot-table trap (DAT_0211a61c[4] != 225, zeroing weapon
 * and rare drops from treasure chests and enemies). */
u32 FUN_020c5b1c(u32 cb) { (void)cb; return 0; }
u32 FUN_020c5c04(u32 cb) { if (cb) ((void (*)(void))(unsigned long)cb)(); return 1; }
u32 FUN_020c5cec(u32 cb) { (void)cb; return 0; }
u32 FUN_020c5dd4(u32 cb) { if (cb) ((void (*)(void))(unsigned long)cb)(); return 1; }

/* ITCM fast routines (0x01ff8000..0x01ff8138): ALL four are MIi_DmaSetParams variants! */
void FUN_01ff80d4(u32 chan, u32 src_addr, u32 dst_addr, u32 cnt) {
    /* MIi_DmaSetParams: execute DS DMA immediately into linear memory! */
    u32 count = cnt & 0x001fffffu;
    u32 is32 = (cnt >> 26) & 1u;
    u32 src_mode = (cnt >> 23) & 3u;
    u32 dst_mode = (cnt >> 21) & 3u;
    u32 step = is32 ? 4u : 2u;
    u32 s = src_addr;
    u32 d = dst_addr;
    u32 i;
    if ((cnt & 0x80000000u) && count > 0 && s != 0 && d != 0) {
        for (i = 0; i < count; i++) {
            if (is32) {
                *(volatile u32 *)d = *(volatile u32 *)s;
            } else {
                *(volatile u16 *)d = *(volatile u16 *)s;
            }
            if (src_mode == 0) s += step;
            else if (src_mode == 1) s -= step;
            if (dst_mode == 0 || dst_mode == 3) d += step;
            else if (dst_mode == 1) d -= step;
        }
    }
    /* Clear busy bit in REG_DMAxCNT so caller's wait loop finishes immediately */
    if (chan < 4) {
        *(volatile u32 *)(0x040000b8u + chan * 12u) = cnt & 0x7fffffffu;
    }
}
void FUN_01ff8000(u32 chan, u32 src, u32 dst, u32 cnt) { FUN_01ff80d4(chan, src, dst, cnt); }
void FUN_01ff8040(u32 chan, u32 src, u32 dst, u32 cnt) { FUN_01ff80d4(chan, src, dst, cnt); }
void FUN_01ff80b0(u32 chan, u32 src, u32 dst, u32 cnt) { FUN_01ff80d4(chan, src, dst, cnt); }
void FUN_01ff8138(u32 chan, const u32 *src, u32 size) {
    (void)chan;
    if (src && size) psz_host_gx_fifo((u32)(unsigned long)src, size);
}

/* OS Main Arena bounds override: give PSZ 22 MiB contiguous native RAM (0x00800000..0x01e00000)! */
u32 psz_port_arena_lo_override(int id) { (void)id; return 0x00800000u; }
u32 psz_port_arena_hi_override(int id) { (void)id; return 0x01e00000u; }

/* ---- Ghidra-missed NNS OAM loaders & Fnd Allocator vtable callbacks ---- */
void FUN_02012c10(const void *src, u32 off, u32 sz) { FUN_020654dc(src, (void *)(0x07000400u + off), (s32)sz); }
void FUN_02012c24(const void *src, u32 off, u32 sz) { FUN_020654dc(src, (void *)(0x07000000u + off), (s32)sz); }

extern void *FUN_020121ac(void *heap, u32 sz, s32 align);
extern void  FUN_020121dc(void *heap, void *ptr);
extern void *FUN_02012454(void *heap, u32 sz, s32 align);
extern void *FUN_0201256c(void *heap, u32 sz);
extern void  FUN_020125ac(void *heap, void *ptr);
extern void *FUN_02067904(u32 a, u32 b, u32 sz);
extern void  FUN_02067a0c(u32 a, u32 b, void *ptr);

struct NnsAllocator { void *pFuncs; void *pHeap; u32 param1; u32 param2; };
void *FUN_020127ec(struct NnsAllocator *a, u32 sz) { return FUN_020121ac(a->pHeap, sz, (s32)a->param1); }
void  FUN_02012800(struct NnsAllocator *a, void *p) { FUN_020121dc(a->pHeap, p); }
void *FUN_02012810(struct NnsAllocator *a, u32 sz) { return FUN_02012454(a->pHeap, sz, (s32)a->param1); }
void  FUN_02012824(struct NnsAllocator *a, void *p) { (void)a; (void)p; }
void *FUN_02012828(struct NnsAllocator *a, u32 sz) {
    u32 max_sz = *(u32 *)((u8 *)a->pHeap + 0x28);
    if (sz > max_sz) return 0;
    return FUN_0201256c(a->pHeap, sz);
}
void  FUN_02012848(struct NnsAllocator *a, void *p) { FUN_020125ac(a->pHeap, p); }
void *FUN_02012858(struct NnsAllocator *a, u32 sz) { return FUN_02067904(a->param1, (u32)(unsigned long)a->pHeap, sz); }
void  FUN_02012874(struct NnsAllocator *a, void *p) { FUN_02067a0c(a->param1, (u32)(unsigned long)a->pHeap, p); }

/* ---- Ghidra-missed NNS G3D callbacks (JointScaleBasic, VisAnm Init/GetResult) ---- */
extern u32 DAT_020f66fc;
void FUN_0201f9e8(u8 *obj, void *res, const u8 *mdl) {
    u32 i;
    *(u32 *)(obj + 12) = DAT_020f66fc;
    obj[25] = mdl[23];
    *(void **)(obj + 8) = res;
    for (i = 0; i < obj[25]; i++) {
        *(u16 *)(obj + 26 + i * 2) = (u16)(i | 0x100u);
    }
}

void FUN_0201fa34(u32 *res, const u8 *anm, u32 node_id) {
    const u8 *dat = *(const u8 *const *)(anm + 8);
    s32 frame = *(const s32 *)(anm + 0) >> 12;
    u16 num_nodes = *(const u16 *)(dat + 6);
    u32 idx = (u32)(frame * (s32)num_nodes) + node_id;
    u32 word = *(const u32 *)(dat + 12 + (idx >> 5) * 4);
    res[0] = word & (1u << (idx & 31u));
}

void FUN_0201fae8(u32 *res, const u32 *data, const void *sbc, u32 flag) {
    (void)sbc;
    if (flag & 4u) {
        res[0] |= 1u;
    } else {
        res[1] = data[0];
        res[2] = data[1];
        res[3] = data[2];
    }
    res[0] |= 24u;
}

void FUN_0201fd98(s32 *m, const u8 *mat) {
    m[0] = 0x1000;
    m[5] = 0x1000;
    m[1] = 0;
    m[4] = 0;
    m[12] = (-(*(const s32 *)(mat + 36)) * (s32)(*(const u16 *)(mat + 44))) << 4;
    m[13] = ((*(const s32 *)(mat + 40)) * (s32)(*(const u16 *)(mat + 46))) << 4;
}

void FUN_0201ffb0(s32 *m, const u8 *mat) {
    s32 ss = *(const s32 *)(mat + 24);
    s32 st = *(const s32 *)(mat + 28);
    m[0] = ss;
    m[5] = st;
    m[1] = 0;
    m[4] = 0;
    m[12] = ((0x1000 - ss) * (s32)(*(const u16 *)(mat + 44))) << 3;
    m[13] = ((0x1000 - st) * (s32)(*(const u16 *)(mat + 46))) << 3;
}

void FUN_02020000(s32 *m, const u8 *mat) {
    (void)mat;
    m[0] = 0x1000;
    m[1] = 0;
    m[4] = 0;
    m[5] = 0x1000;
    m[12] = 0;
    m[13] = 0;
}

/* Ghidra-missed NNSi_G2dGetCharUTF16 (0x020188d8, 5 ARM instructions):
   reads next UTF-16 code unit and advances *pp by 2 bytes. */
u32 FUN_020188d8(const u16 **pp) {
    const u16 *p = *pp;
    u16 ch = *p++;
    *pp = p;
    return (u32)ch;
}

/* Ghidra-missed UTF-16 glyph sanitizer (0x020c3740): replaces unsupported chars with repl */
extern void *FUN_020c3a1c(void);
extern int   FUN_020c39f4(void *, u32);
int FUN_020c3740(u16 *str, u32 repl) {
    int changed = 0;
    while (*str != 0) {
        if (FUN_020c39f4(FUN_020c3a1c(), (u32)*str) == 0) {
            *str = (u16)repl;
            changed = 1;
        }
        str++;
    }
    return changed;
}

/* Ghidra-missed ARM9 sinit element ctors (0x02078d54, 0x020b4960) */
void *FUN_02078d54(u32 *p) {
    if (p) *p = 0;
    return p;
}

extern u32 DAT_020fc958[];
extern void FUN_0207f3fc(void *);
void *FUN_020b4960(u8 *self) {
    if (!self) return (void *)0;
    *(u32 *)(self + 0) = 0;
    *(u32 *)(self + 20) = DAT_020fc958[0];
    *(u32 *)(self + 24) = DAT_020fc958[1];
    *(u32 *)(self + 28) = DAT_020fc958[2];
    FUN_0207f3fc(self + 32);
    self[36] = 0; self[37] = 0; self[38] = 0; self[39] = 0;
    return self;
}
