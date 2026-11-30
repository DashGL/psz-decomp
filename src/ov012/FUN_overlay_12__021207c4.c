// FUN_overlay_12__021207c4 @ 0x021207c4 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch19.json; original draft retained for referenced provenance.
// FUN_overlay_12__021207c4 @ 0x021207c4 (code 0x18, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Reset receiver display resources then destroy two embedded pointer holders in reverse order.
 * Field identities remain provisional.
 */
extern void FUN_020c2b68(void);
extern void FUN_overlay_12__021208c0(void *);
extern void FUN_0200c4d4(void *,unsigned int,unsigned int,void *);
void *FUN_overlay_12__021207c4(void *p) {FUN_overlay_12__021208c0(p);FUN_0200c4d4(p,2,4,(void *)((unsigned int)FUN_020c2b68));return p;}
