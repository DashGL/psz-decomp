// FUN_overlay_12__0213658c @ 0x0213658c (0x18, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch24.json; original draft retained for referenced provenance.
// FUN_overlay_12__0213658c @ 0x0213658c (code 0x10, pool extent 0x18, thumb)
// check: vers=2.0/sp2p3 target=0x18 candidate=0x18 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Clear optional global object extended field.
 * Field identities remain provisional.
 */
extern char * DAT_overlay_12__0213ec98;
void FUN_overlay_12__0213658c(void) {char *p=DAT_overlay_12__0213ec98;if(p)*(unsigned int *)(p+0xcbc)=0;}
