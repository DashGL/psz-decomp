// FUN_overlay_4__0212bdec @ 0x0212bdec (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch09.json; original draft retained for referenced provenance.
// FUN_overlay_4__0212bdec @ 0x0212bdec (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 4 reconstruction from extracted module bytes, 2026-11-04.
 * Allocate and construct singleton only when absent.
 * Field identities remain provisional.
 */
extern struct { void * f[256]; } DAT_overlay_4__02197f44;
extern void *FUN_020ba894(unsigned int);
extern void *FUN_overlay_4__0212bd1c(void *);
void FUN_overlay_4__0212bdec(void) {if(!DAT_overlay_4__02197f44.f[1]){void *p=FUN_020ba894(52);if(p)p=FUN_overlay_4__0212bd1c(p);DAT_overlay_4__02197f44.f[1]=p;}}
