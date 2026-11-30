// FUN_overlay_12__02121e84 @ 0x02121e84 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch19.json; original draft retained for referenced provenance.
// FUN_overlay_12__02121e84 @ 0x02121e84 (code 0x14, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Invoke optional global owner operation with its field +cac.
 * Field identities and high-level API contracts remain provisional.
 */
extern char * DAT_overlay_12__0213ec98;
extern void FUN_overlay_12__02121ebc(void *,int);
void FUN_overlay_12__02121e84(void) { char *object=DAT_overlay_12__0213ec98; if(object) FUN_overlay_12__02121ebc(object,*(int *)(object+0xcac)); }
