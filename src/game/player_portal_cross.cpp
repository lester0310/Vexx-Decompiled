// CPlayerObject::HandlePortalCrossed (0x8018348C): the player has walked through a portal into another level.
// Class and member names are descriptive; names without a comment come from their use (INFERRED).

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    inline void RotateY(float angle);
};

struct color {
    unsigned char r, g, b, a;

    color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }
};

struct CRange {
    int low, high;
};
struct CString {
    char data[20];
};
struct dynamic_cast_info_type {
    const dynamic_cast_info_type* parent;
};
struct CActor;
struct CPlayerObject;
struct CMicrophone;
struct CMicrophoneOwner;

struct safe_ptr {
    int field0, field4;
    CActor* actor;  // 8

    bool IsNull() const { return actor == 0; }
};

struct CPhysics {
    char field0[28];
    vector3 velocity;  // 28
};

struct CLevel {
    char field0[44];
    const char* name;  // 44
};

struct CActorVector {
    int allocator;
    CActor** first;
    int count;  // 8
};

struct CActor {
    char field0[72];
    vector3 position;       // 72
    char field84[4];
    CLevel* level;          // 88
    char field92[40];
    CActorVector children;  // 132
    char field144[52];
    vector3 field196;       // 196
    char field208[68];
    CPhysics* physics;      // 276
    char field280[328];

#define SLOTS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
    virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();
    virtual const dynamic_cast_info_type* DynamicType();                          // 8
    SLOTS8(a) SLOTS8(b) SLOTS8(c) SLOTS8(d) SLOTS8(e) SLOTS8(f)
    virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4();
    virtual void Finish();                                                        // 440
    SLOTS8(h)
    virtual void i0(); virtual void i1();
    virtual void Reset();                                                         // 528
#undef SLOTS8

    CLevel* Level() const { return level; }
    inline CPhysics* Physics();
    const CActorVector& Children() const { return children; }
};

struct CPortal : CActor {
    char field612[252];
    float turn;  // 864: the angle between both sides
};

struct CTextMessageHandler : CActor {
    char field612[84];
};

struct CCinemaAI {
    char field0[744];
    float duration;  // 744
};

struct CCameraTrack {
    int field0;
    CLevel* level;  // 4

    void SetLevel(CLevel* l) { level = l; }
};

struct CPlayerObject : CActor {
    char field612[860];
    vector3 heading;             // 1472
    char field1484[596];
    CString entrance;            // 2080
    char field2100[4];
    float field2104;             // 2104
    char field2108[40];
    safe_ptr camera;             // 2148
    vector3 direction;           // 2160
    char field2172[184];
    vector3 moveDirection;       // 2356
    char field2368[116];
    CCameraTrack* field2484;     // 2484
    CCameraTrack* field2488;     // 2488
    char field2492[392];
    safe_ptr message;            // 2884
    char field2896[480];
    CActor* carried;             // 3376
    char field3380[452];
    char interest[112];          // 3832
};

extern "C" {
extern const dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
extern const char lbl_802770E8[];  // ""
extern CRange lbl_8031E3A0;

void AddPhysics__6CActorFv(CActor*);
void x_sincos__FfRfRf(float, float&, float&);
void HandlePortalCrossed__6CActorFP7CPortalP6CActor(CActor*, CPortal*, CActor*);
void clear__Q25x_std6stringFv(CString*);
const vector3& fn_800D22F4(CActor*);
CActor* Camera__6CLevelCFi(const CLevel*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type*, const dynamic_cast_info_type*);
int link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
CActor* get__17safe_ptrCFv(const safe_ptr*);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
void fn_800E6308(CPortal*, CActor*, float);
CActor* fn_801E6D8C(CLevel*);
void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(CActor*, const char*, color, CActor*, int, int, int, float, const color*, int);
void RemoveActor__6CLevelFP6CActor(CLevel*, CActor*);
int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
void fn_80168304(CPlayerObject*);
void fn_80182058(CPlayerObject*, float, float);  // UpdateCameraTrackingYCoordinate
vector3 fn_8017F180(CPlayerObject*, float);      // GetLiftActorPositionForTime
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void* __nw__FUi(unsigned);
CActor* fn_801A0C3C(void*);                      // CTextMessageHandler::CTextMessageHandler
CActor* fn_800D2A54(CActor*, int);
void SetGridPlacements__6CActorFv(CActor*);
CMicrophone* Microphone__6CLevelCFi(const CLevel*, int);
void fn_80050BD4(CLevel*, CMicrophone*);
void fn_80158074(CLevel*);                       // CJinxedLevel::SetupMicrophone
void fn_8020EA20(void*, CPlayerObject*, int, CRange, int);  // CInterestManager::Initialize
const char* x_strstr__FPCcT0(const char*, const char*);
vector3 UnscaledWorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
CCinemaAI* fn_8019BCE4(CPlayerObject*, const vector3&);     // CVexxCinemaAI::MakeAI
}

inline CPhysics* CActor::Physics() {
    if (!physics) AddPhysics__6CActorFv(this);
    return physics;
}

inline void vector3::RotateY(float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float x0 = x;
    float z0 = z;
    x = c * x0 + s * z0;
    z = c * z0 - s * x0;
}

template <const dynamic_cast_info_type* target> inline CActor* ActorCast(CActor* actor) {
    if (actor) {
        bool same = false;
        const dynamic_cast_info_type* type = actor->DynamicType();
        const dynamic_cast_info_type* wanted = target;
        if (wanted == type || (type &&
            dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, type->parent)))
            same = true;
        if (same) return actor;
    }
    return 0;
}

extern "C" void HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor(CPlayerObject* self, CPortal* portal, CActor* target) {
    CLevel* oldLevel = self->level;
    CLevel* newLevel = target ? target->level : 0;
    CLevel* portalLevel = portal ? portal->level : 0;
    HandlePortalCrossed__6CActorFP7CPortalP6CActor(self, portal, target);
    clear__Q25x_std6stringFv(&self->entrance);
    self->field2104 = 0.1f;
    self->heading.RotateY(portal->turn);
    self->moveDirection.RotateY(portal->turn);
    self->direction.RotateY(portal->turn);
    self->field196 = fn_800D22F4(self);
    if (self->camera.IsNull())
        link__t8safe_ptr1Z6CActorP6CActor(&self->camera, ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(Camera__6CLevelCFi(self->level, 0)));
    fn_800E6308(portal, __opP6CActor__Ct8safe_ptr1Z6CActor(&self->camera), 0.5f);
    CActor* owner = fn_801E6D8C(portalLevel);
    if (owner) owner->Finish();
    if (newLevel != portalLevel && __opP6CActor__Ct8safe_ptr1Z6CActor(&self->message)) {
        CActor* message = get__17safe_ptrCFv(&self->message);
        Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0, 0, 0, 0), 0, 0, 0, 0, -1.0f, 0, 0);
        if (message->level) RemoveActor__6CLevelFP6CActor(message->level, message);
    }
    fn_80168304(self);
    self->field2484->SetLevel(self->Level());
    self->field2488->SetLevel(self->Level());
    fn_80182058(self, 0.0f, 1.0f / 60.0f);
    if (self->carried) {
        RemoveActor__6CLevelFP6CActor(portalLevel, self->carried);
        SpawnActor__6CLevelFP6CActorP6CActor(oldLevel, self->carried, 0);
        SetPosition__6CActorFRC7vector3(self->carried, fn_8017F180(self, 3.0f));
    }
    CActor* message = get__17safe_ptrCFv(&self->message);
    if (!message) {
        message = fn_801A0C3C(__nw__FUi(696));
        link__t8safe_ptr1Z6CActorP6CActor(&self->message, message);
    } else {
        message->Reset();
        for (int i = 0; i < message->Children().count; i++) fn_800D2A54(message, i)->Finish();
    }
    Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0, 0, 0, 0), 0, 0, 0, 0, -1.0f, 0, 0);
    SpawnActor__6CLevelFP6CActorP6CActor(oldLevel, __opP6CActor__Ct8safe_ptr1Z6CActor(&self->message), 0);
    SetGridPlacements__6CActorFv(__rf__17safe_ptrCFv(&self->message));
    if (newLevel != portalLevel) {
        CMicrophone* microphone = Microphone__6CLevelCFi(portalLevel, 0);
        if (microphone) fn_80050BD4(portalLevel, microphone);
        if (!Microphone__6CLevelCFi(newLevel, 0)) fn_80158074(newLevel);
    }
    fn_8020EA20(self->interest, self, 1, lbl_8031E3A0, 0);
    self->Physics()->velocity.x *= 0.4f;
    vector3& velocity = self->Physics()->velocity;
    velocity.z *= 0.4f;
    float distance = 3.5f;
    if (x_strstr__FPCcT0(oldLevel->name, "ac2_exterior_dry") || x_strstr__FPCcT0(oldLevel->name, "minaret_portal")) distance += 1.7f;
    fn_8019BCE4(self, UnscaledWorldPosition__6CActorCFRC7vector3(target, vector3(0.0f, 0.0f, distance)))->duration = 4.0f;
}
