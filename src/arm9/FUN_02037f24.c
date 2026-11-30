// FUN_02037f24 @ 0x02037f24 (0x68, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch15-manifest.json; original draft retained for referenced provenance.
// FUN_02037f24 @ 0x02037f24 (inventory code 0x58, thumb)
// check: 2.0/sp2p3 target=0x68 candidate=0x68 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 39.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b39/02037f24.txt.
 */
extern unsigned char DAT_020f701c[];
extern void FUN_02050c40(void);
extern void FUN_02037a00(void);
extern void FUN_02033948(void);
extern void FUN_02037e2c(void *);extern void FUN_02037aa0(void *);extern void FUN_0200c530(void *,unsigned int,unsigned int,void *);extern void FUN_020ba8ac(void *);
void *FUN_02037f24(char *s){*(unsigned int *)s=((unsigned int)DAT_020f701c);FUN_02037e2c(s);FUN_02037aa0(s);if(*(void **)(s+12)){FUN_0200c530(*(void **)(s+12),16,8,(void *)((unsigned int)FUN_02050c40));*(void **)(s+12)=0;}if(*(void **)(s+8)){FUN_0200c530(*(void **)(s+8),20,8,(void *)((unsigned int)FUN_02037a00));*(void **)(s+8)=0;}if(*(void **)(s+4)){FUN_0200c530(*(void **)(s+4),28,8,(void *)((unsigned int)FUN_02033948));*(void **)(s+4)=0;}FUN_020ba8ac(s);return s;}
