// FUN_overlay_15__021318ac @ 0x021318ac (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch18.json; original draft retained for referenced provenance.
// FUN_overlay_15__021318ac @ 0x021318ac (code 0xc, pool extent 0x10, thumb)
// check: vers=2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Return embedded block +400 of module object.
 * Field identities and high-level API contracts remain provisional.
 */
extern char * DAT_overlay_15__0213e8c4;
void *FUN_overlay_15__021318ac(void) { return DAT_overlay_15__0213e8c4+0x400; }
