// FUN_overlay_20__021995f4 @ 0x021995f4 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch19.json; original draft retained for referenced provenance.
// FUN_overlay_20__021995f4 @ 0x021995f4 (code 0x10, pool extent 0x14, thumb)
// check: vers=2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 20 reconstruction from extracted module bytes, 2026-11-04.
 * Call module base initializer, install derived dispatch table and return self.
 * Field identities and high-level API contracts remain provisional.
 */
extern unsigned char DAT_overlay_20__0219fad0[];
extern void FUN_overlay_20__021995a8(void *);
void *FUN_overlay_20__021995f4(unsigned int *self) { FUN_overlay_20__021995a8(self); self[0]=((unsigned int)DAT_overlay_20__0219fad0); return self; }
