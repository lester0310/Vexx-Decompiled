// Enemies respawner / tracker / player-proxy unit.
//
// Retail: 0x801E4414 - 0x801E6E30 (73 functions).
// CCreatureRespawner, CTracker and CPlayerProxy are CActor-derived in
// retail; their bodies are written here with raw offsets into the actor
// block (vptr at +608), as in other matched units.
struct Vector3 {
    float x, y, z;
};

extern "C" {
void* __nw__FUi(unsigned int);
void __ct__6CActorFv_800BA1C4(void*);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void __dt__6CActorFv(void*, void*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void SetPosition__6CActorFRC7vector3(void*, const void*);
void Setup__6CActorFv(void*);
void Update__6CActorFf(void*, float);
void WorldPosition__6CActorCFRC7vector3(void*, void*, const Vector3&);
const float* fn_0x8022DBB4(const float*, const float*);
int BBoxInView__4viewFRC7vector3RC7vector3(void*, const void*, void*);
void* Camera__6CLevelCFi(int, int);
void Reduce__19CActorList_6CActor_Fv(void*);
void* Refresh__6CActorCFv(void*);
void UnscaledWorldDirection__6CActorCFRC7vector3(void*, void*, const Vector3*);
void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void*, const char*, void*, int, Vector3*);
void SetNumberOfReincarnationsLeft__8CCreatureFi(void*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, const void*);
void fn_801CF8A4(void*, void*);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void* fn_801E4518(void*, void*);
void* ParseProperty__6CActorFR15CTextFileParser(void*, void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
float x_frand__Fff(float, float);
void* __ct__Q210CGenerator11CSpawnedSetFv(void*);
int Generate__10CGeneratorFv(char*);
int fn_802557C0(void*, void*);
void fn_80255644(void*, void*);
void fn_80255538(void*, void*);
void StartCountdown__10CGeneratorFi(void*, int);
void Initialize__8CTracker(void*);
void Initialize__12CPlayerProxy(void*);
void SetCollides__6CActorFi(void*, int);
void SetRendered__6CActorFi(void*, int);
void* Player__11CJinxedGameCFv(void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void FirstActorByName__10CActorTreeCFPCc(void*, void*, const char*, ...);
void* TopmostLevel__5CGameCFUiii(void*, int, int, int);
void* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void* fn_80081104(void*, int);
void* JoystickIsActive__6CActorCFv(void*);
void* Joystick__6CActorFv(void*);
float fn_800863AC(void*, int);
void* DrivingMachinePart__6CActorCFv(void*);
void* FindMachineConnection__6CActorCFP6CActor(void*, void*);
void GetHotPoint__6CActorCFiR7matrix4(void*, int, void*);
void SetObjectToWorld__6CActorFRC7matrix4(void*, void*);
void Render__6CActorFv(void*);
void HandlePlayedSound__6CActorFRC10CSoundInfoiii(void*, void*, int);
void TurnOff__6CActorFv(void*);
void TurnOn__6CActorFv(void*);
void SetMode__6CActorFii(void*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
void* SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void* __ct__13CScreenSpriteFi(void*, int);
void fn_800D6450(void*, int);
int fn_8013B95C(void*, void*);
extern void* _g_JinxedGame;
extern void* _g_Game;
extern char lbl_802CE608[];
extern char lbl_802CF580[];
extern char lbl_802CF268[];
extern char lbl_802CE920[];
extern void* m_EmptyData__Q25x_std6string;
extern const float lbl_80286938;
extern const float lbl_80286B34;
extern const float lbl_8028693C;
extern float lbl_80286B2C;
extern const char lbl_802869FC[];
extern const float lbl_80286B30;
extern const float lbl_80286B38;
extern const float lbl_80286B3C;
extern const float lbl_80286B40;
extern const float lbl_80286B44;
extern const float lbl_80286ACC;
extern const float lbl_80286AD0;
extern const float lbl_80286B24;
extern const float lbl_80286AD4;
extern const float lbl_80286AD8;
extern const float lbl_80286AF4;
extern const float lbl_80286AF8;
extern const char lbl_802869B0[];
extern char lbl_802A7D00[];
extern char lbl_802A7E20[];
extern char lbl_802CEC38[];
extern char lbl_802CEF50[];
extern char lbl_802CF898[];
extern char lbl_802CFEC8[];
extern char lbl_802D04F8[];
extern char lbl_802D01E0[];
extern const float lbl_80287024;
extern char lbl_80286BE0[];
extern char lbl_80286BB8[];
extern char lbl_80286CE8[];
extern char lbl_80286D28[];
extern char lbl_80286D84[];
extern char lbl_80286DDC[];
extern char lbl_80286E38[];
extern char lbl_80286E70[];
extern const float lbl_80286EAC;
extern char lbl_80286ED8[];
extern char lbl_80286FBC[];
extern char lbl_80286FCC[];
extern char lbl_80286FDC[];
extern char lbl_80286FEC[];
extern char lbl_8028709C[];
extern char lbl_80287224[];
extern char lbl_80274374[];
extern char lbl_80309C00[];
extern char lbl_80309C0C[];
extern int lbl_8031ECE0;
extern int lbl_8031ECE8;
extern int lbl_8031ECF0;
extern const float lbl_80286BC8;
extern const float lbl_80286BCC;
extern const float lbl_80286BD0;
extern const float lbl_80286BD4;
extern const float lbl_80286BD8;
extern const float lbl_80286BDC;
extern const float lbl_80286C4C;
extern const float lbl_80286C50;
extern float lbl_80286C5C;
extern float lbl_80286C60;
extern const float lbl_80286C64;
extern const float lbl_80286CDC;
extern const float lbl_80286CE0;
extern const float lbl_80286CE4;
extern const float lbl_802870F0;
extern const float lbl_80286F44;
extern const float lbl_80286EA8;
extern const float lbl_80287190;
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, const void*);
void __dt__Q25x_std60list_t8safe_ptr1Z6CActorFv(void*);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

typedef void (*VFn1)(void*, int);

class CCreatureRespawner {
public:
    CCreatureRespawner(void* actor, float range);
};

// 0x801E4414: CCreatureRespawner::__ct
CCreatureRespawner::CCreatureRespawner(void* actor, float range) {
    char* self = (char*)this;
    __ct__6CActorFv_800BA1C4(self);
    *(void**)(self + 608) = lbl_802CE608;
    *(void**)(self + 616) = actor;
    if (range <= lbl_80286938) {
        *(float*)(self + 620) = lbl_8028693C;
    } else {
        *(float*)(self + 620) = range;
    }
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    SetPosition__6CActorFRC7vector3(self, (char*)actor + 72);
}

extern "C" {

// 0x801E44A4: fn_801E44A4
void fn_801E44A4(void* self, void* arg2) {
    char* s = (char*)self;
    *(void**)(s + 608) = lbl_802CE608;
    void* actor = *(void**)(s + 616);
    if (actor != 0) {
        char* vtbl = *(char**)((char*)actor + 608);
        ((VFn1)*(void**)(vtbl + 732))((char*)actor + *(short*)(vtbl + 728), 3);
    }
    *(int*)(s + 616) = 0;
    __dt__6CActorFv(self, arg2);
}

// 0x801E4518: fn_801E4518
void* fn_801E4518(void* self, void* arg2) {
    char* a = (char*)arg2;
    Vector3 v;
    float lim = *(float*)(a + 664);
    v.x = lim < lbl_80286ACC ? lbl_80286ACC
          : lim == lbl_80286ACC ? x_frand__Fff(-*(float*)(a + 148), *(float*)(a + 148)) * lbl_80286AD0
          : x_frand__Fff(-lim, lim) * lbl_80286AD0;
    lim = *(float*)(a + 668);
    v.y = lim < lbl_80286ACC ? lbl_80286ACC
          : lim == lbl_80286ACC ? x_frand__Fff(-*(float*)(a + 152), *(float*)(a + 152)) * lbl_80286AD0
          : x_frand__Fff(-lim, lim) * lbl_80286AD0;
    lim = *(float*)(a + 672);
    v.z = lim < lbl_80286ACC ? lbl_80286ACC
          : lim == lbl_80286ACC ? x_frand__Fff(-*(float*)(a + 156), *(float*)(a + 156)) * lbl_80286AD0
          : x_frand__Fff(-lim, lim) * lbl_80286AD0;
    *(Vector3*)self = v;
    return self;
}

// 0x801E461C: fn_801E461C
int fn_801E461C(void* self, void* arg2) {
    Vector3 wp1, a, b, c;
    float* ap = (float*)&a;
    ap[0] = lbl_80286AD4; ap[1] = lbl_80286AD4; ap[2] = lbl_80286AD4;
    WorldPosition__6CActorCFRC7vector3(&wp1, self, a);
    float* bp = (float*)&b;
    bp[0] = lbl_80286AD8; bp[1] = lbl_80286AD8; bp[2] = lbl_80286AD8;
    WorldPosition__6CActorCFRC7vector3(&a, self, b);
    const float* p1 = fn_0x8022DBB4(&wp1.x, &a.x);
    const float* p2 = fn_0x8022DBB4(&wp1.y, &a.y);
    const float* p3 = fn_0x8022DBB4(&wp1.z, &a.z);
    float bx = *p1; float by = *p2; float bz = *p3;
    b.x = bx; b.y = by; b.z = bz;
    const float* rx = &max__H1Zf_5x_stdRCX01T1_RCX01(wp1.x, a.x);
    const float* ry = &max__H1Zf_5x_stdRCX01T1_RCX01(wp1.y, a.y);
    const float* rz = &max__H1Zf_5x_stdRCX01T1_RCX01(wp1.z, a.z);
    float cx = *rx; float cy = *ry; float cz = *rz;
    c.x = cx; c.y = cy; c.z = cz;
    return BBoxInView__4viewFRC7vector3RC7vector3(arg2, &b, &c);
}

// 0x801E4740: Generate__10CGeneratorFv
int Generate__10CGeneratorFv(char* self) {
    void* camera;
    char* list;
    char* hdr;
    float lo;
    int ok;
    int result;
    result = 0;
    if (*(char*)(self + 49) == 0)
        goto done;
    camera = Camera__6CLevelCFi(*(int*)(self + 88), 0);
    list = self + 632;
    hdr = self + 616;
    Reduce__19CActorList_6CActor_Fv(list);
    lo = lbl_80286AF4;
    ok = 1;
    if (*(float*)(hdr + 4) != lo)
        ok = (x_frand__Fff(lo, lbl_80286AF8) <= *(float*)(hdr + 4));
    if (ok == 0)
        goto done;
    if (*(int*)(hdr + 12) > 0)
        ok = (*(int*)(hdr + 36) < *(int*)(hdr + 12));
    if (ok == 0)
        goto done;
    if (*(int*)(hdr + 8) > 0)
        ok = (*(unsigned int*)(hdr + 8) > (unsigned int)size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(list));
    if (ok == 0)
        goto done;
    if (camera != 0 && *(float*)(self + 680) > lbl_80286AF4) {
        float radius = *(float*)(self + 680);
        radius = radius * radius;
        Vector3* a = (Vector3*)(self + 72);
        Vector3* b = (Vector3*)((char*)camera + 72);
        Vector3 diff;
        float dx = a->x - b->x;
        float dy = a->y - b->y;
        float dz = a->z - b->z;
        diff.x = dx;
        diff.y = dy;
        diff.z = dz;
        float d2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        ok = (d2 > radius);
    }
    if (!ok)
        goto done;
    if (camera && (*(int*)(self + 688) & 1)) {
        if (*((char*)camera + 50)) {
            void* vt = *(void**)((char*)camera + 608);
            void* base = (char*)vt + 776;
            short adj = *(short*)base;
            void* adj_this = (char*)camera + adj;
            void* arg;
            if (*(void**)((char*)camera + 124) != 0)
                arg = (void*)Refresh__6CActorCFv(*(void**)((char*)camera + 124));
            else
                arg = 0;
            typedef void (*Fn)(void*, void*);
            ((Fn)((void**)base)[1])(adj_this, arg);
            *(char*)((char*)camera + 50) = 0;
        }
        ok = fn_801E461C(self, (char*)camera + 616) == 0;
    }
    if (!ok)
        goto done;
    if (camera && (*(int*)(self + 688) & 2)) {
        if (*((char*)camera + 50)) {
            void* vt = *(void**)((char*)camera + 608);
            void* base = (char*)vt + 776;
            short adj = *(short*)base;
            void* adj_this = (char*)camera + adj;
            void* arg;
            if (*(void**)((char*)camera + 124) != 0)
                arg = (void*)Refresh__6CActorCFv(*(void**)((char*)camera + 124));
            else
                arg = 0;
            typedef void (*Fn)(void*, void*);
            ((Fn)((void**)base)[1])(adj_this, arg);
            *(char*)((char*)camera + 50) = 0;
        }
        ok = fn_801E461C(self, (char*)camera + 616);
    }
    if (!ok)
        goto done;
    result = 1;
    void* spawned;
    Vector3 tmp;
    fn_801E4518(&tmp, self);
    Vector3 dir;
    UnscaledWorldDirection__6CActorCFRC7vector3(&dir, self, &tmp);
    spawned = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(self, lbl_802869B0, *(void**)(hdr), 0, &dir);
    if (spawned != 0) {
        if (*(int*)(hdr + 8) > 0) {
            fn_80255538(hdr + 16, spawned);
            *(int*)(hdr + 36) += 1;
        }
        void* vt = *(void**)((char*)spawned + 608);
        short adj = *(short*)((char*)vt + 8);
        typedef const void* (*Fn2)(void*);
        const void* info = ((Fn2)*(void**)((char*)vt + 12))((char*)spawned + adj);
        int matches = 0;
        const void* type = lbl_802A7D00;
        if ((type == info) ||
            (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(type, *(const void* const*)info) != 0))
            matches = 1;
        if (matches)
            goto typed;
    }
    spawned = 0;
  typed:
    if (spawned) {
        SetNumberOfReincarnationsLeft__8CCreatureFi(spawned, 0);
        fn_801CF8A4(spawned, self);
    }
  done:
    return result;
}

// 0x801E4A8C: fn_801E4A8C
void fn_801E4A8C(void* self) {
    char* s = (char*)self;
    float v = lbl_80286B24;
    Vector3& offset = *(Vector3*)(s + 664);
    *(float*)(s + 656) = v;
    *(float*)(s + 660) = v;
    offset.z = v;
    offset.y = v;
    offset.x = v;
    *(float*)(s + 676) = v;
    *(float*)(s + 680) = v;
    *(float*)(s + 684) = v;
    *(int*)(s + 688) = 0;
}

// 0x801E4AC4: fn_801E4AC4
int fn_801E4AC4(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_802869FC) != 0) {
        result = 1;
    } else if (ParseProperty__6CActorFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}

// 0x801E4B2C: __ct__Q210CGenerator11CSpawnedSetFv
void* __ct__Q210CGenerator11CSpawnedSetFv(void* self) {
    char* s = (char*)self;
    *(void**)s = m_EmptyData__Q25x_std6string;
    *(float*)(s + 4) = lbl_80286B2C;
    *(int*)(s + 8) = 0;
    *(int*)(s + 12) = 0;
    char allocator[4];
    __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(s + 16, allocator);
    *(int*)(s + 36) = 0;
    return self;
}

// 0x801E4B8C: Update__10CGeneratorFf
void Update__10CGeneratorFf(void* self, float dt) {
    char* s = (char*)self;

    Update__6CActorFf(self, dt);
    if (*(unsigned char*)(s + 49) != 0) {
        float t = *(float*)(s + 676) - dt;
        *(float*)(s + 676) = t;
        if (t <= lbl_80286B30) {
            StartCountdown__10CGeneratorFi(self, Generate__10CGeneratorFv((char*)self));
        }
    }
}

// 0x801E4C04: Setup__10CGeneratorFv
void Setup__10CGeneratorFv(void* self) {
    char* s = (char*)self;
    Setup__6CActorFv(self);
    if (*(float*)(s + 656) == lbl_80286B34) {
        *(float*)(s + 656) = lbl_80286B38;
    }
    StartCountdown__10CGeneratorFi(self, 0);
}

// 0x801E4C5C: StartCountdown__10CGeneratorFi
void StartCountdown__10CGeneratorFi(void* self, int flag) {
    char* s = (char*)self;
    if (flag != 0) {
        *(float*)(s + 676) = *(float*)(s + 656);
        float bound = *(float*)(s + 660);
        if (bound != lbl_80286B3C) {
            *(float*)(s + 676) = *(float*)(s + 676) + x_frand__Fff(-bound, bound);
        }
    } else {
        *(float*)(s + 676) = lbl_80286B40;
    }
    float tmp = lbl_80286B44;
    *(float*)(s + 676) = max__H1Zf_5x_stdRCX01T1_RCX01(*(float*)(s + 676), tmp);
}

// 0x801E4CEC: fn_801E4CEC
void* fn_801E4CEC(const char* a, const char* b, const char* c) {
    char* obj = (char*)__nw__FUi(696);
    __ct__6CActorFPCcPCcPCc_800BA2D4(obj, a, b, c);
    *(void**)(obj + 608) = lbl_802CE920;
    char* p = obj + 616;
    int n = 0;
    do {
        __ct__Q210CGenerator11CSpawnedSetFv(p);
        p += 40;
    } while (n-- != 0);
    fn_801E4A8C(obj);
    return obj;
}

// 0x801E4D70: fn_801E4D70
void fn_801E4D70(void* self, void* arg2, void* arg3) {
    char* p = (char*)self + 632;
    if (fn_802557C0(p, arg2) != 0) {
        fn_80255644(p, arg2);
        fn_80255538(p, arg3);
    }
}

extern char lbl_802CFBB0[];
void __t8safe_ptr1Z6CActor(void*);
void destroy_actor_ptr(void*, int);
Vector3 WorldDirection__6CActorCFRC7vector3(void*, const Vector3*);
static inline void subtract(Vector3& v, const Vector3& other) {
    v.x -= other.x;
    v.y -= other.y;
    v.z -= other.z;
}

static inline float dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

}

template <const float& threshold, const float& scale>
static inline int normalize(Vector3& v) {
    // Retry at a larger scale when the original vector is too short.
    float square = dot(v, v);
    if (square >= threshold) {
        square = x_1oversqrt__Ff(square);
        v.x *= square;
        v.y *= square;
        v.z *= square;
        return 1;
    } else {
        float sx = v.x * scale;
        float sy = v.y * scale;
        float sz = v.z * scale;
        square = sx * sx + sy * sy + sz * sz;
        if (square >= threshold) {
            square = x_1oversqrt__Ff(square);
            float rx = sx * square;
            float ry = sy * square;
            float rz = sz * square;
            v.x = rx;
            v.y = ry;
            v.z = rz;
            return 1;
        }
    }
    return 0;
}

extern "C" {
// Project the player onto the segment, clamping at both endpoints.
void ComputeScale__18CPlayerLineMonitorFv(void* actor) {
    char* self = (char*)actor;
    char* player = (char*)Player__11CJinxedGameCFv(_g_JinxedGame);
    *(float*)(self + 620) = lbl_80286BC8;
    const Vector3& pos = *(Vector3*)(player + 72);

    Vector3 a = pos;
    subtract(a, *(Vector3*)(self + 624));
    Vector3 b = pos;
    subtract(b, *(Vector3*)(self + 636));
    Vector3 axis = *(Vector3*)(self + 636);
    subtract(axis, *(Vector3*)(self + 624));
    float projection = dot(axis, a);
    if (projection < lbl_80286BC8) {
        *(float*)(self + 620) = lbl_80286BC8;
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, *(float*)(self + 620));
        return;
    } else {
        float nx = -axis.x;
        float ny = -axis.y;
        float nz = -axis.z;
        float bx = b.x;
        float by = b.y;
        float bz = b.z;
        axis.x = nx;
        axis.y = ny;
        axis.z = nz;
        projection = nx * bx + ny * by + nz * bz;
        if (projection < lbl_80286BC8) {
            *(float*)(self + 620) = lbl_80286BD4;
            CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, *(float*)(self + 620));
            return;
        } else {
            float distance = x_sqrt__Ff(dot(a, a));
            normalize<lbl_80286BD8, lbl_80286BDC>(a);
            axis = *(Vector3*)(self + 636);
            subtract(axis, *(Vector3*)(self + 624));
            float length = x_sqrt__Ff(dot(axis, axis));
            normalize<lbl_80286BD8, lbl_80286BDC>(axis);
            *(float*)(self + 620) = dot(a, axis) * distance / length;
        }
    }
    CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, *(float*)(self + 620));
}

void fn_801E51F4(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE0 = 0;
}

void fn_801E521C(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CEC38;
    __dt__6CActorFv(self, flags);
}

void fn_801E52D8(char*);
void* fn_801E5294(char*, const char* a, const char* b, const char* c);

void* fn_801E524C(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(648);
    return fn_801E5294(self, a, b, c);
}

void* fn_801E5294(char* self, const char* a, const char* b, const char* c) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CEC38;
    fn_801E52D8(self);
    return self;
}

void fn_801E52D8(char* self) {
    *(void**)(self + 616) = 0;
    *(float*)(self + 620) = lbl_80286C4C;
    Vector3& start = *(Vector3*)(self + 624);
    Vector3& end = *(Vector3*)(self + 636);
    start.z = lbl_80286C4C;
    start.y = lbl_80286C4C;
    start.x = lbl_80286C4C;
    end.x = lbl_80286C4C;
    end.y = lbl_80286C4C;
    end.z = lbl_80286C50;
    SetCollides__6CActorFi(self, 0);
}

void TurnOn__18CPlayerLineMonitorFv(char* self) {
    Vector3& pos = *(Vector3*)(self + 72);
    *(Vector3*)(self + 624) = pos;
    Vector3 dir;
    const float* zero = &lbl_80286C5C;
    const float* forward = &lbl_80286C60;
    dir.x = *zero;
    dir.y = *zero;
    dir.z = *forward;
    Vector3 world = WorldDirection__6CActorCFRC7vector3(self, &dir);
    Vector3& end = *(Vector3*)(self + 636);
    *(unsigned int*)&end.x = *(unsigned int*)&world.x;
    *(unsigned int*)&end.y = *(unsigned int*)&world.y;
    *(unsigned int*)&end.z = *(unsigned int*)&world.z;
    end.x += pos.x;
    end.y += pos.y;
    end.z += pos.z;
    TurnOn__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

void TurnOff__18CPlayerLineMonitorFv(char* self) {
    *(void**)(self + 616) = 0;
    *(float*)(self + 620) = lbl_80286C64;
    TurnOff__6CActorFv(self);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

void HandleTriggeredLinkEvent__18CPlayerLineMonitorFUcP6CActor(char* self, int id, void* value) {
    if (id == 79)
        *(void**)(self + 616) = value;
}

void Update__18CPlayerLineMonitorFf(char* self, float dt) {
    if (self[49]) {
        ComputeScale__18CPlayerLineMonitorFv(self);
        char* actor = *(char**)(self + 616);
        if (actor) {
            char* table = *(char**)(actor + 608);
            typedef void (*Notify)(void*, void*, int, void*, int);
            (*(Notify*)(table + 436))(actor + *(short*)(table + 432), self, 1, self + 620, 0);
        } else {
            Vector3 pos = *(Vector3*)(self + 72);
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286BE0, pos.x, pos.y, pos.z);
        }
    }
}

void fn_801E5524() {
    fn_801E51F4(1, 65535);
}

// Radial falloff can ignore height or invert the resulting weight.
void ComputeScale__23CPlayerProximityMonitorFv(void* actor) {
    char* self = (char*)actor;
    char* player = (char*)Player__11CJinxedGameCFv(_g_JinxedGame);
    *(float*)(self + 624) = lbl_80286CDC;
    if (player) {
        Vector3 delta = *(Vector3*)(self + 72);
        subtract(delta, *(Vector3*)(player + 72));
        if (*(int*)(self + 628))
            delta.y = lbl_80286CDC;
        float square = dot(delta, delta);
        float radius = *(float*)(self + 148) * lbl_80286CE0;
        if (square <= radius * radius) {
            float distance = x_sqrt__Ff(square);
            float inner = *(float*)(self + 620);
            distance = (distance - inner) / (*(float*)(self + 148) * lbl_80286CE0 - inner);
            inner = lbl_80286CE4 - distance;
            *(float*)(self + 624) = inner;
            *(float*)(self + 624) = *(float*)(self + 624) > lbl_80286CE4 ? lbl_80286CE4 : *(float*)(self + 624);
        }
        if (*(int*)(self + 632))
            *(float*)(self + 624) = lbl_80286CE4 - *(float*)(self + 624);
    }
}

void TurnOn__23CPlayerProximityMonitorFv(char* self) {
    TurnOn__6CActorFv(self);
    Vector3& scale = *(Vector3*)(self + 148);
    if (scale.x != scale.y || scale.x != scale.z) {
        Vector3 pos = *(Vector3*)(self + 72);
        Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286D28, pos.x, pos.y, pos.z);
        Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286D84, *(float*)(self + 148) * lbl_80286EA8);
    }
    if (*(float*)(self + 620) > *(float*)(self + 148) * lbl_80286EA8) {
        Vector3 pos = *(Vector3*)(self + 72);
        Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286DDC, pos.x, pos.y, pos.z);
        Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286E38, *(float*)(self + 148) * lbl_80286EA8);
        *(float*)(self + 620) = lbl_80286EAC;
        Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80286E70);
    }
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

void fn_801E5810(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE8 = 0;
}

void Init__23CPlayerProximityMonitorFv(char*);
void* __ct__23CPlayerProximityMonitorFPCcPCcPCc(char*, const char* a, const char* b, const char* c);

void* fn_801E5838(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(640);
    return __ct__23CPlayerProximityMonitorFPCcPCcPCc(self, a, b, c);
}

void* __ct__23CPlayerProximityMonitorFPCcPCcPCc(char* self, const char* a, const char* b, const char* c) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CEF50;
    Init__23CPlayerProximityMonitorFv(self);
    return self;
}

void __dt__23CPlayerProximityMonitorFv(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CEF50;
    __dt__6CActorFv(self, flags);
}

void Init__23CPlayerProximityMonitorFv(char* self) {
    *(int*)(self + 628) = 0;
    *(int*)(self + 632) = 0;
    *(float*)(self + 620) = lbl_80286F44;
    *(float*)(self + 624) = lbl_80286F44;
    SetRendered__6CActorFi(self, 0);
    SetCollides__6CActorFi(self, 0);
    *(void**)(self + 616) = 0;
    char* table = *(char**)(self + 608);
    typedef void (*Callback)(void*);
    (*(Callback*)(table + 540))(self + *(short*)(table + 536));
}

void Update__23CPlayerProximityMonitorFf(char* self, float dt) {
    if (self[49]) {
        ComputeScale__23CPlayerProximityMonitorFv(self);
        char* actor = *(char**)(self + 616);
        if (actor) {
            char* table = *(char**)(actor + 608);
            typedef void (*Notify)(void*, void*, int, void*, int);
            (*(Notify*)(table + 436))(actor + *(short*)(table + 432), self, 1, self + 624, 0);
        } else {
            Vector3 pos = *(Vector3*)(self + 72);
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80286CE8, pos.x, pos.y, pos.z);
        }
        Update__6CActorFf(self, dt);
    }
}

void TurnOff__23CPlayerProximityMonitorFv(char* self) {
    *(void**)(self + 616) = 0;
    TurnOff__6CActorFv(self);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

void HandleTriggeredLinkEvent__23CPlayerProximityMonitorFUcP6CActor(char* self, int id, void* value) {
    if (id == 79)
        *(void**)(self + 616) = value;
}

float Strength__23CPlayerProximityMonitorCFv(char* self) {
    return *(float*)(self + 624);
}

int ParseProperty__23CPlayerProximityMonitorFR15CTextFileParser(void* self, void* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286ED8))
        handled = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        handled = 1;
    return handled;
}

void fn_801E5AF4() {
    fn_801E5810(1, 65535);
}

void fn_801E5B20(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CF898;
    destroy_actor_ptr(self + 616, 2);
    __dt__6CActorFv(self, flags);
}

void fn_801E5BDC(char*);

void* fn_801E5B70(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(632);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CF898;
    __t8safe_ptr1Z6CActor(self + 616);
    fn_801E5BDC(self);
    return self;
}

void fn_801E5BDC(char* self) {
    *(int*)(self + 628) = 0;
}

void fn_801E5BE8(void* self) {
    SetMode__6CActorFii(self);
}

int fn_801E5C08(void* self, void* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286FBC))
        handled = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        handled = 1;
    return handled;
}

extern const float lbl_80287020;

void fn_801E5C70(char* self, float dt) {
    char* ptr = self + 616;
    void* list;
    if (!*(void**)(ptr + 8))
        list = 0;
    else
        list = *(void**)((char*)__rf__17safe_ptrCFv(ptr) + 504);
    char* entry = list ? (char*)fn_80081104(list, 5) : 0;
    int advance = 0;
    if (*(int*)(self + 628)) {
        void* target = entry ? *(void**)(entry + 20) : 0;
        unsigned int result[4];
        if (target && !fn_8013B95C(target, result)) {
            *(int*)(self + 628) = 0;
            advance = 1;
        }
        if (!advance)
            Update__6CActorFf(self, lbl_80287020);
    } else {
        advance = 1;
    }
    if (advance)
        Update__6CActorFf(self, dt);
}

void __dt__8CTrackerFv(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CF580;
    __dt__6CActorFv(self, flags);
}

}

// 0x801E5D84: CTracker::__ct
extern "C" void* __8CTracker(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(624);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CF580;
    Initialize__8CTracker(self);
    return self;
}

// 0x801E5DE8: CTracker::Initialize
void Initialize__8CTracker(void* self) {
    *(int*)((char*)self + 616) = 0;
}

extern "C" {
void fn_801E5DF4(void* self) {
    SetMode__6CActorFii(self);
}

int ParseProperty__8CTrackerFR15CTextFileParser(void* self, void* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286FCC))
        handled = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        handled = 1;
    return handled;
}

void Update__8CTrackerFf(char* self, float dt) {
    int advance = 0;
    if (*(int*)(self + 616)) {
        void* list = *(void**)(self + 504);
        char* entry = list ? (char*)fn_80081104(list, 5) : 0;
        void* target = entry ? *(void**)(entry + 20) : 0;
        unsigned int result[4];
        if (target && !fn_8013B95C(target, result)) {
            *(int*)(self + 616) = 0;
            advance = 1;
        }
        if (!advance)
            Update__6CActorFf(self, lbl_80287024);
    } else {
        advance = 1;
    }
    if (advance)
        Update__6CActorFf(self, dt);
}

void fn_801E5F44(char* self, void* actor, int type) {
    if (type == 5)
        *(int*)(self + 616) = 1;
    HandlePlayedSound__6CActorFRC10CSoundInfoiii(self, actor, type);
}

void __dt__12CPlayerProxyFv(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CF268;
    __dt__6CActorFv(self, flags);
}
}

// 0x801E5FA4: CPlayerProxy::__ct
extern "C" void* __12CPlayerProxy(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(616);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CF268;
    Initialize__12CPlayerProxy(self);
    return self;
}

// 0x801E6008: CPlayerProxy::Initialize
void Initialize__12CPlayerProxy(void* self) {
    (void)self;
}

extern "C" {
int fn_801E600C(void* self, void* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286FDC))
        handled = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        handled = 1;
    return handled;
}

void fn_801E6074(void* self, void* actor, int type) {
    HandlePlayedSound__6CActorFRC10CSoundInfoiii(self, actor, type);
    if (type == 5) {
        char* level = (char*)TopmostLevel__5CGameCFUiii(_g_Game, 2, 0, 0);
        char* target;
        if (level) {
            char* found;
            FirstActorByName__10CActorTreeCFPCc(&found, *(void**)(level + 172), lbl_80286FEC);
            target = found;
        } else {
            target = 0;
        }
        if (target) {
            link__t8safe_ptr1Z6CActorP6CActor(target + 616, self);
            *(int*)(target + 628) = 1;
        }
    }
}
}

extern "C" {

extern const float lbl_802870AC, lbl_802870B0, lbl_802870B4, lbl_802870B8;
extern const float lbl_802870BC, lbl_802870C0, lbl_802870C4;
extern const Vector3 m_ZeroVector__6CActor;
char* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
float x_ModAngle__Ff(float);
Vector3* fn_800D22FC(void*);
void AddPhysics__6CActorFv(void*);
void x_sincos__FfRfRf(float, float&, float&);

void fn_801E610C(char* self, float dt) {
    char* owner = *(char**)(self + 520);
    char* target = owner ? __opP6CActor__Ct8safe_ptr1Z6CActor(owner + 36) : 0;
    *(float*)(self + 616) = x_ModAngle__Ff(*(float*)(self + 616) + dt * lbl_802870AC);
    Vector3 direction, adjusted;

    // Redirect the current speed toward the target before applying oscillation.
    if (target) {
        Vector3& velocity = *fn_800D22FC(self);
        float speed = x_sqrt__Ff(dot(velocity, velocity));
        Vector3& dest = *(Vector3*)(target + 72);
        Vector3& pos = *(Vector3*)(self + 72);
        Vector3& heading = direction;
        float dx = dest.x - pos.x;
        float dy = dest.y - pos.y;
        float dz = dest.z - pos.z;
        direction.x = dx;
        direction.y = dy;
        direction.z = dz;
        direction.y += lbl_802870B0;
        float square = dot(heading, heading);
        int valid = square >= lbl_802870B4;
        if (valid) {
            float inv = x_1oversqrt__Ff(square);
            heading.x *= inv;
            heading.y *= inv;
            heading.z *= inv;
        }
        if (!*(void**)(self + 276))
            AddPhysics__6CActorFv(self);
        float vx = heading.x * speed;
        float vy = heading.y * speed;
        float vz = heading.z * speed;
        adjusted.x = vx;
        adjusted.y = vy;
        adjusted.z = vz;
        *(Vector3*)(*(char**)(self + 276) + 28) = adjusted;
    }
    char* physics = *(char**)(self + 276);
    direction = physics ? *(Vector3*)(physics + 28) : m_ZeroVector__6CActor;
    direction.y = lbl_802870B8;
    if (normalize<lbl_802870BC, lbl_802870C0>(direction)) {
        Vector3 up, side, offset, vertical, lateral;
        Vector3& verticalAxis = up;
        verticalAxis.x = lbl_802870B8;
        verticalAxis.y = lbl_802870C4;
        verticalAxis.z = lbl_802870B8;
        Vector3& forward = direction;
        float sideX = forward.y * up.z - forward.z * up.y;
        float sideY = forward.z * up.x - forward.x * up.z;
        float sideZ = forward.x * up.y - forward.y * up.x;
        side.x = sideX;
        side.y = sideY;
        side.z = sideZ;
        float sine, cosine;
        x_sincos__FfRfRf(*(float*)(self + 616), sine, cosine);
        float height = (cosine + cosine) * dt;
        float width = sine * dt;
        vertical.x = up.x * height;
        vertical.y = up.y * height;
        vertical.z = up.z * height;
        lateral.x = side.x * width;
        lateral.y = side.y * width;
        lateral.z = side.z * width;
        offset.x = vertical.x + lateral.x;
        offset.y = vertical.y + lateral.y;
        offset.z = vertical.z + lateral.z;
        Vector3& motion = *(Vector3*)(self + 284);
        motion.x += offset.x;
        motion.y += offset.y;
        motion.z += offset.z;
    }
    Update__6CActorFf(self, dt);
}

void fn_801E64CC(char* self, void* flags) {
    *(void**)(self + 608) = lbl_802CFBB0;
    __dt__6CActorFv(self, flags);
}

void fn_801E6560(char*);

void* fn_801E64FC(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(624);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CFBB0;
    fn_801E6560(self);
    return self;
}

void fn_801E6560(char* self) {
    *(float*)(self + 616) = lbl_802870F0;
}

int fn_801E6570(void* self, void* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8028709C))
        handled = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        handled = 1;
    return handled;
}

void fn_801E65D8(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECF0 = 0;
}

void Update__9CWindShipFf(char* self, float dt) {
    int active = 0;
    if (*(void**)(self + 552) && JoystickIsActive__6CActorCFv(self))
        active = 1;
    if (active) {
        char* state = (char*)Joystick__6CActorFv(self);
        float scale = fn_800863AC(*(void**)(state + 4), 128);
        dt *= scale + scale + lbl_80287190;
    }
    Update__6CActorFf(self, dt);
}

void* Make__9CWindShipFPCcPCcPCc(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(616);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802CFEC8;
    return self;
}

void fn_801E66EC() {
    fn_801E65D8(1, 65535);
}

struct FadeActor {
    char actor[608];
    void* vtable;
    int reserved;
    float startX, startY, endX, endY;
    float rise, fall, hold, elapsed;
    int phase;
    float blend;
    char* effect;
    int requested;
};

extern float lbl_80287204, lbl_80287208;
extern float lbl_8028720C, lbl_80287210;
extern float lbl_80287214, lbl_80287218, lbl_8028721C, lbl_80287220;
extern const float lbl_80287238, lbl_8028723C, lbl_80287240, lbl_80287244, lbl_80287248;
int fn_801555B4(void*);
float x_cos__Ff(float);
void fn_8000D2D0(int, int);
void DrawTexture__13CScreenSpriteFf(void*, float);

static inline void releaseEffect(char* effect) {
    if (effect) {
        char* table = *(char**)(effect + 76);
        (*(VFn1*)(table + 12))(effect + *(short*)(table + 8), 3);
    }
}

typedef void (*EffectPair)(void*, float, float);

static inline void setPair(char* effect, float x, float y) {
    char* table = *(char**)(effect + 76);
    (*(EffectPair*)(table + 44))(effect + *(short*)(table + 40), x, y);
}

FadeActor* __ct__17CDialogBackgroundFPCcPCcPCc(FadeActor* self, const char* name, const char* asset, const char* texture) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, asset, 0);
    *(void**)((char*)self + 608) = lbl_802D01E0;
    *(char**)((char*)self + 656) = 0;
    float initialX = lbl_80287204;
    float initialY = lbl_80287208;
    *(float*)((char*)self + 616) = initialX;
    *(float*)((char*)self + 620) = initialY;
    float endY = lbl_8028720C;
    *(float*)((char*)self + 624) = initialX;
    *(float*)((char*)self + 628) = endY;
    *(float*)((char*)self + 632) = lbl_80287210;
    *(float*)((char*)self + 636) = lbl_80287214;
    *(float*)((char*)self + 640) = lbl_80287218;
    *(float*)((char*)self + 652) = *(float*)((char*)self + 644) = lbl_8028721C;
    *(int*)((char*)self + 648) = 1;
    *(int*)((char*)self + 660) = 0;
    fn_800D6450(self, 114);
    self->actor[115] = 2;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    char* effect = (char*)__ct__13CScreenSpriteFi(__nw__FUi(80), 1);
    releaseEffect(*(char**)((char*)self + 656));
    *(char**)((char*)self + 656) = effect;
    if (texture) {
        typedef void (*SetTexture)(void*, int, const char*);
        char* table = *(char**)(effect + 76);
        (*(SetTexture*)(table + 36))(effect + *(short*)(table + 32), 0, texture);
        char* current = *(char**)((char*)self + 656);
        char* vtable = *(char**)(current + 76);
        (*(EffectPair*)(vtable + 52))(current + *(short*)(vtable + 48), initialY, lbl_80287220);
        *(int*)(*(char**)((char*)self + 656) + 20) = 4;
        *(int*)(*(char**)((char*)self + 656) + 16) = 0;
        setPair(*(char**)((char*)self + 656), *(float*)((char*)self + 624), *(float*)((char*)self + 628));
    }
    return self;
}

static inline char* asFadeActor(char* actor) {
    if (actor) {
        char* table = *(char**)(actor + 608);
        typedef void* (*TypeInfo)(void*);
        int matches = 0;
        void* info = (*(TypeInfo*)(table + 12))(actor + *(short*)(table + 8));
        const void* type = lbl_802A7E20;
        if (type == info || (info &&
            dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(lbl_802A7E20, *(void**)info)))
            matches = 1;
        if (matches)
            return actor;
    }
    return 0;
}

char* DialogBackground__17CDialogBackgroundFR6CLevel(char* level) {
    char* found;
    const char* name = lbl_80287224;
    FirstActorByName__10CActorTreeCFPCc(&found, *(void**)(level + 172), name);
    char* actor = found;
    if (!actor) {
        actor = (char*)__ct__17CDialogBackgroundFPCcPCcPCc((FadeActor*)__nw__FUi(664), name, 0, lbl_80274374);
        SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
    }
    return asFadeActor(actor);
}

void fn_801E69A0(FadeActor* self, float dt) {
    Update__6CActorFf(self, dt);
    self->elapsed += dt;
    // Idle, rising, holding, then falling. A request can reverse the fade.
    switch (self->phase) {
    case 0:
        if (self->requested) {
            self->phase = 1;
            self->elapsed = self->blend = lbl_80287238;
        }
        break;
    case 1:
        if (self->elapsed >= self->rise) {
            self->phase = 2;
            self->blend = lbl_8028723C;
            self->elapsed = lbl_80287238;
        } else {
            self->blend = self->elapsed / self->rise;
        }
        break;
    case 2:
        if (self->requested) {
            self->elapsed = lbl_80287238;
        } else if (self->elapsed >= self->hold) {
            self->phase = 3;
            self->blend = lbl_8028723C;
            self->elapsed = lbl_80287238;
        }
        break;
    case 3:
        if (self->requested) {
            self->phase = 1;
            self->elapsed = self->blend * self->rise;
        } else if (self->elapsed >= self->fall) {
            self->phase = 0;
            self->elapsed = self->blend = lbl_80287238;
        } else {
            self->blend = lbl_8028723C - self->elapsed / self->fall;
        }
        break;
    }
    self->requested = 0;
}

void fn_801E6B1C(FadeActor* self) {
    if (!fn_801555B4(_g_JinxedGame)) {
        Render__6CActorFv(self);
        float x0 = self->startX, x1 = self->endX;
        float x = x0 + (lbl_80287244 - x_cos__Ff(self->blend * lbl_80287240)) * lbl_80287248 * (x1 - x0);
        float y0 = self->startY, y1 = self->endY;
        float y = y0 + (lbl_80287244 - x_cos__Ff(self->blend * lbl_80287240)) * lbl_80287248 * (y1 - y0);
        setPair(self->effect, x, y);
        fn_8000D2D0(0, 0);
        DrawTexture__13CScreenSpriteFf(self->effect, lbl_80287244);
    }
}

void* fn_801E6C38() {
    return lbl_802A7E20;
}

void Render__6CWingsFv(void* self) {
    void* parent = DrivingMachinePart__6CActorCFv(self);
    if (parent) {
        char* link = (char*)FindMachineConnection__6CActorCFP6CActor(parent, self);
        if (link && *(int*)(link + 236) >= 0 && *(int*)(link + 232) >= 0) {
            float matrix[16];
            GetHotPoint__6CActorCFiR7matrix4(parent, *(int*)(link + 232), matrix);
            SetObjectToWorld__6CActorFRC7matrix4(self, matrix);
        }
    }
    Render__6CActorFv(self);
}

void* Make__6CWingsFPCcPCcPCc(const char* a, const char* b, const char* c) {
    char* self = (char*)__nw__FUi(616);
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *(void**)(self + 608) = lbl_802D04F8;
    return self;
}

void fn_801E6D20(FadeActor* self, void* flags) {
    self->vtable = lbl_802D01E0;
    releaseEffect(self->effect);
    __dt__6CActorFv(self, flags);
}

char* fn_801E6D8C(char* level) {
    char* actor;
    FirstActorByName__10CActorTreeCFPCc(&actor, *(void**)(level + 172), lbl_80287224);
    return asFadeActor(actor);
}

}
