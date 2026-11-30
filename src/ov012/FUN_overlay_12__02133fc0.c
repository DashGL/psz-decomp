// FUN_overlay_12__02133fc0 @ 0x02133fc0 (0x40, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch45.json; original draft retained for referenced provenance.
// FUN_overlay_12__02133fc0 @ 0x02133fc0 (code 0x3a, pool extent 0x40, thumb)
// check: vers=2.0/sp2p3 target=0x40 candidate=0x40 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Draw initialized descriptor when shared display is active.
 * Field identities remain provisional.
 */
extern int * DAT_overlay_12__0213f2f4;
typedef struct {short a,b,c,d;int x,y;} D;
extern int FUN_overlay_12__02134000(void);
extern void FUN_02071d0c(void *);
extern void FUN_02090b44(void *);
extern void FUN_020c32b4(void *,int);
void FUN_overlay_12__02133fc0(void) {D d;if(FUN_overlay_12__02134000()){FUN_02071d0c(&d);FUN_02090b44(&d);d.x=208896;d.y=1490944;d.a=3;FUN_020c32b4(&d,(DAT_overlay_12__0213f2f4)[17]);}}
