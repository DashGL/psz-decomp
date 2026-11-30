// FUN_overlay_10__02121ae0 @ 0x02121ae0 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch15.json; original draft retained for referenced provenance.
// FUN_overlay_10__02121ae0 @ 0x02121ae0 (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 10 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize optional global singleton by allocation and receiver constructor.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_10__02122e00;
extern void *FUN_020ba894(unsigned int);
extern void *FUN_overlay_10__02121db8(void *);
void FUN_overlay_10__02121ae0(void) {if(!*DAT_overlay_10__02122e00.f){void *p=FUN_020ba894(136);if(p)p=FUN_overlay_10__02121db8(p);*DAT_overlay_10__02122e00.f=p;}}
