// FUN_overlay_31__0219c6c0 @ 0x0219c6c0 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_31__0219c6c0 @ 0x0219c6c0 (code 0x1a, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 31 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize module vector and scalar defaults.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_31__0219cb40[];
extern unsigned char DAT_overlay_31__0219cb3c[];
extern void FUN_02035408(void *,int,int,int),FUN_02042960(void *,unsigned int);
void FUN_overlay_31__0219c6c0(void) { FUN_02035408((void *)((unsigned int)DAT_overlay_31__0219cb40),0,-221,0); FUN_02042960((void *)((unsigned int)DAT_overlay_31__0219cb3c),0xf33); }
