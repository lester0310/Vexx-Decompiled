extern "C" {
struct Color { unsigned char r,g,b,a; };
struct Param { int value[10]; int index; inline const int& Get() const {return value[index];}inline void Set(int n){value[index]=n;} };
extern int _s_bEND_FogLocked;
extern unsigned int s_DrawMode;
extern Param QStackFogEnable,QStackFogColor,QStackFogType,QStackFogStart,QStackFogEnd;
extern const int lbl_80258D0C[];
void DRAW_Primitives__FiiPC7vector3PC5color(int,int,int,int);
void DRAW_TexturedPrimitives__FiiPC7vector3PC5colorPC7vector2i(int,int,int,int,int,int);
void DRAW_SpriteUV__Ffffffffff5color(Color,float,float,float,float,float,float,float,float,float);
void *ENG_GetActiveView__Fv();
void GetZLimits__C4viewRfT1(void*,float*,float*);
void GXSetFog(int,Color,float,float,float,float);
void GXSetTevKColor(int,Color);
void __sinit_GC_Draw_cpp(int,int) {}
// Name INFERRED (not recovered): describes what the code does.
void DRAW_Kill__Fv(int) {_s_bEND_FogLocked=0;}
void ENG_SetFogLocked__Fi(int locked){_s_bEND_FogLocked=locked;}
void DRAW_Lines__FiPC7vector3PC5color(int a,int b,int c){DRAW_Primitives__FiiPC7vector3PC5color(168,a,b,c);}
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int a,int b,int c,int d,int e){DRAW_TexturedPrimitives__FiiPC7vector3PC5colorPC7vector2i(144,a,b,c,d,e);}
void DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(int a,int b,int c,int d,int e){unsigned old=s_DrawMode;s_DrawMode=(old&~4U)|3;DRAW_TexturedPrimitives__FiiPC7vector3PC5colorPC7vector2i(144,a,b,c,d,e);s_DrawMode=old;}
// Name INFERRED (not recovered): describes what the code does.
void DRAW_Sprite__FRC5colorfffff(const Color&color,float a,float b,float c,float d,float e){DRAW_SpriteUV__Ffffffffff5color(color,a,b,c,d,e,0.0f,0.0f,1.0f,1.0f);}
extern const char debugPadding[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";
void _GLOBAL__I_GC_Draw_cpp(){__sinit_GC_Draw_cpp(1,65535);}
// Name INFERRED (not recovered): describes what the code does.
void ENG_ApplyFog__Fv(){Color color;
 if(QStackFogEnable.Get()) {
  unsigned packed=QStackFogColor.Get();
  color.r=packed>>24;color.g=(packed&0x00ff0000)>>16;color.b=(packed&0x0000ff00)>>8;color.a=255;
  float nearZ,farZ;GetZLimits__C4viewRfT1(ENG_GetActiveView__Fv(),&nearZ,&farZ);
  GXSetFog(lbl_80258D0C[QStackFogType.Get()],color,
   ((float*)QStackFogStart.value)[QStackFogStart.index],((float*)QStackFogEnd.value)[QStackFogEnd.index],nearZ,farZ);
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

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetConstantColor__Fif(int index,float value) { if(value<0.0f)value=0.0f;if(value>1.0f)value=1.0f;switch(index){
case 0:lbl_8029CB34=(int)(value*255.0f);break;
case 1:lbl_8029CB35=(int)(value*255.0f);break;
case 2:lbl_8029CB36=(int)(value*255.0f);break;
case 3:lbl_8029CB37=(int)(value*255.0f);break;
case 4:lbl_8029CB38=(int)(value*255.0f);break;
case 5:lbl_8029CB39=(int)(value*255.0f);break;
case 6:lbl_8029CB3A=(int)(value*255.0f);break;
case 7:lbl_8029CB3B=(int)(value*255.0f);break;
case 8:lbl_8029CB3C=(int)(value*255.0f);break;
case 9:lbl_8029CB3D=(int)(value*255.0f);break;
case 10:lbl_8029CB3E=(int)(value*255.0f);break;
case 11:lbl_8029CB3F=(int)(value*255.0f);break;
case 12:lbl_8029CB40=(int)(value*255.0f);break;
case 13:lbl_8029CB41=(int)(value*255.0f);break;
case 14:lbl_8029CB42=(int)(value*255.0f);break;
case 16:break;case 15:lbl_8029CB43=(int)(value*255.0f);break;
}}
inline static bool different(const Color4&a,const Color4&b){return a.c[0]!=b.c[0] || a.c[1]!=b.c[1] || a.c[2]!=b.c[2] || a.c[3]!=b.c[3];}
// Name INFERRED (not recovered): describes what the code does.
void ENG_SendConstantColors__Fi(int force){
if(force || ((Color4*)&lbl_8029CB44)->c[0]!=((Color4*)&lbl_8029CB34)->c[0] || ((Color4*)&lbl_8029CB44)->c[1]!=((Color4*)&lbl_8029CB34)->c[1] || ((Color4*)&lbl_8029CB44)->c[2]!=((Color4*)&lbl_8029CB34)->c[2] || ((Color4*)&lbl_8029CB44)->c[3]!=((Color4*)&lbl_8029CB34)->c[3]){GXSetTevKColor(0,*(Color*)&lbl_8029CB34);*(Color4*)&lbl_8029CB44=*(Color4*)&lbl_8029CB34;}
if(force || ((Color4*)&lbl_8029CB48)->c[0]!=((Color4*)&lbl_8029CB38)->c[0] || ((Color4*)&lbl_8029CB48)->c[1]!=((Color4*)&lbl_8029CB38)->c[1] || ((Color4*)&lbl_8029CB48)->c[2]!=((Color4*)&lbl_8029CB38)->c[2] || ((Color4*)&lbl_8029CB48)->c[3]!=((Color4*)&lbl_8029CB38)->c[3]){GXSetTevKColor(1,*(Color*)&lbl_8029CB38);*(Color4*)&lbl_8029CB48=*(Color4*)&lbl_8029CB38;}
if(force || ((Color4*)&lbl_8029CB4C)->c[0]!=((Color4*)&lbl_8029CB3C)->c[0] || ((Color4*)&lbl_8029CB4C)->c[1]!=((Color4*)&lbl_8029CB3C)->c[1] || ((Color4*)&lbl_8029CB4C)->c[2]!=((Color4*)&lbl_8029CB3C)->c[2] || ((Color4*)&lbl_8029CB4C)->c[3]!=((Color4*)&lbl_8029CB3C)->c[3]){GXSetTevKColor(2,*(Color*)&lbl_8029CB3C);*(Color4*)&lbl_8029CB48=*(Color4*)&lbl_8029CB38;}
if(force || ((Color4*)&lbl_8029CB50)->c[0]!=((Color4*)&lbl_8029CB40)->c[0] || ((Color4*)&lbl_8029CB50)->c[1]!=((Color4*)&lbl_8029CB40)->c[1] || ((Color4*)&lbl_8029CB50)->c[2]!=((Color4*)&lbl_8029CB40)->c[2] || ((Color4*)&lbl_8029CB50)->c[3]!=((Color4*)&lbl_8029CB40)->c[3]){GXSetTevKColor(3,*(Color*)&lbl_8029CB40);*(Color4*)&lbl_8029CB50=*(Color4*)&lbl_8029CB40;}
}
}
