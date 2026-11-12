// NONMATCHING: 288/292 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: fn_8016c84c | FAIL size 288/292 | 0 | 3

extern "C" {
extern const float lbl_802A7A50;
extern const float lbl_8027A0E4;
extern const float m_ZeroVector__6CActor[3];
void fn_801986F0(void*);
float x_sqrt__Ff(float);
int fn_80181D9C(void*);
int fn_8019801C(void*);
void fn_8017A820(void*, int);
}

extern "C" void fn_8016C84C(char* self)
{
    if (*reinterpret_cast<float*>(self + 2116) < lbl_802A7A50)
        *reinterpret_cast<float*>(*reinterpret_cast<char**>(self + 276) + 20) =
            lbl_8027A0E4;

    fn_801986F0(self);

    char* p = *reinterpret_cast<char**>(self + 276);
    float limit = *reinterpret_cast<float*>(self + 688);
    float* pos = p ? reinterpret_cast<float*>(p + 28)
                   : reinterpret_cast<float*>(
                         const_cast<float*>(m_ZeroVector__6CActor));
    float len = x_sqrt__Ff(pos[0] * pos[0] + pos[1] * pos[1] +
                           pos[2] * pos[2]);

    if (len <= limit) {
        int flag = 1;
        int st = 0;
        void* q = *reinterpret_cast<void**>(self + 324);
        if (q)
            st = *reinterpret_cast<int*>(q);
        if (st == 25 && fn_80181D9C(self) == 0)
            flag = 0;
        if (flag) {
            char* tbl = *reinterpret_cast<char**>(self + 608);
            short off = *reinterpret_cast<short*>(tbl + 608);
            void (*fn)(void*, int) =
                *reinterpret_cast<void (**)(void*, int)>(tbl + 612);
            fn(self + off, fn_8019801C(self));
            return;
        }
    }

    if (*reinterpret_cast<int*>(self + 2124) == 0)
        fn_8017A820(self, 1);
}
