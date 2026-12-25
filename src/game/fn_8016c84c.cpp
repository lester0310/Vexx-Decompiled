// MATCHING: 73/73 instructions (292 bytes)

extern "C" {
extern const float lbl_802A7A50;
extern const float lbl_8027A0E4;
extern const float m_ZeroVector__6CActor[3];
void fn_801986F0(void*);
float x_sqrt__Ff(float);
int CanStandFromCrouch__13CPlayerObjectFv(void*);
int ModeAfterSkidComplete__13CPlayerObjectFv(void*);
void Fall__13CPlayerObjectFi(void*, int);
}

extern "C" void CrouchedIdleAdvance__13CPlayerObjectFR6CActorf(char* self)
{
    char stack_pad[5];
    (void)stack_pad;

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
        if (st == 25 && CanStandFromCrouch__13CPlayerObjectFv(self) == 0)
            flag = 0;
        if (flag) {
            struct VSlot {
                short delta;
                short pad;
                void (*fn)(void*, int);
            };
            char* tbl = *reinterpret_cast<char**>(self + 608);
            short off = *reinterpret_cast<short*>(tbl + 608);
            VSlot* slot = reinterpret_cast<VSlot*>(tbl + 608);
            char* adjThis = self + off;
            int arg = ModeAfterSkidComplete__13CPlayerObjectFv(self);
            slot->fn(adjThis, arg);
            return;
        }
    }

    if (*reinterpret_cast<int*>(self + 2124) == 0)
        Fall__13CPlayerObjectFi(self, 1);
}
