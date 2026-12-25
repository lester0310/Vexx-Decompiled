extern "C" {
struct StringHeader { unsigned length,capacity; char chars[1]; };
extern void *(*lbl_8029CB70)(unsigned);
extern void (*_deallocator_function)(void*);
extern char *m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void*);
void clear__Q25x_std6stringFv(void*);
void reserve__Q25x_std6stringFUi(void*,unsigned);
void *__nwa__FUiPCci(unsigned);
void __builtin_vec_delete(void*);
void *x_memcpy_pointer(void*,const void*,int);
void *x_memcpy__FPvPCvi(void*,const void*,int);
int x_strlen__FPCc(const char*);
const int *fn_802214BC(const int*,const int*);
const int *fn_802214D4(const int*,const int*);
inline static int Length(void*obj){return *(int*)(*(char**)obj-8);}
inline static void SetLength(void*obj,int len){*(int*)(*(char**)obj-8)=len;}
inline static void Grow(void*obj,unsigned n){
 char*data=*(char**)obj;unsigned cap=*(unsigned*)(data-4);
 if(!cap || cap<n){unsigned capacity=n+10;Delete__Q25x_std6stringFv(obj);
  StringHeader *base; unsigned request=n+19;
  if(!lbl_8029CB70)base=(StringHeader*)__nwa__FUiPCci(request);else base=(StringHeader*)lbl_8029CB70(request);
  base->capacity=capacity;base->chars[0]=(base->length=0);*(char**)obj=base->chars;
 }
}
inline static void ClearAllocation(void*obj){char*data=*(char**)obj;if(data!=m_EmptyData__Q25x_std6string){void*base=data-8;if(!_deallocator_function){if(base)__builtin_vec_delete(base);}else _deallocator_function(base);*(char**)obj=m_EmptyData__Q25x_std6string;}}
char *Replace__Q25x_std6stringFUiUiPCcUi(void*obj,int pos,int remove,const char*src,int count){
 struct Frame {int remove;int pad0;int n;int pad1;int zero;int remaining;int tail;} fr;
 int len=Length(obj);fr.remove=remove;fr.remaining=len-pos;fr.zero=0;
 int removed=*fn_802214D4(&fr.zero,fn_802214BC(&fr.remove,&fr.remaining));
 int delta=count-removed;int newlen=len+delta;char*dest=0;
 if(delta>0){
  int oldlen=Length(obj);int tail=oldlen-pos;
  if(tail>=0){oldlen+=delta;reserve__Q25x_std6stringFUi(obj,oldlen);x_memcpy__FPvPCvi(*(char**)obj+(pos+delta),*(char**)obj+pos,tail);(*(char**)obj)[oldlen]=0;SetLength(obj,oldlen);}
  dest=*(char**)obj+pos;if(count && src)x_memcpy__FPvPCvi(dest,src,count);
  (*(char**)obj)[newlen]=0;SetLength(obj,newlen);
 }else if(delta<0){
  int oldlen=Length(obj);fr.tail=oldlen-pos;
  int amount=-delta;if(amount){fr.n=amount;int cut=*fn_802214BC(&fr.tail,&fr.n);if(cut>0){oldlen-=cut;x_memcpy__FPvPCvi(*(char**)obj+pos,*(char**)obj+(pos+cut),fr.tail-cut);(*(char**)obj)[oldlen]=0;SetLength(obj,oldlen);}}
  dest=*(char**)obj+pos;if(count && src)x_memcpy__FPvPCvi(dest,src,count);
 }else if(removed){dest=*(char**)obj+pos;if(src)x_memcpy__FPvPCvi(dest,src,removed);}
 return dest;
}
void *__as__Q25x_std6stringFRCQ25x_std6string(void*obj,const void*other){
 if(obj!=other){unsigned len=*(unsigned*)(*(char*const*)other-8);if(!len)clear__Q25x_std6stringFv(obj);else {Grow(obj,len);SetLength(obj,0);x_memcpy_pointer(*(char**)obj,*(char*const*)other,len+1);SetLength(obj,len);}}
 return obj;
}
void *__as__Q25x_std6stringFPCc(void*obj,const char*src){if(!src)ClearAllocation(obj);else{unsigned len=x_strlen__FPCc(src);if(!len)clear__Q25x_std6stringFv(obj);else{Grow(obj,len);SetLength(obj,0);x_memcpy_pointer(*(char**)obj,src,len+1);SetLength(obj,len);}}return obj;}
}
