// Vexx (GJXP51) - Sliph: hides in a hole, comes out for the player, and attacks with its long neck
// Range: 0x801DE720 - 0x801E0944 (8740 bytes, 93 functions). The original file is Sliph.cpp; its name and the class are from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80285CF8-0x802860F8, .data 0x802A7E00-0x802A7E0C and .bss 0x8031EC9C-0x8031ECAC.
//
// The PS2 build has the functions in the order of the source file. Retail has the large ones first; the others follow in that order.
#include "game/paired_matrix.hpp"

// The compiler makes the method table here. The build compares it with retail and links the retail one (link order).
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80285CF8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80285D24[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80285D40[] = "Filename not saved in release builds.";
extern const char lbl_80285D68[] = "";

// A time to wait, picked at random around a base value. INFERRED: the name
struct CRandomTimer {
    CRandomTimer() : m_base(-1.0f), m_variation(-1.0f), m_limit(-1.0f), m_elapsed(-1.0f) {}
    void Start() {
        m_limit = m_base + x_frand__Fff(-m_variation, m_variation);
        m_limit = maxFloat(m_limit, 0.0f);
        m_elapsed = 0.0f;
    }
    bool Advance(float time) {
        m_elapsed += time;
        return m_elapsed > m_limit;
    }

    float m_base;
    float m_variation;
    float m_limit;
    float m_elapsed;
};

// How far the neck bends. INFERRED: the name
struct CNeckPitch {
    float m_lowest;
    float m_highest;
    float m_current;
    float unknown12;
};

class CSliph : public CCreature {
public:
    CSliph(const char* name, const char* className, const char* geometryFileName);
    virtual inline ~CSliph();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int EnterStunnedOrNextBestMode();
    virtual void DetectAndTargetPlayer();
    virtual int DoIdle();
    virtual int DoAttack();
    virtual void AdvanceIdleMode(float time);
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual void AdvanceRecoverMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    static const matrix4* HeadTrackCallBack(const matrix4* parent, const matrix4* bone, const vector3& unused, int number, void* actor);

    // The functions of the mode table
    static void EnterHide(CActor& actor);
    static void AdvanceHide(CActor& actor, float time);
    static void ExitHide(CActor& actor);
    static void EnterPeek(CActor& actor);
    static void AdvancePeek(CActor& actor, float time);
    static void ExitPeek(CActor& actor);
    static void EnterEnterHole(CActor& actor);
    static void AdvanceEnterHole(CActor& actor, float time);
    static void ExitEnterHole(CActor& actor);
    static void EnterExitHole(CActor& actor);
    static void AdvanceExitHole(CActor& actor, float time);
    static void ExitExitHole(CActor& actor);
    static void EnterThrow(CActor& actor);
    static void AdvanceThrow(CActor& actor, float time);
    static void ExitThrow(CActor& actor);
    static void EnterAttack1(CActor& actor);
    static void AdvanceAttack1(CActor& actor, float time);
    static void ExitAttack1(CActor& actor);
    static void EnterAttack2(CActor& actor);
    static void AdvanceAttack2(CActor& actor, float time);
    static void ExitAttack2(CActor& actor);
    static void EnterAttack3(CActor& actor);
    static void AdvanceAttack3(CActor& actor, float time);
    static void ExitAttack3(CActor& actor);
    static void EnterAttack4(CActor& actor);
    static void AdvanceAttack4(CActor& actor, float time);
    static void ExitAttack4(CActor& actor);
    static void EnterAttack5(CActor& actor);
    static void AdvanceAttack5(CActor& actor, float time);
    static void ExitAttack5(CActor& actor);
    static void EnterAttack6(CActor& actor);
    static void AdvanceAttack6(CActor& actor, float time);
    static void ExitAttack6(CActor& actor);
    static void EnterAttack7(CActor& actor);
    static void AdvanceAttack7(CActor& actor, float time);
    static void ExitAttack7(CActor& actor);

    void EnterHideMode();
    void AdvanceHideMode(float time);
    void ExitHideMode();
    void EnterPeekMode();
    void AdvancePeekMode(float time);
    void ExitPeekMode();
    void EnterEnterHoleMode();
    void AdvanceEnterHoleMode(float time);
    void ExitEnterHoleMode();
    void EnterExitHoleMode();
    void AdvanceExitHoleMode(float time);
    void ExitExitHoleMode();
    void EnterAttack1Mode();
    void AdvanceAttack1Mode(float time);
    void ExitAttack1Mode();
    void EnterAttack2Mode();
    void AdvanceAttack2Mode(float time);
    void ExitAttack2Mode();
    void EnterAttack3Mode();
    void AdvanceAttack3Mode(float time);
    void ExitAttack3Mode();
    void EnterAttack4Mode();
    void AdvanceAttack4Mode(float time);
    void ExitAttack4Mode();
    void EnterAttack5Mode();
    void AdvanceAttack5Mode(float time);
    void ExitAttack5Mode();
    void EnterAttack6Mode();
    void AdvanceAttack6Mode(float time);
    void ExitAttack6Mode();
    void EnterAttack7Mode();
    void AdvanceAttack7Mode(float time);
    void ExitAttack7Mode();
    void EnterThrowMode();
    void AdvanceThrowMode(float time);
    void ExitThrowMode();

    matrix4 m_headMatrix;    // 1400: HeadTrackCallBack returns it
    CNeckPitch m_neck;       // 1464
    vector3 m_attackPoint;   // 1480
    vector3 m_headPosition;  // 1492
    CRandomTimer m_hidden;   // 1504: properties "bhdtm" and "rhdtm"
};

extern "C" {
extern const CActorModeInfo m_ModeTable__6CSliph[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature

matrix4 multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");

void __ct__9CCreatureFPCcPCcPCc(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
int x_strcmp__FPCcT0(const char*, const char*);
void BeginDangling__13CPlayerObjectFP6CActori(CActor* player, CActor* from, int);
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CActor*, int bone, const matrix4* (*function)(const matrix4*, const matrix4*, const vector3&, int, void*), void* context, int);
void DeactivateOverrideBone__6CActorCFi(CActor*, int bone);  // stops the function of the bone. INFERRED
void ActivateOverrideBone__6CActorCFi(CActor*, int bone);  // starts it. INFERRED
}

extern "C" const CActorModeInfoList m_ModeHierarchy__6CSliph = {m_ModeTable__6CSliph, &m_ModeHierarchy__9CCreature};

#define MODE(id, name, function) {id, name, CSliph::Enter##function, CSliph::Advance##function, CSliph::Exit##function, 0, 0, 0}
extern "C" const CActorModeInfo m_ModeTable__6CSliph[] = {
    MODE(19, "Hide", Hide),
    MODE(20, "Peek", Peek),
    MODE(21, "Enter", EnterHole),
    MODE(22, "Exit", ExitHole),
    MODE(30, "Throw", Throw),
    MODE(23, "Attack1", Attack1),
    MODE(24, "Attack2", Attack2),
    MODE(25, "Attack3", Attack3),
    MODE(26, "Attack4", Attack4),
    MODE(27, "Attack5", Attack5),
    MODE(28, "Attack6", Attack6),
    MODE(29, "Attack7", Attack7),
    {0, 0, 0, 0, 0, 0, 0, 0},
};
#undef MODE

inline matrix4 operator*(const matrix4& a, const matrix4& b) { return multiply(a, b); }
inline void RotateY(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    matrix = multiply(T, matrix);
}
inline double Square(double value) { return value * value; }
inline float SquaredDistance(const vector3& a, const vector3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline int PreviousMode(const CActor* actor) { return LacksMode(actor) ? 0 : actor->m_mode->m_previous; }

// The attack that the player can see: the neck goes to the place where the player was. INFERRED: the name
#define IS_ATTACKING(actor) \
    (ModeNumber(actor) == 5 || ModeNumber(actor) == 23 || ModeNumber(actor) == 24 || ModeNumber(actor) == 25 \
     || ModeNumber(actor) == 26 || ModeNumber(actor) == 27 || ModeNumber(actor) == 28 || ModeNumber(actor) == 29)

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031ECA8).
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;

// 0x801DE720 (644 bytes)
void CSliph::Update(float time) {
    static const char* ATTACH_PLAYER_CAUSE_NAME = "AttachPlayer";
    if (!fn_801CD7E8())
        return;
    DetectAndTargetPlayer();
    ActivateOverrideBone__6CActorCFi(this, 12);
    if (IS_ATTACKING(this)) {
        ActivateOverrideBone__6CActorCFi(this, 5);
        if (ModeTime() > 0.1f && HitStunLeft(Player(this)) < 0.0001f && SquaredDistance(m_headPosition, Player(this)->Position()) < Square(2.0f)) {
            HandleCause(6, this, ATTACH_PLAYER_CAUSE_NAME);
            m_alsoIgnores |= 8;
            SetMode(30);
        }
    } else {
        DeactivateOverrideBone__6CActorCFi(this, 5);
        m_turnTarget.Set(Player(this));
        TurnTowardsTarget(time);
    }
    CCreature::Update(time);
}

extern "C" const CProperty MemberProperties__6CSliph[] = {
    {"bhdtm", 13, 1504, 0},
    {"rhdtm", 13, 1508, 0},
    {0, 0, 0, 0},
};

// 0x801DE9A4 (536 bytes)
void CSliph::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* GRABBED_PLAYER = "GrabbedPlayer";
    static const char* THROW_PLAYER = "ThrowPlayer";
    if (message) {
        CCreature* player = Player(this);
        if (!x_strcmp__FPCcT0(message, GRABBED_PLAYER)) {
            BeginDangling__13CPlayerObjectFP6CActori(player, this, 0);
        } else if (!x_strcmp__FPCcT0(message, THROW_PLAYER)) {
            player->HandleMessage(player, 9, 0, 0);
            m_alsoIgnores &= ~8;
            ChangeAngles(player).x = 0.0f;
            ChangeAngles(player).z = 0.0f;
            ChangeAngles(player).y = m_rotation.Angles().y;
            BounceAndDamage(*Player(this));
        }
    }
    CActor::HandleHey(caller, other, message, range);
}

// 0x801DEBBC (2432 bytes)
// Bone callback: remembers where the head is, and turns the neck to the place where the player was seen.
const matrix4* CSliph::HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor) {
    CSliph* self = static_cast<CSliph*>(static_cast<CActor*>(actor));
    if (IsDead(Player(self)))
        return m2;

    matrix4 world = self->m_objectToWorld;
    world = world * *m1;
    world.AddTranslate(self->m_objectToWorld.TransformNoTranslate(vector3(0.0f, self->m_height, 0.0f)));
    vector3 position = world.GetTranslation();
    if (bone == 12) {
        self->m_headPosition = position;
        return m2;
    }
    CNeckPitch& neck = self->m_neck;

    matrix4 parent;
    self->m_geometry->GetBindMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    vector3 target = self->m_attackPoint;
    target -= position;

    vector3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float targetPitch = -Pitch(target);
    pitch = Clamp(-x_ModAngle2__Ff(targetPitch - pitch), neck.m_lowest, neck.m_highest);

    float offset = 0.0f;
    switch (self->ModeId()) {
        case 5:
            offset = 0.0f;
            break;
        case 23:
            offset = -1.0471976f;
            break;
        case 24:
            offset = -1.3089969f;
            break;
        case 25:
            offset = -1.0471976f;
            break;
        case 26:
            offset = 1.0471976f;
            break;
        case 27:
            offset = 1.5707964f;
            break;
        case 28:
            offset = 3.1415927f;
            break;
        case 29:
            offset = 2.3561945f;
            break;
    }
    const float turnRate = 0.1f;
    neck.m_current += turnRate * x_MinAngleDiff__Fff(pitch + offset, neck.m_current);

    matrix4 local;
    self->m_geometry->GetBindMatrix(bone, local);
    local.ClearTranslation();
    self->m_headMatrix = parent;
    self->m_headMatrix = self->m_headMatrix * local;
    RotateY(self->m_headMatrix, neck.m_current);
    return &self->m_headMatrix;
}

// 0x801DF53C (288 bytes)
void CSliph::DetectAndTargetPlayer() {
    if (ModeNumber(this) != 5 && ModeNumber(this) != 23 && ModeNumber(this) != 24 && ModeNumber(this) != 25
        && ModeNumber(this) != 26 && ModeNumber(this) != 27 && ModeNumber(this) != 28 && ModeNumber(this) != 29 && ModeNumber(this) != 30
        && PreviousMode(this) != 30) {
        m_turningScale = 1.0f;
        CCreature::DetectAndTargetPlayer();
    } else {
        m_turningScale = 0.0f;
    }
}

// 0x801DF65C (384 bytes)
int CSliph::DoAttack() {
    static float near = Square(7.25f);
    if (FlatDistanceSquared(this, Player(this)) < near && Absolute(YawTo(*Player(this))) < 0.2617994f) {
        vector3 path = Player(this)->Position();
        path -= m_headPosition;
        CCollision collision;
        if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, collision, this, 2, m_headPosition, path, 0.0f))
            return SetMode(5);
    }
    return 0;
}

// 0x801DF7DC (336 bytes)
// Picks the attack that reaches as far as the target.
void CSliph::AdvanceAttackMode(float time) {
    if (ModeTime() > 0.2f) {
        float square = FlatDistanceSquared(Position(), m_attackPoint);
        int mode;
        if (square < Square(1.5f))
            mode = 23;
        else if (square < Square(2.5f))
            mode = 24;
        else if (square < Square(3.5f))
            mode = 25;
        else if (square < Square(4.5f))
            mode = 26;
        else if (square < Square(5.5))
            mode = 27;
        else if (square < Square(6.0f))
            mode = 28;
        else
            mode = 29;
        SetMode(mode);
    }
    CCreature::AdvanceAttackMode(time);
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_8028605C[] = "Blocking on an async load for CRC=%x.\n";
// The functions from here on are inline: the compiler writes them out in the order of their definitions.

// 0x801DF954 (12 bytes)
inline const CActorModeInfo* CSliph::ModeTable() const {
    return m_ModeTable__6CSliph;
}

// 0x801DF960 (12 bytes)
inline const CActorModeInfoList* CSliph::ModeHierarchy() const {
    return &m_ModeHierarchy__6CSliph;
}

// 0x801DF96C (32 bytes)
inline void CSliph::EnterHide(CActor& actor) {
    static_cast<CSliph&>(actor).EnterHideMode();
}

// 0x801DF98C (32 bytes)
inline void CSliph::AdvanceHide(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceHideMode(time);
}

// 0x801DF9AC (32 bytes)
inline void CSliph::ExitHide(CActor& actor) {
    static_cast<CSliph&>(actor).ExitHideMode();
}

// 0x801DF9CC (32 bytes)
inline void CSliph::EnterPeek(CActor& actor) {
    static_cast<CSliph&>(actor).EnterPeekMode();
}

// 0x801DF9EC (32 bytes)
inline void CSliph::AdvancePeek(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvancePeekMode(time);
}

// 0x801DFA0C (32 bytes)
inline void CSliph::ExitPeek(CActor& actor) {
    static_cast<CSliph&>(actor).ExitPeekMode();
}

// 0x801DFA2C (32 bytes)
inline void CSliph::EnterEnterHole(CActor& actor) {
    static_cast<CSliph&>(actor).EnterEnterHoleMode();
}

// 0x801DFA4C (32 bytes)
inline void CSliph::AdvanceEnterHole(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceEnterHoleMode(time);
}

// 0x801DFA6C (32 bytes)
inline void CSliph::ExitEnterHole(CActor& actor) {
    static_cast<CSliph&>(actor).ExitEnterHoleMode();
}

// 0x801DFA8C (32 bytes)
inline void CSliph::EnterExitHole(CActor& actor) {
    static_cast<CSliph&>(actor).EnterExitHoleMode();
}

// 0x801DFAAC (32 bytes)
inline void CSliph::AdvanceExitHole(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceExitHoleMode(time);
}

// 0x801DFACC (32 bytes)
inline void CSliph::ExitExitHole(CActor& actor) {
    static_cast<CSliph&>(actor).ExitExitHoleMode();
}

// 0x801DFAEC (32 bytes)
inline void CSliph::EnterThrow(CActor& actor) {
    static_cast<CSliph&>(actor).EnterThrowMode();
}

// 0x801DFB0C (32 bytes)
inline void CSliph::AdvanceThrow(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceThrowMode(time);
}

// 0x801DFB2C (32 bytes)
inline void CSliph::ExitThrow(CActor& actor) {
    static_cast<CSliph&>(actor).ExitThrowMode();
}

// 0x801DFB4C (32 bytes)
inline void CSliph::EnterAttack1(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack1Mode();
}

// 0x801DFB6C (32 bytes)
inline void CSliph::AdvanceAttack1(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack1Mode(time);
}

// 0x801DFB8C (32 bytes)
inline void CSliph::ExitAttack1(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack1Mode();
}

// 0x801DFBAC (32 bytes)
inline void CSliph::EnterAttack2(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack2Mode();
}

// 0x801DFBCC (32 bytes)
inline void CSliph::AdvanceAttack2(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack2Mode(time);
}

// 0x801DFBEC (32 bytes)
inline void CSliph::ExitAttack2(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack2Mode();
}

// 0x801DFC0C (32 bytes)
inline void CSliph::EnterAttack3(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack3Mode();
}

// 0x801DFC2C (32 bytes)
inline void CSliph::AdvanceAttack3(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack3Mode(time);
}

// 0x801DFC4C (32 bytes)
inline void CSliph::ExitAttack3(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack3Mode();
}

// 0x801DFC6C (32 bytes)
inline void CSliph::EnterAttack4(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack4Mode();
}

// 0x801DFC8C (32 bytes)
inline void CSliph::AdvanceAttack4(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack4Mode(time);
}

// 0x801DFCAC (32 bytes)
inline void CSliph::ExitAttack4(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack4Mode();
}

// 0x801DFCCC (32 bytes)
inline void CSliph::EnterAttack5(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack5Mode();
}

// 0x801DFCEC (32 bytes)
inline void CSliph::AdvanceAttack5(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack5Mode(time);
}

// 0x801DFD0C (32 bytes)
inline void CSliph::ExitAttack5(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack5Mode();
}

// 0x801DFD2C (32 bytes)
inline void CSliph::EnterAttack6(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack6Mode();
}

// 0x801DFD4C (32 bytes)
inline void CSliph::AdvanceAttack6(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack6Mode(time);
}

// 0x801DFD6C (32 bytes)
inline void CSliph::ExitAttack6(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack6Mode();
}

// 0x801DFD8C (32 bytes)
inline void CSliph::EnterAttack7(CActor& actor) {
    static_cast<CSliph&>(actor).EnterAttack7Mode();
}

// 0x801DFDAC (32 bytes)
inline void CSliph::AdvanceAttack7(CActor& actor, float time) {
    static_cast<CSliph&>(actor).AdvanceAttack7Mode(time);
}

// 0x801DFDCC (32 bytes)
inline void CSliph::ExitAttack7(CActor& actor) {
    static_cast<CSliph&>(actor).ExitAttack7Mode();
}

// 0x801DFDEC (48 bytes)
CSliph::~CSliph() {}

// The original linker removed the separate copy of the constructor, but kept its constants (0x80286084). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CSliph::CSliph(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_hidden.m_base = 0.0f;
    m_hidden.m_variation = 0.0f;
    m_neck.m_lowest = -1.0471976f;
    m_neck.m_highest = 1.0471976f;
    m_neck.m_current = 0.0f;
    m_neck.unknown12 = 1.5707964f;
    m_hasFixedNudges = 1;
}

// 0x801DFE1C (56 bytes)
inline void CSliph::Setup() {
    CCreature::Setup();
    m_privateSettings |= 4096;
}

// 0x801DFE54 (204 bytes)
inline void CSliph::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    m_privateSettings |= 0x100000;
    CActorTypeInfo* info = const_cast<CActorTypeInfo*>(m_typeInfo);
    if (info)
        info->m_bounds.m_size *= 1.1f;
    RefreshCollisionGeometry();
    SetMode(19);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 5, HeadTrackCallBack, this, 0);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 12, HeadTrackCallBack, this, 0);
}

// 0x801DFF20 (184 bytes)
inline CActor* CSliph::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSliph(name, className, geometryFileName);
}

// 0x801DFFD8 (104 bytes)
inline int CSliph::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__6CSliph))
        parsed = 1;
    else if (CCreature::ParseProperty(parser))
        parsed = 1;
    return parsed;
}

// 0x801E0040 (8 bytes)
inline int CSliph::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801E0048 (96 bytes)
inline int CSliph::EnterStunnedOrNextBestMode() {
    SetMode(0);
    return SetMode(21);
}

// 0x801E00A8 (140 bytes)
inline void CSliph::AdvanceIdleMode(float) {
    if (!IgnoreThisTarget(*Player(this))) {
        DoAttack();
    } else if (m_countdown.m_hasExpired) {
        SetMode(21);
    }
}

// 0x801E0134 (128 bytes)
inline void CSliph::EnterAttackMode() {
    CTarget* enemy = &m_enemy;
    CCreature::EnterAttackMode();
    enemy->Set(Player(this));
    m_attackPoint = Player(this)->m_position;
    m_ignores |= 0x20;
}

// 0x801E01B4 (144 bytes)
inline void CSliph::EnterHideMode() {
    SetRendered(0);
    m_alsoIgnores |= 8;
    ResetTargets();
    m_hidden.Start();
}

// 0x801E0244 (192 bytes)
inline void CSliph::AdvanceHideMode(float time) {
    if (m_hidden.Advance(time))
        SetMode(20);
    CActor* enemy = m_enemy.Actor();
    if (enemy != 0 && !IgnoreThisTarget(*enemy))
        SetMode(22);
}

// 0x801E0304 (128 bytes)
inline void CSliph::ExitHideMode() {
    m_hidden.Start();
    m_alsoIgnores &= ~8;
}

// 0x801E0384 (4 bytes)
inline void CSliph::EnterPeekMode() {}

// 0x801E0388 (88 bytes)
inline void CSliph::AdvancePeekMode(float) {
    SetRendered(1);
    if (m_animationHasEnded)
        SetMode(21);
}

// 0x801E03E0 (4 bytes)
inline void CSliph::ExitPeekMode() {}

// 0x801E03E4 (4 bytes)
inline void CSliph::EnterEnterHoleMode() {}

// 0x801E03E8 (72 bytes)
inline void CSliph::AdvanceEnterHoleMode(float) {
    if (m_animationHasEnded)
        SetMode(19);
}

// 0x801E0430 (4 bytes)
inline void CSliph::ExitEnterHoleMode() {}

// 0x801E0434 (4 bytes)
inline void CSliph::EnterExitHoleMode() {}

// 0x801E0438 (88 bytes)
inline void CSliph::AdvanceExitHoleMode(float) {
    SetRendered(1);
    if (m_animationHasEnded)
        SetMode(1);
}

// 0x801E0490 (4 bytes)
inline void CSliph::ExitExitHoleMode() {}

// 0x801E0494 (96 bytes)
inline int CSliph::DoIdle() {
    int changed;
    if (ModeId() == 22)
        changed = 0;
    else
        changed = SetMode(1);
    return changed;
}

// 0x801E04F4 (72 bytes)
inline void CSliph::AdvanceRecoverMode(float) {
    if (m_animationHasEnded)
        SetMode(1);
}

// 0x801E053C (4 bytes)
inline void CSliph::EnterAttack1Mode() {}

// 0x801E0540 (104 bytes)
inline void CSliph::AdvanceAttack1Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E05A8 (4 bytes)
inline void CSliph::ExitAttack1Mode() {}

// 0x801E05AC (4 bytes)
inline void CSliph::EnterAttack2Mode() {}

// 0x801E05B0 (104 bytes)
inline void CSliph::AdvanceAttack2Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0618 (4 bytes)
inline void CSliph::ExitAttack2Mode() {}

// 0x801E061C (4 bytes)
inline void CSliph::EnterAttack3Mode() {}

// 0x801E0620 (104 bytes)
inline void CSliph::AdvanceAttack3Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0688 (4 bytes)
inline void CSliph::ExitAttack3Mode() {}

// 0x801E068C (4 bytes)
inline void CSliph::EnterAttack4Mode() {}

// 0x801E0690 (104 bytes)
inline void CSliph::AdvanceAttack4Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E06F8 (4 bytes)
inline void CSliph::ExitAttack4Mode() {}

// 0x801E06FC (4 bytes)
inline void CSliph::EnterAttack5Mode() {}

// 0x801E0700 (104 bytes)
inline void CSliph::AdvanceAttack5Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0768 (4 bytes)
inline void CSliph::ExitAttack5Mode() {}

// 0x801E076C (4 bytes)
inline void CSliph::EnterAttack6Mode() {}

// 0x801E0770 (104 bytes)
inline void CSliph::AdvanceAttack6Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E07D8 (4 bytes)
inline void CSliph::ExitAttack6Mode() {}

// 0x801E07DC (4 bytes)
inline void CSliph::EnterAttack7Mode() {}

// 0x801E07E0 (104 bytes)
inline void CSliph::AdvanceAttack7Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0848 (4 bytes)
inline void CSliph::ExitAttack7Mode() {}

// 0x801E084C (4 bytes)
inline void CSliph::EnterThrowMode() {}

// 0x801E0850 (196 bytes)
inline void CSliph::AdvanceThrowMode(float) {
    m_turningScale = 0.0f;
    if (m_animationHasEnded) {
        SetMode(21);
        m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    }
}

// 0x801E0914 (4 bytes)
inline void CSliph::ExitThrowMode() {}
