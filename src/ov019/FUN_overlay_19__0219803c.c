// FUN_overlay_19__0219803c @ 0x0219803c (0x40, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch06.json; original draft retained for referenced provenance.
// FUN_overlay_19__0219803c @ 0x0219803c (code 0x34, full extent 0x40, thumb)
// check: vers=2.0/sp2p3 target=0x40 candidate=0x40 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete owner destructor lifecycle.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch552.md.
 */
extern void * DAT_0210e24c;
extern int * DAT_02108c84;
extern unsigned char DAT_overlay_19__0219d10c[];
typedef void (*Clear)(void *,int);extern void FUN_overlay_19__021986f4(void *);extern void FUN_02051128(void *);extern void *FUN_02035518(void *);extern void FUN_020ba8ac(void *);
void * FUN_overlay_19__0219803c(void *self) { int *manager;*(unsigned *)self=((unsigned int)DAT_overlay_19__0219d10c);FUN_overlay_19__021986f4(self);FUN_02051128(DAT_0210e24c);manager=DAT_02108c84;if(manager){void *child=(void *)manager[23];if(child)((Clear)(*(unsigned **)child)[21])(child,0);}FUN_02035518(self);return self; }
