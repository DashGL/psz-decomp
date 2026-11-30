// FUN_overlay_11__02122600 @ 0x02122600 (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch08.json; original draft retained for referenced provenance.
// FUN_overlay_11__02122600 @ 0x02122600 (code 0x26, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 11 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize class table and embedded holder, clear handles and configure display.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_11__02124720[];
extern void *FUN_020c2b50(void *);
extern void FUN_overlay_11__02122698(void *);
void *FUN_overlay_11__02122600(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_11__02124720);FUN_020c2b50(p+1);p[2]=0;p[3]=-1;p[4]=-1;p[5]=-1;p[6]=0;FUN_overlay_11__02122698(p);return p;}
