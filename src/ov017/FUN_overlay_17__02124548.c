// FUN_overlay_17__02124548 @ 0x02124548 (0x18, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch13.json; original draft retained for referenced provenance.
// FUN_overlay_17__02124548 @ 0x02124548 (code 0x14, pool extent 0x18, thumb)
// check: vers=2.0/sp2p3 target=0x18 candidate=0x18 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 17 reconstruction from extracted module bytes, 2026-11-04.
 * Push global mode predicate into receiver stack.
 * Field identities remain provisional.
 */
extern unsigned char DAT_0211a51c[];
extern int FUN_02084bf8(const void *);
extern void FUN_overlay_17__02123df4(void *,unsigned int);
void FUN_overlay_17__02124548(void *p) {unsigned int v=FUN_02084bf8((void *)((unsigned int)DAT_0211a51c));FUN_overlay_17__02123df4(p,v);}
