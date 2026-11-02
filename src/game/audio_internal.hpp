#ifndef AUDIO_INTERNAL_HPP
#define AUDIO_INTERNAL_HPP

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

#ifdef __cplusplus
extern "C" {
#endif

// Audio global state and data blocks
extern unsigned char lbl_802EACA0[];
extern unsigned char lbl_802EB2A0[];
extern unsigned char lbl_802EBA58[];
extern unsigned char lbl_8029E6A0[];
extern unsigned char lbl_802EFAC0[];
extern unsigned char lbl_802EFB00[];

// SDA Audio variables
extern unsigned int lbl_8031FE50;
extern unsigned int lbl_803202D0;
extern unsigned int lbl_803202D8;
extern unsigned int lbl_803202DC;
extern unsigned int lbl_803202E0;
extern unsigned int lbl_803202E4;
extern unsigned int lbl_803202E8;
extern unsigned int lbl_803202F0;
extern unsigned int lbl_803202F4;
extern unsigned int lbl_803202F8;
extern unsigned int lbl_803202FC;
extern void (*lbl_80320300)(void);
extern unsigned int lbl_80320304;
extern unsigned int lbl_80320308;
extern unsigned int lbl_8032030C;
extern unsigned int lbl_80320310;
extern unsigned int lbl_80320314;
extern unsigned int lbl_80320318;
extern unsigned int lbl_8032031C;
extern unsigned int lbl_80320320;
extern unsigned int lbl_80320324;
extern unsigned int lbl_80320328;
extern unsigned int lbl_8032032C;
extern unsigned int lbl_80320330;
extern unsigned int lbl_80320338;
extern unsigned int lbl_8032033C;
extern unsigned int lbl_80320340;
extern unsigned int lbl_8032034C;
extern unsigned int lbl_80320350;
extern unsigned int lbl_80320354;
extern float lbl_80320880;
extern unsigned char lbl_8029CB78[];
extern unsigned char lbl_802A05C0[];
extern unsigned char lbl_80300F00[];

// Subroutines and helpers
int fn_800048A0(float f);
void x_GetTimerTicks__Fv(void);
void* fn_80017594(int prio);
void fn_800175AC(void);
void fn_80017788(void* voice);
void fn_800177A8(void* voice);
void fn_80017CA8(void);
void fn_80017EF0(void);
void fn_80017EF8(void);
void fn_80017F34(void* dst, void* src);
void fn_80018620(unsigned int ticks);
void fn_800187A8(void);
void fn_80018810(void);
void fn_8001881C(void);
void fn_80018874(void);
void fn_80018880(void);
void fn_80018CEC(void);
void fn_80019114(const u8* src);
u32 fn_800191A8(void);
void fn_800191B0(const u8* channel_data);
void fn_800198AC(void* arg);
void* fn_8001A218(void);
u32 fn_8001A270(void);
void fn_8001A278(u32 val);
void fn_8001A530(u32 ch);
void fn_8001A5D8(u32 ch);
int fn_8001A71C(u32 ch, void* p);
int fn_8001A80C(u32 ch);
void fn_8001A8B8(void* port);
int fn_8001A95C(u32 ch);
int fn_8001AB88(u32 ch, int a);
int fn_8001AC98(u32 ch, void* cb1, void* cb2);
int fn_8001B09C(u32 ch, u32 param);
void fn_8001B218(u32 ch);
int fn_8001B250(u32 ch, void* p);
int fn_8001B308(u8* p, int val);
int fn_8001B5D4(void* p);
int fn_8001B92C(u32 ch, void* p);
int fn_8001B9D8(void* p);
int fn_8001D514(u32 ch);
int fn_800208C8(u32 ch, int a, int b, void* c, void* cb);
void fn_80020A18(void);
void fn_80020A50(unsigned int val);
void fn_80020A64(void);
int fn_80020B1C(void);
void fn_80020B24(void);
void fn_80020B6C(void);
int fn_80020BAC(void);
void fn_80020BBC(void* ptr);
void fn_80020C2C(void* ptr);
int fn_80025644(u32 ch, void* p, int a, int b, int c);
int fn_800258A0(u32 ch, void* p, int a, int b);
int fn_80025940(u32 ch, int a, int b, int c, void* p);
int fn_80025A2C(u32 ch);
void fn_80025CAC(u32 ch, int a);
int fn_80025E9C(u32 ch);
int fn_80026198(u32 ch, int a, int b);
int fn_800262C4(u32 ch);
int fn_80026890(u32 ch, int a, int b);
void fn_80026984(u32 ch);
void fn_80030B60(void);
void fn_80030BAC(void* p);
void fn_80030E08(void* p, int a, int b, void* cb);
void fn_80030E70(void* p);
void fn_800317E4(void* ptr, int size);
void fn_80031814(void* ptr, int size);
void fn_80031848(void* ptr, int size);
int fn_80032A14(void);
void fn_80032A3C(int val);
void fn_80033578(void* p);
void fn_80034838(void* p);
void fn_8003531C(void* p);
void fn_80035408(void* p);
void fn_8003C258(void* dst, void* src, int sz);
void fn_8014E46C(void* fn);
void fn_8014E4B0(void* ptr);
void fn_8014E538(void);
void fn_8014E550(void);

#ifdef __cplusplus
}
#endif

#endif // AUDIO_INTERNAL_HPP
