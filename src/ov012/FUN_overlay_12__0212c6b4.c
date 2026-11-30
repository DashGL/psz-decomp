// FUN_overlay_12__0212c6b4 @ 0x0212c6b4 (0x18, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212c6b4 @ 0x0212c6b4 (code 0x14, pool extent 0x18, thumb)
// check: vers=2.0/sp2p3 target=0x18 candidate=0x18 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Forward input to embedded +14 operation on optional global owner.
 * Field identities and high-level API contracts remain provisional.
 */
extern char * DAT_overlay_12__0213f2c4;
extern void FUN_overlay_12__0212c6cc(void *,unsigned int);
void FUN_overlay_12__0212c6b4(unsigned int value) { char *object=DAT_overlay_12__0213f2c4; if(object) FUN_overlay_12__0212c6cc(object+20,value); }
