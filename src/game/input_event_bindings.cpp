// Vexx (GJXP51) - controller event bindings and container members
// Range: 0x802505B0 - 0x80251A60
#include "game/x_vector.hpp"
#include "game/x_list.hpp"
#include "game/x_text.hpp"

struct Pair { int first, second; };
struct Item40 { int words[10]; };
struct Vec3 {
    float x, y, z;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void set(float value) { x = value; y = value; z = value; }
};

class InPlace;
inline void* operator new(unsigned int, InPlace* place) { return place; }
// Arrays of objects whose constructors do nothing.
struct Empty { Empty() {} };
struct EmptyArrays {
    Empty first[2], second[2], third[2];
    Empty table[4][100][2];
    Empty last[2];
    inline EmptyArrays() {}
};

// Weak pointer to an actor, linked into the list at the start of that actor.
struct ActorLink {
    ActorLink* previous;
    ActorLink* next;
    void* target;
    ~ActorLink() {
        if (target) {
            ActorLink* before = previous;
            ActorLink* after = next;
            before->next = after;
            after->previous = before;
        }
    }
    bool operator==(const ActorLink& other) const { return target == other.target; }
};

// Controller bindings: each event tests buttons and an axis, then reports to members of a target.
class InputTarget;
struct InputEvent {
    int held;                       // 0: buttons that must be down
    int modifiers;                  // 4
    int axis;                       // 8: 4 when there is none
    int analogButtons;              // 12
    int valueAxis;                  // 16
    void (InputTarget::*pressed)(float, float);   // 20
    void (InputTarget::*holding)(float, float);   // 28
    void (InputTarget::*released)(float);         // 36
    void (InputTarget::*idle)(float);             // 44
    int InputTarget::*activeMember;               // 52
    float InputTarget::*valueMember;              // 56
    int id;                         // 60
    bool HasAxis() const { return axis != 4; }
};
extern "C" void* memset(...);
struct InputState {
    int active;
    int changed;
    float time;
    float value;
    InputState() { memset(this, 0, sizeof(*this)); }
};
extern "C" float JoystickButtonValue__13CInputManagerFiUi(int, int);
struct PadState {
    int words0[2];
    float axes[4];                  // 8
    int held;                       // 24
    int modifiers;                  // 28
    int pressed;                    // 32
    int words36[12];
};
extern PadState m_joystick__13CInputManager[];
struct PadSelector {
    int word0;
    int index;
    void Select(int pad) { index = pad; }
    int Held() const { return m_joystick__13CInputManager[index].held; }
    int Pressed() const { return m_joystick__13CInputManager[index].pressed; }
    int Modifiers() const { return m_joystick__13CInputManager[index].modifiers; }
    float Axis(int axis) const { return m_joystick__13CInputManager[index].axes[axis]; }
    float Pressure(int button) const { return JoystickButtonValue__13CInputManagerFiUi(index, button); }
};
struct InputMap {
    int stopped;                    // 0
    InputEvent* events;             // 4
    int count;                      // 8
    InputEvent* previousEvents;     // 12
    int previousCount;              // 16
    x_std::vector<InputState> states;   // 20
    PadSelector pad;                // 36
    int word44, word48;
    InputMap();
    InputState& State(int index) { return states[index]; }
};
inline InputMap::InputMap() {
    stopped = 0;
    events = 0;
    count = 0;
    previousEvents = 0;
    previousCount = 0;
    pad.Select(0);
    word44 = 0;
    word48 = 0;
}
extern const float lbl_8027C528;
extern float noAxisValue __asm__("lbl_8027C528");
extern float lbl_8027CC48, lbl_8027CC4C, lbl_8027CC50, lbl_8027CC54, lbl_8027CC58;
extern const float lbl_8027CC68, lbl_8027CC6C, lbl_8027CC70, lbl_8027CFB8;


extern "C" {
void __ct__31CPlayerGroundMovementParametersFv(char*);
void __ct__24CPlayerJumpingParametersFv(char*);
void __ct__27CPlayerAirControlParametersFv(char*);
void __ct__24CPlayerFallingParametersFv(char*);
void __ct__23CPlayerAttackParametersFv(char*);
void __ct__25CPlayerSwimmingParametersFv(char*);
void __ct__25CPlayerClimbingParametersFv(char*);
void __ct__29CPlayerPoleClimbingParametersFv(char*);
void __ct__23CPlayerFlyingParametersFv(char*);
void __ct__30CPlayerWallKnockbackParametersFv(char*);
void __ct__23CPlayerFlinchParametersFv(char*);
void __ct__30CPlayerCarryingActorParametersFv(char*);
void __ct__27CPlayerSlopeSlideParametersFv(char*);
void __ct__24CPlayerPowerupParametersFv(char*);
void __ct__28CPlayerFirstPersonParametersFv(char*);
void __ct__30CPlayerAutoTargetingParametersFv(char*);
void __ct__29CPlayerFireBouncingParametersFv(char*);
void __ct__27CPlayerIdleTwitchParametersFv(char*);
void __ct__24CPlayerShockedParametersFv(char*);
void __ct__26CPlayerInhibitedParametersFv(char*);
void __ct__26CPlayerWallSneakParametersFv(char*);
float x_1oversqrt__Ff(float);
void __builtin_delete(void*);
void clear__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(x_std::vector<Item40>*);

void reserve__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FUi(x_std::vector<Item40>* self, unsigned int count) { self->reserve(count); }

int* find_PCP6CActor_PC6CActor___5x_stdFPCP6CActorPCP6CActorRCPC6CActor(int* first, int* last, const int& value) {
    for (; first != last; ++first) {
        if (*first == value)
            break;
    }
    return first;
}

x_std::vector<int>* __ct__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FRCQ25x_std36allocator_23CPlayerAttackDamageInfo_(x_std::vector<int>* self) { return self->init(); }

void __dt__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(x_std::vector<Item40>* self, int flags) {
    clear__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void push_back__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FRC23CPlayerAttackDamageInfo(x_std::vector<Item40>* self, const Item40& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FUi(self, self->size() + 1);
    self->append(value);
}

void clear__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(x_std::vector<InputState>* self) { self->clear(); }

void __dt__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(x_std::vector<Pair>* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}

void insert__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__FUiUiRCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus(x_std::vector<InputState>* self, unsigned int index, unsigned int count, const InputState& value) {
    self->insert(index, count, value);
}

void resize__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__FUiQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus(x_std::vector<InputState>* self, unsigned int count, const InputState& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(self);
    else if (count > length)
        insert__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__FUiUiRCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

// 0x80250E5C: reports every event to the target; a handler can stop the round
void UpdateObject__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFP13CPlayerObject(InputMap* self, InputTarget* target) {
    self->stopped = 0;
    if (target) {
        int i;
        for (i = 0; !self->stopped && i < self->count; ++i) {
            const InputEvent& event = self->events[i];
            const InputState& state = self->State(i);
            if (event.activeMember)
                target->*event.activeMember = state.active;
            if (event.valueMember)
                target->*event.valueMember = state.value;
        }
        for (i = 0; !self->stopped && i < self->count; ++i) {
            const InputState& state = self->State(i);
            const InputEvent& event = self->events[i];
            if (state.active) {
                if (state.changed) {
                    if (event.pressed)
                        (target->*event.pressed)(state.time, state.value);
                } else {
                    if (event.holding)
                        (target->*event.holding)(state.time, state.value);
                }
            } else {
                if (state.changed) {
                    if (event.released)
                        (target->*event.released)(state.time);
                } else {
                    if (event.idle)
                        (target->*event.idle)(state.time);
                }
            }
        }
    }
    self->stopped = 0;
}

// 0x80251110: reads the pad into the state of every event
void Update__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FfP13CPlayerObject(InputMap* self, InputTarget* target, float seconds) {
    int held = self->pad.Held();
    int pressed = self->pad.Pressed();
    int modifiers = self->pad.Modifiers();
    for (int i = 0; i < self->count; ++i) {
        const float zero = lbl_8027C528;
        const InputEvent& event = self->events[i];
        InputState& state = self->State(i);
        int wasActive = state.active;
        int wasChanged = state.changed;
        bool hasAxis = event.HasAxis();
        float axis = hasAxis ? self->pad.Axis(event.axis) : noAxisValue;
        int active = 0;
        int down = event.held & held;
        if (down == event.held && (down == 0 || state.active || (down & pressed)) &&
            (event.modifiers & modifiers) == event.modifiers && (!hasAxis || axis != zero))
            active = 1;
        state.active = active;
        int changed = active != wasActive;
        state.changed = changed;
        if (active) {
            if (!changed)
                state.time += seconds;
            else
                state.time = zero;
        } else {
            if (wasChanged)
                state.time = zero;
            else
                state.time += seconds;
        }
        state.value = zero;
        if (state.active) {
            int buttons = event.analogButtons;
            for (int button = 0; buttons != 0 && button < 24; ++button) {
                int bit = 1 << button;
                if (buttons & bit) {
                    state.value += self->pad.Pressure(bit);
                    buttons &= ~bit;
                }
            }
            if (event.valueAxis != 4)
                state.value += self->pad.Axis(event.valueAxis);
        }
    }
    if (target)
        UpdateObject__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFP13CPlayerObject(self, target);
}

void remove__Q25x_std66list_17safe_ptr_6CActor__Q25x_std30allocator_17safe_ptr_6CActor___FRC17safe_ptr_6CActor_(x_std::list<ActorLink>* self, const ActorLink& value) { self->remove(value); }

void reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(x_std::vector<Pair>* self, unsigned int count) { self->reserve(count); }

// 0x80251558: default settings, one group after another
// Name INFERRED (not recovered): describes what the code does.
char* __ct__17CPlayerParametersFv(char* self) {
    __ct__31CPlayerGroundMovementParametersFv(self);
    __ct__24CPlayerJumpingParametersFv(self + 36);
    __ct__27CPlayerAirControlParametersFv(self + 116);
    __ct__24CPlayerFallingParametersFv(self + 128);
    __ct__23CPlayerAttackParametersFv(self + 168);
    __ct__25CPlayerSwimmingParametersFv(self + 264);
    __ct__25CPlayerClimbingParametersFv(self + 352);
    __ct__29CPlayerPoleClimbingParametersFv(self + 380);
    __ct__23CPlayerFlyingParametersFv(self + 396);
    *reinterpret_cast<float*>(self + 404) = lbl_8027CC48;
    *reinterpret_cast<float*>(self + 408) = lbl_8027CC4C;
    *reinterpret_cast<float*>(self + 412) = lbl_8027CC50;
    *reinterpret_cast<float*>(self + 416) = lbl_8027CC54;
    reinterpret_cast<Vec3*>(self + 420)->set(lbl_8027CC58);
    __ct__30CPlayerWallKnockbackParametersFv(self + 432);
    __ct__23CPlayerFlinchParametersFv(self + 448);
    __ct__30CPlayerCarryingActorParametersFv(self + 456);
    __ct__27CPlayerSlopeSlideParametersFv(self + 472);
    __ct__24CPlayerPowerupParametersFv(self + 516);
    __ct__28CPlayerFirstPersonParametersFv(self + 572);
    __ct__30CPlayerAutoTargetingParametersFv(self + 592);
    __ct__29CPlayerFireBouncingParametersFv(self + 604);
    __ct__27CPlayerIdleTwitchParametersFv(self + 620);
    __ct__24CPlayerShockedParametersFv(self + 632);
    __ct__26CPlayerInhibitedParametersFv(self + 636);
    __ct__26CPlayerWallSneakParametersFv(self + 660);
    return self;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
EmptyArrays* __ct__12CPlayerClimbFv(EmptyArrays* self) { return new (reinterpret_cast<InPlace*>(self)) EmptyArrays; }

// 0x802516EC: unit vector, or the x axis when the length is near zero
// Name INFERRED (not recovered): describes what the code does.
Vec3 NormalizeOrXAxis__FRC7vector3(const Vec3& value) {
    float square = value.x * value.x + value.y * value.y + value.z * value.z;
    if (square >= lbl_8027CC68) {
        float scale = x_1oversqrt__Ff(square);
        return Vec3(value.x * scale, value.y * scale, value.z * scale);
    }
    return Vec3(lbl_8027CC6C, lbl_8027CC70, lbl_8027CC70);
}

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(InputMap* self, int id) {
    int found = -1;
    for (int i = 0; found < 0 && i < self->count; ++i) {
        if (self->events[i].id == id)
            found = i;
    }
    return found >= 0 ? self->State(found).active : 0;
}

bool empty__Q25x_std66list_17safe_ptr_Q25x_std30allocator_17safe_ptr__CFv(const x_std::list<ActorLink>* self) { return self->count == 0; }

void UNREF_5color___FRC5color() {}

void __dt__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(x_std::vector<InputState>* self, int flags) {
    clear__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

InputMap* __ct__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_Fv(InputMap* self) { return new (reinterpret_cast<InPlace*>(self)) InputMap; }

x_std::vector<int>* CGenerator__Initialize(x_std::vector<int>* self) { return self->init(); }

// 0x802518F0: selects a new set of events, all idle
void SetActions__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FPCQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_7CActioni(InputMap* self, InputEvent* events, int count) {
    self->previousEvents = self->events;
    self->previousCount = self->count;
    self->events = events;
    self->count = events ? count : 0;
    InputState empty;
    resize__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__FUiQ268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus(&self->states, self->count, empty);
    for (int i = 0; i < self->count; ++i) {
        InputState& state = self->State(i);
        state.active = 0;
        state.changed = 0;
        state.time = lbl_8027CFB8;
        state.value = lbl_8027CFB8;
    }
    self->stopped = 1;
}

Pair* erase__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FPQ213CPlayerObject18PendingButtonPress(x_std::vector<Pair>* self, Pair* position) { return self->erase(position); }
}
