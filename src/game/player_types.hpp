// Layouts shared by the player units. Class and member names are descriptive (INFERRED).
#ifndef GAME_PLAYER_TYPES_HPP
#define GAME_PLAYER_TYPES_HPP

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    inline void RotateY(float angle);
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Clear() { x = y = z = 0.0f; }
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
    char data[8];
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
    char field144[20];
    void* collision;        // 164
    char field168[28];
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

struct CJoystick {
    int field0;
    int number;  // 4

    CJoystick(int n) : number(n) {}
    CJoystick() {}
};

struct CControls {
    char field0[36];
    CJoystick joystick;  // 36
    char field44[8];

    void SetJoystick(CJoystick j) { joystick = j; }
};

struct CSwing {
    int used;
    vector3 field4;

    void Start() { field4.x = field4.y = field4.z = 0.0f; used = 1; }
    void Clear() { field4.Clear(); used = 0; field4.x = 0.0f; }
};

struct CPlayerObject : CActor {
    char field612[4];
    int field616;                // 616
    int field620;                // 620
    char field624[4];
    int field628;                // 628
    int field632;                // 632
    int field636;                // 636
    int field640;                // 640
    float field644;              // 644
    int field648;                // 648
    int field652;                // 652
    char field656[4];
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
    char field872[456];
    CControls controls;          // 1328
    int field1380;               // 1380
    char field1384[16];
    safe_ptr target;             // 1400
    char field1412[12];
    int field1424;               // 1424
    char field1428[4];
    int field1432;               // 1432
    char field1436[12];
    float field1448;             // 1448
    int field1452;               // 1452
    int field1456;               // 1456
    char field1460[8];
    int field1468;               // 1468
    vector3 heading;             // 1472
    char field1484[12];
    float field1496;             // 1496
    vector3 climbOffsets[30];    // 1500: the hand position in each frame of the climb
    float climbLeans[30];        // 1860
    int field1980;               // 1980
    int field1984;               // 1984
    int field1988;               // 1988
    char field1992[64];
    vector3 field2056;           // 2056
    float field2068;             // 2068
    int field2072;               // 2072
    float field2076;             // 2076
    CString entrance;            // 2080
    float field2088;             // 2088
    float field2092;             // 2092
    float field2096;             // 2096
    float field2100;             // 2100
    float field2104;             // 2104
    int field2108;               // 2108
    int field2112;               // 2112
    float field2116;             // 2116
    float speed;                 // 2120
    char field2124[4];
    int field2128;               // 2128
    char field2132[4];
    vector3 field2136;           // 2136
    safe_ptr camera;             // 2148
    vector3 direction;           // 2160
    float field2172;             // 2172
    float field2176;             // 2176
    float field2180;             // 2180
    float field2184;             // 2184
    float field2188;             // 2188
    int field2192;               // 2192
    float field2196;             // 2196
    float field2200;             // 2200
    vector3 field2204;           // 2204
    float field2216;             // 2216
    int field2220;               // 2220
    char field2224[20];
    int field2244;               // 2244
    char field2248[104];
    float field2352;             // 2352
    vector3 moveDirection;       // 2356
    vector3 groundForward;       // 2368
    int field2380;               // 2380
    vector3 groundNormals[5];    // 2384
    vector3 field2444;           // 2444
    int field2456;               // 2456
    int field2460;               // 2460
    int field2464;               // 2464
    int field2468;               // 2468
    int field2472[3];            // 2472
    CCameraTrack* field2484;     // 2484
    CCameraTrack* field2488;     // 2488
    char field2492[92];
    vector3 field2584;           // 2584
    vector3 field2596;           // 2596
    int field2608;               // 2608
    int field2612;               // 2612
    int field2616;               // 2616
    int field2620;               // 2620
    int field2624;               // 2624
    char field2628[8];
    char pendingButtons[12];     // 2636: a vector
    char field2648[4];
    int field2652;               // 2652
    float field2656;             // 2656
    char field2660[8];
    int field2668;               // 2668
    int field2672;               // 2672
    char field2676[28];
    CActor* field2704;           // 2704
    float field2708;             // 2708
    char field2712[40];
    int field2752;               // 2752
    char field2756[20];
    int field2776;               // 2776
    float field2780;             // 2780
    float field2784;             // 2784
    safe_ptr field2788;          // 2788
    int field2800;               // 2800
    int field2804;               // 2804
    float jumpSpeed;             // 2808
    float field2812;             // 2812
    float field2816;             // 2816
    int field2820;               // 2820
    float field2824;             // 2824
    int field2828;               // 2828
    int field2832;               // 2832
    int hasClaws;                // 2836
    char field2840[40];
    float field2880;             // 2880
    safe_ptr message;            // 2884
    char field2896[108];
    int field3004;               // 3004
    int field3008;               // 3008
    char field3012[12];
    int field3024;               // 3024
    float field3028;             // 3028
    char field3032[4];
    int field3036;               // 3036
    int walkPair;                // 3040: which walk animations play, 0 for none
    float speedHistory[25];      // 3044
    int field3144;               // 3144
    CSwing swings[5];            // 3148
    float swingTime;             // 3228
    float field3232;             // 3232
    float field3236;             // 3236
    char field3240[4];
    int field3244;               // 3244
    int field3248;               // 3248
    float field3252;             // 3252
    char field3256[104];
    int field3360;               // 3360
    float field3364;             // 3364
    float field3368;             // 3368
    int field3372;               // 3372
    CActor* carried;             // 3376
    char field3380[72];
    float field3452;             // 3452
    char field3456[12];
    float field3468;             // 3468
    char field3472[12];
    float field3484;             // 3484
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
