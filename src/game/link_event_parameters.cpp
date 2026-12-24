// Vexx (GJXP51): link_event_parameters
// Range: 0x8005BD80 - 0x80063790 (31248 bytes, 171 functions). An empty body is a stub: that function is not written yet.
#include "game/scene_particles_link_events_decls.hpp"
#include "game/particles_tail_types.hpp"

// --- types ---
class CShadowManager;

// A text that frees its characters when it goes away.
struct LinkText : LinkString {
    LinkText(const LinkText&);
    ~LinkText();
};

extern "C" {
void Delete__Q25x_std6stringFv(LinkString*);
void __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString&);
LinkText MakeDataFileName__5CGameCFPCc(const CGame*, const char*);
void ChangeToDataFileName__5CGameCFRQ25x_std6string(const CGame*, LinkString*);
int CLinkConditional_IsTrue(const void* self, CActor* target);
const char* CActor_IdText(const CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
const float& fn_0x8022DBB4(const float&, const float&);                  // x_std::min<float>
float fn_801045CC(const CActor*, int channel);                           // CMachinePartFormula::ChannelValue
int fn_80043CC8(CGame*, unsigned int history);
void fn_800D3F98(CActor*, float seconds);                                // CActor::SetTimer
CLevel* FindLevelByFileName__5CGameCFPCc(const CGame*, const char*);
void fn_8007E9D4(void*);
}

inline LinkText::~LinkText() {
    if (data != m_EmptyData__Q25x_std6string)
        Delete__Q25x_std6stringFv(this);
}

enum ValueTest {
    kEqual,
    kNotEqual,
    kLess,
    kLessOrEqual,
    kGreater,
    kGreaterOrEqual,
    kFirstCase,
    kSecondCase,
    kInRange,
    kOutOfRange
};

template <class T>
inline bool InRange(T value, T low, T high) {
    return value >= low && value <= high;
}

// Compares a number in the way that a designer chose. An unknown test leaves the result alone.
#define TEST_FLOAT(result, test, value, low, high) \
    switch (test) { \
    case 0: \
        result = value == low; \
        break; \
    case 1: \
        result = value != low; \
        break; \
    case 2: \
        result = value < low; \
        break; \
    case 3: \
        result = value <= low; \
        break; \
    case 4: \
        result = value > low; \
        break; \
    case 5: \
        result = value >= low; \
        break; \
    case 6: \
        result = InRange(value, low, high); \
        break; \
    case 7: \
        result = !InRange(value, low, high); \
        break; \
    }

#define TEST_INTEGER(result, test, value, low, high) \
    switch (test) { \
    case 0: \
        result = value == low; \
        break; \
    case 1: \
        result = value != low; \
        break; \
    case 2: \
        result = value < low; \
        break; \
    case 3: \
        result = value <= low; \
        break; \
    case 4: \
        result = value > low; \
        break; \
    case 5: \
        result = value >= low; \
        break; \
    case 6: \
        result = value == low || value == high; \
        break; \
    case 7: \
        result = value != low && value != high; \
        break; \
    case 8: \
        result = InRange(value, low, high); \
        break; \
    case 9: \
        result = !InRange(value, low, high); \
        break; \
    }

inline bool HasAny(unsigned int bits, unsigned int mask) { return (bits & mask) != 0; }
inline bool HasAll(unsigned int bits, unsigned int mask) { return (bits & mask) == mask; }

struct ActorTypeInfo {
    char unknown00[0x10];
    const char* name;
};

struct ActorHealth {
    int unknown00;
    float value;
};

struct ActorTimer {
    char unknown00[0xC];
    float remaining;
};

// The fields of an actor that the causes read.
struct CauseTarget {
    char unknown000[0x34];
    unsigned int flags;             // 0x034
    char unknown038[0x30];
    unsigned char contactA;         // 0x068
    unsigned char contactB;         // 0x069
    char unknown06A[0xA];
    const char* name;               // 0x074
    char unknown078[0x184];
    ActorTypeInfo* type;            // 0x1FC
    ActorHealth* health;            // 0x200
    ActorTimer* timer;              // 0x204
    char* associates;               // 0x208
    char unknown20C[0x1C];
    int controlled;                 // 0x228
};

// Selects actors by their flags, their type and their name. An empty field accepts every actor.
struct ActorFilter {
    unsigned int flags;
    LinkString type;
    LinkString name;

    bool FlagsMatch(const CauseTarget* actor) const {
        bool result = true;
        if (flags)
            result = actor && HasAny(actor->flags, flags);
        return result;
    }
};

// Selects the surface materials of a contact.
struct MaterialFilter {
    unsigned int any;
    unsigned int only;
    unsigned int never;
};

struct CauseContact {
    char unknown00[0x34];
    CauseTarget* actor;             // 0x34
    char unknown38[0x1C];
    int material;                   // 0x54
};

// The connected controllers, one bit for each.
struct ControllerState {
    unsigned int connected;
    unsigned int players;
    unsigned int disabled;
};

struct CauseGame {
    char unknown00[0x98];
    void* languages;                // 0x98
    char unknown9C[4];
    void* instanceValues;           // 0xA0
    char unknownA4[0x30];
    ControllerState* controllers;   // 0xD4
    int videoMode;                  // 0xD8
};

struct SceneMaterialCall {
    short adjustment;
    short unused;
    unsigned int (*call)(char*, int);
};

inline CauseGame* Game() { return reinterpret_cast<CauseGame*>(_g_Game); }
inline unsigned int MaterialBits(int material) {
    char* game = reinterpret_cast<char*>(_g_Game);
    const SceneMaterialCall& entry = (*reinterpret_cast<const SceneMaterialCall**>(game + 0x104))[28];
    return entry.call(game + entry.adjustment, material);
}

// Tests an actor against a filter.
#define MATCH_FILTER(result, filter, target, typeKnown) \
    bool result = true; \
    if (filter.flags) \
        result = target && HasAny(target->flags, filter.flags); \
    if (result && !filter.type.IsEmpty()) \
        result = target && typeKnown && x_stricmp__FPCcT0(target->type->name, filter.type.data) == 0; \
    if (result && !filter.name.IsEmpty()) \
        result = target && x_stricmp__FPCcT0(target->name, filter.name.data) == 0;

// Reads the property table and then changes the file name to a full path.
#define PARSE_CAUSE_WITH_FILE(self, parser, properties, field) \
    int result = 0; \
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &properties)) { \
        result = 1; \
        if (parser->IsProperty("S") && !field.IsEmpty()) \
            __as__Q25x_std6stringFRCQ25x_std6string(&field, MakeDataFileName__5CGameCFPCc(_g_Game, field.data)); \
    } else if (fn_80057698(self, parser)) { \
        result = 1; \
    } \
    return result;

extern "C" {
extern const CProperty lbl_8025CA88, lbl_8025CC10, lbl_8025CC50, lbl_8025CCB0, lbl_8025CCF4, lbl_8025C9D8, lbl_8025D2A0, lbl_8025D3BC;
}
// --- end of types ---

extern "C" {
// 0x8005BD80 (892 bytes): fn_8005BD80
struct ButtonStates {
    unsigned int held;
    unsigned int up;
    unsigned int pressed;
    unsigned int released;
};
struct PadState {
    char unknown00[24];
    ButtonStates buttons;           // 0x18
    char unknown28[44];
};
struct ControllerRef {
    int unknown00;
    int index;
};
struct CControllerButtonLinkCause {
    char unknown00[0x14];
    int action;                     // 0x14
    unsigned int buttons;           // 0x18
    unsigned int anyButtons;        // 0x1C
    unsigned int heldButtons;       // 0x20
    unsigned int upButtons;         // 0x24
};
extern const unsigned int lbl_8025CE88[];   // the button of each number that a designer can write

static inline unsigned int ButtonBit(int number) { return number ? 1 << (number - 1) : 0; }
static inline unsigned int ButtonMask(unsigned int numbers) {
    unsigned int mask = 0;
    for (int i = 1; numbers != 0 && i <= 24; i++) {
        unsigned int bit = ButtonBit(i);
        if (numbers & bit) {
            mask |= lbl_8025CE88[i];
            numbers &= ~bit;
        }
    }
    return mask;
}

int fn_8005BD80(CControllerButtonLinkCause* self, CTextFileParser* parser) {
    int result = 0;
    int value = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C9D8)) {
        result = 1;
    } else if (parser->GetInteger("B", &value)) {
        result = 1;
        self->buttons = lbl_8025CE88[value + 1];
    } else if (parser->GetInteger("Any", &value)) {
        result = 1;
        self->anyButtons = ButtonMask(value);
    } else if (parser->GetInteger("APs", &value)) {
        result = 1;
    } else if (parser->GetInteger("AGc", &value)) {
        result = 1;
        if (value)
            self->anyButtons = ButtonMask(value);
    } else if (parser->GetInteger("Up", &value)) {
        result = 1;
        self->upButtons = ButtonMask(value);
    } else if (parser->GetInteger("Down", &value)) {
        result = 1;
        self->heldButtons = ButtonMask(value);
    } else if (fn_80057698(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005C0FC (332 bytes): fn_8005C0FC
extern PadState lbl_8031FB30[];

int fn_8005C0FC(const CControllerButtonLinkCause* self, const ControllerRef* controller) {
    int index = controller->index;
    int result = 0;
    bool ready = HasAll(lbl_8031FB30[index].buttons.held, self->heldButtons) && HasAll(lbl_8031FB30[index].buttons.up, self->upButtons);
    if (ready) {
        if (self->anyButtons == 0) {
            switch (self->action) {
            case 0:
                result = HasAny(lbl_8031FB30[index].buttons.pressed, self->buttons);
                break;
            case 1:
                result = HasAny(lbl_8031FB30[index].buttons.released, self->buttons);
                break;
            case 2:
                result = HasAny(lbl_8031FB30[index].buttons.held, self->buttons);
                break;
            case 3:
                result = HasAny(lbl_8031FB30[index].buttons.up, self->buttons);
                break;
            }
        } else {
            switch (self->action) {
            case 0:
                result = HasAny(lbl_8031FB30[index].buttons.pressed, self->anyButtons);
                break;
            case 1:
                result = HasAny(lbl_8031FB30[index].buttons.released, self->anyButtons);
                break;
            case 2:
                result = HasAny(lbl_8031FB30[index].buttons.held, self->anyButtons);
                break;
            case 3:
                result = HasAny(lbl_8031FB30[index].buttons.up, self->anyButtons);
                break;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005C248 (512 bytes): fn_8005C248
extern int lbl_802A4AB4;            // the last controller that met a cause, counted from 1
extern char lbl_80309C17[];
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
int fn_800D2424(const CauseTarget*);
int fn_800D2454(const CauseTarget*);
int fn_800D247C(const CauseTarget*);
const ControllerRef* fn_800D5F80(const CauseTarget*);

static inline bool UsesOneController(const CauseTarget* actor) { return actor->controlled && fn_800D2424(actor); }
static inline bool UsesAnyController(const CauseTarget* actor) { return actor->controlled && fn_800D2454(actor); }
static inline bool UsesPlayerControllers(const CauseTarget* actor) { return actor->controlled && fn_800D247C(actor); }

int fn_8005C248(const CControllerButtonLinkCause* self, void*, const CauseTarget* actor) {
    int result = 0;
    if (UsesOneController(actor)) {
        const ControllerRef* controller = fn_800D5F80(actor);
        result = fn_8005C0FC(self, controller);
        if (result)
            lbl_802A4AB4 = controller->index + 1;
    } else if (UsesAnyController(actor)) {
        const ControllerState* controllers = Game()->controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (!(controllers->disabled & (1 << i))) {
                ControllerRef controller;
                controller.index = i;
                result = fn_8005C0FC(self, &controller);
                if (result)
                    lbl_802A4AB4 = i + 1;
            }
        }
    } else if (UsesPlayerControllers(actor)) {
        const ControllerState* controllers = Game()->controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (HasAny(controllers->players, 1 << i)) {
                ControllerRef controller;
                controller.index = i;
                result = fn_8005C0FC(self, &controller);
                if (result)
                    lbl_802A4AB4 = i + 1;
            }
        }
    }
    if (result)
        Print__7CDebugIFiPCce(lbl_80309C17, 0, "Link cause: controller button %s\n",
                              CActor_IdText(reinterpret_cast<const CActor*>(actor)));
    return result;
}
}

extern "C" {
// 0x8005C448 (1276 bytes): CControllerLinkCause::ConditionIsTrue
struct CControllerLinkCauseData {
    char unknown00[0x14];
    unsigned int changes;           // 0x14
    unsigned int options;           // 0x18
};
struct ControllerChange {
    int kind;
    unsigned int previous;
};

int CControllerLinkCause_ConditionIsTrue(const CControllerLinkCauseData* self, void*, void*, const ControllerChange* change) {
    int result = 0;
    switch (change->kind) {
    case 0: {
        const ControllerState* controllers = Game()->controllers;
        unsigned int previous = change->previous;
        unsigned int players = controllers->players;
        unsigned int connected = controllers->connected;
        unsigned int added = connected & ~previous;
        unsigned int removed = previous & ~connected;
        if (added && (self->changes & 1)) {
            if (HasAny(self->options, 1) || (HasAny(self->options, 4) && (added & players)) ||
                (HasAny(self->options, 8) && (added & players) && (connected & players) == players) ||
                (HasAny(self->options, 0x10) && (added & ~players)) || (HasAny(self->options, 0x100) && HasAny(added, 1)) ||
                (HasAny(self->options, 0x200) && HasAny(added, 2)) || (HasAny(self->options, 0x400) && HasAny(added, 4)) ||
                (HasAny(self->options, 0x800) && HasAny(added, 8)) || (HasAny(self->options, 0x1000) && HasAny(added, 0x10)) ||
                (HasAny(self->options, 0x2000) && HasAny(added, 0x20)) || (HasAny(self->options, 0x4000) && HasAny(added, 0x40)) ||
                (HasAny(self->options, 0x8000) && HasAny(added, 0x80)))
                result = 1;
        }
        if (removed && (self->changes & 2)) {
            if (result || HasAny(self->options, 1) || (HasAny(self->options, 2) && previous && !added) ||
                (HasAny(self->options, 4) && (removed & players)) ||
                (HasAny(self->options, 8) && (removed & players) && (connected & players) == 0) ||
                (HasAny(self->options, 0x10) && (removed & ~players)) || (HasAny(self->options, 0x100) && HasAny(removed, 1)) ||
                (HasAny(self->options, 0x200) && HasAny(removed, 2)) || (HasAny(self->options, 0x400) && HasAny(removed, 4)) ||
                (HasAny(self->options, 0x800) && HasAny(removed, 8)) || (HasAny(self->options, 0x1000) && HasAny(removed, 0x10)) ||
                (HasAny(self->options, 0x2000) && HasAny(removed, 0x20)) || (HasAny(self->options, 0x4000) && HasAny(removed, 0x40)) ||
                (HasAny(self->options, 0x8000) && HasAny(removed, 0x80)))
                result = 1;
        }
        break;
    }
    case 1:
        result = (self->changes & 4) != 0;
        break;
    case 2:
        result = (self->changes & 8) != 0;
        break;
    }
    return result;
}
}

extern "C" {
// 0x8005C944 (228 bytes): fn_8005C944
struct CActorContactCause {
    char unknown00[0x14];
    ActorFilter actor;              // 0x14
    MaterialFilter materials;       // 0x20
};

int fn_8005C944(CActorContactCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CA88, self->actor.type)
}
}

extern "C" {
// 0x8005CA28 (380 bytes): fn_8005CA28
inline bool MaterialsMatch(const MaterialFilter& filter, int material) {
    unsigned int bits = MaterialBits(material);
    bool result = true;
    if (filter.any)
        result = HasAny(bits, filter.any);
    if (result && filter.only)
        result = HasAll(bits, filter.only);
    if (result && filter.never)
        result = (bits & filter.never) == 0;
    return result;
}

bool fn_8005CA28(const CActorContactCause* self, const CauseTarget* actor, const CauseTarget*, const CauseContact* contact) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    if (result)
        result = MaterialsMatch(self->materials, contact->material);
    return result;
}
}

extern "C" {
// 0x8005CBA4 (388 bytes): fn_8005CBA4
bool fn_8005CBA4(const CActorContactCause* self, const void*, const CauseContact* contact) {
    MATCH_FILTER(result, self->actor, contact->actor, contact->actor->type)
    if (result)
        result = MaterialsMatch(self->materials, contact->material);
    return result;
}
}

extern "C" {
// 0x8005CD28 (404 bytes): fn_8005CD28
struct CHealthLinkCause {
    char unknown00[0x14];
    int condition;                  // 0x14
    float value;                    // 0x18
    unsigned int flags;             // 0x1C
    unsigned int kinds;             // 0x20
    unsigned int excludedKinds;     // 0x24
};

struct CauseDamage {
    int unknown00;
    int kind;
};

int fn_8005CD28(const CHealthLinkCause* self, const CauseTarget* source, const CauseTarget* actor, const CauseDamage* damage) {
    int result = 0;
    bool accepted = self->flags == 0 || (source && HasAny(source->flags, self->flags));
    if (accepted && self->kinds)
        accepted = HasAny(self->kinds, 1 << damage->kind);
    if (accepted && self->excludedKinds)
        accepted = (self->excludedKinds & (1 << damage->kind)) == 0;
    if (accepted) {
        float health = actor->health ? actor->health->value : 0.0f;
        switch (self->condition) {
        case 0:
            result = 1;
            break;
        case 1:
            result = health == self->value;
            break;
        case 2:
            result = health != self->value;
            break;
        case 3:
            result = health < self->value;
            break;
        case 4:
            result = health <= self->value;
            break;
        case 5:
            result = health > self->value;
            break;
        case 6:
            result = health >= self->value;
            break;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005CEBC (228 bytes): fn_8005CEBC
struct CActorLinkCause {
    char unknown00[0x14];
    ActorFilter actor;              // 0x14
};

int fn_8005CEBC(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CC10, self->actor.type)
}
}

extern "C" {
// 0x8005CFA0 (220 bytes): fn_8005CFA0
bool fn_8005CFA0(const CActorLinkCause* self, const CauseTarget* actor) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    return result;
}
}

extern "C" {
// 0x8005D07C (228 bytes): fn_8005D07C
int fn_8005D07C(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CC50, self->actor.type)
}
}

extern "C" {
// 0x8005D160 (220 bytes): fn_8005D160
bool fn_8005D160(const CActorLinkCause* self, const CauseTarget* actor) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    return result;
}
}

extern "C" {
// 0x8005D23C (228 bytes): fn_8005D23C
int fn_8005D23C(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CCB0, self->actor.type)
}
}

extern "C" {
// 0x8005D320 (240 bytes): fn_8005D320
bool fn_8005D320(const CActorLinkCause* self, const CauseTarget* actor) {
    const CauseTarget* other =
        actor->associates ? reinterpret_cast<CauseTarget*>(__opP6CActor__Ct8safe_ptr1Z6CActor(actor->associates + 0x30)) : 0;
    MATCH_FILTER(result, self->actor, other, true)
    return result;
}
}

extern "C" {
// 0x8005D410 (228 bytes): fn_8005D410
struct CTriggerLinkCause {
    char unknown00[0x14];
    int entering;                   // 0x14
    ActorFilter actor;              // 0x18
};

int fn_8005D410(CTriggerLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CCF4, self->actor.type)
}
}

extern "C" {
// 0x8005D4F4 (212 bytes): fn_8005D4F4
bool fn_8005D4F4(const CTriggerLinkCause* self, const CauseTarget*, const CauseTarget*, const CauseTarget* actor) {
    MATCH_FILTER(result, self->actor, actor, true)
    return result;
}
}

extern "C" {
// 0x8005D5C8 (40 bytes): fn_8005D5C8
void* fn_8005D5C8() {
    return fn_8005DA60(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D5F0 (40 bytes): fn_8005D5F0
void* fn_8005D5F0() {
    return fn_8005DBC0(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D618 (40 bytes): fn_8005D618
void* fn_8005D618() {
    return fn_8005DD2C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D640 (40 bytes): fn_8005D640
void* fn_8005D640() {
    return fn_8005DE44(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8005D668 (40 bytes): fn_8005D668
void* fn_8005D668() {
    return fn_8005DF28(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D690 (44 bytes): fn_8005D690
void* fn_8005D690() {
    return fn_8005E00C(__nw__19CGameClassAllocatorUi(0x20), 1);
}
}

extern "C" {
// 0x8005D6BC (44 bytes): fn_8005D6BC
void* fn_8005D6BC() {
    return fn_8005E00C(__nw__19CGameClassAllocatorUi(0x20), 0);
}
}

extern "C" {
// 0x8005D6E8 (40 bytes): fn_8005D6E8
void* fn_8005D6E8() {
    return fn_8005E0CC(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D710 (40 bytes): fn_8005D710
void* fn_8005D710() {
    return fn_8005E2B0(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D738 (40 bytes): fn_8005D738
void* fn_8005D738() {
    return fn_8005E304(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D760 (40 bytes): fn_8005D760
void* fn_8005D760() {
    return fn_8005E3E4(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8005D788 (40 bytes): fn_8005D788
void* fn_8005D788() {
    return fn_8005E444(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7B0 (40 bytes): fn_8005D7B0
void* fn_8005D7B0() {
    return fn_8005E550(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7D8 (40 bytes): fn_8005D7D8
void* fn_8005D7D8() {
    return fn_8005E694(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D800 (40 bytes): fn_8005D800
void* fn_8005D800() {
    return fn_8005E774(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D828 (40 bytes): fn_8005D828
void* fn_8005D828() {
    return fn_8005E854(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D850 (40 bytes): fn_8005D850
void* fn_8005D850() {
    return fn_8005E918(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D878 (40 bytes): fn_8005D878
void* fn_8005D878() {
    return fn_8005E96C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D8A0 (40 bytes): fn_8005D8A0
void* fn_8005D8A0() {
    return fn_8005E9C0(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D8C8 (40 bytes): fn_8005D8C8
void* fn_8005D8C8() {
    return fn_8005EAC4(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D8F0 (44 bytes): fn_8005D8F0
void* fn_8005D8F0() {
    return fn_8005EB18(__nw__19CGameClassAllocatorUi(0x24), 1);
}
}

extern "C" {
// 0x8005D91C (44 bytes): fn_8005D91C
void* fn_8005D91C() {
    return fn_8005EB18(__nw__19CGameClassAllocatorUi(0x24), 0);
}
}

extern "C" {
// 0x8005D948 (40 bytes): fn_8005D948
void* fn_8005D948() {
    return fn_8005EB74(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D970 (40 bytes): fn_8005D970
void* fn_8005D970() {
    return fn_8005EC40(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D998 (40 bytes): fn_8005D998
void* fn_8005D998() {
    return fn_8005ED0C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D9C0 (40 bytes): fn_8005D9C0
void* fn_8005D9C0() {
    return fn_8005EE48(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D9E8 (40 bytes): fn_8005D9E8
void* fn_8005D9E8() {
    return fn_8005EFBC(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005DA10 (40 bytes): fn_8005DA10
void* fn_8005DA10() {
    return fn_8005F0C8(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005DA38 (40 bytes): fn_8005DA38
void* fn_8005DA38() {
    return fn_8005F194(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005DA60 (80 bytes): fn_8005DA60
void* fn_8005DA60(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8CA8;
    *reinterpret_cast<int*>(object + 0x18) = 5;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DAB0 (104 bytes): fn_8005DAB0
int fn_8005DAB0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C750) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DB18 (104 bytes): fn_8005DB18
int fn_8005DB18(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C7B8) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DB80 (64 bytes): fn_8005DB80
static inline bool SceneHasMask(const char* object, int mask) {
    return (*reinterpret_cast<const int*>(object + 0x34) & mask) != 0;
}

int fn_8005DB80(const char* self, const char* object) {
    int result = 0;
    if (object != 0) {
        int mask = *reinterpret_cast<const int*>(self + 0x14);
        if (mask == 0 || SceneHasMask(object, mask)) {
            result = 1;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005DBC0 (72 bytes): fn_8005DBC0
void* fn_8005DBC0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    float defaultValue1 = lbl_8025CE80;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8C48;
    *reinterpret_cast<float*>(object + 0x14) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8005DC08 (104 bytes): fn_8005DC08
int fn_8005DC08(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C7E0) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DC70 (188 bytes): fn_8005DC70
struct CAnimationTimeLinkCause {
    char unknown00[0x14];
    float time;                     // 0x14
};
int fn_800D4100(const CauseTarget*);
float fn_800D4080(const CauseTarget*);
float fn_800D40A0(const CauseTarget*);
float fn_800D40C0(const CauseTarget*);
float fn_800D40E0(const CauseTarget*);

bool fn_8005DC70(const CAnimationTimeLinkCause* self, const CauseTarget* actor) {
    bool result = true;
    if (actor) {
        float previous;
        float current;
        if (fn_800D4100(actor)) {
            previous = fn_800D4080(actor);
            current = fn_800D40A0(actor);
        } else {
            previous = fn_800D40C0(actor);
            current = fn_800D40E0(actor);
        }
        if (previous <= current)
            result = previous <= self->time && self->time < current;
        else
            result = previous <= self->time || self->time < current;
    }
    return result;
}
}

extern "C" {
// 0x8005DD2C (76 bytes): fn_8005DD2C
void* fn_8005DD2C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8C18;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DD78 (104 bytes): fn_8005DD78
int fn_8005DD78(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C80C) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DDE0 (100 bytes): fn_8005DDE0
int fn_8005DDE0(const char* self, void*, const char* context) {
    const int* time = reinterpret_cast<const int*>(
        *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(context + 0x58) + 0x1A4) + 0x10);
    int result = 0;
    int hour = *reinterpret_cast<const int*>(self + 0x14);
    if (hour < 0 || hour == time[3]) {
        int minute = *reinterpret_cast<const int*>(self + 0x18);
        if (minute < 0 || minute == time[2]) {
            int second = *reinterpret_cast<const int*>(self + 0x1C);
            if (second < 0 || second == time[1]) {
                result = 1;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005DE44 (96 bytes): fn_8005DE44
void* fn_8005DE44(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8BE8;
    *reinterpret_cast<int*>(object + 0x14) = 4;
    *reinterpret_cast<int*>(object + 0x2C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DEA4 (132 bytes): fn_8005DEA4
int fn_8005DEA4(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C858);
    int result = 0;
    if (found != 0) {
        result = 1;
        int& count = *reinterpret_cast<int*>(self + 0x14);
        if (count == 0) {
            count = 20;
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DF28 (88 bytes): fn_8005DF28
void* fn_8005DF28(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8BB8;
    __ct__12CHistoryItemFv(self + 0x14);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 1;
    return self;
}
}

extern "C" {
// 0x8005DF80 (140 bytes): fn_8005DF80
int fn_8005DF80(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C928);
    int result = 0;
    if (found != 0 || fn_80045EFC(self + 0x14, parser, lbl_8025C968, lbl_8025C970) != 0 ||
        fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E00C (88 bytes): fn_8005E00C
void* fn_8005E00C(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B88;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName1;
    *reinterpret_cast<int*>(object + 0x14) = option;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E064 (104 bytes): fn_8005E064
int fn_8005E064(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C980) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E0CC (72 bytes): fn_8005E0CC
void* fn_8005E0CC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B58;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E114 (204 bytes): fn_8005E114
int fn_8005E114(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C9B8);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025C9B0) != 0) {
            SceneString& path = *reinterpret_cast<SceneString*>(self + 0x14);
            const char* name = path.data;
            if (*reinterpret_cast<const int*>(name - 8) != 0) {
                __as__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, name));
                NormalizePath__5CGameFRQ25x_std6string(&path);
            }
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E1E0 (116 bytes): fn_8005E1E0
extern void* lbl_802A4AB0;

int fn_8005E1E0(const char* self) {
    const char* text = *reinterpret_cast<char* const*>(self + 0x14);
    int result = 0;
    if (*reinterpret_cast<const int*>(text - 8) == 0) {
        result = 1;
    } else {
        const char* game = reinterpret_cast<const char*>(lbl_802A4AB0);
        if (game != 0) {
            const char* name = *reinterpret_cast<char* const*>(game + 0x24);
            if (x_stricmp__FPCcT0(text, *name != 0 ? name : 0) == 0) {
                result = 1;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005E254 (92 bytes): fn_8005E254
struct SceneVirtualEntry3 {
    short adjustment;
    short unused;
    void (*call)(char*, int, int, int);
};

extern void* lbl_802A4AB0;

void fn_8005E254(void* value, char* object) {
    const SceneVirtualEntry3& entry =
        (*reinterpret_cast<const SceneVirtualEntry3**>(object + 0x260))[13];
    lbl_802A4AB0 = value;
    entry.call(object + entry.adjustment, 32, 0, 0);
    lbl_802A4AB0 = 0;
}
}

extern "C" {
// 0x8005E2B0 (84 bytes): fn_8005E2B0
void* fn_8005E2B0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B28;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E304 (72 bytes): fn_8005E304
void* fn_8005E304(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8AF8;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E34C (104 bytes): fn_8005E34C
int fn_8005E34C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CA3C) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E3B4 (32 bytes): fn_8005E3B4
void fn_8005E3B4(int* state, int enabled) {
    if (enabled != 0) {
        *state = 1;
    } else {
        *state = 2;
    }
}
}

extern "C" {
// 0x8005E3D4 (16 bytes): fn_8005E3D4
struct LinkEventPair {
    void* first;
    void* second;
};

void fn_8005E3D4(LinkEventPair* self, void* value) {
    self->second = value;
    self->first = 0;
}
}

extern "C" {
// 0x8005E3E4 (96 bytes): fn_8005E3E4
extern const char lbl_802A8AC8[];

void* fn_8005E3E4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8AC8;
    *reinterpret_cast<char**>(object + 0x18) = emptyName;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E444 (72 bytes): fn_8005E444
void* fn_8005E444(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A98;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E48C (104 bytes): fn_8005E48C
int fn_8005E48C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB00) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E4F4 (92 bytes): fn_8005E4F4
int fn_8005E4F4(const char* self, void*, void*, const int* valuePtr) {
    int value = *valuePtr;
    int result = 1;
    int mask = *reinterpret_cast<const int*>(self + 0x14);
    if (mask != 0) {
        int hit = 0;
        if (value & mask) {
            hit = 1;
        }
        result = hit;
    }
    int required = *reinterpret_cast<const int*>(self + 0x18);
    if (required != 0) {
        result = result && (value & required) == required;
    }
    return result;
}
}

extern "C" {
// 0x8005E550 (76 bytes): fn_8005E550
extern const char lbl_802A8A68[];

void* fn_8005E550(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A68;
    *reinterpret_cast<char**>(object + 0x14) = emptyName;
    *reinterpret_cast<char**>(object + 0x18) = emptyName;
    return memory;
}
}

extern "C" {
// 0x8005E59C (104 bytes): fn_8005E59C
int fn_8005E59C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB38) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E604 (144 bytes): fn_8005E604
int fn_8005E604(const char* self, void*, void* actor, const char* name) {
    if (name == 0) {
        name = lbl_8025C738;
    }
    const char* actorName = fn_800D4518(actor);
    int result = 0;
    const char* first = *reinterpret_cast<char* const*>(self + 0x14);
    if (*reinterpret_cast<const int*>(first - 8) == 0 || x_stricmp__FPCcT0(first, name) == 0) {
        const char* second = *reinterpret_cast<char* const*>(self + 0x18);
        if (*reinterpret_cast<const int*>(second - 8) == 0 || x_stricmp__FPCcT0(second, actorName) == 0) {
            result = 1;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005E694 (76 bytes): fn_8005E694
extern const char lbl_802A8A38[];

struct TwoNameCause {
    char unknown00[0x10];
    const void* vtable;             // 0x10
    char* first;                    // 0x14
    char* second;                   // 0x18
};

void* fn_8005E694(void* memory) {
    TwoNameCause* self = static_cast<TwoNameCause*>(memory);
    fn_80057594(static_cast<char*>(memory));
    char* empty = m_EmptyData__Q25x_std6string;
    self->first = empty;
    self->vtable = lbl_802A8A38;
    self->second = empty;
    return self;
}
}

extern "C" {
// 0x8005E6E0 (148 bytes): fn_8005E6E0
struct CTwoNameLinkCause {
    char unknown00[0x14];
    LinkString first;               // 0x14
    LinkString second;              // 0x18
};

int fn_8005E6E0(const CTwoNameLinkCause* self, void* actor, void*, const char* name) {
    int result = 0;
    if (actor != 0) {
        const char* text = name;
        if (text == 0)
            text = lbl_8025C738;
        const char* actorName = fn_800D4518(actor);
        if ((self->first.IsEmpty() || x_stricmp__FPCcT0(self->first.data, text) == 0) &&
            (self->second.IsEmpty() || x_stricmp__FPCcT0(self->second.data, actorName) == 0))
            result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E774 (72 bytes): fn_8005E774
void* fn_8005E774(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A08;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E7BC (104 bytes): fn_8005E7BC
int fn_8005E7BC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB68) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E824 (48 bytes): fn_8005E824
int fn_8005E824(const char* self, void*, void*, const char* name) {
    return x_stricmp__FPCcT0(name, *reinterpret_cast<const char* const*>(self + 0x14)) == 0;
}
}

extern "C" {
// 0x8005E854 (92 bytes): fn_8005E854
void* fn_8005E854(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    float defaultValue1 = lbl_8025CE84;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A89D8;
    *reinterpret_cast<float*>(object + 0x18) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E8B0 (104 bytes): fn_8005E8B0
int fn_8005E8B0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CBAC) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E918 (84 bytes): fn_8005E918
void* fn_8005E918(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A89A8;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005E96C (84 bytes): fn_8005E96C
void* fn_8005E96C(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8978;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005E9C0 (68 bytes): fn_8005E9C0
void* fn_8005E9C0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8948;
    return memory;
}
}

extern "C" {
// 0x8005EA04 (104 bytes): fn_8005EA04
int fn_8005EA04(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CC90) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EA6C (88 bytes): fn_8005EA6C
int fn_8005EA6C(const char* self, void*, void*, const int* valuePtr) {
    int result = 1;
    if (*reinterpret_cast<const int*>(self + 0x14) != 0) {
        int value = *valuePtr;
        result = 0;
        if ((*reinterpret_cast<const int*>(self + 0x14) & 1) && value != 0) {
            result = 1;
        }
        if (*reinterpret_cast<const int*>(self + 0x14) & 2) {
            result = result || value == 0;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005EAC4 (84 bytes): fn_8005EAC4
void* fn_8005EAC4(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8918;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005EB18 (92 bytes): fn_8005EB18
extern const char lbl_802A88E8[];

void* fn_8005EB18(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A88E8;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    *reinterpret_cast<char**>(object + 0x20) = emptyName;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x14) = option;
    return memory;
}
}

extern "C" {
// 0x8005EB74 (68 bytes): fn_8005EB74
void* fn_8005EB74(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A88B8;
    return memory;
}
}

extern "C" {
// 0x8005EBB8 (128 bytes): fn_8005EBB8
int fn_8005EBB8(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD34);
    int result = 0;
    if (found != 0) {
        result = 1;
        int& count = *reinterpret_cast<int*>(self + 0x14);
        if (count == 0) {
            count = 1;
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EC38 (8 bytes): fn_8005EC38
int fn_8005EC38() {
    return 1;
}
}

extern "C" {
// 0x8005EC40 (68 bytes): fn_8005EC40
void* fn_8005EC40(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8888;
    return memory;
}
}

extern "C" {
// 0x8005EC84 (104 bytes): fn_8005EC84
int fn_8005EC84(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD54) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005ECEC (32 bytes): fn_8005ECEC
int fn_8005ECEC(const char* self, void*, void*, const unsigned int* input) {
    unsigned int mask = *input;
    int result = 1;
    unsigned int storedMask = *reinterpret_cast<const unsigned int*>(self + 0x14);
    if ((storedMask & mask) == 0) {
        result = 0;
    }
    return result;
}
}

extern "C" {
// 0x8005ED0C (80 bytes): fn_8005ED0C
void* fn_8005ED0C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8858;
    *reinterpret_cast<int*>(object + 0x18) = 1;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005ED5C (164 bytes): fn_8005ED5C
int fn_8005ED5C(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD80);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025CD78) != 0) {
            ++*reinterpret_cast<int*>(self + 0x18);
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EE00 (72 bytes): fn_8005EE00
bool fn_8005EE00(const int* self, void*, void*, const int* values) {
    bool matches = false;
    if (values != 0 && values[1] == self[6] && values[0] == self[5]) {
        matches = values[2] == self[7];
    }
    return matches;
}
}

extern "C" {
// 0x8005EE48 (72 bytes): fn_8005EE48
void* fn_8005EE48(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8828;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005EE90 (204 bytes): fn_8005EE90
int fn_8005EE90(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CDC4);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025CDC0) != 0) {
            SceneString& path = *reinterpret_cast<SceneString*>(self + 0x14);
            const char* name = path.data;
            if (*reinterpret_cast<const int*>(name - 8) != 0) {
                __as__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, name));
                NormalizePath__5CGameFRQ25x_std6string(&path);
            }
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EF5C (96 bytes): fn_8005EF5C
bool fn_8005EF5C(const char* self) {
    bool result = false;
    const char* name = *reinterpret_cast<const char* const*>(self + 0x14);
    int length = *reinterpret_cast<const int*>(name - 8);
    if (length == 0) {
        result = true;
    } else if (lbl_802A4B48 != 0) {
        result = x_strnicmp__FPCcT0i(name, lbl_802A4B48 + 0x1C, length - 4) == 0;
    }
    return result;
}
}

extern "C" {
// 0x8005EFBC (72 bytes): fn_8005EFBC
void* fn_8005EFBC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A87F8;
    *reinterpret_cast<int*>(object + 0x14) = 1;
    *reinterpret_cast<int*>(object + 0x18) = 1;
    return memory;
}
}

extern "C" {
// 0x8005F004 (104 bytes): fn_8005F004
int fn_8005F004(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CDE4) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F06C (92 bytes): fn_8005F06C
struct CButtonLinkCause {
    char unknown00[0x14];
    int button;                     // 0x14
    int change;                     // 0x18
};
struct ButtonChange {
    int button;
    int state;
};

int fn_8005F06C(const CButtonLinkCause* self, void*, void*, const ButtonChange* data) {
    int result = 0;
    if (data && data->button == self->button) {
        int state = data->state;
        if ((self->change == 1 && state > 4) || (self->change == 2 && state > 3) || (state & self->change))
            result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F0C8 (68 bytes): fn_8005F0C8
void* fn_8005F0C8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A87C8;
    return memory;
}
}

extern "C" {
// 0x8005F10C (104 bytes): fn_8005F10C
int fn_8005F10C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CE14) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F174 (32 bytes): fn_8005F174
int fn_8005F174(const char* self, void*, void*, const unsigned int* input) {
    unsigned int mask = *input;
    int result = 1;
    unsigned int storedMask = *reinterpret_cast<const unsigned int*>(self + 0x14);
    if ((mask & storedMask) == 0) {
        result = 0;
    }
    return result;
}
}

extern "C" {
// 0x8005F194 (72 bytes): fn_8005F194
void* fn_8005F194(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8798;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005F1DC (104 bytes): fn_8005F1DC
int fn_8005F1DC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CE38) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F244 (92 bytes): fn_8005F244
int fn_8005F244(const char* self, void*, void*, const char* target) {
    if (target == 0) {
        target = lbl_8025C738;
    }
    int result = 0;
    const char* name = *reinterpret_cast<const char* const*>(self + 0x14);
    if (*reinterpret_cast<const int*>(name - 8) == 0 || x_stricmp__FPCcT0(name, target) == 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F2A0 (368 bytes): fn_8005F2A0
struct ChannelConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    float low;                      // 0x20
    float high;                     // 0x24
    int channel;                    // 0x28
};

int fn_8005F2A0(const ChannelConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        float value = fn_801045CC(target, self->channel);
        TEST_FLOAT(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
// 0x8005F410 (612 bytes): fn_8005F410
struct CounterConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
    int counter;                    // 0x28
};

int fn_8005F410(const CounterConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const LinkTimerCounters* counters = target->Counters();
        bool found = counters && counters->Has(self->counter);
        if (found) {
            int value = counters->Value(self->counter);
            TEST_INTEGER(result, self->test, value, self->low, self->high)
        } else {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "Target actor %s does not have counter %i used in conditional.",
                                    CActor_IdText(target), self->counter);
        }
    }
    return result;
}
}

extern "C" {
// 0x8005F674 (964 bytes): fn_8005F674
struct HistoryConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
    unsigned char counters;         // 0x28: 1 and 2 say that `low` and `high` are numbers of counters
    unsigned int history;           // 0x2C
};

static inline int ReadCounter(CActor* target, int& value) {
    const LinkTimerCounters* counters = target->Counters();
    int found = counters && value > 0 && counters->Has(value);
    if (found)
        value = counters->Value(value);
    else
        LogWarning__5CGameFPCce(_g_Game, "Conditional: History - target actor %s does not have counter %i", CActor_IdText(target),
                                value);
    return found;
}

int fn_8005F674(const HistoryConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        unsigned int history = self->history;
        if (history == 0)
            history = target->HistoryId();
        if (history == 0) {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "History conditional on actor %s used unrecognized or missing history file",
                                    CActor_IdText(target));
        } else {
            int value = fn_80043CC8(_g_Game, history);
            int low = self->low;
            int high = self->high;
            if (self->counters & 1) {
                if (!ReadCounter(target, low))
                    result = 0;
            }
            if (self->counters & 2) {
                if (!ReadCounter(target, high))
                    result = 0;
            }
            if (result) {
                TEST_INTEGER(result, self->test, value, low, high)
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005FA38 (612 bytes): fn_8005FA38
int fn_8005FA38(const CounterConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const LinkTimerCounters* counters = target->Counters();
        bool found = counters && counters->Has(self->counter);
        if (found) {
            int value = counters->Value(self->counter);
            TEST_INTEGER(result, self->test, value, self->low, self->high)
        } else {
            result = 0;
            LogWarning__5CGameFPCce(_g_Game, "Target actor %s does not have counter %i used in conditional.",
                                    CActor_IdText(target), self->counter);
        }
    }
    return result;
}
}

extern "C" {
// 0x8005FC9C (428 bytes): fn_8005FC9C
struct ControllerCountConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    float low;                      // 0x20
    float high;                     // 0x24
    int what;                       // 0x28
};
int fn_800447B0(ControllerState*);

int fn_8005FC9C(const ControllerCountConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        float value;
        if (self->what == 0)
            value = fn_800447B0(Game()->controllers);
        else
            value = 0.0f;
        TEST_FLOAT(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
// 0x8005FE48 (220 bytes): fn_8005FE48
struct ControllerConditional {
    char unknown00[0x1C];
    unsigned char test;             // 0x1C
    unsigned char controllers;      // 0x1D
};

int fn_8005FE48(const ControllerConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const ControllerState* state = Game()->controllers;
        unsigned int mask = self->controllers;
        switch (self->test) {
        case 0:
            result = HasAny(state->connected, mask);
            break;
        case 1:
            result = HasAll(state->connected, mask);
            break;
        case 2:
            result = HasAny(state->players, mask);
            break;
        case 3:
            result = HasAll(state->players, mask);
            break;
        case 4:
            result = HasAny(~state->disabled, mask);
            break;
        case 5:
            result = HasAll(~state->disabled, mask);
            break;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005FF24 (252 bytes): fn_8005FF24
static inline bool IsDigit(int c) { return InRange(c, int('0'), int('9')); }

// Reads a time of day such as "T7:30" and returns its minutes, or -1.
int fn_8005FF24(const char* text) {
    bool valid = true;
    int hours = 0;
    int minutes = 0;
    if (*text == 'T' || *text == 't')
        text++;
    while (IsDigit(*text)) {
        hours = hours * 10 - '0' + *text;
        text++;
    }
    valid = valid && *text == ':';
    if (valid) {
        text++;
        while (IsDigit(*text)) {
            minutes = minutes * 10 - '0' + *text;
            text++;
        }
        valid = valid && *text == 0;
        if (valid)
            return hours * 60 + minutes;
    }
    return -1;
}
}

extern "C" {
// 0x80060020 (440 bytes): fn_80060020
struct TimeOfDayConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int first;                      // 0x20
    int second;                     // 0x24
};

int fn_80060020(TimeOfDayConditional* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D2A0)) {
        result = 1;
    } else if (parser->IsProperty("T1")) {
        result = 1;
        self->first = fn_8005FF24(parser->Value());
        if (self->first < 0) {
            LogWarning__5CGameFPCce(_g_Game, "Conditional: time of day - invalid first time: '%s'", parser->Value());
            self->first = 0;
        }
    } else if (parser->IsProperty("T2")) {
        result = 1;
        if (*parser->Value() == 0) {
            self->second = self->first;
        } else {
            self->second = fn_8005FF24(parser->Value());
            if (self->second < 0) {
                LogWarning__5CGameFPCce(_g_Game, "Conditional: time of day - invalid second time: '%s'", parser->Value());
                self->second = self->first;
            }
        }
    } else if (fn_80057F30(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x800601D8 (492 bytes): fn_800601D8
struct DayTime {
    int second;
    int minute;
    int hour;
    int day;
};
struct DayClock {
    int hoursPerDay;
    int minutesPerHour;
    int unknown08[2];
    DayTime time;                   // 0x10
    int DayMinutes(const DayTime& at) const { return at.minute + minutesPerHour * at.hour; }
};

static inline bool IsBetween(int now, int first, int second) {
    if (first <= second)
        return InRange(now, first, second);
    return now >= first || now <= second;
}

int fn_800601D8(const TimeOfDayConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const DayClock* clock = reinterpret_cast<const DayClock*>(target->level->clock);
        int now = clock->DayMinutes(clock->time);
        switch (self->test) {
        case 0:
            result = IsBetween(now, self->first, self->second);
            break;
        case 1:
            result = !IsBetween(now, self->first, self->second);
            break;
        case 2:
            result = now < self->first;
            break;
        case 3:
            result = now < self->first || IsBetween(now, self->first, self->second);
            break;
        case 4:
            result = now > self->second;
            break;
        case 5:
            result = now > self->second || IsBetween(now, self->first, self->second);
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}
}

extern "C" {
// 0x800603C4 (476 bytes): fn_800603C4
struct InstanceValueConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    int low;                        // 0x20
    int high;                       // 0x24
};
int fn_80126780(void* values, const CActor*);

int fn_800603C4(const InstanceValueConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        int value = fn_80126780(Game()->instanceValues, target);
        TEST_INTEGER(result, self->test, value, self->low, self->high)
    }
    return result;
}
}

extern "C" {
// 0x800605A0 (556 bytes): fn_800605A0
struct LevelConditional {
    char unknown00[0x1C];
    unsigned int tests;             // 0x1C
    LinkString name;                // 0x20
};
struct ViewStatus {
    char unknown00[0x30];
    unsigned char inactive;         // 0x30
};
extern const char lbl_8025D464[];   // the name that stands for the level that was fingered
const char* CShadowManager_IsCollectingShadows(CGame*);
int fn_80042B44(CGame*, const char*);
ViewStatus* Player__6CLevelCFi(const CLevel*, int);
int PlayerCount__6CLevelCFv(const CLevel*);
ViewStatus* Camera__6CLevelCFi(const CLevel*, int);
int fn_80050A00(const CLevel*);
int fn_800442D8(CGame*);

static inline const char* LevelName(const char* name) {
    if (x_stricmp__FPCcT0(name, lbl_8025D464) == 0) {
        name = CShadowManager_IsCollectingShadows(_g_Game);
        if (*name == 0)
            LogWarning__5CGameFPCce(_g_Game, "Special level name %s was specified but there was no fingered level.", lbl_8025D464);
    }
    return name;
}
int fn_800605A0(const LevelConditional* self, CActor* target) {
    int result = 0;
    if (CLinkConditional_IsTrue(self, target) && self->tests) {
        CLevel* own = target->level;
        CGame* game = _g_Game;
        const char* name = LevelName(self->name.data);
        CLevel* level = *name ? FindLevelByFileName__5CGameCFPCc(game, name) : own;
        bool current = fn_80042B44(game, name) != 0;
        result = 1;
        if (self->tests & 1)
            result = level && !current;
        if (result && (self->tests & 2))
            result = current;
        if (result && (self->tests & 4)) {
            bool player = false;
            bool camera = false;
            for (int i = 0; !player && i < PlayerCount__6CLevelCFv(level); i++) {
                const ViewStatus* status = Player__6CLevelCFi(level, i);
                if (status)
                    player = status->inactive == 0;
            }
            for (int i = 0; !camera && i < fn_80050A00(level); i++) {
                const ViewStatus* status = Camera__6CLevelCFi(level, i);
                if (status)
                    camera = status->inactive == 0;
            }
            result = player && camera;
        }
        if (result && (self->tests & 8))
            result = fn_800442D8(_g_Game);
        if (result && (self->tests & 0x10))
            result = fn_800442D8(_g_Game) == 0;
    }
    return result;
}
}

extern "C" {
// 0x800607CC (40 bytes): fn_800607CC
void* fn_800607CC() {
    return fn_800609AC(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800607F4 (40 bytes): fn_800607F4
void* fn_800607F4() {
    return fn_80060AF4(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006081C (40 bytes): fn_8006081C
void* fn_8006081C() {
    return fn_80060C98(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x80060844 (40 bytes): fn_80060844
void* fn_80060844() {
    return fn_80060D58(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006086C (40 bytes): fn_8006086C
void* fn_8006086C() {
    return fn_8006130C(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060894 (40 bytes): fn_80060894
void* fn_80060894() {
    return fn_80060E14(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x800608BC (40 bytes): fn_800608BC
void* fn_800608BC() {
    return fn_80060EF8(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x800608E4 (40 bytes): fn_800608E4
void* fn_800608E4() {
    return fn_80060FB4(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006090C (40 bytes): fn_8006090C
void* fn_8006090C() {
    return fn_80061074(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x80060934 (40 bytes): fn_80060934
void* fn_80060934() {
    return fn_80061124(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006095C (40 bytes): fn_8006095C
void* fn_8006095C() {
    return fn_80061170(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060984 (40 bytes): fn_80060984
void* fn_80060984() {
    return fn_800613C0(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800609AC (80 bytes): fn_800609AC
void* fn_800609AC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E90;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x800609FC (104 bytes): fn_800609FC
int fn_800609FC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CF6C) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060A64 (144 bytes): fn_80060A64
struct AnimationConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    LinkString name;                // 0x20
};

static inline bool SameText(const char* a, const char* b) { return x_stricmp__FPCcT0(a, b) == 0; }

int fn_80060A64(const AnimationConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        switch (self->test) {
        case 0: {
            const char* name = self->name.data;
            result = SameText(fn_800D4518(target), name);
            break;
        }
        case 1: {
            const char* name = self->name.data;
            result = !SameText(fn_800D4518(target), name);
            break;
        }
        }
    }
    return result;
}
}

extern "C" {
// 0x80060AF4 (76 bytes): fn_80060AF4
void* fn_80060AF4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E68;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80060B40 (104 bytes): fn_80060B40
int fn_80060B40(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CFA8) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060BA8 (240 bytes): fn_80060BA8
struct StateConditional {
    char unknown00[0x1C];
    MaterialFilter states;          // 0x1C
};

int fn_80060BA8(const StateConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        const CauseTarget* actor = reinterpret_cast<const CauseTarget*>(target);
        int state = 0;
        unsigned int a = actor->contactA;
        unsigned int b = actor->contactB;
        a |= b;
        if (a & 1)
            state |= 1;
        if (a & 4)
            state |= 2;
        if (b & 0x20)
            state |= 4;
        if (b & 0x10)
            state |= 8;
        if (self->states.any)
            result = result && (self->states.any & state);
        if (self->states.only)
            result = result && (self->states.only & state) == self->states.only;
        if (self->states.never)
            result = result && (self->states.never & state) == 0;
    }
    return result;
}
}

extern "C" {
// 0x80060C98 (88 bytes): fn_80060C98
void* fn_80060C98(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    float defaultValue1 = lbl_8025D45C;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E40;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x80060CF0 (104 bytes): fn_80060CF0
int fn_80060CF0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CFF4) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060D58 (84 bytes): fn_80060D58
void* fn_80060D58(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E18;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060DAC (104 bytes): fn_80060DAC
int fn_80060DAC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D048) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060E14 (88 bytes): fn_80060E14
void* fn_80060E14(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057E68(self);
    *reinterpret_cast<const void**>(self + 0x18) = lbl_802A8DC8;
    __ct__12CHistoryItemFv(self + 0x2C);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 0;
    self[0x28] = 0;
    return self;
}
}

extern "C" {
// 0x80060E6C (140 bytes): fn_80060E6C
int fn_80060E6C(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D0DC);
    int result = 0;
    if (found != 0 || fn_80045EFC(self + 0x2C, parser, lbl_8025D12C, lbl_8025D044) != 0 ||
        fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060EF8 (84 bytes): fn_80060EF8
void* fn_80060EF8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8DA0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060F4C (104 bytes): fn_80060F4C
int fn_80060F4C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D1BC) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060FB4 (88 bytes): fn_80060FB4
void* fn_80060FB4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    float defaultValue1 = lbl_8025D460;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D78;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x8006100C (104 bytes): fn_8006100C
int fn_8006100C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D210) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061074 (72 bytes): fn_80061074
void* fn_80061074(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D50;
    *reinterpret_cast<unsigned char*>(object + 0x1C) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x1D) = 0;
    return memory;
}
}

extern "C" {
// 0x800610BC (104 bytes): fn_800610BC
int fn_800610BC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D270) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061124 (76 bytes): fn_80061124
void* fn_80061124(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D28;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061170 (80 bytes): fn_80061170
void* fn_80061170(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D00;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x24) = 1;
    return memory;
}
}

extern "C" {
// 0x800611C0 (104 bytes): fn_800611C0
int fn_800611C0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D338) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061228 (228 bytes): fn_80061228
struct PlatformConditional {
    char unknown00[0x1C];
    int test;                       // 0x1C
    unsigned int modes;             // 0x20
    unsigned char languages;        // 0x24
};
int fn_80044D1C(void*);

int fn_80061228(const PlatformConditional* self, CActor* target) {
    int result = CLinkConditional_IsTrue(self, target);
    if (result) {
        if (self->modes) {
            int mode = Game()->videoMode;
            if (mode == 0)
                mode = 1;
            unsigned int bit = 1 << (mode - 1);
            switch (self->test) {
            case 0:
                result = HasAny(bit, self->modes);
                break;
            case 1:
                result = (bit & self->modes) == 0;
                break;
            }
        }
        if (result && self->languages) {
            unsigned char bit = 1 << fn_80044D1C(Game()->languages);
            result = HasAny(self->languages, bit);
        }
    }
    return result;
}
}

extern "C" {
// 0x8006130C (76 bytes): fn_8006130C
void* fn_8006130C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8DF0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061358 (104 bytes): fn_80061358
int fn_80061358(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D378) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x800613C0 (80 bytes): fn_800613C0
void* fn_800613C0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8CD8;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x80061410 (168 bytes): fn_80061410
int fn_80061410(LevelConditional* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D3BC)) {
        result = 1;
        if (parser->IsProperty("LN"))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, &self->name);
    } else if (fn_80057F30(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x800614B8 (420 bytes): fn_800614B8
struct CLinkEventToSetTimer : CLinkEvent {
    int action;                     // 0x2C
    float seconds;                  // 0x30
};

// 0x800614B8: CTimerLinkEvent::Apply
void fn_800614B8(const CLinkEventToSetTimer* self, CActor*, CActor*, CActor* target) {
    const CauseTarget* actor = reinterpret_cast<const CauseTarget*>(target);
    float seconds = actor->timer ? actor->timer->remaining : 0.0f;
    float current = seconds;
    switch (self->action) {
    case 0:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(self->seconds, 0.0001f);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer set-> %6.2f", seconds);
        break;
    case 1:
        seconds = 0.0f;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer reset-> %6.2f", seconds);
        break;
    case 2:
        seconds += self->seconds;
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer add-> %6.2f", seconds);
        break;
    case 3:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(seconds - self->seconds, 0.0001f);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer sub.-> %6.2f", seconds);
        break;
    case 4:
        seconds = max__H1Zf_5x_stdRCX01T1_RCX01(current, self->seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at least-> %6.2f", seconds);
        break;
    case 5:
        seconds = fn_0x8022DBB4(current, self->seconds);
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Timer at most-> %6.2f", seconds);
        break;
    }
    fn_800D3F98(target, seconds);
}
}

extern "C" {
// 0x8006165C (212 bytes): fn_8006165C
void* fn_8006165C(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x80061730 (2832 bytes): fn_80061730
void fn_80061730() {
}
}

extern "C" {
// 0x80062240 (1824 bytes): fn_80062240
void fn_80062240() {
}
}

extern "C" {
// 0x80062960 (932 bytes): fn_80062960
void fn_80062960() {
}
}

extern "C" {
// 0x80062D04 (380 bytes): fn_80062D04
void fn_80062D04() {
}
}

extern "C" {
// 0x80062E80 (568 bytes): fn_80062E80
void fn_80062E80() {
}
}

extern "C" {
// 0x800630B8 (772 bytes): fn_800630B8
void fn_800630B8() {
}
}

// 0x800633BC (372 bytes): CLinkEventToChangeTimeOfDay::Apply
void CLinkEventToChangeTimeOfDay::Apply() {
}

extern "C" {
// 0x80063530 (608 bytes): RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType
void RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType() {
}
}

