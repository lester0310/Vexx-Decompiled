extern "C" {
struct Color { unsigned char r,g,b,a; };
struct Param { int value[10]; int index; inline const int& Get() const {return value[index];}inline void Set(int n){value[index]=n;} };
extern int _s_bEND_FogLocked;
extern unsigned int s_DrawMode;
extern Param lbl_802E7D84,lbl_802E7DDC,lbl_802E7DB0,lbl_802E7E08,lbl_802E7E34;
extern const int lbl_80258D0C[];
extern float lbl_80258C40,lbl_80258C44,lbl_80258C90,lbl_80258C94,lbl_80258C98;
extern float lbl_80258C9C,lbl_80258CA0,lbl_80258CA4;
void fn_80012200(int,int,int,int);
void fn_80012624(int,int,int,int,int,int);
void DRAW_SpriteUV__Ffffffffff5color(Color,float,float,float,float,float,float,float,float,float);
void *ENG_GetActiveView__Fv();
void GetZLimits__C4viewRfT1(void*,float*,float*);
void GXSetFog(int,Color,float,float,float,float);
void GXSetTevKColor(int,Color);
void fn_80013D28(int,int) {}
void fn_80013D2C(int) {_s_bEND_FogLocked=0;}
void ENG_SetFogLocked__Fi(int locked){_s_bEND_FogLocked=locked;}
void fn_80013D48(int a,int b,int c){fn_80012200(168,a,b,c);}
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int a,int b,int c,int d,int e){fn_80012624(144,a,b,c,d,e);}
void DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(int a,int b,int c,int d,int e){unsigned old=s_DrawMode;s_DrawMode=(old&~4U)|3;fn_80012624(144,a,b,c,d,e);s_DrawMode=old;}
void fn_80013E24(const Color&color,float a,float b,float c,float d,float e){DRAW_SpriteUV__Ffffffffff5color(color,a,b,c,d,e,0.0f,0.0f,1.0f,1.0f);}
extern const char debugPadding[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";
void fn_80013E6C(){fn_80013D28(1,65535);}
void fn_80013E98(){Color color;
 if(lbl_802E7D84.Get()) {
  unsigned packed=lbl_802E7DDC.Get();
  color.r=packed>>24;color.g=(packed&0x00ff0000)>>16;color.b=(packed&0x0000ff00)>>8;color.a=255;
  float nearZ,farZ;GetZLimits__C4viewRfT1(ENG_GetActiveView__Fv(),&nearZ,&farZ);
  GXSetFog(lbl_80258D0C[lbl_802E7DB0.Get()],color,
   ((float*)lbl_802E7E08.value)[lbl_802E7E08.index],((float*)lbl_802E7E34.value)[lbl_802E7E34.index],nearZ,farZ);
 }else{color.r=0;color.g=0;color.b=0;color.a=0;GXSetFog(0,color,0.0f,1.0f,0.1f,1.0f);}
}
struct Color4 { unsigned char c[4]; };
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int lbl_8029CB30 __attribute__((aligned(8))) = 0;  // fog state locked; used in snapshot_effect
unsigned char lbl_8029CB34 = 255;
unsigned char lbl_8029CB35 = 255;
unsigned char lbl_8029CB36 = 255;
unsigned char lbl_8029CB37 = 255;
unsigned char lbl_8029CB38 = 255;
unsigned char lbl_8029CB39 = 255;
unsigned char lbl_8029CB3A = 255;
unsigned char lbl_8029CB3B = 255;
unsigned char lbl_8029CB3C = 255;
unsigned char lbl_8029CB3D = 255;
unsigned char lbl_8029CB3E = 255;
unsigned char lbl_8029CB3F = 255;
unsigned char lbl_8029CB40 = 255;
unsigned char lbl_8029CB41 = 255;
unsigned char lbl_8029CB42 = 255;
unsigned char lbl_8029CB43 = 255;
unsigned char lbl_8029CB44 = 255;
unsigned char lbl_8029CB45 = 255;
unsigned char lbl_8029CB46 = 255;
unsigned char lbl_8029CB47 = 255;
unsigned char lbl_8029CB48 = 255;
unsigned char lbl_8029CB49 = 255;
unsigned char lbl_8029CB4A = 255;
unsigned char lbl_8029CB4B = 255;
unsigned char lbl_8029CB4C = 255;
unsigned char lbl_8029CB4D = 255;
unsigned char lbl_8029CB4E = 255;
unsigned char lbl_8029CB4F = 255;
unsigned char lbl_8029CB50 = 255;
unsigned char lbl_8029CB51 = 255;
unsigned char lbl_8029CB52 = 255;
unsigned char lbl_8029CB53 = 255;

void fn_80013FC4(int index,float value) { if(value<lbl_80258C9C)value=lbl_80258C9C;if(value>lbl_80258CA0)value=lbl_80258CA0;switch(index){
case 0:lbl_8029CB34=(int)(value*lbl_80258CA4);break;
case 1:lbl_8029CB35=(int)(value*lbl_80258CA4);break;
case 2:lbl_8029CB36=(int)(value*lbl_80258CA4);break;
case 3:lbl_8029CB37=(int)(value*lbl_80258CA4);break;
case 4:lbl_8029CB38=(int)(value*lbl_80258CA4);break;
case 5:lbl_8029CB39=(int)(value*lbl_80258CA4);break;
case 6:lbl_8029CB3A=(int)(value*lbl_80258CA4);break;
case 7:lbl_8029CB3B=(int)(value*lbl_80258CA4);break;
case 8:lbl_8029CB3C=(int)(value*lbl_80258CA4);break;
case 9:lbl_8029CB3D=(int)(value*lbl_80258CA4);break;
case 10:lbl_8029CB3E=(int)(value*lbl_80258CA4);break;
case 11:lbl_8029CB3F=(int)(value*lbl_80258CA4);break;
case 12:lbl_8029CB40=(int)(value*lbl_80258CA4);break;
case 13:lbl_8029CB41=(int)(value*lbl_80258CA4);break;
case 14:lbl_8029CB42=(int)(value*lbl_80258CA4);break;
case 16:break;case 15:lbl_8029CB43=(int)(value*lbl_80258CA4);break;
}}
inline static bool different(const Color4&a,const Color4&b){return a.c[0]!=b.c[0] || a.c[1]!=b.c[1] || a.c[2]!=b.c[2] || a.c[3]!=b.c[3];}
void fn_800142B8(int force){
if(force || ((Color4*)&lbl_8029CB44)->c[0]!=((Color4*)&lbl_8029CB34)->c[0] || ((Color4*)&lbl_8029CB44)->c[1]!=((Color4*)&lbl_8029CB34)->c[1] || ((Color4*)&lbl_8029CB44)->c[2]!=((Color4*)&lbl_8029CB34)->c[2] || ((Color4*)&lbl_8029CB44)->c[3]!=((Color4*)&lbl_8029CB34)->c[3]){GXSetTevKColor(0,*(Color*)&lbl_8029CB34);*(Color4*)&lbl_8029CB44=*(Color4*)&lbl_8029CB34;}
if(force || ((Color4*)&lbl_8029CB48)->c[0]!=((Color4*)&lbl_8029CB38)->c[0] || ((Color4*)&lbl_8029CB48)->c[1]!=((Color4*)&lbl_8029CB38)->c[1] || ((Color4*)&lbl_8029CB48)->c[2]!=((Color4*)&lbl_8029CB38)->c[2] || ((Color4*)&lbl_8029CB48)->c[3]!=((Color4*)&lbl_8029CB38)->c[3]){GXSetTevKColor(1,*(Color*)&lbl_8029CB38);*(Color4*)&lbl_8029CB48=*(Color4*)&lbl_8029CB38;}
if(force || ((Color4*)&lbl_8029CB4C)->c[0]!=((Color4*)&lbl_8029CB3C)->c[0] || ((Color4*)&lbl_8029CB4C)->c[1]!=((Color4*)&lbl_8029CB3C)->c[1] || ((Color4*)&lbl_8029CB4C)->c[2]!=((Color4*)&lbl_8029CB3C)->c[2] || ((Color4*)&lbl_8029CB4C)->c[3]!=((Color4*)&lbl_8029CB3C)->c[3]){GXSetTevKColor(2,*(Color*)&lbl_8029CB3C);*(Color4*)&lbl_8029CB48=*(Color4*)&lbl_8029CB38;}
if(force || ((Color4*)&lbl_8029CB50)->c[0]!=((Color4*)&lbl_8029CB40)->c[0] || ((Color4*)&lbl_8029CB50)->c[1]!=((Color4*)&lbl_8029CB40)->c[1] || ((Color4*)&lbl_8029CB50)->c[2]!=((Color4*)&lbl_8029CB40)->c[2] || ((Color4*)&lbl_8029CB50)->c[3]!=((Color4*)&lbl_8029CB40)->c[3]){GXSetTevKColor(3,*(Color*)&lbl_8029CB40);*(Color4*)&lbl_8029CB50=*(Color4*)&lbl_8029CB40;}
}
}
