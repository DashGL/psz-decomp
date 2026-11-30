// FUN_overlay_22__021a019c @ 0x021a019c (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch20.json; original draft retained for referenced provenance.
// FUN_overlay_22__021a019c @ 0x021a019c (code 0xc, pool extent 0x10, thumb)
// check: vers=2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 22 reconstruction from extracted module bytes, 2026-11-04.
 * Install resident dispatch table and clear two payload words; return self.
 * Field identities and high-level API contracts remain provisional.
 */
extern unsigned char DAT_020f6fb0[];
void *FUN_overlay_22__021a019c(unsigned int *self) { self[0]=((unsigned int)DAT_020f6fb0); self[1]=0; self[2]=0; return self; }
