// NONMATCHING unit: first helper matches; companion pointer-base setup differs.
extern "C" {
extern const float lbl_80279FBC;
extern const float lbl_80279FC0;
extern const float lbl_80279FC4;
extern const float lbl_80279FC8;
extern const float lbl_80279FCC;
extern const float lbl_80279FD0;
extern const float lbl_80279FD4;
extern const float lbl_80279FD8;
extern const float lbl_80279FDC;
extern const float lbl_80279FE0;
extern const float lbl_80279FE4;
extern const float m_ZeroVector__6CActor[3];
float x_sqrt__Ff(float);
}
struct V {float x,y,z;};
struct Frame {V velocity;char gap[4];float scale;};
extern "C" float fn_8016A860(const void* player) {
 const char* p=(const char*)player;Frame frame;
 const int* mode=*(const int*const*)(p+0x144);
 frame.scale=*(const float*)(p+0xAFC);
 int current=mode?*mode:0;
 switch(current){case 0x25:frame.scale=lbl_80279FBC;break;
 case 0x1f:case 0x20: {
 float* scale=&frame.scale;
 const char* physics=*(const char*const*)(p+0x114);
 const V* source=physics?(const V*)(physics+0x1C):(const V*)m_ZeroVector__6CActor;
 int x=*(const int*)&source->x,y=*(const int*)&source->y,z=*(const int*)&source->z;
 *(int*)&frame.velocity.z=z; *(int*)&frame.velocity.x=x; *(int*)&frame.velocity.y=y;
 float speed=x_sqrt__Ff(frame.velocity.x*frame.velocity.x+frame.velocity.z*frame.velocity.z);
 float limit=lbl_80279FC0; float clamped=speed; if(speed>limit)clamped=limit;
 speed=lbl_80279FC4-clamped/limit; speed=speed*lbl_80279FC8+lbl_80279FCC; *scale *= speed;
}break;}
 return frame.scale;
}
extern "C" float fn_8016A95C(const void* player) {
 const char* p=(const char*)player;Frame frame;
 frame.scale=fn_8016A860(player);
 if(*(const int*)(p+0x8ac)==2)frame.scale=*(const float*)(p+0x4a8);
 const int* mode=*(const int*const*)(p+0x144);
 const int* copy=mode;
 bool missing=mode==0;
 int current=0;if(!missing)current=*copy;
 switch(current){case 0x25:frame.scale=lbl_80279FD0;break;
 case 0x1e:{int previous=0;copy=(const int*)previous;if(!missing)previous=mode[1];copy=(const int*)current;if(previous==0x25)frame.scale=lbl_80279FD4;break;}
 case 0x1f:case 0x20:{
 float* scale=&frame.scale;
 const char* physics=*(const char*const*)(p+0x114);
 const V* source=physics?(const V*)(physics+0x1C):(const V*)m_ZeroVector__6CActor;
 int x=*(const int*)&source->x,y=*(const int*)&source->y,z=*(const int*)&source->z;
 *(int*)&frame.velocity.z=z; *(int*)&frame.velocity.x=x; *(int*)&frame.velocity.y=y;
 float speed=x_sqrt__Ff(frame.velocity.x*frame.velocity.x+frame.velocity.z*frame.velocity.z);
 float limit=lbl_80279FD8; float clamped=speed; if(speed>limit)clamped=limit;
 speed=lbl_80279FDC-clamped/limit; speed=speed*lbl_80279FE0+lbl_80279FE4; *scale *= speed;
}break;}
 return frame.scale;
}
