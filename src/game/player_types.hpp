// Layouts shared by the player units. Class and member names are descriptive (INFERRED).
#ifndef GAME_PLAYER_TYPES_HPP
#define GAME_PLAYER_TYPES_HPP

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    inline void RotateY(float angle);
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float DistanceSquared(const vector3& v) const { return (v - *this).LengthSquared(); }
    inline float Length() const;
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
struct quaternion {
    float x, y, z, w;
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
    bool IsSet() const { return actor != 0; }
};

struct CPhysics {
    char field0[28];
    vector3 velocity;  // 28
};

struct CLevel {
    char field0[44];
    const char* name;  // 44
    char field48[344];
    unsigned frame;    // 392
    char field396[544];
    CActor* field940;  // 940
};

struct CActorVector {
    int allocator;
    CActor** first;
    int count;  // 8
};

// The animation that plays now (field 324).
struct CAnimation {
    int id;
    int previousId;
    char field8[8];
    float phase;  // 16
};

struct CHealth {
    int field0;
    float amount;  // 4
};

struct CActor {
    char field0[50];
    unsigned char dirty;    // 50
    char field51[17];
    int flags;              // 68
    vector3 position;       // 72
    char field84[4];
    CLevel* level;          // 88
    char field92[40];
    CActorVector children;  // 132
    char field144[52];
    vector3 field196;       // 196
    char field208[36];
    int isQuaternion;       // 244
    quaternion rotation;    // 248
    vector3 angles;         // 264
    CPhysics* physics;      // 276
    char field280[44];
    CAnimation* animation;  // 324
    char field328[184];
    CHealth* health;  // 512
    char field516[92];

#define SLOTS8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); \
    virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();
    virtual const dynamic_cast_info_type* DynamicType();                          // 8
    SLOTS8(a) SLOTS8(b) SLOTS8(c) SLOTS8(d) SLOTS8(e) SLOTS8(f)
    virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4();
    virtual void Finish();                                                        // 440
    SLOTS8(h)
    virtual void i0(); virtual void i1();
    virtual void Reset();                                                         // 528
    SLOTS8(j)
    virtual void k0();
    virtual void SetState(int state);                                             // 608
    SLOTS8(l) SLOTS8(m) SLOTS8(n)
    virtual int HandleActionButton(CPlayerObject*);                               // 808
#undef SLOTS8

    CLevel* Level() const { return level; }
    inline CPhysics* Physics();
    void SetAnimationMultiplier(float rate, int);
    const CActorVector& Children() const { return children; }
    const vector3& Position() const { return position; }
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

struct CSwing {
    int used;
    float field4, field8, field12;
    void Start() { field4 = field8 = field12 = 0.0f; used = 1; }
};

struct CPlayerObject : CActor {
    char field612[32];
    float field644;              // 644
    char field648[12];
    float field660;              // 660
    char field664[60];
    float lateJumpTime;          // 724
    char field728[64];
    float field792;              // 792
    char field796[44];
    float field840;              // 840: animation phases from which an attack can go on
    float field844;              // 844
    float field848;              // 848
    float field852;              // 852
    float field856;              // 856
    char field860[8];
    float field868;              // 868
    char field872[508];
    int field1380;               // 1380
    char field1384[16];
    safe_ptr target;             // 1400
    char field1412[36];
    float field1448;             // 1448
    char field1452[20];
    vector3 heading;             // 1472
    char field1484[596];
    CString entrance;            // 2080
    char field2100[4];
    float field2104;             // 2104
    char field2108[8];
    float field2116;             // 2116
    float speed;                 // 2120
    char field2124[16];
    float field2140;             // 2140
    char field2144[4];
    safe_ptr camera;             // 2148
    vector3 direction;           // 2160
    char field2172[48];
    int field2220;               // 2220
    char field2224[132];
    vector3 moveDirection;       // 2356
    char field2368[116];
    CCameraTrack* field2484;     // 2484
    CCameraTrack* field2488;     // 2488
    char field2492[104];
    vector3 field2596;           // 2596
    char field2608[96];
    CActor* field2704;           // 2704
    char field2708[100];
    float jumpSpeed;             // 2808
    char field2812[24];
    int hasClaws;                // 2836
    char field2840[44];
    safe_ptr message;            // 2884
    char field2896[144];
    int walkPair;                // 3040: which walk animations play, 0 for none
    float speedHistory[25];      // 3044
    int field3144;               // 3144
    CSwing swings[5];            // 3148
    float swingTime;             // 3228
    char field3232[144];
    CActor* carried;             // 3376
    char field3380[108];
    char recentAttacks[344];     // 3488
    char interest[112];          // 3832
    char field3944[10392];
    float field14336;            // 14336
    char field14340[64];
    int field14404;              // 14404
};

extern "C" {
void AddPhysics__6CActorFv(CActor*);
void x_sincos__FfRfRf(float, float&, float&);
float x_sqrt__Ff(float);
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

inline float vector3::Length() const { return x_sqrt__Ff(LengthSquared()); }

#endif
