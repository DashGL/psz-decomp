// FUN_overlay_21__0219b6c4 @ 0x0219b6c4 (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch20.json; original draft retained for referenced provenance.
// FUN_overlay_21__0219b6c4 @ 0x0219b6c4 (code 0xa, pool extent 0x10, thumb)
// check: vers=2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 21 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize dispatch and two receiver fields.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_21__021a1364[];
void *FUN_overlay_21__0219b6c4(unsigned int *p,unsigned int a,unsigned int b) {p[0]=((unsigned int)DAT_overlay_21__021a1364);p[1]=a;p[2]=b;return p;}
