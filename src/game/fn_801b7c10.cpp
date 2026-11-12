// NONMATCHING: 30/79 instructions (+196 bytes)
// BLOCKER: frame-size
// NOTES: frame 0x38 vs 0x30; bdnz schedules forward

// Vexx (GJXP51) - Span Area 1: fn_801b7c10
// Address: 0x801B7C10 - 0x801B7D4C (size 0x13C)
// Symbol: fn_801B7C10 (fn_801B7C10)

extern "C" {
extern const float lbl_8028252C;
extern const float lbl_80282530;
extern const float lbl_80282534;
extern char lbl_802BE0B0[];
extern char lbl_802BF200[];
extern char lbl_802C06E8[];

void fn_801CF80C(void* self);
void fn_80254CC8(void* self, void* scratch);
void fn_8023F044(void* self, void* arg);
void fn_80254C58(void* self);
void __t8safe_ptr1Z6CActor(void* self);

void* fn_801B7C10(void* self) {
    char* p = static_cast<char*>(self);

    fn_801CF80C(self);
    *(void**)(p + 0x260) = lbl_802C06E8;

    int buf[6];
    for (int i = 0; i < 6; i++) {
    }

    *(void**)(p + 0x260) = lbl_802BF200;
    *(int*)(p + 0x5C8) = 0;
    *(char*)(p + 0x3AF) = 0;
    *(char*)(p + 0x3B3) = 1;
    float c = lbl_8028252C;
    *(float*)(p + 0x5D0) = c;
    fn_80254CC8(p + 0x5D4, buf);

    int flags = *(int*)(p + 0x44);
    flags = flags | 0x1000;
    *(int*)(p + 0x5FC) = 1;
    *(int*)(p + 0x5E8) = -1;
    *(int*)(p + 0x5EC) = 0;
    *(int*)(p + 0x5F0) = 0;
    *(int*)(p + 0x5F4) = 0;
    *(int*)(p + 0x5F8) = 0;
    *(int*)(p + 0x600) = 0;
    *(int*)(p + 0x604) = 0;
    *(int*)(p + 0x608) = 0;
    *(int*)(p + 0x60C) = 0;
    *(int*)(p + 0x44) = flags;
    *(void**)(p + 0x260) = lbl_802BE0B0;

    fn_8023F044(p + 0x610, 0);
    __t8safe_ptr1Z6CActor(p + 0x61C);
    __t8safe_ptr1Z6CActor(p + 0x628);

    *(int*)(p + 0x648) = -1;
    *(float*)(p + 0x650) = lbl_80282530;
    *(int*)(p + 0x644) = 0;
    *(int*)(p + 0x64C) = 0;
    *(float*)(p + 0x654) = lbl_80282534;
    *(float*)(p + 0x658) = c;
    *(float*)(p + 0x65C) = c;
    fn_80254C58(p + 0x650);

    *(float*)(p + 0x660) = c;
    *(char*)(p + 0x666) = 0;
    *(int*)(p + 0x5F8) = 2;
    *(char*)(p + 0x664) = 0;
    *(char*)(p + 0x665) = 0;
    *(int*)(p + 0x5F4) = 2;

    return self;
}
}
