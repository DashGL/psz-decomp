// FUN_overlay_12__0212b240 @ 0x0212b240 (0x30, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212b240 @ 0x0212b240 (code 0x2a, pool extent 0x30, thumb)
// check: vers=2.0/sp2p3 target=0x30 candidate=0x30 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Clear selected record state and mark matching singleton pending.
 * Field identities remain provisional.
 */
extern int * DAT_overlay_12__0213f2c0;
extern void FUN_overlay_12__021298c0(int);
void FUN_overlay_12__0212b240(const short *record) {int *p;FUN_overlay_12__021298c0(record[2]);p=DAT_overlay_12__0213f2c0;if(p&&p[111]==record[2])p[117]=1;}
