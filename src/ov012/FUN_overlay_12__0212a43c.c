// FUN_overlay_12__0212a43c @ 0x0212a43c (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212a43c @ 0x0212a43c (code 0x16, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Lazily allocate one byte for optional resident global; return current/new pointer.
 * Field identities and high-level API contracts remain provisional.
 */
extern void * DAT_0211a9a4;
extern void *FUN_020ba894(unsigned int);
void *FUN_overlay_12__0212a43c(void) { void *object=DAT_0211a9a4; if(!object) { object=FUN_020ba894(1); DAT_0211a9a4=object; } return object; }
