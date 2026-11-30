// FUN_overlay_12__0212a474 @ 0x0212a474 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212a474 @ 0x0212a474 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Allocate optional owner-linked singleton and construct it.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_12__0213f2c0;
extern void *FUN_020ba918(unsigned int);
extern void *FUN_overlay_12__0212a4ec(void *,void *);
void FUN_overlay_12__0212a474(void *owner) {if(!*DAT_overlay_12__0213f2c0.f){void *p=FUN_020ba918(552);if(p)p=FUN_overlay_12__0212a4ec(p,owner);*DAT_overlay_12__0213f2c0.f=p;}}
