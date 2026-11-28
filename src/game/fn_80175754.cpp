// Vexx (GJXP51) - Span Area 1: fn_80175754
// Address: 0x80175754 - 0x80175974 (size 0x220)
// Symbol: fn_80175754

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A4A8;
extern const float lbl_8027A4AC;
extern const float lbl_802A7A7C;
extern const vector3 lbl_8031ECF4;

int fn_80188234(void*);
void SetCollides__6CActorFi(void*, int);
int fn_801EE5A4(void*);
int fn_801E968C(void*, void*);
void fn_801E8C94(void*, const vector3*, float, float);
void OrientPlayerOnCliff__13CPlayerObjectFv(void*);
void fn_801744CC(vector3&, void*);
void Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);

int fn_80175754(char* self, void* arg2, char* colInfo) {
    if (*(float*)(self + 0x894) > lbl_8027A4A8) {
        return 0;
    }

    char* stateObj = *(char**)(self + 0x144);
    int state = (stateObj != 0) ? *(int*)stateObj : 0;
    if (state == 42 || *(int*)(self + 0x84C) != 0) {
        return 0;
    }

    if (fn_80188234(self) != 0) {
        return 0;
    }

    SetCollides__6CActorFi(self, 0);

    char* sub = *(char**)(colInfo + 0x50);
    if (sub != 0) {
        if ((*(int*)(sub + 12) & 4) != 0) {
            goto flag_action;
        }
        char* mainSub = *(char**)colInfo;
        if (mainSub != 0 && (*(unsigned char*)(mainSub + 25) & 8) != 0) {
            goto flag_action;
        }
    }

    if (fn_801E968C(*(void**)(self + 0x9B4), colInfo) == 0 ||
        fn_801E968C(*(void**)(self + 0x9B8), colInfo) == 0)
    {
        SetCollides__6CActorFi(self, 1);
        return 0;
    }

    {
        float f31 = lbl_802A7A7C * lbl_8027A4AC;
        fn_801E8C94(*(void**)(self + 0x9B4), &lbl_8031ECF4, -f31, lbl_8027A4A8);
        fn_801E8C94(*(void**)(self + 0x9B8), &lbl_8031ECF4, f31, lbl_8027A4A8);

        *(int*)(self + 0xA64) = 2;
        OrientPlayerOnCliff__13CPlayerObjectFv(self);

        typedef void (*VFunc)(char*);
        char* vtable = *(char**)(self + 0x260);
        short off = *(short*)(vtable + 0x260);
        VFunc vf = *(VFunc*)(vtable + 0x264);
        vf(self + off);

        vector3 mid;
        fn_801744CC(mid, self);

        vector3 curPos = *(vector3*)(self + 0x48);
        vector3 diff;
        diff.x = mid.x - curPos.x;
        diff.y = mid.y - curPos.y;
        diff.z = mid.z - curPos.z;

        Move__6CActorFRC7vector3P18CCollisionSubspacei(self, diff, 0, 0);
        SetCollides__6CActorFi(self, 1);

        *(int*)(self + 0xB14) = 1;
        *(int*)(self + 0xB10) = 1;
        return 1;
    }

flag_action:
    if (fn_801EE5A4(self + 0xF68) != 0) {
        typedef void (*VFunc)(char*);
        char* vtable = *(char**)(self + 0x260);
        short off = *(short*)(vtable + 0x260);
        VFunc vf = *(VFunc*)(vtable + 0x264);
        vf(self + off);
    }
    SetCollides__6CActorFi(self, 1);
    return 1;
}
}
