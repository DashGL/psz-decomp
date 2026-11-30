// FUN_overlay_4__02128958 @ 0x02128958 (0x60, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch42.json; original draft retained for referenced provenance.
// FUN_overlay_4__02128958 @ 0x02128958 (code 0x52, pool extent 0x60, thumb)
// check: vers=2.0/sp2p3 target=0x60 candidate=0x60 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 4 reconstruction from extracted module bytes, 2026-11-04.
 * Enable the shared manager flag, lazily configure the global resource holder, and reset its state.
 * Field identities remain provisional.
 */
extern struct { unsigned char f[256]; } DAT_overlay_4__02197f0c;
extern unsigned char DAT_02108d04[];
extern unsigned char DAT_overlay_4__0212ea94[];
extern void *FUN_020ba894(unsigned int),*FUN_020c2b50(void *);extern void FUN_020c2c4c(void *),FUN_020c2bfc(void *,const void *,int,int,int);void FUN_overlay_4__02128958(void){unsigned char *manager=*(unsigned char * *)DAT_02108d04;void *p;if(manager)*(unsigned int *)(manager+592)|=1;if(!*(void **)DAT_overlay_4__02197f0c.f){p=FUN_020ba894(4);if(p)p=FUN_020c2b50(p);*(void **)DAT_overlay_4__02197f0c.f=p;}FUN_020c2c4c(*(void **)DAT_overlay_4__02197f0c.f);FUN_020c2bfc(*(void **)DAT_overlay_4__02197f0c.f,(void *)DAT_overlay_4__0212ea94,7,3,5);*(int *)(DAT_overlay_4__02197f0c.f+4)=0;}
