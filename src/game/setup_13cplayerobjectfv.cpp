// Vexx (GJXP51) - CPlayerObject::Setup
// Address: 0x80167D38 - 0x80168304 (size 0x5CC)
// Symbol: Setup__13CPlayerObjectFv
//
// Owns .rodata 0x80279EA0-0x80279EC0, so those float constants must stay literals. The 0.0 and the strings
// before it start at an address that is not a multiple of 8 and stay external.
// Class and member names are descriptive.

struct vector3 {
    float x, y, z;

    vector3() {}
};

struct radian3 {
    float x, y, z;

    radian3() {}
};

struct quaternion {
    float x, y, z, w;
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

struct CActor;
struct CPlayerObject;
struct CActorTree;
struct CHistories;
struct CHistoryItem;
struct CHotPoints;
struct CModeStack;

struct CGame {
    char pad0[176];
    CHistories* m_histories; // 176
    char padB4[276 - 180];
    int m_276;
    char pad118[468 - 280];
    CModeStack* m_modes;     // 468
};

struct CLevel {
    char pad0[72];
    int m_flags;             // 72
    char pad4C[168 - 76];
    const char* m_entrance;  // 168
    CActorTree* m_actors;    // 172
};

struct CModel {
    char pad0[68];
    CHotPoints* m_hotPoints; // 68
};

struct CPhysics {
    char pad0[12];
    float m_gravity;         // 12
    float m_mass;            // 16
    float m_friction;        // 20
    float m_bounce;          // 24
};

struct CString {
    char data[20];
};

struct CName {
    char data[20];
};

struct safe_ptr {
    CActor* m_actor;
    safe_ptr* m_next;
    safe_ptr* m_previous;
};

struct CCollision {
    char data[104];
};

struct CRange {
    int m_low;
    int m_high;
};

struct CPlayerParameters {
    char pad0[1252 - 656];
    float m_sightRange; // 596
    float m_sightAngle; // 600
    char pad25C[672 - 604];
};

extern "C" {
radian3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
}

struct CActor {
    char pad0[68];
    int m_filterFlags;        // 68
    vector3 m_position;       // 72
    char pad54[88 - 84];
    CLevel* m_level;          // 88
    char pad5C[244 - 92];
    int m_isQuaternion;       // 244
    quaternion m_quaternion;  // 248
    radian3 m_angles;         // 264
    CPhysics* m_physics;      // 276
    char pad118[456 - 280];
    CActor* m_nextNamesake;   // 456
    char pad1CC[508 - 460];
    CModel* m_model;          // 508
    char pad200[608 - 512];

    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void SetState(int); // +608
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void PlayerEntered(CPlayerObject*, int); // +832
    virtual void PlayerStarted(CPlayerObject*, int, int, int); // +840

    radian3 Rotations() const {
        if (m_isQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CActorIterator {
    CActor* m_actor;

    operator CActor*() const { return m_actor; }
    CActorIterator& operator++() {
        m_actor = m_actor->m_nextNamesake;
        return *this;
    }
};

struct CSight {
    int m_0;
    CActor* m_owner;     // 4
    float m_angle;       // 8
    float m_rangeSquared; // 12

};

struct CTrail {
    char pad0[84];
    int m_84;

    void Stop() { m_84 = 0; }
};

struct CPlayerObject : CActor {
    char pad264[648 - 612];
    void* m_648;
    char pad28C[656 - 652];
    CPlayerParameters m_parameters; // 656
    CName m_name;             // 1328
    char pad544[1456 - 1348];
    CHistoryItem* m_1456;
    CHistoryItem* m_1460;
    CHistoryItem* m_1464;
    char pad5BC[2080 - 1468];
    CString m_entrance;       // 2080
    char pad834[2180 - 2100];
    float m_startHeight;      // 2180
    char pad888[2248 - 2184];
    CCollision m_ground;      // 2248
    char pad930[2804 - 2352];
    CHistoryItem* m_2804;
    char padAF8[2840 - 2808];
    CSight m_sight;           // 2840
    char padB28[2884 - 2856];
    safe_ptr m_message;       // 2884
    char padB50[3380 - 2896];
    int m_carryPoint;         // 3380
    char padD38[3616 - 3384];
    int m_3616;
    char padE24[3832 - 3620];
    char m_3832[3944 - 3832];
    CTrail m_trail;           // 3944
    char padFC0[14304 - 4032];
    vector3 m_14304;
    vector3 m_14316;
    char pad37F8[14384 - 14328];
    CPlayerObject* m_14384;
    char pad3834[14404 - 14388];
    int m_14404;
    int m_14408;
    int m_14412;

    bool HasName() const {
        bool result = true;
        if (!m_648) {
            result = false;
        }
        return result;
    }
};

extern "C" {
extern CGame* _g_JinxedGame;
extern CPlayerParameters g_PlayerParameters;
extern const char lbl_80273BF4[]; // "$\Data\History\Game.hst"
extern const char lbl_802770E8[]; // ""
extern const char lbl_80279B6C[];
extern const char lbl_80279E3C[]; // "CarryingObject"
extern const char lbl_80279E4C[]; // "Could not find entrance point '%s'"
extern const char lbl_80279E70[]; // "There was more than one entrance point '%s'"
extern const float lbl_80279E9C;  // 0.0f
extern float lbl_802A7A40;        // 2.85f
extern CRange fPLAYER_INTEREST_FOV;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;      // the origin

void Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(CCollision*, int, int);
void SetRotations__6CActorFfff(CActor*, float, float, float);
void SetRotations__6CActorFRC7radian3(CActor*, const radian3&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SetCollides__6CActorFi(CActor*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void UseGroundInfo__6CActorFi(CActor*, int);
void Setup__6CActorFv(CActor*);
CHistoryItem* FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char*, unsigned short);
int FollowBehavior__13CJinxedCameraCFv(const CLevel*);
int FindIndex__10CHotPointsCFPCc(const CHotPoints*, const char*);
void SetActions__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FPCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_7CActioni(void*, const char*, int);
void clear__Q25x_std6stringFv(CString*);
void __as__Q25x_std6stringFPCc(CString*, const char*);
CActorIterator FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
CActor* GetJinxedCamera__13CPlayerObjectFv(CPlayerObject*);
void Initialize__16CInterestManagerFP6CActori7vector2i(void*, CPlayerObject*, int, CRange, int);
void InitializeInventory__13CPlayerObject(CPlayerObject*);
void fn_801683AC(CPlayerObject*, CLevel*);
int fn_8015936C(CModeStack*);
void fn_8015938C(CModeStack*, void*);
void* __nw__FUi(unsigned int);
void* __ct__8CGameHUDFPC7CCamera(void*, int);
CActor* fn_801A0C3C(void*);
int link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(CActor*, const char*, color, CActor*, int, int, int, float, const color*, int);
void InitializePoleActorList__13CPlayerObjectFv(CPlayerObject*);
int HealthInHistory__13CPlayerObject(CPlayerObject*);
const int& fn_80225DFC(const int&, const int&); // max
void SetHealth__6CActorFfii(CPlayerObject*, int, int, float);
void SetHealthInHistory__13CPlayerObjecti(CPlayerObject*, int);
}

// Prepares the player for a level: history items, entrance point, physics, inventory and health.
extern "C" void Setup__13CPlayerObjectFv(CPlayerObject* self) {
    CGame* game = _g_JinxedGame;
    Reset__10CCollisionFPCQ212Intersection8CContactPCQ210CCollision5CFace(&self->m_ground, 0, 0);
    self->m_14384 = self;
    float heading = self->Rotations().y;
    SetRotations__6CActorFfff(self, lbl_80279E9C, heading, lbl_80279E9C);
    CLevel* level = self->m_level;
    SetCollides__6CActorFi(self, 1);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x10000);
    self->m_filterFlags |= 0xA000;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    self->m_startHeight = self->m_position.y + 0.5f;
    self->m_1456 = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 1);
    self->m_1460 = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 2);
    self->m_1464 = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 130);
    self->m_2804 = FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 66);
    if (!(FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16)) {
        self->m_carryPoint = FindIndex__10CHotPointsCFPCc(self->m_model->m_hotPoints, lbl_80279E3C);
    }
    if (!self->HasName()) {
        SetActions__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FPCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_7CActioni(&self->m_name, lbl_80279B6C, 11);
    }
    const char* entrance = self->m_level->m_entrance;
    clear__Q25x_std6stringFv(&self->m_entrance);
    if (entrance && *entrance) {
        CActorIterator it = FirstActorByName__10CActorTreeCFPCc(self->m_level->m_actors, entrance);
        CActor* point = it;
        if (!point) {
            LogWarning__5CGameFPCce(game, lbl_80279E4C, entrance);
        } else {
            SetPosition__6CActorFRC7vector3(self, point->m_position);
            SetRotations__6CActorFRC7radian3(self, point->Rotations());
            ++it;
            if (it) {
                LogWarning__5CGameFPCce(game, lbl_80279E70, entrance);
            }
            GetJinxedCamera__13CPlayerObjectFv(self)->PlayerEntered(self, 1);
            __as__Q25x_std6stringFPCc(&self->m_entrance, entrance);
        }
    }
    Setup__6CActorFv(self);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x1000);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x40000);
    CSight& sight = self->m_sight;
    sight.m_owner = self;
    sight.m_angle = self->m_parameters.m_sightAngle * 0.017453292f;
    sight.m_rangeSquared = self->m_parameters.m_sightRange * self->m_parameters.m_sightRange;
    Initialize__16CInterestManagerFP6CActori7vector2i(self->m_3832, self, 1, fPLAYER_INTEREST_FOV, 0);
    self->m_14404 = 0;
    self->m_14412 = 0;
    self->m_14408 = 1;
    self->m_trail.Stop();
    self->m_14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    self->m_14316 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    g_PlayerParameters = self->m_parameters;
    UseGroundInfo__6CActorFi(self, 1);
    InitializeInventory__13CPlayerObject(self);
    float mass = FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16 ? 12.0f : 40.0f;
    self->m_physics->m_mass = mass;
    self->m_physics->m_gravity = lbl_802A7A40;
    self->m_physics->m_friction = 1.0f;
    self->m_physics->m_bounce = lbl_80279E9C;
    fn_801683AC(self, level);
    self->m_3616 = 0;
    CModeStack* modes = game->m_modes;
    if (!fn_8015936C(modes)) {
        fn_8015938C(modes, __ct__8CGameHUDFPC7CCamera(__nw__FUi(680), 0));
    }
    if (self->m_level->m_flags & 1) {
        CActor* message = fn_801A0C3C(__nw__FUi(696));
        link__t8safe_ptr1Z6CActorP6CActor(&self->m_message, message);
        SpawnActor__6CLevelFP6CActorP6CActor(level, message, 0);
        Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0, 0, 0, 0), 0, 0, 0, 0, -1.0f, 0, 0);
    }
    self->SetState(1);
    InitializePoleActorList__13CPlayerObjectFv(self);
    if (FollowBehavior__13CJinxedCameraCFv(self->m_level) & 16) {
        GetJinxedCamera__13CPlayerObjectFv(self)->PlayerStarted(self, 1, 0, 1);
    } else {
        int health = fn_80225DFC(HealthInHistory__13CPlayerObject(self), 1);
        SetHealth__6CActorFfii(self, 1, 1, (float)health);
        SetHealthInHistory__13CPlayerObjecti(self, health);
    }
    game->m_276 = 0;
}
