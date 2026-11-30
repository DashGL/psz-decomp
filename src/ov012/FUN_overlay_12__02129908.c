// FUN_overlay_12__02129908 @ 0x02129908 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch20.json; original draft retained for referenced provenance.
// FUN_overlay_12__02129908 @ 0x02129908 (code 0x22, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Allocate optional singleton and construct with forwarded owner or option.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_12__0213f2bc;
extern void *FUN_020ba918(unsigned int);
extern void *FUN_overlay_12__02129930(void *,unsigned int);
void FUN_overlay_12__02129908(unsigned int value) {if(!*DAT_overlay_12__0213f2bc.f){void *p=FUN_020ba918(112);if(p)p=FUN_overlay_12__02129930(p,value);*DAT_overlay_12__0213f2bc.f=p;}}
