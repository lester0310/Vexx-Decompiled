#ifndef GAME_CAMERA_BEHAVIORS_HPP
#define GAME_CAMERA_BEHAVIORS_HPP

// Shared by the small camera behaviors of span 5. Class and function names are from the PS2 build; member names are
// descriptive, and a function without a PS2 name keeps its address.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
};

struct TypeInfo {
    int words[4];
};

class CActor;
class CTextFileParser;

struct ActorPtr {
    void* links[3];

    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
};

class CActor {
public:
    vector3 WorldDirection(const vector3& direction) const __asm__("WorldDirection__6CActorCFRC7vector3");
    void SetPosition(const vector3& position) __asm__("SetPosition__6CActorFRC7vector3");
    const vector3& Position() const { return m_position; }
    vector3 CopyOfPosition() const { return m_position; }

    char pad0[72];
    vector3 m_position; // 72
    char pad84[524];
    // 608: table of virtual functions
#define SLOT(n) virtual void Slot##n();
#define SLOTS(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) SLOTS(5)
    SLOT(60)
    virtual float Slot61() const;
    SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOTS(7) SLOTS(8) SLOTS(9)
    virtual int Slot100() const;
#undef SLOTS
#undef SLOT
};

class CBlendedCamera : public CActor {
public:
    void AddPosition(const vector3& position, float weight, int priority, int, const char* name) __asm__("fn_80115514");
    void BlendPosition(int priority, float weight) __asm__("fn_8011575C");
    void AddLookAt(const vector3& position, float weight, int priority, int, const char* name) __asm__("fn_801155F8");
    void BlendLookAt(int priority, float weight) __asm__("fn_801157D4");
    vector3 LookAtPosition() const { return m_lookAt; }

    char pad612[744];
    vector3 m_lookAt;       // 1356
    char pad1368[108];
    int m_flags;            // 1476
    char pad1480[304];
    ActorPtr m_focusActor;  // 1784
};

class CCameraBehavior : public CActor {
public:
    void Update(float dt) __asm__("fn_8011657C");
    void Setup() __asm__("Setup__15CCameraBehaviorFv");
    void Activate() __asm__("fn_80116BB0");
    CBlendedCamera* Camera() const __asm__("fn_80116DA4");
    CBlendedCamera* ThirdPersonCamera() const __asm__("fn_80115E50");
    bool HasSuggestedPosition() const __asm__("fn_80116E4C");
    vector3 SuggestedPosition() const;
    void SuggestPosition(const vector3& position, int priority, int, const char* name) __asm__("fn_801162D0");

    float Weight() const { return Slot61() * m_weight; }

    char pad612[40];
    float m_weight;         // 652
    int m_followsFocus;     // 656
    char pad660[24];
    int m_flags;            // 684
    char pad688[20];
    int m_kind;             // 708
    int m_isUrgent;         // 712
    int m_keepsControl;     // 716
};

extern "C" {
extern const void* const lbl_802AFC40[]; // virtual functions of CCameraBehavior
void* __nw__FUi(unsigned int size);
void __dt__6CActorFv(void* self, int flags);
void fn_80116A0C(void* self, const char* a, const char* b, const char* c); // CCameraBehavior::CCameraBehavior
int fn_80116B48(void* self, CTextFileParser* parser);                      // CCameraBehavior::ParseProperty
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const void* properties);
}

inline void SetVirtualFunctions(CActor* actor, const void* const* table) {
    *reinterpret_cast<const void* const**>(reinterpret_cast<char*>(actor) + 608) = table;
}

#endif
