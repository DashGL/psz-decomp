// flags: -O4,s
#pragma opt_propagation off
extern unsigned char DAT_020fcae8[];
extern unsigned char DAT_0211c864[];
extern void FUN_020c28a4(void);
extern void FUN_02003d54(void *,const void *,unsigned int),FUN_02003dd4(void *,const void *,unsigned int);
extern unsigned int FUN_020ba174(void *,void *,unsigned int,int),FUN_020ba50c(void);
void FUN_020c2774(unsigned int *self,unsigned int *resource,const void *path,unsigned int arg) {
    const void *ext = (void *)DAT_020fcae8;
    FUN_02003d54((void *)DAT_0211c864, path, 127);
    FUN_02003dd4((void *)DAT_0211c864, ext, 127);
    resource[2] = FUN_020ba174((void *)DAT_0211c864, (void *)FUN_020c28a4, arg, -32);
    resource[13] = FUN_020ba50c();
}
