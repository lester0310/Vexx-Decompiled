// Vexx (GJXP51) - Span Area 1: fn_801b3a50
// Address: 0x801B3A50 - 0x801B3ACC (size 0x7C)
// Symbol: IgnorePlayerOutsideOfRing__Q26Bosses5CSumoCFv (IgnorePlayerOutsideOfRing__Q26Bosses5CSumoCFv)

extern "C" {
extern const float lbl_80281EB0;

void* __cl__Ct8safe_ptr1Z6CActor(void*);
void* Player__6CLevelCFi(void*, int);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void*, void*);

int IgnorePlayerOutsideOfRing__Q26Bosses5CSumoCFv(void* self) {
    char* p = (char*)self;
    int r = 0;
    char* sp = p + 1408;
    if (__cl__Ct8safe_ptr1Z6CActor(sp) != 0) {
        void* a = __cl__Ct8safe_ptr1Z6CActor(sp);
        void* pl = Player__6CLevelCFi(*(void**)(p + 88), 0);
        float v = SignedDistanceToBoundary__7CRegionCFRC7vector3(a, (char*)pl + 72);
        if (v > lbl_80281EB0) {
            r = 1;
        }
    }
    return r;
}
}
