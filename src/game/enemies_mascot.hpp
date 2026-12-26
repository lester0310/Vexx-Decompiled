#ifndef GAME_ENEMIES_MASCOT_HPP
#define GAME_ENEMIES_MASCOT_HPP
// Types of the climbing part of the player, and of the opponent in a mini game with pads (0x801EB928 - 0x801F06C4).
//
// CPlayerClimb and CWallClimber are names from the game. INFERRED: all other names come from what the code does.
#include "game/creature.hpp"

typedef float PairedFloat __attribute__((mode(PS)));

struct Matrix44 {
    union {
        float M[4][4];
        PairedFloat pairs[8];
    };
    Matrix44() {}
    Matrix44(PairedFloat p0, PairedFloat p1, PairedFloat p2, PairedFloat p3, PairedFloat p4, PairedFloat p5, PairedFloat p6, PairedFloat p7) {
        pairs[0] = p0;
        pairs[1] = p1;
        pairs[2] = p2;
        pairs[3] = p3;
        pairs[4] = p4;
        pairs[5] = p5;
        pairs[6] = p6;
        pairs[7] = p7;
    }
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    Vec3 Translation() const { return Vec3(M[3][0], M[3][1], M[3][2]); }
    void SetTranslation(const Vec3& v) {
        M[3][0] = v.x;
        M[3][1] = v.y;
        M[3][2] = v.z;
    }
    Vec3 operator*(const Vec3& v) const {
        return Vec3(M[0][0] * v.x + M[1][0] * v.y + M[2][0] * v.z + M[3][0],
                    M[0][1] * v.x + M[1][1] * v.y + M[2][1] * v.z + M[3][1],
                    M[0][2] * v.x + M[1][2] * v.y + M[2][2] * v.z + M[3][2]);
    }
    Vec3 Turned(const Vec3& v) const {
        return Vec3(M[0][0] * v.x + M[1][0] * v.y + M[2][0] * v.z,
                    M[0][1] * v.x + M[1][1] * v.y + M[2][1] * v.z,
                    M[0][2] * v.x + M[1][2] * v.y + M[2][2] * v.z);
    }
    void SetAngles(const Vec3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        M[0][0] = cy * cz + sy * sxsz;
        M[0][1] = cx * sz;
        M[0][2] = cy * sxsz - sy * cz;
        M[1][0] = sy * sxcz - sz * cy;
        M[1][1] = cx * cz;
        M[1][2] = sy * sz + sxcz * cy;
        M[2][0] = cx * sy;
        M[2][1] = -sx;
        M[2][2] = cx * cy;
        M[0][3] = M[1][3] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[3][3] = 1.0f;
    }
    void Rotate(const Vec3& angles);
    void RotateZ(float angle);
    void PreRotateY(float angle);
    void Invert();
};
extern "C" {
Matrix44 multiply(const Matrix44& a, const Matrix44& b) __asm__("__ml__FRC7matrix4RC7matrix4");
void multiplyBy(Matrix44* a, const Matrix44& b) __asm__("__amu__7matrix4FRC7matrix4");
}
inline void Matrix44::Rotate(const Vec3& angles) {
    Matrix44 turn;
    turn.SetAngles(angles);
    *this = multiply(turn, *this);
}
inline void Matrix44::RotateZ(float angle) {
    Matrix44 turn;
    float sine, cosine;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, sine, cosine);
    turn.Identity();
    turn.M[0][0] = cosine;
    turn.M[1][0] = -sine;
    turn.M[0][1] = sine;
    turn.M[1][1] = cosine;
    *this = multiply(turn, *this);
}
inline void Matrix44::PreRotateY(float angle) {
    Matrix44 turn;
    float sine, cosine;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, sine, cosine);
    turn.Identity();
    turn.M[0][0] = cosine;
    turn.M[2][0] = sine;
    turn.M[0][2] = -sine;
    turn.M[2][2] = cosine;
    multiplyBy(this, turn);
}
// The product of two matrices without a projection part, computed with paired singles.
inline Matrix44 operator*(const Matrix44& a, const Matrix44& b) {
    return Matrix44(
        __builtin_ps_madds0(a.pairs[4], b.pairs[1], __builtin_ps_madds1(a.pairs[2], b.pairs[0], __builtin_ps_muls0(a.pairs[0], b.pairs[0]))),
        __builtin_ps_madds0(a.pairs[5], b.pairs[1], __builtin_ps_madds1(a.pairs[3], b.pairs[0], __builtin_ps_muls0(a.pairs[1], b.pairs[0]))),
        __builtin_ps_madds0(a.pairs[4], b.pairs[3], __builtin_ps_madds1(a.pairs[2], b.pairs[2], __builtin_ps_muls0(a.pairs[0], b.pairs[2]))),
        __builtin_ps_madds0(a.pairs[5], b.pairs[3], __builtin_ps_madds1(a.pairs[3], b.pairs[2], __builtin_ps_muls0(a.pairs[1], b.pairs[2]))),
        __builtin_ps_madds0(a.pairs[4], b.pairs[5], __builtin_ps_madds1(a.pairs[2], b.pairs[4], __builtin_ps_muls0(a.pairs[0], b.pairs[4]))),
        __builtin_ps_madds0(a.pairs[5], b.pairs[5], __builtin_ps_madds1(a.pairs[3], b.pairs[4], __builtin_ps_muls0(a.pairs[1], b.pairs[4]))),
        __builtin_ps_madds0(a.pairs[4], b.pairs[7], __builtin_ps_madds1(a.pairs[2], b.pairs[6], __builtin_ps_madds0(a.pairs[0], b.pairs[6], a.pairs[6]))),
        __builtin_ps_madds0(a.pairs[5], b.pairs[7], __builtin_ps_madds1(a.pairs[3], b.pairs[6], __builtin_ps_madds0(a.pairs[1], b.pairs[6], a.pairs[7]))));
}
inline float Magnitude(float value) { return value < 0.0f ? -value : value; }
// Inverse of a matrix with rotation, scale and translation.
inline void Matrix44::Invert() {
    Matrix44 from(*this);
    float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
    float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
    float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
    float determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
    if (Magnitude(determinant) < 0.0001f)
        return;
    determinant = 1.0f / determinant;
    M[0][0] = determinant * c1;
    M[0][1] = -determinant * (from.M[0][1] * from.M[2][2] - from.M[0][2] * from.M[2][1]);
    M[0][2] = determinant * (from.M[0][1] * from.M[1][2] - from.M[0][2] * from.M[1][1]);
    M[0][3] = 0.0f;
    M[1][0] = -determinant * c0;
    M[1][1] = determinant * (from.M[0][0] * from.M[2][2] - from.M[0][2] * from.M[2][0]);
    M[1][2] = -determinant * (from.M[0][0] * from.M[1][2] - from.M[0][2] * from.M[1][0]);
    M[1][3] = 0.0f;
    M[2][0] = determinant * c2;
    M[2][1] = -determinant * (from.M[0][0] * from.M[2][1] - from.M[0][1] * from.M[2][0]);
    M[2][2] = determinant * (from.M[0][0] * from.M[1][1] - from.M[0][1] * from.M[1][0]);
    M[2][3] = 0.0f;
    M[3][0] = -(from.M[3][0] * M[0][0] + from.M[3][1] * M[1][0] + from.M[3][2] * M[2][0]);
    M[3][1] = -(from.M[3][0] * M[0][1] + from.M[3][1] * M[1][1] + from.M[3][2] * M[2][1]);
    M[3][2] = -(from.M[3][0] * M[0][2] + from.M[3][1] * M[1][2] + from.M[3][2] * M[2][2]);
    M[3][3] = 1.0f;
}

// The modes of the player that matter here.
enum PlayerMode {
    kModeNone = 0,
    kFall = 30,
    kHang38 = 38,
    kHang39 = 39,
    kHang40 = 40,
    kClimbUp = 42,
    kClimbDown = 43,
    kClimbLeft = 44,                // INFERRED: left and right may be exchanged
    kClimbRight = 45,
    kClimbIdle = 46,
    kMonkeyBarMove = 51,
    kMonkeyBarIdleRight = 52,
    kMonkeyBarIdleLeft = 53
};

// A mesh that plays an animation.
struct Mesh {
    char pad0[88];
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual float AnimationLength();                                            // 21
    virtual void V22();
    virtual float AnimationTime();                                              // 23
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void GetBoneMatrix(Matrix44& matrix, int bone, int animation, float time);   // 31
};
struct MeshHolder {
    int word0;
    Mesh* mesh;                     // 4
};

struct PlayerModeState {
    PlayerMode id;
    int words[3];
    float time;                     // 16
};

struct ModeAnimation {
    int word0;
    int index;                      // 4
};

struct Joystick {
    int word0;
    int number;                     // 4
    unsigned Held() const;
};
struct JoystickState {
    int words0[6];
    unsigned buttons;               // 24
    int words28[14];
};

struct MascotActor;
extern "C" void* Refresh__6CActorCFv(const MascotActor*);

struct MascotActor {
    char pad0[46];
    unsigned char isOn;             // 46
    char pad47[3];
    unsigned char matrixIsOld;      // 50
    char pad51[21];
    Vec3 position;                  // 72
    char pad84[4];
    Level* level;                   // 88
    char pad92[32];
    MascotActor* parent;            // 124
    char pad128[16];
    MeshHolder* mesh;               // 144
    char pad148[128];
    Physics* physics;               // 276
    char pad280[44];
    PlayerModeState* mode;          // 324
    Matrix44 toWorld;               // 328
    Matrix44 toLocal;               // 392
    char pad456[152];

#define MASCOT_SLOTS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
    virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();
    MASCOT_SLOTS8(A) MASCOT_SLOTS8(B) MASCOT_SLOTS8(C) MASCOT_SLOTS8(D) MASCOT_SLOTS8(E)
    MASCOT_SLOTS8(F) MASCOT_SLOTS8(G) MASCOT_SLOTS8(H) MASCOT_SLOTS8(I)
    virtual void V73(); virtual void V74(); virtual void V75();
    virtual void SetMode(int mode); // 76
    MASCOT_SLOTS8(J) MASCOT_SLOTS8(K)
    virtual void V93(); virtual void V94(); virtual void V95(); virtual void V96();
    virtual void UpdateMatrix(void* parent);                                    // 97

    void Refresh() {
        if (matrixIsOld) {
            UpdateMatrix(parent ? Refresh__6CActorCFv(parent) : 0);
            matrixIsOld = 0;
        }
    }
    const Matrix44& ToWorld() {
        Refresh();
        return toWorld;
    }
    const Matrix44& ToLocal() {
        Refresh();
        return toLocal;
    }
    const Vec3& Position() const { return position; }
    int HasNoMode() const { return mode == 0; }
    PlayerMode ModeId() const { return HasNoMode() ? kModeNone : mode->id; }
    PlayerMode CurrentMode() const { return mode ? mode->id : kModeNone; }
    float ModeTime() const { return mode ? mode->time : 0.0f; }
    void ChangeMode(PlayerMode wanted) {
        if (wanted != CurrentMode())
            SetMode(wanted);
    }
    inline void SetVelocity(const Vec3& velocity);
};

struct WallClimber {
    int isHolding;                  // 0
    Vec3 Position() const __asm__("sym_CWallClimber_Position");
};

// What the player holds on to, for each hand.
struct HeldPoints {
    MascotActor* actors[2];
    int word8;
    Vec3 points[2];                 // 12: in the space of the actor

    Vec3 Place(int hand) const { return actors[hand]->ToWorld() * points[hand]; }
};

struct JumpSpeeds {
    char pad0[360];
    float up;                       // 360
    float side;                     // 364
    float sideUp;                   // 368

    float Up() const { return up; }
    float Side() const { return side; }
    float SideUp() const { return sideUp; }
};

struct ClimbingPlayer : MascotActor {
    char pad616[40];                // the matrices align the actor to 8 bytes
    JumpSpeeds jumps;               // 656
    char pad1028[300];
    char actions[36];               // 1328
    Joystick joystick;              // 1364
    char pad1372[72];
    float stickX, stickY;           // 1444
    char pad1452[16];
    int number;                     // 1468: which player of the game
    char pad1472[652];
    int carried;                    // 2124
    char pad2128[356];
    WallClimber* climbers[2];       // 2484
    char pad2492[168];
    int movingHand;                 // 2660: 0 or 1, 2 for none
    char pad2664[11676];
    HeldPoints held;                // 14340
    char pad14376[24];
    int tracksArms;                 // 14400

    WallClimber* Climber(int hand) const { return climbers[hand]; }
};

class CDebugI;

extern "C" {
void AddPhysics__6CActorFv(MascotActor*);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
float x_atan2__Fff(float, float);
int x_irand__Fii(int, int);
Vec3 WorldDirection__6CActorCFRC7vector3(const MascotActor*, const Vec3&);
Vec3 ForwardInWorld__6CActorCFv(const MascotActor*);
void printValue(CDebugI&, const char*, ...) __asm__("sym_CDebugI_PrintToScreen_80255BA8");
}

inline void MascotActor::SetVelocity(const Vec3& velocity) {
    if (!physics)
        AddPhysics__6CActorFv(this);
    physics->velocity = velocity;
}

inline Vec3 operator*(const Vec3& a, float s) { return Vec3(a.x * s, a.y * s, a.z * s); }
inline Vec3 Opposite(const Vec3& v, float scale) { return Vec3(-v.x * scale, -v.y * scale, -v.z * scale); }
inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline float Length(const Vec3& v) { return x_sqrt__Ff(v.SquaredLength()); }

inline void NormalizeOrGrow(Vec3& v) {
    float square = v.x * v.x + v.y * v.y + v.z * v.z;
    if (square >= 1.0e-7f) {
        v *= x_1oversqrt__Ff(square);
        return;
    }
    float x = v.x * 1000000.0f, y = v.y * 1000000.0f, z = v.z * 1000000.0f;
    square = x * x + y * y + z * z;
    if (square >= 1.0e-7f) {
        square = x_1oversqrt__Ff(square);
        v.x = x * square;
        v.y = y * square;
        v.z = z * square;
    }
}

// Opponents in the mini game with pads.

struct PadGame;
struct PadGameLevel {
    char pad0[940];
    void* player;                   // 940
};

// An action that starts after a time.
struct TimedAction {
    int words[4];
    TimedAction(int action, float time) __asm__("__ct__Q211CBaseVexxAI14AIPlayerActionFif");
};
struct TimedActions {
    int allocator;
    TimedAction* first;
    TimedAction* last;
    TimedAction* capacity;

    unsigned Count() const { return last - first; }
    bool IsEmpty() const { return last <= first; }
    void Add(const TimedAction& action) __asm__("push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction");
    void Clear() __asm__("clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv");
};
struct ListAllocator {
    ListAllocator() {}
};
struct IntList {
    int allocator;
    int* first;
    int* last;
    int* capacity;

    int& operator[](int index) const { return first[index]; }
    int* begin() const { return first; }
    int* end() const { return last; }

    struct Iterator {
        int* p;
        Iterator() {}
        Iterator(int* q) : p(q) {}
    };
};

struct PadUser {
    char pad0[648];
    int isStanding;                 // 648

    bool IsStanding() const {
        bool standing = true;
        if (!isStanding)
            standing = false;
        return standing;
    }
};
struct Pad {
    MascotActor* actor;             // off when the pad is gone
    PadUser* user;                  // 4: who stands on it
    IntList neighbours;             // 8
};
struct PadList {
    int allocator;
    Pad* first;
    Pad* last;
    Pad* capacity;

    int Count() const { return last - first; }
    Pad& operator[](int index) const { return first[index]; }
};
struct PadBoard {
    int word0;
    PadList pads;                   // 4
    const PadList& Pads() const { return pads; }
};
struct PadGameBase {
    char pad0[608];
    MASCOT_SLOTS8(A) MASCOT_SLOTS8(B) MASCOT_SLOTS8(C) MASCOT_SLOTS8(D) MASCOT_SLOTS8(E) MASCOT_SLOTS8(F)
    MASCOT_SLOTS8(G) MASCOT_SLOTS8(H) MASCOT_SLOTS8(I) MASCOT_SLOTS8(J) MASCOT_SLOTS8(K) MASCOT_SLOTS8(L)
    virtual void V97(); virtual void V98();
    virtual int IsOut(ClimbingPlayer*);                                         // 99
};
struct PadGame : PadGameBase {
    char pad612[96];
    int hasStarted;                 // 708
    char pad712[152];
    int padOfPlayer[9];             // 864
    PadBoard* board;                // 900
};

// How long an opponent waits before it moves.
struct PadWait {
    const void* table;
    float time;                     // 4: negative when it does not wait
    float word8;
};
struct PadOpponent {
    char pad0[88];
    PadGameLevel* level;            // 88
    char pad92[516];
    const void* table;              // 608
    char pad612[4];
    ClimbingPlayer* player;         // 616
    char pad620[12];
    PadWait** wait;                 // 632
    char pad636[12];
    Vec3 direction;                 // 648
    char pad660[12];
    float speed;                    // 672
    ActorPtr target;                // 676
    TimedActions actions;           // 688
    char pad704[40];
    IntList freePads;               // 744
    IntList usedPads;               // 760
    int pad;                        // 776: the one it goes to, or -1
    int previousPad;                // 780

    bool HasActions() const {
        bool has = true;
        if (actions.Count() == 0)
            has = false;
        return has;
    }
};

extern "C" {
extern const float lbl_8027D4E0, lbl_8027D4E4;     // 0 and 0.95: how fast it goes
extern float lbl_8031ED18;                          // square of the distance at which it is there
extern int lbl_8031ED0C, lbl_8031ED14, lbl_8031ED20;
extern const int __vt__Q38MiniGame15CFallAwayGameAI17CStateChaseTarget[], __vt__Q28MiniGame15CFallAwayGameAI[], __vt__Q28MiniGame17CJinxedMiniGameAI[];
PadGame* sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(PadOpponent*);
void MoveTo__11CBaseVexxAIFRC7vector3(PadOpponent*, const Vec3& place);
float YawTo__6CActorCFRC6CActor(const MascotActor*, const MascotActor*);
int IsPlayerStunned__Q28MiniGame16CMiniGameRefereeCFP6CActor(void* player, ClimbingPlayer*);
IntList* createList(IntList*, unsigned count, const int& value, const ListAllocator& allocator) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FUiRCiRCQ25x_std12allocator_i_");
void destroyList(IntList*, int) __asm__("__dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv");
ActorPtr* link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, void*);
void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(PadOpponent*, int);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(PadOpponent*, int, PadWait*);
void SetState__13CStateMachineFPQ213CStateMachine6CState(PadOpponent*, PadWait*);
void __dt__11CBaseVexxAIFv(PadOpponent*, int);
int RoundOver(PadGame*);
void Setup__6CActorFv(PadOpponent*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(PadOpponent*, int);

int FindPath__Q28MiniGame15CFallAwayGameAIFRi(PadOpponent*, int& jumps);
void JumpOffOfFallingPlatform__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetCFPQ28MiniGame15CFallAwayGameAI(PadWait*, PadOpponent*);
void Reset__Q38MiniGame15CFallAwayGameAI17CStateChaseTargetFv(PadWait*);
void __sinit_FallAwayGameAI_cpp(int, int);
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(PadOpponent*, int);
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(PadWait*, int);
}

inline float Square(float x) { return x * x; }
inline float FlatDistance(const MascotActor* a, const MascotActor* b) {
    return Square(a->position.x - b->position.x) + Square(a->position.z - b->position.z);
}
inline float FlatDistance(const MascotActor* a, const Vec3& b) { return Square(a->position.x - b.x) + Square(a->position.z - b.z); }
inline bool IsLow(float y, float limit) { return y < limit; }
inline float FlatDistance(const Vec3& a, const Vec3& b) { return Square(a.x - b.x) + Square(a.z - b.z); }

#endif
