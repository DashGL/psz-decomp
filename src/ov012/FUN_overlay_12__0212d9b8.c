// FUN_overlay_12__0212d9b8 @ 0x0212d9b8 (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch22.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212d9b8 @ 0x0212d9b8 (code 0x28, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay12 ROM reconstruction, 2026-11-05.
 * Singleton construction or controller cleanup in observed order.
 * ABI and behavior: notes/sessions/coverage-overlays-2026-11-05-batch353.md.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_12__0213e244[];
extern void FUN_020b9e9c(void *);extern void FUN_overlay_12__0212c978(int,int,int,int);extern void *FUN_overlay_12__02131dd4(void *);extern void FUN_020ba940(void *);
void * FUN_overlay_12__0212d9b8(int *self) { self[0]=((unsigned int)DAT_overlay_12__0213e244);FUN_020b9e9c(self);FUN_overlay_12__0212c978(40,53,177,89);FUN_overlay_12__02131dd4(self);FUN_020ba940(self);return self; }
