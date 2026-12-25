extern "C" {
extern float lbl_80277064;
void fn_80250810(void*, void*);

struct V3 {
    int a;
    int b;
    int c;
};

struct LocalObj {
    int pad0;
    int f4;
    int f8;
    char rest[24];
    float f36;
};

void Add__20CRecentPlayerAttacksFP13CPlayerObjectPC13CPlayerAttackiRC7vector3RC7vector3(void* self, int a, void* b, int c, void* v1, void* v2) {
    char* s = (char*)self;
    LocalObj local;
    LocalObj* pLocal = &local;
    local.pad0 = 0;
    float f = lbl_80277064;
    pLocal->f4 = 0;
    pLocal->f8 = -1;
    pLocal->f36 = f;
    fn_80250810(self, pLocal);

    char* q = *(char**)(s + 8);
    *(int*)(q - 40) = a;
    char* p = q - 40;
    *(int*)(p + 8) = c;
    *(int*)(p + 4) = (int)b;
    *(V3*)(p + 12) = *(V3*)v1;
    *(V3*)(p + 24) = *(V3*)v2;
    *(float*)(p + 36) = *(float*)((char*)b + 56);
}
}