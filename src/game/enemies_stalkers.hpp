#ifndef GAME_ENEMIES_STALKERS_HPP
#define GAME_ENEMIES_STALKERS_HPP
// Shared by the units of the minion, which fights with a weapon, the enemy that turns its head to its target, and the enemy that hides
// (0x801DC458 - 0x801E0134).
//
// INFERRED: the names of the types and fields come from what the code does with them. "Minion" and "Hide" are texts of the game.
#include "game/enemies_flymbee.hpp"

const float R_180 = 3.1415927f;

inline float Magnitude(float a) { return (a < 0 ? (float)-a : a); }

struct Matrix4 {
    float M[4][4];
    Matrix4() {}
    void Identity() {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
    void ClearTranslation() {
        M[3][0] = 0.0f;
        M[3][1] = 0.0f;
        M[3][2] = 0.0f;
    }
    void Translate(const Vec3& T) {
        M[3][0] += T.x;
        M[3][1] += T.y;
        M[3][2] += T.z;
    }
    Vec3 GetTranslation() const { return Vec3(M[3][0], M[3][1], M[3][2]); }
    // Inverse of a matrix with rotation, scale and translation.
    bool InvertSRT() {
        Matrix4 Src(*this);
        float Determinant;
        float c1 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
        float c0 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
        float c2 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
        Determinant = M[0][0] * c1 - M[0][1] * c0 + M[0][2] * c2;
        if (Magnitude(Determinant) < 0.0001f)
            return false;
        Determinant = 1.0f / Determinant;
        M[0][0] = Determinant * c1;
        M[0][1] = -Determinant * (Src.M[0][1] * Src.M[2][2] - Src.M[0][2] * Src.M[2][1]);
        M[0][2] = Determinant * (Src.M[0][1] * Src.M[1][2] - Src.M[0][2] * Src.M[1][1]);
        M[0][3] = 0.0f;
        M[1][0] = -Determinant * c0;
        M[1][1] = Determinant * (Src.M[0][0] * Src.M[2][2] - Src.M[0][2] * Src.M[2][0]);
        M[1][2] = -Determinant * (Src.M[0][0] * Src.M[1][2] - Src.M[0][2] * Src.M[1][0]);
        M[1][3] = 0.0f;
        M[2][0] = Determinant * c2;
        M[2][1] = -Determinant * (Src.M[0][0] * Src.M[2][1] - Src.M[0][1] * Src.M[2][0]);
        M[2][2] = Determinant * (Src.M[0][0] * Src.M[1][1] - Src.M[0][1] * Src.M[1][0]);
        M[2][3] = 0.0f;
        M[3][0] = -(Src.M[3][0] * M[0][0] + Src.M[3][1] * M[1][0] + Src.M[3][2] * M[2][0]);
        M[3][1] = -(Src.M[3][0] * M[0][1] + Src.M[3][1] * M[1][1] + Src.M[3][2] * M[2][1]);
        M[3][2] = -(Src.M[3][0] * M[0][2] + Src.M[3][1] * M[1][2] + Src.M[3][2] * M[2][2]);
        M[3][3] = 1.0f;
        return true;
    }
    Vec3 operator*(const Vec3& V) const {
        return Vec3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z + M[3][0],
                    M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z + M[3][1],
                    M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z + M[3][2]);
    }
    Vec3 TransformNoTranslate(const Vec3& V) const {
        return Vec3(M[0][0] * V.x + M[1][0] * V.y + M[2][0] * V.z,
                    M[0][1] * V.x + M[1][1] * V.y + M[2][1] * V.z,
                    M[0][2] * V.x + M[1][2] * V.y + M[2][2] * V.z);
    }
    void RotateY(float Ry);
    void PreRotateZ(float Rz);
};

struct BoneAnimations;
typedef const Matrix4* (*BoneCallback)(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);

extern "C" {
Matrix4 multiply(const Matrix4&, const Matrix4&) __asm__("fn_802213BC");
Matrix4& multiplyBy(Matrix4*, const Matrix4&) __asm__("fn_80244798");
}
inline Matrix4 operator*(const Matrix4& a, const Matrix4& b) { return multiply(a, b); }

inline void Matrix4::RotateY(float Ry) {
    Matrix4 T;
    float S, C;
    if (Ry == 0.0f)
        return;
    x_sincos__FfRfRf(Ry, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    *this = multiply(T, *this);
}
inline void Matrix4::PreRotateZ(float Rz) {
    Matrix4 T;
    float S, C;
    if (Rz == 0.0f)
        return;
    x_sincos__FfRfRf(Rz, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[1][0] = -S;
    T.M[0][1] = S;
    T.M[1][1] = C;
    multiplyBy(this, T);
}

// Animated skeleton of an actor.
struct Skeleton {
    char pad0[52];
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void GetBoneMatrix(int bone, Matrix4& out);     // 56
};
// The fields of an actor that turn a bone of its body.
struct Posed {
    char pad0[144];
    Skeleton* skeleton;             // 144
    char pad148[44];
    float height;                   // 192
    char pad196[132];
    Matrix4 objectToWorld;          // 328
};
inline const Posed* Pose(const Creature* self) { return reinterpret_cast<const Posed*>(self); }

struct MinionWeapon { int word0; int kind; };       // 3, 4: short; 5: long; INFERRED
struct WeaponHolder { int words[2]; MinionWeapon* weapon; };
struct Holders { int words[17]; WeaponHolder* first; };

struct Minion : Creature {
    float alertTime;                // 1400
};

struct LookAngles {
    float pitch, yaw, roll;
    LookAngles() {}
    LookAngles(float p, float y, float r) : pitch(p), yaw(y), roll(r) {}
    void Set(float p, float y, float r) { pitch = p; yaw = y; roll = r; }
};
struct Look { LookAngles lowest, highest, current; };

// Turns its head to its target.
struct Looker : Creature {
    Matrix4 head;                   // 1400
    Look look;                      // 1464
};

struct LookPitch { float lowest, highest, current, start; };
struct HideTimes { float first, second, third, fourth; };
// Hides until the player comes near.
struct Hider : Creature {
    Matrix4 head;                   // 1400
    LookPitch pitch;                // 1464
    Vec3 aim;                       // 1480
    Vec3 headPosition;              // 1492
    HideTimes times;                // 1504
};

// The table pointer as a plain field, for the functions that set it.
struct MinionTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char byte947;          // 947
    char pad948[452];
    float alertTime;                // 1400
    int word1404;
};
struct LookerTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[332];
    unsigned char byte944;          // 944
    char pad945[247];
    float value1192;                // 1192
    char pad1196[204];
    Matrix4 head;                   // 1400
    Look look;                      // 1464
    int word1500;
};
struct HiderTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char byte947;          // 947
    char pad948[452];
    Matrix4 head;                   // 1400
    LookPitch pitch;                // 1464
    Vec3 aim, headPosition;         // 1480, 1492
    HideTimes times;                // 1504
};

struct Bounds { char pad0[200]; Vec3 scale; };
struct Bounded { char pad0[508]; Bounds* bounds; };
struct Collision { int words[26]; };

extern "C" {
extern const int lbl_802CA6C0[], lbl_802CAD68[], lbl_802CB410[];
extern char lbl_802859F4[], lbl_80285A34[], lbl_80285B00[], lbl_80285C20[], lbl_80285C28[], lbl_80285D6C[], lbl_80285DD4[];
extern const Property lbl_80285B20, lbl_80285C60, lbl_80285FA4;
extern const char* lbl_802A7E00;    // "AttachPlayer"
extern const char* lbl_802A7E04;
extern const char* lbl_802A7E08;
extern int lbl_8031ECA8;
// 6.0. Not owned by enemies_hider_attack: a text of another file follows directly, and our object would end with a gap of 4 bytes.
extern const float lbl_80286058;

Creature* DrivenMachinePart__6CActorCFi(Creature*, int);
void HandleHey__6CActorFR6CActorP6CActorPCcf(Creature*, Creature*, Creature*, const char*, float);
void End__6CActorFv(ActorBase*);
void fn_800CCEB0(Creature*, int);
void fn_800D11F8(Creature*);
int fn_800D4CFC(Creature*);
void fn_800D4E6C(Creature*, Creature*);
void fn_800D62B8(Creature*, int bone, BoneCallback, void*, int);
void fn_800D62F0(Creature*, int bone);
void fn_800D6328(Creature*, int bone);
int fn_801C5EF8(Creature*);
void fn_801C42D0(Creature*);
int fn_801C6DAC(Creature*, float);       // returns a value; the order of the instructions at the call depends on it
void fn_801CD598(Creature*, int);
void fn_801CE57C(Creature*);
void fn_801DB414(int, int);
const Matrix4* fn_801DD6F4(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
const Matrix4* fn_801DEBBC(const Matrix4*, const Matrix4*, const Vec3&, int bone, void* actor);
void fn_801DD070();
void fn_801DD074(Creature*);
void fn_801DD0B8();
void fn_801DD0BC(Creature*);
void fn_801DD0DC(Creature*);
void fn_801DD188(Creature*);
void fn_801DD1A8(Creature*);
void fn_801DD1C8(Creature*);
void fn_801DD274(Creature*);
void fn_801DD294(Creature*);
void fn_801DD2B4(Creature*);
void fn_801DD374();
void fn_801DD378(Creature*);
void fn_801DD3D8(Creature*);
void fn_801DD4B8();
void fn_801DD4BC(Creature*);
void fn_801DD570();
void fn_801E01B4(int);
void fn_801E0244(int, float);
void fn_801E0304(int);
void fn_801E0384();
void fn_801E0388(int);
void fn_801E03E0();
void fn_801E03E4();
void fn_801E03E8(int);
void fn_801E0430();
void fn_801E0434();
void fn_801E0438(int);
void fn_801E0490();
void fn_801E053C();
void fn_801E0540(int);
void fn_801E05A8();
void fn_801E05AC();
void fn_801E05B0(int);
void fn_801E0618();
void fn_801E061C();
void fn_801E0620(int);
void fn_801E0688();
void fn_801E068C();
void fn_801E0690(int);
void fn_801E06F8();
void fn_801E06FC();
void fn_801E0700(int);
void fn_801E0768();
void fn_801E076C();
void fn_801E0770(int);
void fn_801E07D8();
void fn_801E07DC();
void fn_801E07E0(int);
void fn_801E0848();
void fn_801E084C();
void fn_801E0850(int);
void fn_801E0914();
}

inline WeaponHolder* HolderOf(const Creature* self) {
    return self->visibility ? reinterpret_cast<const Holders*>(self->visibility)->first : 0;
}
inline int WeaponKind(const Creature* self) { return HolderOf(self)->weapon->kind; }

inline double Square(double value) { return value * value; }

inline LookerTable* ConstructLooker(LookerTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802CAD68;
    LookAngles lowest(-0.17453292f, -0.61086524f, 0.0f);
    LookAngles highest(0.17453292f, 0.61086524f, 0.0f);
    self->look.lowest = lowest;
    self->look.highest = highest;
    self->look.current.Set(0.0f, 0.0f, 0.0f);
    self->value1192 = -1.0f;
    self->byte944 = 1;
    return self;
}

inline void ClearTimes(HideTimes& times) {
    times.first = -1.0f;
    times.second = -1.0f;
    times.third = -1.0f;
    times.fourth = -1.0f;
}
inline HiderTable* ConstructHider(HiderTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802CB410;
    ClearTimes(self->times);
    self->times.first = 0.0f;
    self->times.second = 0.0f;
    self->pitch.lowest = -1.0471976f;
    self->pitch.highest = 1.0471976f;
    self->pitch.current = 0.0f;
    self->pitch.start = 1.5707964f;
    self->byte947 = 1;
    return self;
}

// The mode before the present one.
inline int PreviousMode(const Creature* self) { return LacksMode(self) ? 0 : self->mode->words[0]; }

// INFERRED: is it at the place where it lives?
inline bool IsAtHome(Creature* self) {
    bool home = false;
    if (self->range.reach656 > 0.0f && fn_801C7A98(self, self->Position()))
        home = true;
    return home;
}

#endif
