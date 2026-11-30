// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x14, exact bytes and relocation targets.
// FUN_overlay_30__0219ac58 @ 0x0219ac58, verified extent 0x14.
// check: 2.0/sp2p3 exact_bytes=0 bad_relocs=0
// ROM literal-pool bases retained as symbols; field offsets preserve runtime addresses.
extern unsigned char DAT_02042961[];
extern unsigned char DAT_overlay_30__0219b054[];
// FUN_overlay_30__0219ac58 @ 0x0219ac58 (code 0xa, full extent 0x14, thumb)
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete shifted-constant initializer veneer.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch527.md.
 */
typedef void (*Call)(unsigned *,unsigned);
void FUN_overlay_30__0219ac58(void) { ((Call)((unsigned int)DAT_02042961 + 0u))((unsigned *)((unsigned int)DAT_overlay_30__0219b054 + 0u),0x00025800); }
