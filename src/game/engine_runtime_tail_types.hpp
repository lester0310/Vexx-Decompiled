#ifndef GAME_ENGINE_RUNTIME_TAIL_TYPES_HPP
#define GAME_ENGINE_RUNTIME_TAIL_TYPES_HPP

// Types of the unit engine_level_runtime_tail. Names are INFERRED unless the retail symbols give them.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"

extern "C" {
struct IntVector;
void __builtin_delete(void*);
}
int x_rand2(int low, int high);
float x_frand(float low, float high);

struct IntPair {
    int a, b;
    bool operator==(const IntPair& other) const { return a == other.a && b == other.b; }
};
struct FloatPair {
    float a, b;
    FloatPair(const float& x, const float& y) : a(x), b(y) {}
};
struct Words3 { int words[3]; };
struct LinkedWords {
    SharedLink actor;
    Words3 words;                   // 12
};
struct TimedValue {
    int value;
    float time;
    float elapsed;
    int state;
    TimedValue(int v, float t);
};

// List of numbers with its members out of line.
struct NumberVector;
extern "C" {
void reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(void* self, unsigned int count);
void assign__Q25x_std32vector_i_Q25x_std12allocator_i__FPCiPCi(void* self, const int* first, const int* last);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(void* self, int flags);
}
struct NumberVector {
    int alloc;
    int* first;
    int* last;
    int* capacity;
    NumberVector(const NumberVector& other) : alloc(other.alloc), first(0), last(0), capacity(0) {
        reserve__Q25x_std32vector_i_Q25x_std12allocator_i__FUi(this, other.last - other.first);
        assign__Q25x_std32vector_i_Q25x_std12allocator_i__FPCiPCi(this, other.first, other.last);
    }
    NumberVector& operator=(const NumberVector& other) {
        if (this != &other)
            assign__Q25x_std32vector_i_Q25x_std12allocator_i__FPCiPCi(this, other.first, other.last);
        return *this;
    }
    ~NumberVector() { __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(this, 2); }
};
struct NumberListItem {
    int word0, word4;
    NumberVector numbers;           // 8
};

struct IntVector : x_std::vector<int> { typedef int Item; };
struct FloatVector : x_std::vector<float> { typedef float Item; };
struct PairVector : x_std::vector<IntPair> { typedef IntPair Item; };
struct ItemVector : x_std::vector<Item16> { typedef Item16 Item; };
struct VectorVector : x_std::vector<Words3> { typedef Words3 Item; };
struct LinkedVector : x_std::vector<LinkedWords> { typedef LinkedWords Item; };
struct NumberListVector : x_std::vector<NumberListItem> { typedef NumberListItem Item; };

// Pairs of an actor and information about it, as CActorInfoList keeps them.
template <class T> struct ActorInfo {
    ActorLink actor;
    T info;                         // 12
    ActorInfo(const ActorLink& a, const T& i) : actor(a), info(i) {}
};
extern "C" const float lbl_8028115C[];    // 0.0f; it stands with the file of the minigame camera
struct PlaceInfo {
    float x, y;
    PlaceInfo() : x(*lbl_8028115C), y(*lbl_8028115C) {}
};
extern "C" const float lbl_8027D93C;     // 0.0f; it stands with the file of the first caller
extern "C" const float lbl_8028A974[];    // 0.0f; it stands with the file of the follow camera
struct FollowInfo {
    int word0;
    int word4;
    int word8;
    float x, y, z, w;               // 12
    int word28;
    FollowInfo() : word0(1), word4(0), word8(1), x(*lbl_8028A974), y(*lbl_8028A974), z(*lbl_8028A974), w(*lbl_8028A974), word28(0) {}
};
struct ActorFloatList : x_std::list<ActorInfo<float> > { typedef ActorInfo<float> Item; };
struct ActorPlaceList : x_std::list<ActorInfo<PlaceInfo> > { typedef ActorInfo<PlaceInfo> Item; };
struct ActorFollowList : x_std::list<ActorInfo<FollowInfo> > { typedef ActorInfo<FollowInfo> Item; };
struct LinkList : x_std::list<ActorLink> {};

// push_back with the linking code written in place: retail reads the old last link before it stores the information of the new item.
template <class List> inline void Append(List* self, const typename List::Item& value) {
    typename List::node* entry = self->newNode();
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) typename List::Item(value);
    typename List::link* position = &self->root;
    typename List::link* previous = position->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    position->previous = &entry->links;
    entry->links.next = position;
    ++self->count;
}
struct NumberList : x_std::list<int> {};

// Weak pointer to an actor, only read.
struct TargetPointer {
    TargetPointer* next;
    TargetPointer* previous;
    const void* target;
    operator const void*() const { return target; }
};
struct TargetList : x_std::list<TargetPointer> {};

struct DeletableObject {
    virtual ~DeletableObject();
};
struct DeleteObject {
    char unused;
    void operator()(DeletableObject* object) const { delete object; }
};

struct TableActor {
    char unknown0[608];
    void* table;                    // 608
};
struct StateTable { void* table; };
struct StateOwner {
    void* table;
    StateOwner(void* t) : table(t) {}
};
struct WaitingActor {
    char unknown0[632];
    int* pending;                   // 632
};
struct RouteActor {
    char unknown0[608];
    void* table;                    // 608
    char unknown612[24];
    char route[1];                  // 636
};
struct RandomTimer {
    float base;
    float spread;
    float left;
    float elapsed;
};
struct TwoLinks {
    char unknown0[24];
    ActorLink first;                // 24
    char unknown36[16];
    ActorLink second;               // 52
};
struct Vector3 {
    float x, y, z;
    Vector3() {}
};
struct VectorGroup {
    Vector3 a[3], b[3], c[3], d[3], e[3];
    VectorGroup() {}
};
struct OwnedPart {
    int words[4];
    virtual ~OwnedPart();           // 16
};
struct OwnerPart {
    char unknown0[76];
    void* table;                    // 76
    char part80[16];
    OwnedPart* owned;               // 96
    char part100[1];
};
extern "C" {
extern char* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void* self);
void DestroyActorList(void* self, int flags) __asm__("_._Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
}
struct NameString {
    char* data;
    ~NameString() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};
struct NamedGroup {
    NameString name;
    char unknown4[12];
    char members[24];               // 16: list of actors
    ~NamedGroup() { DestroyActorList(members, 0); }
};
class CActor {
public:
    char unknown0[608];
    void* table;                    // 608
    ~CActor();
};
struct NamedGroups : CActor {
    int word612;
    NamedGroup groups[1];           // 616
    ~NamedGroups();
};

// Actors that take part in a minigame. Virtual functions are named by their slot.
struct StageActor;
extern "C" void AddPhysics__6CActorFv(StageActor* self);
struct StagePhysics {
    char unknown0[28];
    Vec3 velocity;                  // 28
};
struct StageMode { int id; };
struct StageHealth {
    int kind;
    float points;
};
struct StageAssociates {
    char unknown0[36];
    char actor[12];                 // 36: weak pointer
};
struct StageLevel {
    char unknown0[940];
    StageActor* player;             // 940
};
struct StageSpot {
    char unknown0[72];
    Vec3 position;                  // 72
};
struct StageFields {
    char unknown0[88];
    StageLevel* level;              // 88
    char unknown92[24];
    const char* name;               // 116
    char unknown120[48];
    Vec3 origin;                    // 168
    char unknown180[96];
    StagePhysics* physics;          // 276
    char unknown280[44];
    StageMode* mode;                // 324
    char unknown328[184];
    StageHealth* health;            // 512
    char unknown516[4];
    StageAssociates* associates;    // 520
    char unknown524[84];
};
struct StageModes : StageFields {
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76(int mode);
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual int V99(StageActor* actor);
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106(StageActor* actor);
};
struct StageActor : StageModes {
    int word612;
    StageActor* held;               // 616
    char unknown620[28];
    StageSpot* spot;                // 648
    char unknown652[20];
    StageActor* actor672;           // 672
    char unknown676[32];
    int word708;                    // 708
    char unknown712[124];
    StageActor* replaced[5];        // 836
    StageActor* actor856;           // 856
    char unknown860[608];
    int number;                     // 1468
    char unknown1472[652];
    int word2124;                   // 2124

    StagePhysics* GetPhysics() {
        if (!physics)
            AddPhysics__6CActorFv(this);
        return physics;
    }
    bool IsDead() const { return !health || health->points <= lbl_8027D93C; }
    int ModeId() const { return mode ? mode->id : 0; }
    StageActor* Associate() const;
};
extern "C" StageActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* link);
inline StageActor* StageActor::Associate() const {
    return associates ? __opP6CActor__Ct8safe_ptr1Z6CActor(associates->actor) : 0;
}

// Button bindings of an object: which buttons call which of its member functions.
struct Bindable {
    virtual void Unused();
};
struct PadState {
    int words[2];
    float axes[4];                  // 8
    int held;                       // 24
    int available;                  // 28
    int pressed;                    // 32
    int words36[12];
};
enum { kNoAxis = 4 };
struct Binding {
    int buttons;
    int required;
    int axis;                       // 8
    int valueButtons;               // 12
    int valueAxis;                  // 16
    void (Bindable::*onPress)(float time, float value);     // 20
    void (Bindable::*onHold)(float time, float value);      // 28
    void (Bindable::*onRelease)(float time);                // 36
    void (Bindable::*onIdle)(float time);                   // 44
    int Bindable::*flag;            // 52
    float Bindable::*level;         // 56
    int word60;
};
struct BindingState {
    int down;
    int changed;
    float time;
    float value;
};
struct PadReader {
    int word0;
    int port;                       // 4
    void Select(int number) { port = number; }
    int Held() const;
    int Pressed() const;
    int Available() const;
    float Axis(int axis) const;
    float Pressure(int button) const;
};
extern "C" {
extern PadState m_joystick__13CInputManager[4];
float JoystickButtonValue__13CInputManagerFiUi(int port, int button);
}
inline int PadReader::Held() const { return m_joystick__13CInputManager[port].held; }
inline int PadReader::Pressed() const { return m_joystick__13CInputManager[port].pressed; }
inline int PadReader::Available() const { return m_joystick__13CInputManager[port].available; }
inline float PadReader::Axis(int axis) const { return m_joystick__13CInputManager[port].axes[axis]; }
inline float PadReader::Pressure(int button) const { return JoystickButtonValue__13CInputManagerFiUi(port, button); }
struct BindingStates : x_std::vector<Item16> {
    BindingState& State(int index) { return reinterpret_cast<BindingState&>(first[index]); }
};
extern "C" void* memset(void* to, int value, int size, ...);  // memset
struct EmptyState : Item16 {
    EmptyState() { memset(this, 0, sizeof(*this)); }
};
struct Controls {
    int stopped;
    const Binding* bindings;        // 4
    int count;                      // 8
    const Binding* oldBindings;     // 12
    int oldCount;                   // 16
    BindingStates states;           // 20
    PadReader pad;                  // 36
    int word44, word48;
    Controls() {
        stopped = 0;
        bindings = 0;
        count = 0;
        oldBindings = 0;
        oldCount = 0;
        pad.Select(0);
        word44 = 0;
        word48 = 0;
    }
};

namespace x_std {
template <class T> inline const T& max(const T& a, const T& b);
extern const float& max(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
}

template <class T> static inline void Swap(T& a, T& b) {
    T old = a;
    a = b;
    b = old;
}
template <class T, class V> static inline void Fill(T* first, T* last, const V& value) {
    for (; first != last; ++first)
        *first = value;
}
template <class T, class V> static inline T* Find(T* first, T* last, const V& value) {
    while (first != last && !(*first == value))
        ++first;
    return first;
}
static inline void Reverse(int* first, int* last) {
    while (first != last && first != --last)
        Swap(*first, *last), ++first;
}

extern "C" {
void reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(PairVector* self, unsigned int count);
void reserve__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FUi(ItemVector* self, unsigned int count);
void clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(ItemVector* self);
void Setup__Q28MiniGame17CJinxedMiniGameAIFv(void* self);
void __dt__Q28MiniGame17CJinxedMiniGameAIFv(void* self, int flags);
void __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(void* self, int flags);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(void* self, int index, StateOwner* state);
void* __nw__FUi(unsigned int size);
void SetMiniGameAI__13CPlayerObjectFP6CActor(StageActor* self, StageActor* target);
StageActor* GetMiniGameAI__13CPlayerObjectCFv(StageActor* self);
void SetActive__6CActorFi(StageActor* self, int active);
void SetPosition__6CActorFRC7vector3(StageActor* self, const Vec3& position);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(StageActor* self, int setting);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(StageActor* self, int setting);
int x_strcmp__FPCcT0(const char* a, const char* b);
void SetHealth__6CActorFfii(StageActor* self, int a, int b, float time);
int GameIsOver__Q28MiniGame16CMiniGameRefereeFv(StageActor* self);
StageActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* link);
void Delete__Q25x_std6stringFv(void* self);
void DestroyActorList(void* self, int flags) __asm__("_._Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
extern char* m_EmptyData__Q25x_std6string;

void SetState__13CStateMachineFPQ213CStateMachine6CState(void* self, int state);
void __dt__9CBackdropFv(void* self, int flags);
void __dt__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(void* self, int flags);
void __dt__Q25x_std112vector_39TResourceHandle_Q25Morph12CMorphStream__Q25x_std52allocator_39TResourceHandle_Q25Morph12CMorphStream___Fv(void* self, int flags);
void __dt__Q24Anim9CSkeletonFv(void* self, int flags);
void __dt__13CMeshResourceFv(void* self, int flags);
void __dt__13CAlphaManagerFv(void* self);
void __dt__5CMeshFv(void* self);
void __dt__11CSimpleTaskFv(void* self, int flags);
void __dt__6CActorFv(void* self, int flags);
}

#endif
