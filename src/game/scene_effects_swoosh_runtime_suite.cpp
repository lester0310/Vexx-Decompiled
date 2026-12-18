// Vexx (GJXP51) - Span 2: Effects, Swoosh System and Runtime Tail
// Range: 0x8008CBE8 - 0x800ABACC (126692 bytes, 287 functions)

struct Vec3 {
    float x, y, z;
};

struct VT {
    int a;
    int b;
    short adj;
    short pad;
    void (*fn)(void*, int);
};

struct VT2 {
    int a[10];
    short adj;
    short pad;
    void (*fn)(void*, int);
};

struct VT3 {
    int a[24];
    short adj;
    short pad;
    void (*fn)(void*);
};

struct VT4 {
    int a[6];
    short adj;
    short pad;
    void (*fn)(void*, void*);
};

struct VT5 {
    int a[34];
    short adj;
    short pad;
    int (*fn)(void*);
};

struct S800A5828 {
    int x;
    int pad;
    char* begin;
    char* end;
};

struct A64 {
    int w[16];
};

struct NameValue {
    const char* name;
    int value;
};

int x_strcmp(const char*, const char*);

struct VT6 {
    int a[4];
    short adj;
    short pad;
    void (*fn)(void*, int);
};

struct VT7 {
    int a[22];
    short adj;
    short pad;
    void (*fn)(void*);
};

struct VT30 {
    int a[30];
    short adj;
    short pad;
    int (*fn)(void*);
};

struct VT36 {
    int a[36];
    short adj;
    short pad;
    void* (*fn)(void*);
};

extern "C" {
extern float lbl_802653C0;
extern float lbl_80308248[];
void SwooshWeDied__FP13CSwooshSystemP7CSwoosh(void*, void*);
}


extern "C" {
void fn_800A5668(void*);
void fn_80236C20(void*, int);
void fn_80237A80(void*, int);
void fn_802379DC(void*, int);
void fn_80239150(void*, void*);
void fn_8023920C(void*, int);
void fn_80239610(void*, void*);
void fn_800A8018();
void fn_800A98D4(void*);
void fn_802396CC(void*, int);
void fn_800AA558(void*);
void fn_800A5FE0(void*);
void fn_8023A1E4(void*, void*, int, void*);
void fn_8023AA68(void*, void*);
void fn_8023ABDC(void*, void*);
void fn_8023AAA0(void*);
void fn_8023AC14(void*);
void* fn_800AA388(void*, void*);
void* fn_800AA9AC(void*, void*);
void fn_800A9EDC(void*, int, int);
void fn_80239928(void*, void*, int, void*);
void fn_80239ABC(void*, void*);
void fn_8023ACA8(void*, int);
void fn_8023AB34(void*, int);
void fn_8023A378(void*, void*);
void* __nw__FUi(unsigned int);
void* __nwa__FUiPCci(unsigned int);
void __builtin_vec_delete(void*);
extern void* _gAnimResourceManager;
extern void* lbl_803097F4;
extern char lbl_802AA648[];
extern char lbl_802AA6B0[];
extern char lbl_802AA608[];
extern char lbl_802AA6D8[];
extern int lbl_802A7E48;
void fn_800AC0FC();
void fn_800AC014();
void fn_800F90F4(void*, int);
void fn_800F9048(void*);
void* fn_80143708(int, int, const char*, int);
int fn_801F787C(void*, void*, int, int*);
void __opP6CActor__Ct8safe_ptr1Z6CActor(void*, void*);
void __dt_t8safe_ptr1Z6CActor(void*, int);
void __dl__19CGameClassAllocatorPv(void*);
int fn_8008D96C(int*);
void fn_8009DC18(void*, void*);
extern char _5CEmit_virtual_table[];
void fn_801F7DBC(void*, void*, void*, void*);
void fn_800A5220(void*);
extern char lbl_803081FC[];
extern char lbl_802662B4[];
void fn_8009AB04(void*, void*, void*, float);
void fn_8009E264(void*);
extern char lbl_802A4B50[];
extern int lbl_802A4B54;
extern char lbl_802A4BA0[];
extern int lbl_802A4BA4;
extern char lbl_802A4BF8[];
extern int lbl_802A4BFC;
extern char lbl_802A4C40[];
extern int lbl_802A4C44;
extern char lbl_802A4C68[];
extern int lbl_802A4C6C;
extern char lbl_802A4C98[];
extern int lbl_802A4C9C;
extern char lbl_802A4CB0[];
extern int lbl_802A4CB4;
extern char lbl_802A4CE0[];
extern int lbl_802A4CE4;
void ParticleTellActorWeDied(void*, void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

}
struct VAGMEM;
void GCNFreeSPUMemory(VAGMEM*);

extern "C" {
extern void* (*_STDIO_Open)(char*, const char*);
extern int (*_STDIO_FileLength)(void*);
extern void (*_STDIO_Close)(void*);
extern int (*lbl_802A6738)(void*, void*, int);
extern char lbl_802662A8[];
}

class CEmit {
public:
    void TellActorWeDied();
};

class CGeometryResourceManager {
public:
    static void AsyncCallback();
};

class CLoadParticle {
public:
    void FindTexSet();
    void FindTexSetNumList();
};

class CPartDef {
public:
    void LinkAllFormulae();
    void StreamlineData();
};

class CParticle {
public:
    void AddVelocity(Vec3* v);
    void ClipToCollisionSurface();
    int Level();
    void RemoveParticleReferences();
    void SetTrackingId(int id);
};

class CParticleSystem {
public:
    int ParticlesIn2ndRenderStage();
    void RemoveListOne(void* node);
    void Render();
    void RenderOneTable();
    void SetCullingMode(int mode, float a, float b, float c, float d);
    void SortParticleRenderTable();
};

class CRenderParticleTable {
public:
    void AttachEntry();
    void HashSort();
    void __ct();
};

class CRenderSwooshTable {
public:
    void Clear();
};


class CSwooshManager {
public:
    void LoadSwooshDefinitions();
};

class CSwooshSystem {
public:
    void Advance();
    void Initialise(int value);
};



extern "C" {
void fn_800950C8(int, unsigned int);
void fn_80080D74(void*, int);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* fn_80080D24(void*);
void fn_8007F2B4(void*, void*, void*, int);
void* fn_801386E4(int, const char*, int);
extern char lbl_80265A98[];
extern float lbl_802633AC;
extern float lbl_802633B0;
extern float lbl_80265ADC;
void fn_8009DB8C(int, unsigned int);
void fn_800A4420(void*, void*);
void fn_80239150(void*, void*);
void fn_800A9968(void*);
void ObDied__13CSwooshSystemFP7CSwoosh(void*, void*);
void fn_8023A9A4(void*, void*, int, void*);
void fn_800AB820(void*, int, int);
void fn_800A97A0(int, unsigned int);
void __builtin_delete(void*);
void __dt__8CPosTypeFv(void*);
CParticle* GetRoot__9CParticleCFv(const CParticle*);
extern int _current_valid;
extern float _current_val;
extern int _evaluate_error;
extern void* lbl_802A6280;
extern const float lbl_80265910;
}

struct S80095534 {
    char pad[236];
    float threshold;
    int value;
};

extern "C" {
// 0x8008CBE8 (2112 bytes): fn_8008CBE8
void fn_8008CBE8() {
}
}

extern "C" {
// 0x8008D428 (1244 bytes): fn_8008D428
void fn_8008D428() {
}
}

extern "C" {
// 0x8008D904 (88 bytes): fn_8008D904
void fn_8008D904(void* self, void* arg) {
    *(void**)((char*)self + 452) = _5CEmit_virtual_table;
    __dl__19CGameClassAllocatorPv((void*)fn_8008D96C((int*)self));
    __dt_t8safe_ptr1Z6CActor((char*)self + 464, 2);
    fn_8009DC18(self, arg);
}
}

extern "C" {
// 0x8008D95C (8 bytes): fn_8008D95C
int fn_8008D95C(int* self) {
    return self[125];
}
}

extern "C" {
// 0x8008D964 (8 bytes): fn_8008D964
int fn_8008D964(int* self) {
    return self[126];
}
}

extern "C" {
// 0x8008D96C (8 bytes): fn_8008D96C
int fn_8008D96C(int* self) {
    return self[131];
}
}

extern "C" {
// 0x8008D974 (36 bytes): fn_8008D974
void fn_8008D974(void* self, void* actor) {
    __opP6CActor__Ct8safe_ptr1Z6CActor((char*)self + 464, actor);
}
}

extern "C" {
// 0x8008D998 (8 bytes): fn_8008D998
int fn_8008D998(int* self) {
    return self[115];
}
}

extern "C" {
// 0x8008D9A0 (148 bytes): __ct__5CEmitFv
void __ct__5CEmitFv() {
}
}

extern "C" {
// 0x8008DA34 (60 bytes): fn_8008DA34
void fn_8008DA34(void* self) {
    ((CParticle*)self)->RemoveParticleReferences();
    fn_800A4420(*(void**)(*(char**)((char*)self + 72) + 17472), self);
}
}

extern "C" {
// 0x8008DA70 (4 bytes): fn_8008DA70
void fn_8008DA70() {
}
}

extern "C" {
// 0x8008DA74 (8 bytes): fn_8008DA74
int fn_8008DA74() {
    return 2;
}
}

extern "C" {
// 0x8008DA7C (128 bytes): fn_8008DA7C
void fn_8008DA7C() {
}
}

extern "C" {
// 0x8008DAFC (4 bytes): fn_8008DAFC
void fn_8008DAFC() {
}
}

extern "C" {
// 0x8008DB00 (84 bytes): fn_8008DB00
void fn_8008DB00(CParticle* self, Vec3* v) {
    self->AddVelocity(v);
    CParticle* p = *(CParticle**)((char*)self + 520);
    while (p) {
        p->AddVelocity(v);
        p = *(CParticle**)((char*)p + 424);
    }
}
}

extern "C" {
// 0x8008DB54 (108 bytes): fn_8008DB54
void fn_8008DB54(void* self, void* a, void* b, float f) {
    volatile float stack_pad[2];
    fn_8009AB04(self, a, b, f);
    void* p = *(void**)((char*)self + 520);
    while (p) {
        fn_8009AB04(p, a, b, f);
        p = *(void**)((char*)p + 424);
    }
}
}

extern "C" {
// 0x8008DBC0 (96 bytes): fn_8008DBC0
void fn_8008DBC0(void* self, int arg) {
    void* p = *(void**)((char*)self + 520);
    *(int*)((char*)self + 188) = arg;
    while (p) {
        VT6* vt = *(VT6**)((char*)p + 452);
        vt->fn((char*)p + vt->adj, arg);
        p = *(void**)((char*)p + 424);
    }
}
}

extern "C" {
// 0x8008DC20 (116 bytes): fn_8008DC20
void fn_8008DC20(void* self, float f) {
    void* p = *(void**)((char*)self + 520);
    *(float*)((char*)self + 496) = f;
    while (p) {
        if (*(int*)((char*)p + 8) & 1)
            fn_8008DC20(p, f);
        p = *(void**)((char*)p + 424);
    }
}
}

extern "C" {
// 0x8008DC94 (48 bytes): fn_8008DC94
void fn_8008DC94() {
    char* p = lbl_803081FC;
    p += 8;
    __dt_t8safe_ptr1Z6CActor(p, 2);
}
}

extern "C" {
// 0x8008DCC4 (92 bytes): fn_8008DCC4
void fn_8008DCC4(void* self) {
    while (*(void**)((char*)self + 520)) {
        void* p = *(void**)((char*)self + 520);
        VT7* vt = *(VT7**)((char*)p + 452);
        vt->fn((char*)p + vt->adj);
    }
    fn_8009E264(self);
}
}

extern "C" {
// 0x8008DD20 (168 bytes): fn_8008DD20
void fn_8008DD20() {
}
}

extern "C" {
// 0x8008DDC8 (104 bytes): AddChild__5CEmitFP9CParticle
void AddChild__5CEmitFP9CParticle(void* self, void* child) {
    VT30* vt = *(VT30**)((char*)self + 452);
    int n = vt->fn((char*)self + vt->adj);
    *(int*)((char*)self + 500) = n + 1;
    void* head = *(void**)((char*)self + 520);
    if (head) {
        *(void**)((char*)head + 420) = child;
        *(void**)((char*)child + 424) = *(void**)((char*)self + 520);
    }
    *(void**)((char*)self + 520) = child;
}
}

extern "C" {
// 0x8008DE30 (200 bytes): fn_8008DE30
void fn_8008DE30() {
}
}

extern "C" {
// 0x8008DEF8 (92 bytes): fn_8008DEF8
void fn_8008DEF8(void* self, void* dst) {
    float* src = (float*)(*(char**)((char*)self + 488) + 64);
    float f0 = (src[0] + src[1]) / lbl_802633AC;
    float f13 = src[2] / lbl_802633AC;
    float f12 = lbl_802633B0;
    *(float*)((char*)dst + 52) = f12;
    *(float*)((char*)dst + 56) = f13;
    *(float*)((char*)dst + 48) = f0;
}
}

extern "C" {
// 0x8008DF54 (88 bytes): fn_8008DF54
void fn_8008DF54() {
}
}

extern "C" {
// 0x8008DFAC (180 bytes): fn_8008DFAC
void fn_8008DFAC() {
}
}

// 0x8008E060 (96 bytes): CEmit::TellActorWeDied
void CEmit::TellActorWeDied() {
    VT36* vt = *(VT36**)((char*)this + 452);
    void* actor = vt->fn((char*)this + vt->adj);
    if (actor) {
        ParticleTellActorWeDied(this, actor);
        link__t8safe_ptr1Z6CActorP6CActor((char*)this + 464, 0);
    }
}

extern "C" {
// 0x8008E0C0 (500 bytes): fn_8008E0C0
void fn_8008E0C0() {
}
}

extern "C" {
// 0x8008E2B4 (272 bytes): LoadParticleFile__13CLoadParticleFRQ25x_std6stringRPc
void LoadParticleFile__13CLoadParticleFRQ25x_std6stringRPc() {
}
}

extern "C" {
// 0x8008E3C4 (2500 bytes): fn_8008E3C4
void fn_8008E3C4() {
}
}

extern "C" {
// 0x8008ED88 (3948 bytes): fn_8008ED88
void fn_8008ED88() {
}
}

extern "C" {
// 0x8008FCF4 (12632 bytes): fn_8008FCF4
void fn_8008FCF4() {
}
}

extern "C" {
// 0x80092E4C (772 bytes): fn_80092E4C
void fn_80092E4C() {
}
}

extern "C" {
// 0x80093150 (1528 bytes): fn_80093150
void fn_80093150() {
}
}

extern "C" {
// 0x80093748 (1716 bytes): fn_80093748
void fn_80093748() {
}
}

extern "C" {
// 0x80093DFC (660 bytes): fn_80093DFC
void fn_80093DFC() {
}
}

// 0x80094090 (160 bytes): CLoadParticle::FindTexSet
void CLoadParticle::FindTexSet() {
}

// 0x80094130 (160 bytes): CLoadParticle::FindTexSetNumList
void CLoadParticle::FindTexSetNumList() {
}

extern "C" {
// 0x800941D0 (156 bytes): fn_800941D0
void fn_800941D0() {
}
}

extern "C" {
// 0x8009426C (152 bytes): fn_8009426C
void fn_8009426C() {
}
}

extern "C" {
// 0x80094304 (168 bytes): fn_80094304
void fn_80094304() {
}
}

extern "C" {
// 0x800943AC (152 bytes): fn_800943AC
void fn_800943AC() {
}
}

extern "C" {
// 0x80094444 (140 bytes): fn_80094444
void fn_80094444() {
}
}

extern "C" {
// 0x800944D0 (204 bytes): LoadPartDef__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string
void LoadPartDef__13CLoadParticleFR10CEffectSysRQ25x_std6stringRQ25x_std6string() {
}
}

extern "C" {
// 0x8009459C (200 bytes): LoadPartDef__13CLoadParticleFR10CEffectSysPciRQ25x_std6string
void LoadPartDef__13CLoadParticleFR10CEffectSysPciRQ25x_std6string() {
}
}

extern "C" {
// 0x80094664 (144 bytes): fn_80094664
void fn_80094664() {
}
}

extern "C" {
// 0x800946F4 (1128 bytes): fn_800946F4
void fn_800946F4() {
}
}

extern "C" {
// 0x80094B5C (488 bytes): fn_80094B5C
void fn_80094B5C() {
}
}

// 0x80094D44 (704 bytes): CPartDef::StreamlineData
void CPartDef::StreamlineData() {
}

// 0x80095004 (196 bytes): CPartDef::LinkAllFormulae
void CPartDef::LinkAllFormulae() {
}

extern "C" {
// 0x800950C8 (192 bytes): fn_800950C8
void fn_800950C8() {
}
}

extern "C" {
// 0x80095188 (100 bytes): fn_80095188
int fn_80095188(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4B50;
    NameValue* end = (NameValue*)((char*)p + 72);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4B54;
}
}

extern "C" {
// 0x800951EC (100 bytes): fn_800951EC
int fn_800951EC(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4BA0;
    NameValue* end = (NameValue*)((char*)p + 80);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4BA4;
}
}

extern "C" {
// 0x80095250 (100 bytes): fn_80095250
int fn_80095250(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4BF8;
    NameValue* end = (NameValue*)((char*)p + 64);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4BFC;
}
}

extern "C" {
// 0x800952B4 (100 bytes): fn_800952B4
int fn_800952B4(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4C40;
    NameValue* end = (NameValue*)((char*)p + 32);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4C44;
}
}

extern "C" {
// 0x80095318 (100 bytes): fn_80095318
int fn_80095318(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4C68;
    NameValue* end = (NameValue*)((char*)p + 40);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4C6C;
}
}

extern "C" {
// 0x8009537C (100 bytes): fn_8009537C
int fn_8009537C(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4C98;
    NameValue* end = (NameValue*)((char*)p + 16);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4C9C;
}
}

extern "C" {
// 0x800953E0 (100 bytes): fn_800953E0
int fn_800953E0(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4CB0;
    NameValue* end = (NameValue*)((char*)p + 40);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4CB4;
}
}

extern "C" {
// 0x80095444 (100 bytes): fn_80095444
int fn_80095444(const char* s) {
    NameValue* p = (NameValue*)lbl_802A4CE0;
    NameValue* end = (NameValue*)((char*)p + 32);
    do {
        if (x_strcmp(s, p->name) != 0)
            p++;
        else
            return p->value;
    } while (p <= end);
    return lbl_802A4CE4;
}
}

extern "C" {
// 0x800954A8 (140 bytes): fn_800954A8
void fn_800954A8() {
}
}

extern "C" {
// 0x80095534 (24 bytes): fn_80095534
void fn_80095534(S80095534* self, float v, int x) {
    if (!(v > self->threshold))
        return;
    self->value = x;
    self->threshold = v;
}
}

extern "C" {
// 0x8009554C (44 bytes): fn_8009554C
void fn_8009554C() {
    fn_800950C8(1, 0xFFFF);
}
}

extern "C" {
// 0x80095578 (44 bytes): fn_80095578
void fn_80095578() {
    fn_800950C8(0, 0xFFFF);
}
}

extern "C" {
// 0x800955A4 (136 bytes): __ct__9CParticleFv
void __ct__9CParticleFv() {
}
}

extern "C" {
// 0x8009562C (240 bytes): fn_8009562C
void fn_8009562C() {
}
}

// 0x8009571C (1220 bytes): CParticle::ClipToCollisionSurface
void CParticle::ClipToCollisionSurface() {
}

extern "C" {
// 0x80095BE0 (188 bytes): UpdateEffectiveTime__9CParticleFv
void UpdateEffectiveTime__9CParticleFv() {
}
}

extern "C" {
// 0x80095C9C (820 bytes): fn_80095C9C
void fn_80095C9C() {
}
}

extern "C" {
// 0x80095FD0 (1528 bytes): fn_80095FD0
void fn_80095FD0() {
}
}

extern "C" {
// 0x800965C8 (860 bytes): fn_800965C8
void fn_800965C8() {
}
}

extern "C" {
// 0x80096924 (972 bytes): fn_80096924
void fn_80096924() {
}
}

extern "C" {
// 0x80096CF0 (4092 bytes): fn_80096CF0
void fn_80096CF0() {
}
}

extern "C" {
// 0x80097CEC (1200 bytes): fn_80097CEC
void fn_80097CEC() {
}
}

extern "C" {
// 0x8009819C (256 bytes): fn_8009819C
void fn_8009819C() {
}
}

extern "C" {
// 0x8009829C (2612 bytes): fn_8009829C
void fn_8009829C() {
}
}

extern "C" {
// 0x80098CD0 (1184 bytes): fn_80098CD0
void fn_80098CD0() {
}
}

extern "C" {
// 0x80099170 (1052 bytes): fn_80099170
void fn_80099170() {
}
}

extern "C" {
// 0x8009958C (1228 bytes): fn_8009958C
void fn_8009958C() {
}
}

extern "C" {
// 0x80099A58 (712 bytes): fn_80099A58
void fn_80099A58() {
}
}

extern "C" {
// 0x80099D20 (460 bytes): fn_80099D20
void fn_80099D20() {
}
}

extern "C" {
// 0x80099EEC (2900 bytes): Spawn__9CParticleFRC14CSpawnParticle
void Spawn__9CParticleFRC14CSpawnParticle() {
}
}

extern "C" {
// 0x8009AA40 (196 bytes): CountSiblings__9CParticleCFv
void CountSiblings__9CParticleCFv() {
}
}

extern "C" {
// 0x8009AB04 (2160 bytes): fn_8009AB04
void fn_8009AB04(void*, void*, void*, float) {
}
}

extern "C" {
// 0x8009B374 (1592 bytes): Setup_ParentAlign__9CParticleFv
void Setup_ParentAlign__9CParticleFv() {
}
}

extern "C" {
// 0x8009B9AC (1620 bytes): fn_8009B9AC
void fn_8009B9AC() {
}
}

extern "C" {
// 0x8009C000 (3904 bytes): fn_8009C000
void fn_8009C000() {
}
}

extern "C" {
// 0x8009CF40 (608 bytes): fn_8009CF40
void fn_8009CF40() {
}
}

extern "C" {
// 0x8009D1A0 (344 bytes): fn_8009D1A0
void fn_8009D1A0() {
}
}

extern "C" {
// 0x8009D2F8 (472 bytes): fn_8009D2F8
void fn_8009D2F8() {
}
}

extern "C" {
// 0x8009D4D0 (1724 bytes): fn_8009D4D0
void fn_8009D4D0() {
}
}

extern "C" {
// 0x8009DB8C (56 bytes): fn_8009DB8C
void fn_8009DB8C(int a, unsigned int b) {
    if (b != 0xFFFF)
        return;
    if (!a)
        return;
    float z = lbl_802653C0;
    lbl_80308248[0] = z;
    lbl_80308248[1] = z;
    lbl_80308248[2] = z;
}
}

extern "C" {
// 0x8009DBC4 (8 bytes): fn_8009DBC4
void fn_8009DBC4(int* self, int value) {
    self[47] = value;
}
}

extern "C" {
// 0x8009DBCC (40 bytes): fn_8009DBCC
void fn_8009DBCC(int* self, int on) {
    if (on)
        self[2] |= 0x10000;
    else
        self[2] &= ~0x10000;
}
}

extern "C" {
// 0x8009DBF4 (4 bytes): fn_8009DBF4
void fn_8009DBF4() {
}
}

extern "C" {
// 0x8009DBF8 (8 bytes): fn_8009DBF8
int fn_8009DBF8() {
    return 0;
}
}

extern "C" {
// 0x8009DC00 (8 bytes): fn_8009DC00
int fn_8009DC00() {
    return 0;
}
}

extern "C" {
// 0x8009DC08 (8 bytes): fn_8009DC08
int fn_8009DC08() {
    return 0;
}
}

extern "C" {
// 0x8009DC10 (8 bytes): fn_8009DC10
int fn_8009DC10() {
    return 0;
}
}

extern "C" {
// 0x8009DC18 (140 bytes): fn_8009DC18
void fn_8009DC18(void*, void*) {
}
}

// 0x8009DCA4 (224 bytes): CParticle::RemoveParticleReferences
void CParticle::RemoveParticleReferences() {
}

extern "C" {
// 0x8009DD84 (4 bytes): fn_8009DD84
void fn_8009DD84() {
}
}

extern "C" {
// 0x8009DD88 (8 bytes): fn_8009DD88
int fn_8009DD88() {
    return 1;
}
}

extern "C" {
// 0x8009DD90 (16 bytes): fn_8009DD90
void fn_8009DD90(int, int, int* value) {
    (*value)++;
}
}

extern "C" {
// 0x8009DDA0 (4 bytes): fn_8009DDA0
void fn_8009DDA0() {
}
}

extern "C" {
// 0x8009DDA4 (1216 bytes): fn_8009DDA4
void fn_8009DDA4() {
}
}

extern "C" {
// 0x8009E264 (52 bytes): fn_8009E264
void fn_8009E264(void* self) {
    VT3* vt = *(VT3**)((char*)self + 452);
    vt->fn((char*)self + vt->adj);
}
}

extern "C" {
// 0x8009E298 (4 bytes): fn_8009E298
void fn_8009E298() {
}
}

extern "C" {
// 0x8009E29C (144 bytes): SetEmitIndex__9CParticleFUi
void SetEmitIndex__9CParticleFUi() {
}
}

// 0x8009E32C (92 bytes): CParticle::AddVelocity
void CParticle::AddVelocity(Vec3* v) {
    Vec3* p = (Vec3*)((char*)this + 36);
    Vec3 t;
    t.x = p->x + v->x;
    t.y = p->y + v->y;
    t.z = p->z + v->z;
    *p = t;
}

extern "C" {
// 0x8009E388 (208 bytes): SetIsAlive__9CParticleFi
void SetIsAlive__9CParticleFi() {
}
}

extern "C" {
// 0x8009E458 (72 bytes): TellSwooshWeDied__9CParticleFv
void TellSwooshWeDied__9CParticleFv(void* self) {
    void* swoosh = *(void**)((char*)self + 280);
    if (swoosh) {
        void* system = *(void**)(*(char**)((char*)self + 72) + 104);
        SwooshWeDied__FP13CSwooshSystemP7CSwoosh(system, swoosh);
        *(int*)((char*)self + 280) = 0;
    }
}
}

extern "C" {
// 0x8009E4A0 (32 bytes): fn_8009E4A0
float* fn_8009E4A0(float* out, float a, float b, float c, float d) {
    float t0 = c * a;
    float t3 = c * b;
    float t2 = d * b + t0;
    float t4 = d * a - t3;
    out[1] = t2;
    out[0] = t4;
    return out;
}
}

extern "C" {
// 0x8009E4C0 (200 bytes): fn_8009E4C0
void fn_8009E4C0() {
}
}

extern "C" {
// 0x8009E588 (540 bytes): fn_8009E588
void fn_8009E588() {
}
}

extern "C" {
// 0x8009E7A4 (1000 bytes): fn_8009E7A4
void fn_8009E7A4() {
}
}

extern "C" {
// 0x8009EB8C (432 bytes): fn_8009EB8C
void fn_8009EB8C() {
}
}

extern "C" {
// 0x8009ED3C (532 bytes): fn_8009ED3C
void fn_8009ED3C() {
}
}

extern "C" {
// 0x8009EF50 (532 bytes): fn_8009EF50
void fn_8009EF50() {
}
}

extern "C" {
// 0x8009F164 (104 bytes): fn_8009F164
void fn_8009F164(void*, A64* dst, A64* src) {
    *dst = *src;
}
}

extern "C" {
// 0x8009F1CC (112 bytes): fn_8009F1CC
void fn_8009F1CC(void* self, A64* dst) {
    A64* src = (A64*)(*(char**)((char*)self + 448) + 24);
    *dst = *src;
}
}

extern "C" {
// 0x8009F23C (112 bytes): fn_8009F23C
void fn_8009F23C(void* self, A64* dst) {
    A64* src = (A64*)(*(char**)((char*)self + 448) + 24);
    *dst = *src;
}
}

extern "C" {
// 0x8009F2AC (140 bytes): fn_8009F2AC
void fn_8009F2AC() {
}
}

extern "C" {
// 0x8009F338 (104 bytes): fn_8009F338
void fn_8009F338(void*, A64* dst, A64* src) {
    *dst = *src;
}
}

extern "C" {
// 0x8009F3A0 (40 bytes): fn_8009F3A0
float* fn_8009F3A0(float* out, void* owner) {
    float* src = (float*)(*(char**)((char*)owner + 72) + 2704);
    float x = src[12];
    float y = src[13];
    float z = src[14];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
}

extern "C" {
// 0x8009F3C8 (72 bytes): fn_8009F3C8
int fn_8009F3C8(void* self) {
    char* p = *(char**)((char*)self + 76);
    if (p) {
        VT5* vt = *(VT5**)(p + 452);
        return vt->fn(p + vt->adj);
    }
    return 0;
}
}

// 0x8009F410 (12 bytes): CParticle::Level
int CParticle::Level() {
    return *(int*)(*(char**)((char*)this + 72) + 2696);
}

extern "C" {
// 0x8009F41C (160 bytes): fn_8009F41C
void fn_8009F41C() {
}
}

extern "C" {
// 0x8009F4BC (160 bytes): fn_8009F4BC
void fn_8009F4BC() {
}
}

extern "C" {
// 0x8009F55C (36 bytes): fn_8009F55C
int fn_8009F55C(CParticle* self) {
    return *(int*)((char*)GetRoot__9CParticleCFv(self) + 480);
}
}

// 0x8009F580 (48 bytes): CParticle::SetTrackingId
void CParticle::SetTrackingId(int id) {
    *(int*)((char*)GetRoot__9CParticleCFv(this) + 480) = id;
}

extern "C" {
// 0x8009F5B0 (56 bytes): GetRoot__9CParticleCFv
CParticle* GetRoot__9CParticleCFv(const CParticle* self) {
    CParticle* root = *(CParticle**)((const char*)self + 76);
    if (!root)
        return (CParticle*)self;
    while (*(CParticle**)((char*)root + 76))
        root = *(CParticle**)((char*)root + 76);
    return root;
}
}

extern "C" {
// 0x8009F5E8 (2316 bytes): fn_8009F5E8
void fn_8009F5E8() {
}
}

extern "C" {
// 0x8009FEF4 (120 bytes): fn_8009FEF4
void fn_8009FEF4(void* self, void* a, void* b) {
    if (*(void**)((char*)self + 444) == 0) {
        void* obj = fn_80080D24(__nw__19CGameClassAllocatorUi(24));
        if (*(void**)((char*)self + 444))
            fn_80080D74(*(void**)((char*)self + 444), 3);
        *(void**)((char*)self + 444) = obj;
    }
    fn_8007F2B4(*(void**)((char*)self + 444), a, b, 1);
}
}

extern "C" {
// 0x8009FF6C (68 bytes): fn_8009FF6C
void fn_8009FF6C(void* self, int x) {
    void* p = *(void**)((char*)self + 444);
    if (p)
        fn_80080D74(p, 3);
    *(int*)((char*)self + 444) = x;
}
}

extern "C" {
// 0x8009FFB0 (44 bytes): fn_8009FFB0
void fn_8009FFB0() {
    fn_8009DB8C(1, 0xFFFF);
}
}

extern "C" {
// 0x8009FFDC (264 bytes): fn_8009FFDC
void fn_8009FFDC() {
}
}

extern "C" {
// 0x800A00E4 (2080 bytes): Evaluate__23CParticleFormulaHandlerFPCcPi
void Evaluate__23CParticleFormulaHandlerFPCcPi() {
}
}

extern "C" {
// 0x800A0904 (392 bytes): InitializeLookups__Fv
void InitializeLookups__Fv() {
}
}

extern "C" {
// 0x800A0A8C (2028 bytes): add_operator__Fc
void add_operator__Fc() {
}
}

extern "C" {
// 0x800A1278 (52 bytes): add_value__Ff
void add_value__Ff(float v) {
    if (_current_valid) {
        _evaluate_error = 1;
        return;
    }
    _current_val = v;
    _current_valid = 1;
}
}

extern "C" {
// 0x800A12AC (388 bytes): __ct__15CParticleSystemFv
void __ct__15CParticleSystemFv() {
}
}

extern "C" {
// 0x800A1430 (576 bytes): fn_800A1430
void fn_800A1430() {
}
}

extern "C" {
// 0x800A1670 (472 bytes): Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi
void Initialise__15CParticleSystemFP10CEffectSysP13CSwooshSystemP13CLoadParticleP20CRenderParticleTableP6CLevelfUiUi() {
}
}

extern "C" {
// 0x800A1848 (272 bytes): fn_800A1848
void fn_800A1848() {
}
}

extern "C" {
// 0x800A1958 (2008 bytes): Spawn__15CParticleSystemFRC14CSpawnParticle
void Spawn__15CParticleSystemFRC14CSpawnParticle() {
}
}

extern "C" {
// 0x800A2130 (484 bytes): fn_800A2130
void fn_800A2130() {
}
}

extern "C" {
// 0x800A2314 (496 bytes): fn_800A2314
void fn_800A2314() {
}
}

extern "C" {
// 0x800A2504 (496 bytes): fn_800A2504
void fn_800A2504() {
}
}

extern "C" {
// 0x800A26F4 (424 bytes): fn_800A26F4
void fn_800A26F4() {
}
}

extern "C" {
// 0x800A289C (424 bytes): fn_800A289C
void fn_800A289C() {
}
}

extern "C" {
// 0x800A2A44 (804 bytes): fn_800A2A44
void fn_800A2A44() {
}
}

extern "C" {
// 0x800A2D68 (388 bytes): fn_800A2D68
void fn_800A2D68() {
}
}

// 0x800A2EEC (476 bytes): CParticleSystem::Render
void CParticleSystem::Render() {
}

extern "C" {
// 0x800A30C8 (128 bytes): SpawnPrioritySetDeclineRange__15CParticleSystemFiff
void SpawnPrioritySetDeclineRange__15CParticleSystemFiff() {
}
}

extern "C" {
// 0x800A3148 (152 bytes): fn_800A3148
void fn_800A3148() {
}
}

extern "C" {
// 0x800A31E0 (160 bytes): fn_800A31E0
void fn_800A31E0() {
}
}

extern "C" {
// 0x800A3280 (100 bytes): fn_800A3280
void fn_800A3280(void* self) {
    char* p = *(char**)((char*)self + 17048);
    while (p) {
        char* cur = p;
        p = *(char**)(p + 424);
        VT7* vt = *(VT7**)(cur + 452);
        vt->fn(cur + vt->adj);
    }
    *(void**)((char*)self + 17048) = 0;
}
}

extern "C" {
// 0x800A32E4 (44 bytes): AddToRootList__15CParticleSystemFP9CParticle
void AddToRootList__15CParticleSystemFP9CParticle(void* self, void* particle) {
    if (*(int*)((char*)particle + 76))
        return;
    void* head = *(void**)((char*)self + 17048);
    if (head)
        *(void**)((char*)head + 420) = particle;
    *(void**)((char*)particle + 424) = *(void**)((char*)self + 17048);
    *(void**)((char*)self + 17048) = particle;
}
}

extern "C" {
// 0x800A3310 (212 bytes): AddToPriorityList__15CParticleSystemFP9CParticle
void AddToPriorityList__15CParticleSystemFP9CParticle() {
}
}

extern "C" {
// 0x800A33E4 (160 bytes): AddToRenderList__15CParticleSystemFP9CParticle
void AddToRenderList__15CParticleSystemFP9CParticle() {
}
}

// 0x800A3484 (32 bytes): CParticleSystem::ParticlesIn2ndRenderStage
int CParticleSystem::ParticlesIn2ndRenderStage() {
    return *(int*)((char*)this + 14736) != (int)((char*)this + 16576);
}

// 0x800A34A4 (112 bytes): CParticleSystem::RemoveListOne
void CParticleSystem::RemoveListOne(void* node) {
    void* a = *(void**)((char*)node + 428);
    void* b = *(void**)((char*)node + 432);
    *(void**)((char*)a + 432) = b;
    *(void**)((char*)b + 428) = a;
    *(void**)((char*)node + 428) = 0;
    *(void**)((char*)node + 432) = 0;
    *(int*)((char*)this + 32) -= 1;
    void* c = *(void**)((char*)node + 436);
    if (c) {
        void* d = *(void**)((char*)node + 440);
        *(void**)((char*)c + 440) = d;
        *(void**)((char*)d + 436) = c;
        *(void**)((char*)node + 436) = 0;
        *(void**)((char*)node + 440) = 0;
    }
    if (*(void**)((char*)this + 17048) == node)
        *(void**)((char*)this + 17048) = *(void**)((char*)node + 424);
}

// 0x800A3514 (32 bytes): CParticleSystem::SetCullingMode
void CParticleSystem::SetCullingMode(int mode, float a, float b, float c, float d) {
    *(int*)((char*)this + 17148) = 0;
    *(int*)((char*)this + 17152) = mode;
    *(float*)((char*)this + 17156) = a;
    *(float*)((char*)this + 17160) = b;
    *(float*)((char*)this + 17164) = c;
    *(float*)((char*)this + 17168) = d;
}

extern "C" {
// 0x800A3534 (12 bytes): fn_800A3534
float fn_800A3534() {
    return lbl_80265910;
}
}

// 0x800A3540 (68 bytes): CParticleSystem::RenderOneTable
void CParticleSystem::RenderOneTable() {
    fn_801F7DBC(*(void**)((char*)this + 112), *(void**)((char*)this + 92), *(void**)((char*)this + 96), *(void**)((char*)this + 100));
    fn_800A5220(*(void**)((char*)this + 112));
}

// 0x800A3584 (120 bytes): CParticleSystem::SortParticleRenderTable
void CParticleSystem::SortParticleRenderTable() {
}

extern "C" {
// 0x800A35FC (668 bytes): fn_800A35FC
void fn_800A35FC() {
}
}

extern "C" {
// 0x800A3898 (488 bytes): fn_800A3898
void fn_800A3898() {
}
}

extern "C" {
// 0x800A3A80 (612 bytes): NewEmitterSimple__21CParticleSystemMemoryFv
void NewEmitterSimple__21CParticleSystemMemoryFv() {
}
}

extern "C" {
// 0x800A3CE4 (592 bytes): fn_800A3CE4
void fn_800A3CE4() {
}
}

extern "C" {
// 0x800A3F34 (592 bytes): NewEmitter__21CParticleSystemMemoryFv
void NewEmitter__21CParticleSystemMemoryFv() {
}
}

extern "C" {
// 0x800A4184 (304 bytes): fn_800A4184
void fn_800A4184() {
}
}

extern "C" {
// 0x800A42B4 (364 bytes): fn_800A42B4
void fn_800A42B4() {
}
}

extern "C" {
// 0x800A4420 (280 bytes): fn_800A4420
void fn_800A4420() {
}
}

extern "C" {
// 0x800A4538 (52 bytes): fn_800A4538
void fn_800A4538(int** self) {
    for (int* p = self[0]; p < self[1]; ++p)
        *p = 0;
    self[2] = (int*)-1;
}
}

extern "C" {
// 0x800A456C (112 bytes): FindBuffer__24CParticleSystemMemoryMapFi
void FindBuffer__24CParticleSystemMemoryMapFi() {
}
}

extern "C" {
// 0x800A45DC (92 bytes): __ct__21CParticleSystemMemoryFv
void* __ct__21CParticleSystemMemoryFv(void* self) {
    *(int*)((char*)self + 284) = 0;
    *(int*)((char*)self + 184) = 1;
    *(int*)((char*)self + 176) = 0;
    *(int*)((char*)self + 168) = 0;
    *(int*)((char*)self + 172) = 0;
    *(int*)((char*)self + 164) = 0;
    *(int*)((char*)self + 180) = 1;
    *(int*)((char*)self + 188) = 0;
    *(int*)((char*)self + 192) = 0;
    *(int*)((char*)self + 196) = 0;
    *(int*)((char*)self + 200) = 0;
    *(int*)((char*)self + 204) = 0;
    *(int*)((char*)self + 208) = 0;
    *(int*)((char*)self + 260) = 0;
    *(int*)((char*)self + 264) = 0;
    *(int*)((char*)self + 268) = 0;
    *(int*)((char*)self + 272) = 0;
    *(int*)((char*)self + 276) = 0;
    *(int*)((char*)self + 280) = 0;
    return self;
}
}

extern "C" {
// 0x800A4638 (40 bytes): fn_800A4638
void fn_800A4638(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x800A4660 (8 bytes): fn_800A4660
int fn_800A4660(int* self) {
    return self[48];
}
}

extern "C" {
// 0x800A4668 (164 bytes): fn_800A4668
void fn_800A4668() {
}
}

extern "C" {
// 0x800A470C (40 bytes): fn_800A470C
void fn_800A470C(void* self, int n) {
    if (n > 0) {
        *(int*)((char*)self + 172) = n;
        *(int*)((char*)self + 168) = 1;
    } else {
        *(int*)((char*)self + 168) = 0;
        *(int*)((char*)self + 172) = 0;
    }
}
}

extern "C" {
// 0x800A4734 (240 bytes): fn_800A4734
void fn_800A4734() {
}
}

extern "C" {
// 0x800A4824 (216 bytes): fn_800A4824
void fn_800A4824() {
}
}

extern "C" {
// 0x800A48FC (240 bytes): fn_800A48FC
void fn_800A48FC() {
}
}

extern "C" {
// 0x800A49EC (324 bytes): fn_800A49EC
void fn_800A49EC() {
}
}

// 0x800A4B30 (356 bytes): CRenderParticleTable::AttachEntry
void CRenderParticleTable::AttachEntry() {
}

// 0x800A4C94 (324 bytes): CRenderParticleTable::HashSort
void CRenderParticleTable::HashSort() {
}

extern "C" {
// 0x800A4DD8 (236 bytes): fn_800A4DD8
void fn_800A4DD8() {
}
}

extern "C" {
// 0x800A4EC4 (364 bytes): fn_800A4EC4
void fn_800A4EC4() {
}
}

extern "C" {
// 0x800A5030 (496 bytes): fn_800A5030
void fn_800A5030() {
}
}

extern "C" {
// 0x800A5220 (240 bytes): fn_800A5220
void fn_800A5220() {
}
}

extern "C" {
// 0x800A5310 (160 bytes): fn_800A5310
void fn_800A5310() {
}
}

extern "C" {
// 0x800A53B0 (344 bytes): fn_800A53B0
void fn_800A53B0() {
}
}

// 0x800A5508 (124 bytes): CRenderParticleTable::__ct
void CRenderParticleTable::__ct() {
}

extern "C" {
// 0x800A5584 (100 bytes): fn_800A5584
void fn_800A5584(void* self, int flags) {
    fn_800A5668(self);
    fn_80236C20((char*)self + 40, 2);
    fn_80237A80((char*)self + 20, 2);
    fn_802379DC((char*)self + 4, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x800A55E8 (128 bytes): fn_800A55E8
void fn_800A55E8() {
}
}

extern "C" {
// 0x800A5668 (68 bytes): fn_800A5668
void fn_800A5668(void* self) {
    void* p = *(void**)((char*)self + 60);
    if (p)
        __dt__8CPosTypeFv(p);
    *(void**)((char*)self + 60) = 0;
    *(void**)((char*)self + 64) = 0;
}
}

extern "C" {
// 0x800A56AC (124 bytes): fn_800A56AC
void fn_800A56AC(void* self, int n) {
    void* p = fn_801386E4(n * 8, lbl_80265A98, 0);
    *(void**)((char*)self + 60) = p;
    if (p) {
        *(int*)((char*)self + 68) = n;
        int* q = (int*)p;
        int* end = (int*)((char*)p + n * 8);
        while (q < end) {
            *q = 0;
            q += 2;
        }
        *(void**)((char*)self + 64) = p;
    }
}
}

extern "C" {
// 0x800A5728 (128 bytes): fn_800A5728
void fn_800A5728() {
}
}

extern "C" {
// 0x800A57A8 (40 bytes): fn_800A57A8
int fn_800A57A8(void* a, void* b) {
    float fa = *(float*)((char*)a + 4);
    float fb = *(float*)((char*)b + 4);
    if (fa < fb)
        return 1;
    if (fa > fb)
        return -1;
    return 0;
}
}

extern "C" {
// 0x800A57D0 (76 bytes): fn_800A57D0
void fn_800A57D0() {
}
}

// 0x800A581C (12 bytes): CRenderSwooshTable::Clear
void CRenderSwooshTable::Clear() {
    *reinterpret_cast<unsigned int*>(this) = 0;
}

extern "C" {
// 0x800A5828 (56 bytes): fn_800A5828
int fn_800A5828(S800A5828* self) {
    return self->x > ((self->end - self->begin) / 88 - 2);
}
}

extern "C" {
// 0x800A5860 (20 bytes): __ct__15CSimpleParticleFv
int* __ct__15CSimpleParticleFv(int* self) {
    self[2] &= ~0x40000000;
    return self;
}
}

extern "C" {
// 0x800A5874 (40 bytes): fn_800A5874
void fn_800A5874(void* self, int flags) {
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x800A589C (32 bytes): fn_800A589C
void fn_800A589C(void* self) {
    fn_800A9968(self);
}
}

extern "C" {
// 0x800A58BC (32 bytes): SwooshWeDied__FP13CSwooshSystemP7CSwoosh
void SwooshWeDied__FP13CSwooshSystemP7CSwoosh(void* sys, void* swoosh) {
    ObDied__13CSwooshSystemFP7CSwoosh(sys, swoosh);
}
}

extern "C" {
// 0x800A58DC (256 bytes): fn_800A58DC
void fn_800A58DC() {
}
}

extern "C" {
// 0x800A59DC (376 bytes): fn_800A59DC
void fn_800A59DC() {
}
}

// 0x800A5B54 (1024 bytes): CSwooshManager::LoadSwooshDefinitions
void CSwooshManager::LoadSwooshDefinitions() {
}

extern "C" {
// 0x800A5F54 (64 bytes): fn_800A5F54
void* fn_800A5F54(void* self) {
    char tmp[8];
    fn_80239150((char*)self + 4, tmp);
    *(int*)self = 0;
    return self;
}
}

extern "C" {
// 0x800A5F94 (76 bytes): fn_800A5F94
void fn_800A5F94(void* self, int flags) {
    fn_800A5FE0(self);
    fn_8023920C((char*)self + 4, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x800A5FE0 (108 bytes): fn_800A5FE0
void fn_800A5FE0(void* self) {
}
}

extern "C" {
// 0x800A604C (168 bytes): fn_800A604C
void fn_800A604C() {
}
}

extern "C" {
// 0x800A60F4 (128 bytes): fn_800A60F4
void fn_800A60F4() {
}
}

// 0x800A6174 (420 bytes): CSwooshSystem::Advance
void CSwooshSystem::Advance() {
}

extern "C" {
// 0x800A6318 (536 bytes): fn_800A6318
void fn_800A6318() {
}
}

extern "C" {
// 0x800A6530 (2908 bytes): fn_800A6530
void fn_800A6530() {
}
}

extern "C" {
// 0x800A708C (340 bytes): fn_800A708C
void fn_800A708C() {
}
}

extern "C" {
// 0x800A71E0 (376 bytes): GetNormal__7CSwooshFiRC7vector3R7vector3
void GetNormal__7CSwooshFiRC7vector3R7vector3() {
}
}

extern "C" {
// 0x800A7358 (1172 bytes): CalcNewPoint__7CSwooshFR8CPosTypefi
void CalcNewPoint__7CSwooshFR8CPosTypefi() {
}
}

extern "C" {
// 0x800A77EC (736 bytes): fn_800A77EC
void fn_800A77EC() {
}
}

extern "C" {
// 0x800A7ACC (400 bytes): DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3
void DropInNewPoint__7CSwooshFfRC7vector3fRC7vector3() {
}
}

extern "C" {
// 0x800A7C5C (656 bytes): fn_800A7C5C
void fn_800A7C5C() {
}
}

extern "C" {
// 0x800A7EEC (300 bytes): fn_800A7EEC
void fn_800A7EEC() {
}
}

extern "C" {
// 0x800A8018 (604 bytes): fn_800A8018
void fn_800A8018() {
}
}

extern "C" {
// 0x800A8274 (1472 bytes): RotateShape__7CSwooshFR8CPosType
void RotateShape__7CSwooshFR8CPosType() {
}
}

extern "C" {
// 0x800A8834 (544 bytes): fn_800A8834
void fn_800A8834() {
}
}

extern "C" {
// 0x800A8A54 (552 bytes): fn_800A8A54
void fn_800A8A54() {
}
}

extern "C" {
// 0x800A8C7C (756 bytes): fn_800A8C7C
void fn_800A8C7C() {
}
}

extern "C" {
// 0x800A8F70 (488 bytes): fn_800A8F70
void fn_800A8F70() {
}
}

extern "C" {
// 0x800A9158 (724 bytes): fn_800A9158
void fn_800A9158() {
}
}

extern "C" {
// 0x800A942C (884 bytes): fn_800A942C
void fn_800A942C() {
}
}

extern "C" {
// 0x800A97A0 (124 bytes): fn_800A97A0
void fn_800A97A0() {
}
}

extern "C" {
// 0x800A981C (100 bytes): fn_800A981C
void* fn_800A981C(void* self, int a, int b, int c, float f) {
    char tmp[16];
    fn_80239610((char*)self + 96, tmp);
    fn_800A8018();
    *(int*)((char*)self + 4) = a;
    *(int*)((char*)self + 16) = b;
    *(int*)((char*)self + 20) = c;
    *(float*)((char*)self + 12) = f;
    return self;
}
}

extern "C" {
// 0x800A9880 (76 bytes): fn_800A9880
void fn_800A9880(void* self, int flags) {
    fn_800A98D4(self);
    fn_802396CC((char*)self + 96, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x800A98CC (8 bytes): CSwooshSystem::Initialise
void CSwooshSystem::Initialise(int value) {
    *(int*)((char*)this + 24) = value;
}

extern "C" {
// 0x800A98D4 (148 bytes): fn_800A98D4
void fn_800A98D4() {
}
}

extern "C" {
// 0x800A9968 (140 bytes): fn_800A9968
void fn_800A9968() {
}
}

extern "C" {
// 0x800A99F4 (148 bytes): ObDied__13CSwooshSystemFP7CSwoosh
void ObDied__13CSwooshSystemFP7CSwoosh() {
}
}

extern "C" {
// 0x800A9A88 (272 bytes): fn_800A9A88
void fn_800A9A88() {
}
}

extern "C" {
// 0x800A9B98 (340 bytes): fn_800A9B98
void fn_800A9B98() {
}
}

extern "C" {
// 0x800A9CEC (452 bytes): fn_800A9CEC
void fn_800A9CEC() {
}
}

extern "C" {
// 0x800A9EB0 (44 bytes): fn_800A9EB0
void fn_800A9EB0() {
    fn_800A97A0(1, 0xFFFF);
}
}

extern "C" {
// 0x800A9EDC (336 bytes): fn_800A9EDC
void fn_800A9EDC(void*, int, int) {
}
}

extern "C" {
// 0x800AA02C (608 bytes): fn_800AA02C
void fn_800AA02C() {
}
}

extern "C" {
// 0x800AA28C (88 bytes): fn_800AA28C
void fn_800AA28C(void* self, int flags) {
    *(void**)((char*)self + 20) = (void*)lbl_802AA648;
    fn_800AA558(self);
    *(void**)((char*)self + 20) = (void*)lbl_802AA6B0;
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x800AA2E4 (76 bytes): fn_800AA2E4
void fn_800AA2E4() {
    void** slot = &_gAnimResourceManager;
    void* p = __nw__FUi(80);
    p = fn_800AA388(p, lbl_803097F4);
    *slot = p;
    *(void**)((char*)p + 48) = (void*)fn_800AC0FC;
}
}

extern "C" {
// 0x800AA330 (88 bytes): fn_800AA330
void fn_800AA330() {
    void** slot = &_gAnimResourceManager;
    char* p = (char*)*slot;
    if (p) {
        VT* vt = *(VT**)(p + 72);
        vt->fn(p + vt->adj, 3);
    }
    *slot = 0;
}
}

extern "C" {
// 0x800AA388 (88 bytes): fn_800AA388
void* fn_800AA388(void* self, void* arg) {
    fn_80239928(self, arg, 1000, (void*)fn_800A9EDC);
    *(void**)((char*)self + 72) = (void*)lbl_802AA608;
    void* p = __nwa__FUiPCci(40960);
    *(void**)((char*)self + 76) = p;
    return self;
}
}

extern "C" {
// 0x800AA3E0 (84 bytes): fn_800AA3E0
void fn_800AA3E0(void* self, void* arg) {
    *(void**)((char*)self + 72) = (void*)lbl_802AA608;
    void* p = *(void**)((char*)self + 76);
    if (p)
        __builtin_vec_delete(p);
    fn_80239ABC(self, arg);
}
}

extern "C" {
// 0x800AA434 (188 bytes): fn_800AA434
void fn_800AA434(void* self, int a, char* filename) {
    int result = 0;
    void* file = _STDIO_Open(filename, lbl_802662A8);
    int len = _STDIO_FileLength(file);
    char* buf = filename;
    if (len <= 40960) {
        buf = *(char**)((char*)self + 76);
        result = lbl_802A6738(file, buf, len);
    }
    _STDIO_Close(file);
    fn_800A9EDC(buf, result, a);
}
}

extern "C" {
// 0x800AA4F0 (104 bytes): fn_800AA4F0
int fn_800AA4F0(int** self, int size) {
    if (*self == 0) {
        int n = (size + 31) & ~31;
        *self = (int*)fn_80143708(n, 0, lbl_802662B4, 0);
    }
    return *self != 0;
}
}

extern "C" {
// 0x800AA558 (144 bytes): fn_800AA558
void fn_800AA558(void* self_) {
    char** self = (char**)self_;
    if (self[0]) {
        GCNFreeSPUMemory((VAGMEM*)self[0]);
        self[0] = 0;
    }
    char* arr = *(char**)((char*)self + 24);
    if (arr) {
        char* p = arr + *(int*)(arr - 8) * 88;
        while (*(char**)((char*)self + 24) != p) {
            p -= 88;
            fn_800F90F4(p, 0);
        }
        __builtin_vec_delete(*(char**)((char*)self + 24) - 8);
        *(char**)((char*)self + 24) = 0;
    }
}
}

extern "C" {
// 0x800AA5E8 (124 bytes): fn_800AA5E8
int fn_800AA5E8(void* self_, int count) {
    char** self = (char**)self_;
    char* p = (char*)__nwa__FUiPCci(count * 88 + 8) + 8;
    ((int*)p)[-2] = count;
    char* cur = p;
    int i = count;
    while (i--) {
        fn_800F9048(cur);
        cur += 88;
    }
    self[6] = p;
    return p != 0;
}
}

// 0x800AA664 (604 bytes): CGeometryResourceManager::AsyncCallback
void CGeometryResourceManager::AsyncCallback() {
}

extern "C" {
// 0x800AA8C0 (88 bytes): fn_800AA8C0
void fn_800AA8C0() {
    void** slot = &lbl_802A6280;
    void* p = __nw__FUi(116);
    p = fn_800AA9AC(p, lbl_803097F4);
    int v = *(int*)((char*)p + 40);
    *slot = p;
    lbl_802A7E48 = v;
    *(void**)((char*)p + 48) = (void*)fn_800AC014;
}
}

extern "C" {
// 0x800AA918 (88 bytes): fn_800AA918
void fn_800AA918() {
    void** slot = &lbl_802A6280;
    char* p = (char*)*slot;
    if (p) {
        VT* vt = *(VT**)(p + 72);
        vt->fn(p + vt->adj, 3);
    }
    *slot = 0;
}
}

extern "C" {
// 0x800AA970 (60 bytes): fn_800AA970
void fn_800AA970(void* a, int b, void* c) {
    fn_8023A9A4(lbl_802A6280, a, b, c);
}
}

extern "C" {
// 0x800AA9AC (120 bytes): fn_800AA9AC
void* fn_800AA9AC(void* self, void* arg) {
    fn_8023A1E4(self, arg, 1000, (void*)CGeometryResourceManager::AsyncCallback);
    char tmp1;
    char tmp2;
    *(void**)((char*)self + 72) = (void*)lbl_802AA6D8;
    fn_8023AA68((char*)self + 76, &tmp1);
    fn_8023ABDC((char*)self + 96, &tmp2);
    fn_8023AAA0((char*)self + 76);
    fn_8023AC14((char*)self + 96);
    return self;
}
}

extern "C" {
// 0x800AAA24 (92 bytes): fn_800AAA24
void fn_800AAA24(void* self, void* arg) {
    *(void**)((char*)self + 72) = (void*)lbl_802AA6D8;
    fn_8023ACA8((char*)self + 96, 2);
    fn_8023AB34((char*)self + 76, 2);
    fn_8023A378(self, arg);
}
}

extern "C" {
// 0x800AAA80 (292 bytes): fn_800AAA80
void fn_800AAA80() {
}
}

extern "C" {
// 0x800AABA4 (184 bytes): fn_800AABA4
void fn_800AABA4() {
}
}

extern "C" {
// 0x800AAC5C (216 bytes): fn_800AAC5C
void fn_800AAC5C() {
}
}

extern "C" {
// 0x800AAD34 (20 bytes): fn_800AAD34
int* fn_800AAD34(int* self, int a, int b, char c) {
    self[0] = a;
    self[1] = b;
    ((char*)self)[8] = c;
    return self;
}
}

extern "C" {
// 0x800AAD48 (20 bytes): fn_800AAD48
int* fn_800AAD48(int* self) {
    self[0] = 0;
    ((char*)self)[8] = 0;
    return self;
}
}

extern "C" {
// 0x800AAD5C (84 bytes): fn_800AAD5C
void fn_800AAD5C(void* a, void* b, int c, int* out) {
    int tmp = 0;
    int r = fn_801F787C(a, b, c, &tmp);
    char* obj = (char*)lbl_802A6280;
    char* sub = *(char**)(obj + 40);
    VT2* vt = *(VT2**)(sub + 20);
    vt->fn(sub + vt->adj, r);
}
}

extern "C" {
// 0x800AADB0 (260 bytes): fn_800AADB0
void fn_800AADB0() {
}
}

extern "C" {
// 0x800AAEB4 (204 bytes): fn_800AAEB4
void fn_800AAEB4() {
}
}

extern "C" {
// 0x800AAF80 (268 bytes): fn_800AAF80
void fn_800AAF80() {
}
}

extern "C" {
// 0x800AB08C (312 bytes): fn_800AB08C
void fn_800AB08C() {
}
}

extern "C" {
// 0x800AB1C4 (512 bytes): fn_800AB1C4
void fn_800AB1C4() {
}
}

extern "C" {
// 0x800AB3C4 (8 bytes): fn_800AB3C4
int fn_800AB3C4(int* self) {
    return self[14];
}
}

extern "C" {
// 0x800AB3CC (8 bytes): fn_800AB3CC
int fn_800AB3CC(int* self) {
    return self[15];
}
}

extern "C" {
// 0x800AB3D4 (176 bytes): fn_800AB3D4
void fn_800AB3D4() {
}
}

extern "C" {
// 0x800AB484 (184 bytes): fn_800AB484
void fn_800AB484() {
}
}

extern "C" {
// 0x800AB53C (180 bytes): fn_800AB53C
void fn_800AB53C() {
}
}

extern "C" {
// 0x800AB5F0 (256 bytes): fn_800AB5F0
void fn_800AB5F0() {
}
}

extern "C" {
// 0x800AB6F0 (128 bytes): fn_800AB6F0
void fn_800AB6F0() {
}
}

extern "C" {
// 0x800AB770 (136 bytes): fn_800AB770
void fn_800AB770() {
}
}

extern "C" {
// 0x800AB7F8 (40 bytes): fn_800AB7F8
void fn_800AB7F8(void* self, int arg) {
    fn_800AB820(self, 0, arg);
}
}

extern "C" {
// 0x800AB820 (288 bytes): fn_800AB820
void fn_800AB820() {
}
}

extern "C" {
// 0x800AB940 (260 bytes): fn_800AB940
void fn_800AB940() {
}
}

extern "C" {
// 0x800ABA44 (8 bytes): fn_800ABA44
int fn_800ABA44(int unused, int value) {
    return value;
}
}

extern "C" {
// 0x800ABA4C (8 bytes): fn_800ABA4C
int fn_800ABA4C(int unused, int value) {
    return value;
}
}

extern "C" {
// 0x800ABA54 (60 bytes): fn_800ABA54
void fn_800ABA54(void* self, void* arg) {
    char* p = *(char**)((char*)self + 32);
    VT4* vt = *(VT4**)(p + 20);
    vt->fn(p + vt->adj, *(void**)((char*)arg + 8));
}
}

extern "C" {
// 0x800ABA90 (60 bytes): fn_800ABA90
void fn_800ABA90(void* self, void* arg) {
    char* p = *(char**)((char*)self + 36);
    VT4* vt = *(VT4**)(p + 20);
    vt->fn(p + vt->adj, *(void**)((char*)arg + 8));
}
}
