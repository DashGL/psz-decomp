// FUN_overlay_12__0212c978 @ 0x0212c978 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch21.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212c978 @ 0x0212c978 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Forward four rectangle fields to optional singleton display receiver.
 * Field identities remain provisional.
 */
extern char * DAT_overlay_12__0213f2c8;
extern void FUN_020c3900(void *,unsigned int,unsigned int,unsigned int,unsigned int);
void FUN_overlay_12__0212c978(unsigned int a,unsigned int b,unsigned int c,unsigned int d) {char *p=DAT_overlay_12__0213f2c8;if(p)FUN_020c3900(p+4,a,b,c,d);}
