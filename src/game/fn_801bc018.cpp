// NONMATCHING: 288/284 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_801bc018 | 0/71 | 284 / 288 | Constructor store order and stack scratch layout differ around the empty `for

extern "C" {
extern const float lbl_80282C68;
extern char lbl_802BCBD8[];
extern char lbl_802BF200[];
extern char lbl_802C06E8[];

void fn_801CF80C(void*);
void fn_80254CC8(void*, void*);
void fn_80254E00(void*, int, void*, void*);
void fn_8023F044(void*, void*);

void* fn_801BC018(void* self, void* arg2, void* arg3, void* arg4) {
    (void)arg2;
    (void)arg3;
    (void)arg4;
    char* p = static_cast<char*>(self);

    fn_801CF80C(self);
    *reinterpret_cast<void**>(p + 0x260) = lbl_802C06E8;

    int buf[6];
    for (int i = 0; i < 6; i++) {
    }

    *reinterpret_cast<void**>(p + 0x260) = lbl_802BF200;
    *reinterpret_cast<int*>(p + 0x5C8) = 0;
    *reinterpret_cast<unsigned char*>(p + 0x3AF) = 0;
    *reinterpret_cast<unsigned char*>(p + 0x3B3) = 1;
    *reinterpret_cast<float*>(p + 0x5D0) = lbl_80282C68;
    fn_80254CC8(p + 0x5D4, buf);

    int flags = *reinterpret_cast<int*>(p + 0x44);
    flags = flags | 0x1000;
    buf[2] = 0;
    *reinterpret_cast<int*>(p + 0x44) = flags;
    *reinterpret_cast<int*>(p + 0x5E8) = -1;
    *reinterpret_cast<void**>(p + 0x260) = lbl_802BCBD8;
    *reinterpret_cast<int*>(p + 0x5EC) = 0;
    *reinterpret_cast<int*>(p + 0x5F0) = 0;
    *reinterpret_cast<int*>(p + 0x5F4) = 0;
    *reinterpret_cast<int*>(p + 0x5F8) = 0;
    *reinterpret_cast<int*>(p + 0x5FC) = 1;
    *reinterpret_cast<int*>(p + 0x600) = 0;
    *reinterpret_cast<int*>(p + 0x604) = 0;
    *reinterpret_cast<int*>(p + 0x608) = 0;
    *reinterpret_cast<int*>(p + 0x60C) = 0;
    buf[3] = 0;
    fn_80254E00(p + 0x610, 6, buf + 2, buf + 4);

    *reinterpret_cast<int*>(p + 0x620) = 0;
    *reinterpret_cast<int*>(p + 0x624) = 0;
    fn_8023F044(p + 0x628, 0);
    *reinterpret_cast<int*>(p + 0x644) = 0;

    *reinterpret_cast<int*>(p + 0x600) = 1;
    *reinterpret_cast<int*>(p + 0x634) = 1;
    *reinterpret_cast<int*>(p + 0x638) = 1;
    *reinterpret_cast<int*>(p + 0x63C) = 0;
    *reinterpret_cast<int*>(p + 0x640) = 0;
    *reinterpret_cast<int*>(p + 0x648) = 1;
    *reinterpret_cast<int*>(p + 0x5F4) = 1;

    return self;
}
}
