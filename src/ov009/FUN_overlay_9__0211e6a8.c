// FUN_overlay_9__0211e6a8 @ 0x0211e6a8 (0xc, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch10.json; original draft retained for referenced provenance.
// FUN_overlay_9__0211e6a8 @ 0x0211e6a8 (code 0x8, pool extent 0xc, thumb)
// check: vers=2.0/sp2p3 target=0xc candidate=0xc words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 9 reconstruction from extracted module bytes, 2026-11-04.
 * Store two incoming global words.
 * Field identities remain provisional.
 */
extern unsigned int DAT_overlay_9__02121134[];
void FUN_overlay_9__0211e6a8(unsigned int a,unsigned int b) {unsigned int *p=DAT_overlay_9__02121134;p[7]=a;p[8]=b;}
