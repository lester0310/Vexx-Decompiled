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
void* __nw__FUi(unsigned int size);
int x_strcmp__FPCcT0(const char* a, const char* b);
void Delete__Q25x_std6stringFv(void* self);
void DestroyActorList(void* self, int flags) __asm__("_._Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
extern char* m_EmptyData__Q25x_std6string;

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
