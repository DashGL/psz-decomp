// FUN_overlay_12__021362a0 @ 0x021362a0 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch24.json; original draft retained for referenced provenance.
// FUN_overlay_12__021362a0 @ 0x021362a0 (code 0x20, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Destroy and free optional global receiver then clear singleton slot.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_12__0213f324;
extern void *FUN_overlay_12__02135da4(void *);
extern void FUN_020ba8ac(void *);
void FUN_overlay_12__021362a0(void) {void *p=DAT_overlay_12__0213f324.f[0];if(p){if(p){FUN_overlay_12__02135da4(p);FUN_020ba8ac(p);}DAT_overlay_12__0213f324.f[0]=0;}}
