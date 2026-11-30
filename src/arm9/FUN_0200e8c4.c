// flags: -O4,p -noThumb
// USA record and vector operations; alias-sensitive load/store order retained.
extern unsigned char DAT_0200f024[];
extern unsigned char DAT_0200f030[];
extern unsigned char DAT_0200f03c[];
extern unsigned int FUN_0205a160(unsigned int,unsigned int,unsigned int);
extern unsigned int FUN_0205a150(unsigned int,unsigned int,unsigned int);
extern unsigned int FUN_0200f18c(unsigned int,unsigned int,unsigned int,unsigned int,unsigned int);
unsigned int FUN_0200e8c4(unsigned int self,unsigned int archive,unsigned int extra){unsigned int resource,result;if(!FUN_0205a160(self+52,0,0))return 0;if(FUN_0205a150(self+52,self,48)!=48)return 0;if(archive){resource=FUN_0200f18c(archive,*(unsigned int *)(self+28),((unsigned int)DAT_0200f024),self,0);*(unsigned int *)(self+140)=resource;if(!resource)return 0;if(!FUN_0205a160(self+52,*(unsigned int *)(self+24),0))return 0;result=FUN_0205a150(self+52,*(unsigned int *)(self+140),*(unsigned int *)(self+28));if(result!=*(unsigned int *)(self+28))return 0;resource=FUN_0200f18c(archive,*(unsigned int *)(self+36),((unsigned int)DAT_0200f030),self,0);*(unsigned int *)(self+132)=resource;if(!resource)return 0;if(!FUN_0205a160(self+52,*(unsigned int *)(self+32),0))return 0;result=FUN_0205a150(self+52,*(unsigned int *)(self+132),*(unsigned int *)(self+36));if(result!=*(unsigned int *)(self+36))return 0;if(extra&&*(unsigned int *)(self+20)){resource=FUN_0200f18c(archive,*(unsigned int *)(self+20),((unsigned int)DAT_0200f03c),self,0);*(unsigned int *)(self+136)=resource;if(!resource)return 0;if(!FUN_0205a160(self+52,*(unsigned int *)(self+16),0))return 0;result=FUN_0205a150(self+52,*(unsigned int *)(self+136),*(unsigned int *)(self+20));if(result!=*(unsigned int *)(self+20))return 0;}}return 1;}
