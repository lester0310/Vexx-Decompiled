extern "C" {
struct Pair { int a,b; };
extern Pair lbl_80258304,lbl_8025830C,lbl_80258314,lbl_8025831C,lbl_80258324;
extern char lbl_802583C0[],lbl_802583D0[];
extern void *lbl_8029CA48,*lbl_8029CA30[];
double x_GetTime__Fv();
int fn_8001D514(int);
int fn_8000982C(char*,int);
void fn_8000ABE4(char*,int,int);
void MC_PRINT__FUcPce(const char*,...);
int fn_8001F388(int,void*);
int x_sprintf__FPcPCce(char*,const char*,...);
void x_memcpy_pointer(void*,const void*,int);
void __builtin_vec_delete(void*);
void *__nwa__FUiPCci(unsigned);
int fn_8000ACD4(char *s) { return *(int*)(s+12)!=0; }
void fn_8000ACEC(char*s,int n) {
 *(double*)(s+40)=x_GetTime__Fv();
 switch(n) {
 case 1: *(Pair*)(s+4)=lbl_80258304; break;
 case 2: *(Pair*)(s+4)=lbl_8025830C; break;
 case 3: *(Pair*)(s+4)=lbl_80258314; break;
 case 4: *(Pair*)(s+4)=lbl_8025831C; break;
 case 5: *(Pair*)(s+4)=lbl_80258324; break;
 default: *(Pair*)(s+4)=Pair(); break;
 }
}
void fn_8000ADB0(int unused, char *s)
{
  int tmp = *((int *) (s + 76));
  tmp = tmp == 8192;
  *((int *) (s + 56)) = tmp;
  tmp = 0;
  *((int *) (s + 60)) = tmp;
  *((int *) (s + 64)) = tmp;
  int *zero = &tmp;
  *((int *) (s + 88)) = tmp;
  *((int *) (s + 80)) = *zero;
  *((int *) (s + 84)) = tmp;
  *((int *) (s + 52)) = 1;
}
void fn_8000B054(char*);
void fn_8000ADE8(char*s,char*f) {
 if(f==*(char**)(s+520) && f) {
  do { *(int*)(s+312)=fn_8001D514(*(int*)(s+524)); } while(*(int*)(s+312)==-1);
  *(int*)(*(char**)(s+520)+64)=0; *(int*)(s+520)=0; *(int*)(s+524)=-1;
  fn_8000B054(s); if(fn_8000ACD4(s)) fn_8000ABE4(s,0,5);
 }
 MC_PRINT__FUcPce(lbl_802583C0,f+4);
 *(int*)(f+52)=0; *(int*)(f+60)=0; *(int*)(f+64)=0; *(int*)(f+72)=0; *(int*)(f+76)=0; *(int*)(f+80)=0; *(int*)(f+84)=0; *(int*)(f+88)=0;
}
int fn_8000B004(char*,int);
int fn_8000B02C(char*,int);
int fn_8000AEB4(char*s) {
 char*f=*(char**)(s+520); if(!f)return 1;
 int r=fn_8001F388(fn_8000B004(s,*(int*)f),*(char**)(s+520)+96);
 switch(r){case 0:break;case -1:case -3:case -128:r=fn_8000982C(s,r);break;default:r=24;break;}return r;
}
int fn_8000AF48(char*s) {
 char*f=*(char**)(s+520);if(!f)return 1;Pair p;
 int r=fn_8001F388(fn_8000B004(s,*(int*)f),&p);
 switch(r){case 0: {char*f=*(char**)(s+520); if(*(int*)(f+96)!=p.a || *(int*)(f+100)!=p.b)r=26;break;}
 case -1:case -3:case -128:r=fn_8000982C(s,r);break;default:r=24;break;}return r;
}
int fn_8000B004(char*s,int n) { int result=-1; switch(n) {case 0:result=0;break;case 1:result=1;break;} return result; }
int fn_8000B02C(char*s,int n) { int result=-1; switch(n) {case 0:result=0;break;case 1:result=1;break;} return result; }
struct DvdSlot { int a,b,c; char d; char pad[31]; }; struct DvdBlock { DvdSlot slots[4]; };
void fn_8000B054(char*s) { for(int i=0;i<*(int*)(s+396);++i) for(int j=0;j<4;++j) {DvdBlock *p = *(DvdBlock**)(s+404);p[i].slots[j].a=0;p[i].slots[j].b=-1;p[i].slots[j].c=-1;p[i].slots[j].d=0;}}
void fn_8000B0C0(char*s,int i,int n,char*out){x_sprintf__FPcPCce(out,lbl_802583D0,*(char**)(s+400)+i*40+4,n);}
void *fn_8000B104(char*s,unsigned n){if(n<=5)return lbl_8029CA30[n];else return lbl_8029CA48;}
int fn_8000B12C(char*s,const void*src,int n,int*out){int avail=8192-*(int*)(s+200);if(n>avail)n=avail;*out=n;x_memcpy_pointer(*(char**)(s+68)+*(int*)(s+200),src,n);*(int*)(s+200)+=n;return avail==n;}
int fn_8000B19C(char*s,int r){switch(r){case 0:*(int*)(s+268)=1;return 0;case -1:case -3:case -4:case -5:case -6:case -7:case -8:case -9:case -10:case -12:case -13:case -128:return fn_8000982C(s,r);default:return 24;}}
int fn_8000B218(char*s,int r){switch(r){case 0:return r;case -1:case -3:case -4:case -5:case -6:case -10:case -11:case -13:case -14:case -128:return fn_8000982C(s,r);default:return 24;}}
void fn_8000B298(char*s,const int*info,const void*data){char*p=s+316;if(*(void**)p){__builtin_vec_delete(*(void**)p);*(int*)p=0;*(int*)(p+4)=0;}*(int*)(s+320)=info[2];*(int*)(s+324)=info[1];*(int*)(s+328)=info[0];void*b=__nwa__FUiPCci(*(int*)(s+320));*(void**)(s+316)=b;x_memcpy_pointer(b,data,*(int*)(s+320));}
}
