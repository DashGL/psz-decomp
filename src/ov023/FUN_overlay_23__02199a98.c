// FUN_overlay_23__02199a98 @ 0x02199a98 (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch11.json; original draft retained for referenced provenance.
// FUN_overlay_23__02199a98 @ 0x02199a98 (code 0x28, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 23 reconstruction from extracted module bytes, 2026-11-04.
 * Release owned resource, collection and base before freeing receiver.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_23__0219d858[];
extern void FUN_020472bc(void *);
extern void FUN_overlay_23__0219a5d0(void *);
extern void *FUN_02035518(void *);
extern void FUN_020ba8ac(void *);
void *FUN_overlay_23__02199a98(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_23__0219d858);FUN_020472bc((void *)p[56]);FUN_overlay_23__0219a5d0(p);FUN_02035518(p);FUN_020ba8ac(p);return p;}
