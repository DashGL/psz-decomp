// FUN_overlay_12__0212c6dc @ 0x0212c6dc (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212c6dc @ 0x0212c6dc (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize optional global singleton using allocation and receiver constructor.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_12__0213f2c4;
extern void *FUN_020ba894(unsigned int);
extern void *FUN_overlay_12__0212c758(void *);
void FUN_overlay_12__0212c6dc(void) {if(!*DAT_overlay_12__0213f2c4.f){void *p=FUN_020ba894(40);if(p)p=FUN_overlay_12__0212c758(p);*DAT_overlay_12__0213f2c4.f=p;}}
