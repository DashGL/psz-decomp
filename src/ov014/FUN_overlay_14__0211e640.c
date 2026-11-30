// FUN_overlay_14__0211e640 @ 0x0211e640 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch11.json; original draft retained for referenced provenance.
// FUN_overlay_14__0211e640 @ 0x0211e640 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 14 reconstruction from extracted module bytes, 2026-11-04.
 * Allocate absent singleton and construct using supplied descriptor.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_14__02122160;
extern void *FUN_020ba894(unsigned int);
extern void *FUN_overlay_14__0211e6b8(void *,const void *);
void FUN_overlay_14__0211e640(const void *descriptor) {if(!DAT_overlay_14__02122160.f[2]){void *p=FUN_020ba894(260);if(p)p=FUN_overlay_14__0211e6b8(p,descriptor);DAT_overlay_14__02122160.f[2]=p;}}
