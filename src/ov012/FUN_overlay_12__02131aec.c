// FUN_overlay_12__02131aec @ 0x02131aec (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch23.json; original draft retained for referenced provenance.
// FUN_overlay_12__02131aec @ 0x02131aec (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Release valid indexed resource slot in optional global receiver.
 * Field identities remain provisional.
 */
extern unsigned int * DAT_overlay_12__0213f2d8;
extern void FUN_overlay_12__02131c30(unsigned int *);
void FUN_overlay_12__02131aec(int index) {unsigned int *p=DAT_overlay_12__0213f2d8;if(p && index>=0 && index<8)FUN_overlay_12__02131c30(p+2+index);}
