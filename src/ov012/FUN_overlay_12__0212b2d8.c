// FUN_overlay_12__0212b2d8 @ 0x0212b2d8 (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212b2d8 @ 0x0212b2d8 (code 0x28, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Validate signed record identifiers against singleton and mark pending change.
 * Field identities remain provisional.
 */
extern int * DAT_overlay_12__0213f2c0;
extern int FUN_overlay_12__0212b4c0(void *,int,int);
void FUN_overlay_12__0212b2d8(const short *record) {int *p=DAT_overlay_12__0213f2c0;if(p&&FUN_overlay_12__0212b4c0(p,record[3],record[2]))p[113]=1;}
