// FUN_overlay_25__021985f4 @ 0x021985f4 (0x8c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch5.json; original draft retained for referenced provenance.
// FUN_overlay_25__021985f4 @ 0x021985f4 (code 0x88, pool extent 0x8c, thumb)
// check: vers=2.0/sp2p3 target=0x8c candidate=0x8c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 25 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize controller state and allocate its concrete child states.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_25__0219ac58[];
extern void *FUN_02037760(void *);extern void *FUN_020ba894(unsigned int);extern void *FUN_overlay_25__02198680(void *);extern void *FUN_overlay_25__021986a4(void *);extern void *FUN_overlay_25__021986b8(void *);extern void *FUN_overlay_25__021986cc(void *);extern void *FUN_overlay_25__021986e0(void *);extern void *FUN_overlay_25__021986f4(void *);
void *FUN_overlay_25__021985f4(int *self){void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_25__0219ac58);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=1;self[19]=-1;self[20]=0;p=FUN_020ba894(16);if(p)p=FUN_overlay_25__02198680(p);self[12]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_25__021986a4(p);self[13]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_25__021986b8(p);self[14]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_25__021986cc(p);self[15]=(int)p;p=FUN_020ba894(20);if(p)p=FUN_overlay_25__021986e0(p);self[16]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_25__021986f4(p);self[17]=(int)p;return self;}
