// FUN_overlay_12__02129390 @ 0x02129390 (0x48, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch59.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: vers=2.0/sp2p3 target=0x48 candidate=0x48 words=0 exact_bytes=0 bad_relocs=0
// USA overlay012 menu teardown; concrete8-byte child vtable213df58 slot4=284cc.
extern unsigned char DAT_overlay_12__0213e060[];
extern unsigned char DAT_overlay_12__0213f2b8[];
typedef struct Object Object;typedef struct Table{void *unused;Object *(*destroy)(Object *);} Table;struct Object{Table *table;};
extern void FUN_overlay_12__02134868(int),FUN_overlay_12__02128a28(void *),FUN_overlay_12__021296f0(void *);
extern void FUN_overlay_12__02132478(void),FUN_overlay_12__02133aa4(void),FUN_overlay_12__02131b98(void),FUN_overlay_12__0212c84c(void),FUN_020ba8ac(void *);
void *FUN_overlay_12__02129390(char *self){
 Object *child;*(unsigned *)self=((unsigned int)DAT_overlay_12__0213e060);
 FUN_overlay_12__02134868(1);FUN_overlay_12__021296f0(self);
 FUN_overlay_12__02131b98();FUN_overlay_12__0212c84c();
 child=*(Object **)(self+28);
 if(child){if(child)child->table->destroy(child);*(Object **)(self+28)=0;}
 *(unsigned *)((unsigned int)DAT_overlay_12__0213f2b8)=0;FUN_020ba8ac(self);
 return self;
}
