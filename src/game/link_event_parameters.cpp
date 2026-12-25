// Vexx (GJXP51) - link causes
// Range: 0x8005BD80 - 0x8005F2A0 (107 functions)
#include "game/link_event_parameters_types.hpp"

extern "C" {
// 0x8005BD80 (892 bytes): ParseProperty__26CControllerButtonLinkCauseFR15CTextFileParser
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
// The constants of this file lie between the property tables, which are still data of the game image.
extern const char lbl_8025C9F8[];  // "B"
extern const char lbl_8025C9FC[];  // "Any"
extern const char lbl_8025CA00[];  // "APs"
extern const char lbl_8025CA04[];  // "AGc"
extern const char lbl_8025CA08[];  // "Up"
extern const char lbl_8025CA0C[];  // "Down"
extern const char lbl_8025CA14[];  // "Link cause: controller button %s\n"
extern const float lbl_8025CC0C;   // 0
extern const unsigned int ControllerButtonCauseButtonToJoystickButtonMappings[];   // the button of each number that a designer can write

static inline unsigned int ButtonBit(int number) { return number ? 1 << (number - 1) : 0; }
static inline unsigned int ButtonMask(unsigned int numbers) {
    unsigned int mask = 0;
    for (int i = 1; numbers != 0 && i <= 24; i++) {
        unsigned int bit = ButtonBit(i);
        if (numbers & bit) {
            mask |= ControllerButtonCauseButtonToJoystickButtonMappings[i];
            numbers &= ~bit;
        }
    }
    return mask;
}

int ParseProperty__26CControllerButtonLinkCauseFR15CTextFileParser(CControllerButtonLinkCause* self, CTextFileParser* parser) {
    int result = 0;
    int value = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C9D8)) {
        result = 1;
    } else if (parser->GetInteger(lbl_8025C9F8, &value)) {
        result = 1;
        self->buttons = ControllerButtonCauseButtonToJoystickButtonMappings[value + 1];
    } else if (parser->GetInteger(lbl_8025C9FC, &value)) {
        result = 1;
        self->anyButtons = ButtonMask(value);
    } else if (parser->GetInteger(lbl_8025CA00, &value)) {
        result = 1;
    } else if (parser->GetInteger(lbl_8025CA04, &value)) {
        result = 1;
        if (value)
            self->anyButtons = ButtonMask(value);
    } else if (parser->GetInteger(lbl_8025CA08, &value)) {
        result = 1;
        self->upButtons = ButtonMask(value);
    } else if (parser->GetInteger(lbl_8025CA0C, &value)) {
        result = 1;
        self->heldButtons = ButtonMask(value);
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser)) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005C0FC (332 bytes): ConditionIsTrue__26CControllerButtonLinkCauseCFRC9CJoystick
extern PadState lbl_8031FB30[];

int ConditionIsTrue__26CControllerButtonLinkCauseCFRC9CJoystick(const CControllerButtonLinkCause* self, const ControllerRef* controller) {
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
// 0x8005C248 (512 bytes): ConditionIsTrue__26CControllerButtonLinkCauseCFPC6CActorPC6CActorPCv
extern int m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause;            // the last controller that met a cause, counted from 1
extern char lbl_80309C17[];
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
int JoystickIsActive__6CActorCFv(const CauseTarget*);
int JoysticksAreActive__6CActorCFv(const CauseTarget*);
int InUseJoysticksAreActive__6CActorCFv(const CauseTarget*);
const ControllerRef* Joystick__6CActorCFv(const CauseTarget*);

static inline bool UsesOneController(const CauseTarget* actor) { return actor->controlled && JoystickIsActive__6CActorCFv(actor); }
static inline bool UsesAnyController(const CauseTarget* actor) { return actor->controlled && JoysticksAreActive__6CActorCFv(actor); }
static inline bool UsesPlayerControllers(const CauseTarget* actor) { return actor->controlled && InUseJoysticksAreActive__6CActorCFv(actor); }

int ConditionIsTrue__26CControllerButtonLinkCauseCFPC6CActorPC6CActorPCv(const CControllerButtonLinkCause* self, void*, const CauseTarget* actor) {
    int result = 0;
    if (UsesOneController(actor)) {
        const ControllerRef* controller = Joystick__6CActorCFv(actor);
        result = ConditionIsTrue__26CControllerButtonLinkCauseCFRC9CJoystick(self, controller);
        if (result)
            m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause = controller->index + 1;
    } else if (UsesAnyController(actor)) {
        const ControllerState* controllers = Game()->controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (!(controllers->disabled & (1 << i))) {
                ControllerRef controller;
                controller.index = i;
                result = ConditionIsTrue__26CControllerButtonLinkCauseCFRC9CJoystick(self, &controller);
                if (result)
                    m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause = i + 1;
            }
        }
    } else if (UsesPlayerControllers(actor)) {
        const ControllerState* controllers = Game()->controllers;
        for (int i = 0; !result && i < 8; i++) {
            if (HasAny(controllers->players, 1 << i)) {
                ControllerRef controller;
                controller.index = i;
                result = ConditionIsTrue__26CControllerButtonLinkCauseCFRC9CJoystick(self, &controller);
                if (result)
                    m_LastControllerNumberThatTriggeredCause__26CControllerButtonLinkCause = i + 1;
            }
        }
    }
    if (result)
        Print__7CDebugIFiPCce(lbl_80309C17, 0, lbl_8025CA14,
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
        unsigned int connected = controllers->connected;
        unsigned int players = controllers->players;
        unsigned int added = connected & ~previous;
        unsigned int removed = previous & ~connected;
        unsigned int plugged = added;
        unsigned int unplugged = removed;
        unsigned int ports = players;
        if (added && (self->changes & 1)) {
            if (HasAny(self->options, 1) || (HasAny(self->options, 4) && (added & players)) ||
                (HasAny(self->options, 8) && (added & players) && (connected & players) == players) ||
                (HasAny(self->options, 0x10) && (plugged & ~players)) || (HasAny(self->options, 0x100) && HasAny(plugged, 1)) ||
                (HasAny(self->options, 0x200) && HasAny(plugged, 2)) || (HasAny(self->options, 0x400) && HasAny(plugged, 4)) ||
                (HasAny(self->options, 0x800) && HasAny(plugged, 8)) || (HasAny(self->options, 0x1000) && HasAny(plugged, 0x10)) ||
                (HasAny(self->options, 0x2000) && HasAny(plugged, 0x20)) || (HasAny(self->options, 0x4000) && HasAny(plugged, 0x40)) ||
                (HasAny(self->options, 0x8000) && HasAny(plugged, 0x80)))
                result = 1;
        }
        if (removed && (self->changes & 2)) {
            if (result || HasAny(self->options, 1) || (HasAny(self->options, 2) && previous && !added) ||
                (HasAny(self->options, 4) && (unplugged & ports)) ||
                (HasAny(self->options, 8) && (unplugged & ports) && (connected & ports) == 0) ||
                (HasAny(self->options, 0x10) && (unplugged & ~players)) || (HasAny(self->options, 0x100) && HasAny(unplugged, 1)) ||
                (HasAny(self->options, 0x200) && HasAny(unplugged, 2)) || (HasAny(self->options, 0x400) && HasAny(unplugged, 4)) ||
                (HasAny(self->options, 0x800) && HasAny(unplugged, 8)) || (HasAny(self->options, 0x1000) && HasAny(unplugged, 0x10)) ||
                (HasAny(self->options, 0x2000) && HasAny(unplugged, 0x20)) || (HasAny(self->options, 0x4000) && HasAny(unplugged, 0x40)) ||
                (HasAny(self->options, 0x8000) && HasAny(unplugged, 0x80)))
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
// 0x8005C944 (228 bytes): ParseProperty__19CCollisionLinkCauseFR15CTextFileParser
struct CActorContactCause {
    char unknown00[0x14];
    ActorFilter actor;              // 0x14
    MaterialFilter materials;       // 0x20
};

int ParseProperty__19CCollisionLinkCauseFR15CTextFileParser(CActorContactCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, m_MemberProperties__19CCollisionLinkCause, self->actor.type)
}
}

extern "C" {
// 0x8005CA28 (380 bytes): fn_8005CA28
bool fn_8005CA28(const CActorContactCause* self, const CauseTarget* actor, const CauseTarget*, const CauseContact* contact) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    if (result) {
        bool matches = true;
        unsigned int bits = _g_Game->MaterialBits(contact->material);
        if (self->materials.any)
            matches = HasAny(bits, self->materials.any);
        if (matches && self->materials.only)
            matches = (bits & self->materials.only) == self->materials.only;
        if (matches && self->materials.never)
            matches = (bits & self->materials.never) == 0;
        result = matches;
    }
    return result;
}
}

extern "C" {
// 0x8005CBA4 (388 bytes): fn_8005CBA4
bool fn_8005CBA4(const CActorContactCause* self, const void*, const CauseContact* contact) {
    MATCH_FILTER(result, self->actor, contact->actor, contact->actor->type)
    if (result) {
        bool matches = true;
        unsigned int bits = _g_Game->MaterialBits(contact->material);
        if (self->materials.any)
            matches = HasAny(bits, self->materials.any);
        if (matches && self->materials.only)
            matches = (bits & self->materials.only) == self->materials.only;
        if (matches && self->materials.never)
            matches = (bits & self->materials.never) == 0;
        result = matches;
    }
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
        float health = actor->health ? actor->health->value : lbl_8025CC0C;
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
// 0x8005CEBC (228 bytes): ParseProperty__27CRegionEntryOrExitLinkCauseFR15CTextFileParser
struct CActorLinkCause {
    char unknown00[0x14];
    ActorFilter actor;              // 0x14
};

int ParseProperty__27CRegionEntryOrExitLinkCauseFR15CTextFileParser(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CC10, self->actor.type)
}
}

extern "C" {
// 0x8005CFA0 (220 bytes): ConditionIsTrue__27CRegionEntryOrExitLinkCauseCFPC6CActorPC6CActorPCv
bool ConditionIsTrue__27CRegionEntryOrExitLinkCauseCFPC6CActorPC6CActorPCv(const CActorLinkCause* self, const CauseTarget* actor) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    return result;
}
}

extern "C" {
// 0x8005D07C (228 bytes): ParseProperty__21CEmbarkationLinkCauseFR15CTextFileParser
int ParseProperty__21CEmbarkationLinkCauseFR15CTextFileParser(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CC50, self->actor.type)
}
}

extern "C" {
// 0x8005D160 (220 bytes): ConditionIsTrue__21CEmbarkationLinkCauseCFPC6CActorPC6CActorPCv
bool ConditionIsTrue__21CEmbarkationLinkCauseCFPC6CActorPC6CActorPCv(const CActorLinkCause* self, const CauseTarget* actor) {
    MATCH_FILTER(result, self->actor, actor, actor->type)
    return result;
}
}

extern "C" {
// 0x8005D23C (228 bytes): ParseProperty__22CActorSpawnedLinkCauseFR15CTextFileParser
int ParseProperty__22CActorSpawnedLinkCauseFR15CTextFileParser(CActorLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, lbl_8025CCB0, self->actor.type)
}
}

extern "C" {
// 0x8005D320 (240 bytes): ConditionIsTrue__22CActorSpawnedLinkCauseCFPC6CActorPC6CActorPCv
bool ConditionIsTrue__22CActorSpawnedLinkCauseCFPC6CActorPC6CActorPCv(const CActorLinkCause* self, const CauseTarget* actor) {
    const CauseTarget* other =
        actor->associates ? reinterpret_cast<CauseTarget*>(__opP6CActor__Ct8safe_ptr1Z6CActor(actor->associates + 0x30)) : 0;
    MATCH_FILTER(result, self->actor, other, true)
    return result;
}
}

extern "C" {
// 0x8005D410 (228 bytes): ParseProperty__14CDropLinkCauseFR15CTextFileParser
struct CTriggerLinkCause {
    char unknown00[0x14];
    int entering;                   // 0x14
    ActorFilter actor;              // 0x18
};

int ParseProperty__14CDropLinkCauseFR15CTextFileParser(CTriggerLinkCause* self, CTextFileParser* parser) {
    PARSE_CAUSE_WITH_FILE(self, parser, m_MemberProperties__14CDropLinkCause, self->actor.type)
}
}

extern "C" {
// 0x8005D4F4 (212 bytes): ConditionIsTrue__14CDropLinkCauseCFPC6CActorPC6CActorPCv
bool ConditionIsTrue__14CDropLinkCauseCFPC6CActorPC6CActorPCv(const CTriggerLinkCause* self, const CauseTarget*, const CauseTarget*, const CauseTarget* actor) {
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
    return __ct__19CTimeOfDayLinkCauseFv(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D640 (40 bytes): fn_8005D640
void* fn_8005D640() {
    return __ct__24CTimeOfDayRangeLinkCauseFv(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8005D668 (40 bytes): fn_8005D668
void* fn_8005D668() {
    return __ct__26CHistoryItemValueLinkCauseFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D690 (44 bytes): fn_8005D690
void* fn_8005D690() {
    return __ct__18CPathNodeLinkCauseFi(__nw__19CGameClassAllocatorUi(0x20), 1);
}
}

extern "C" {
// 0x8005D6BC (44 bytes): fn_8005D6BC
void* fn_8005D6BC() {
    return __ct__18CPathNodeLinkCauseFi(__nw__19CGameClassAllocatorUi(0x20), 0);
}
}

extern "C" {
// 0x8005D6E8 (40 bytes): fn_8005D6E8
void* fn_8005D6E8() {
    return __ct__26CPerformanceEndedLinkCauseFv(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D710 (40 bytes): fn_8005D710
void* fn_8005D710() {
    return __ct__26CControllerButtonLinkCauseFv(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D738 (40 bytes): fn_8005D738
void* fn_8005D738() {
    return __ct__20CControllerLinkCauseFv(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D760 (40 bytes): fn_8005D760
void* fn_8005D760() {
    return __ct__19CCollisionLinkCauseFv(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8005D788 (40 bytes): fn_8005D788
void* fn_8005D788() {
    return __ct__15CLevelLinkCauseFv(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7B0 (40 bytes): fn_8005D7B0
void* fn_8005D7B0() {
    return __ct__20CModeChangeLinkCauseFv(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7D8 (40 bytes): fn_8005D7D8
void* fn_8005D7D8() {
    return __ct__26CParentModeChangeLinkCauseFv(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D800 (40 bytes): fn_8005D800
void* fn_8005D800() {
    return __ct__14CNameLinkCauseFv(__nw__19CGameClassAllocatorUi(0x18));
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
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<const void**>(object + 0x10) = __vt__22CCounterValueLinkCause;
    *reinterpret_cast<int*>(object + 0x18) = 5;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DAB0 (104 bytes): ParseProperty__22CCounterValueLinkCauseFR15CTextFileParser
int ParseProperty__22CCounterValueLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__22CCounterValueLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(object);
    float defaultValue1 = lbl_8025CE80;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__14CTimeLinkCause;
    *reinterpret_cast<float*>(object + 0x14) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8005DC08 (104 bytes): ParseProperty__14CTimeLinkCauseFR15CTextFileParser
int ParseProperty__14CTimeLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C7E0) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DC70 (188 bytes): ConditionIsTrue__14CTimeLinkCauseCFPC6CActorPC6CActorPCv
struct CAnimationTimeLinkCause {
    char unknown00[0x14];
    float time;                     // 0x14
};
int ProcessingAnimationTimeLinks__6CActorCFv(const CauseTarget*);
float PreviousAnimationTime__6CActorCFv(const CauseTarget*);
float CurrentAnimationTime__6CActorCFv(const CauseTarget*);
float PreviousActorTime__6CActorCFv(const CauseTarget*);
float CurrentActorTime__6CActorCFv(const CauseTarget*);

bool ConditionIsTrue__14CTimeLinkCauseCFPC6CActorPC6CActorPCv(const CAnimationTimeLinkCause* self, const CauseTarget* actor) {
    bool result = true;
    if (actor) {
        float previous;
        float current;
        if (ProcessingAnimationTimeLinks__6CActorCFv(actor)) {
            previous = PreviousAnimationTime__6CActorCFv(actor);
            current = CurrentAnimationTime__6CActorCFv(actor);
        } else {
            previous = PreviousActorTime__6CActorCFv(actor);
            current = CurrentActorTime__6CActorCFv(actor);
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
// 0x8005DD2C (76 bytes): __ct__19CTimeOfDayLinkCauseFv
void* __ct__19CTimeOfDayLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<const void**>(object + 0x10) = __vt__19CTimeOfDayLinkCause;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DD78 (104 bytes): ParseProperty__19CTimeOfDayLinkCauseFR15CTextFileParser
int ParseProperty__19CTimeOfDayLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__19CTimeOfDayLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DDE0 (100 bytes): ConditionIsTrue__19CTimeOfDayLinkCauseCFPC6CActorPC6CActorPCv
int ConditionIsTrue__19CTimeOfDayLinkCauseCFPC6CActorPC6CActorPCv(const char* self, void*, const char* context) {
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
// 0x8005DE44 (96 bytes): __ct__24CTimeOfDayRangeLinkCauseFv
void* __ct__24CTimeOfDayRangeLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__24CTimeOfDayRangeLinkCause;
    *reinterpret_cast<int*>(object + 0x14) = 4;
    *reinterpret_cast<int*>(object + 0x2C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DEA4 (132 bytes): ParseProperty__24CTimeOfDayRangeLinkCauseFR15CTextFileParser
int ParseProperty__24CTimeOfDayRangeLinkCauseFR15CTextFileParser(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__24CTimeOfDayRangeLinkCause);
    int result = 0;
    if (found != 0) {
        result = 1;
        int& count = *reinterpret_cast<int*>(self + 0x14);
        if (count == 0) {
            count = 20;
        }
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DF28 (88 bytes): __ct__26CHistoryItemValueLinkCauseFv
void* __ct__26CHistoryItemValueLinkCauseFv(void* memory) {
    char* self = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(self);
    *reinterpret_cast<const void**>(self + 0x10) = __vt__26CHistoryItemValueLinkCause;
    __ct__12CHistoryItemFv(self + 0x14);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 1;
    return self;
}
}

extern "C" {
// 0x8005DF80 (140 bytes): ParseProperty__26CHistoryItemValueLinkCauseFR15CTextFileParser
int ParseProperty__26CHistoryItemValueLinkCauseFR15CTextFileParser(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__26CHistoryItemValueLinkCause);
    int result = 0;
    if (found != 0 || ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(self + 0x14, parser, lbl_8025C968, lbl_8025C970) != 0 ||
        ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E00C (88 bytes): __ct__18CPathNodeLinkCauseFi
void* __ct__18CPathNodeLinkCauseFi(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__18CPathNodeLinkCause;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName1;
    *reinterpret_cast<int*>(object + 0x14) = option;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E064 (104 bytes): ParseProperty__18CPathNodeLinkCauseFR15CTextFileParser
int ParseProperty__18CPathNodeLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CPathNodeLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E0CC (72 bytes): __ct__26CPerformanceEndedLinkCauseFv
void* __ct__26CPerformanceEndedLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__26CPerformanceEndedLinkCause;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E114 (204 bytes): ParseProperty__26CPerformanceEndedLinkCauseFR15CTextFileParser
int ParseProperty__26CPerformanceEndedLinkCauseFR15CTextFileParser(char* self, char* parser) {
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E1E0 (116 bytes): ConditionIsTrue__26CPerformanceEndedLinkCauseCFPC6CActorPC6CActorPCv
extern void* m_PerformanceGroupToCheck__26CPerformanceEndedLinkCause;

int ConditionIsTrue__26CPerformanceEndedLinkCauseCFPC6CActorPC6CActorPCv(const char* self) {
    const char* text = *reinterpret_cast<char* const*>(self + 0x14);
    int result = 0;
    if (*reinterpret_cast<const int*>(text - 8) == 0) {
        result = 1;
    } else {
        const char* game = reinterpret_cast<const char*>(m_PerformanceGroupToCheck__26CPerformanceEndedLinkCause);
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
// 0x8005E254 (92 bytes): Trigger__26CPerformanceEndedLinkCauseFR17CPerformanceGroupR6CActor
struct SceneVirtualEntry3 {
    short adjustment;
    short unused;
    void (*call)(char*, int, int, int);
};

extern void* m_PerformanceGroupToCheck__26CPerformanceEndedLinkCause;

void Trigger__26CPerformanceEndedLinkCauseFR17CPerformanceGroupR6CActor(void* value, char* object) {
    const SceneVirtualEntry3& entry =
        (*reinterpret_cast<const SceneVirtualEntry3**>(object + 0x260))[13];
    m_PerformanceGroupToCheck__26CPerformanceEndedLinkCause = value;
    entry.call(object + entry.adjustment, 32, 0, 0);
    m_PerformanceGroupToCheck__26CPerformanceEndedLinkCause = 0;
}
}

extern "C" {
// 0x8005E2B0 (84 bytes): __ct__26CControllerButtonLinkCauseFv
void* __ct__26CControllerButtonLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<const void**>(object + 0x10) = __vt__26CControllerButtonLinkCause;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E304 (72 bytes): __ct__20CControllerLinkCauseFv
void* __ct__20CControllerLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8AF8;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E34C (104 bytes): ParseProperty__20CControllerLinkCauseFR15CTextFileParser
int ParseProperty__20CControllerLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__20CControllerLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E3B4 (32 bytes): MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi
void MakeAssignmentDetails__Q220CControllerLinkCause8CDetailsFi(int* state, int enabled) {
    if (enabled != 0) {
        *state = 1;
    } else {
        *state = 2;
    }
}
}

extern "C" {
// 0x8005E3D4 (16 bytes): MakeConnectionDetails__Q220CControllerLinkCause8CDetailsFUi
struct LinkEventPair {
    void* first;
    void* second;
};

void MakeConnectionDetails__Q220CControllerLinkCause8CDetailsFUi(LinkEventPair* self, void* value) {
    self->second = value;
    self->first = 0;
}
}

extern "C" {
// 0x8005E3E4 (96 bytes): __ct__19CCollisionLinkCauseFv
extern const char __vt__19CCollisionLinkCause[];

void* __ct__19CCollisionLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__19CCollisionLinkCause;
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
// 0x8005E444 (72 bytes): __ct__15CLevelLinkCauseFv
void* __ct__15CLevelLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    *reinterpret_cast<const void**>(object + 0x10) = __vt__15CLevelLinkCause;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E48C (104 bytes): ParseProperty__15CLevelLinkCauseFR15CTextFileParser
int ParseProperty__15CLevelLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__15CLevelLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E4F4 (92 bytes): ConditionIsTrue__15CLevelLinkCauseCFPC6CActorPC6CActorPCv
int ConditionIsTrue__15CLevelLinkCauseCFPC6CActorPC6CActorPCv(const char* self, void*, void*, const int* valuePtr) {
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
// 0x8005E550 (76 bytes): __ct__20CModeChangeLinkCauseFv
extern const char __vt__20CModeChangeLinkCause[];

void* __ct__20CModeChangeLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__20CModeChangeLinkCause;
    *reinterpret_cast<char**>(object + 0x14) = emptyName;
    *reinterpret_cast<char**>(object + 0x18) = emptyName;
    return memory;
}
}

extern "C" {
// 0x8005E59C (104 bytes): ParseProperty__20CModeChangeLinkCauseFR15CTextFileParser
int ParseProperty__20CModeChangeLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__20CModeChangeLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E604 (144 bytes): ConditionIsTrue__20CModeChangeLinkCauseCFPC6CActorPC6CActorPCv
int ConditionIsTrue__20CModeChangeLinkCauseCFPC6CActorPC6CActorPCv(const char* self, void*, void* actor, const char* name) {
    if (name == 0) {
        name = lbl_8025C738;
    }
    const char* actorName = ModeName__6CActorCFv(actor);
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
// 0x8005E694 (76 bytes): __ct__26CParentModeChangeLinkCauseFv
extern const char __vt__26CParentModeChangeLinkCause[];

struct TwoNameCause {
    char unknown00[0x10];
    const void* vtable;             // 0x10
    char* first;                    // 0x14
    char* second;                   // 0x18
};

// The class derives from the one that __ct__20CModeChangeLinkCauseFv constructs. Its constructor is expanded here; the last line replaces the virtual table.
static inline TwoNameCause* ConstructTwoNames(void* memory) {
    TwoNameCause* self = static_cast<TwoNameCause*>(memory);
    __ct__10CLinkCauseFv(static_cast<char*>(memory));
    self->vtable = __vt__20CModeChangeLinkCause;
    self->first = m_EmptyData__Q25x_std6string;
    self->second = m_EmptyData__Q25x_std6string;
    return self;
}

void* __ct__26CParentModeChangeLinkCauseFv(void* memory) {
    TwoNameCause* self = ConstructTwoNames(memory);
    self->vtable = __vt__26CParentModeChangeLinkCause;
    return self;
}
}

extern "C" {
// 0x8005E6E0 (148 bytes): ConditionIsTrue__26CParentModeChangeLinkCauseCFPC6CActorPC6CActorPCv
struct CTwoNameLinkCause {
    char unknown00[0x14];
    LinkString first;               // 0x14
    LinkString second;              // 0x18
};

int ConditionIsTrue__26CParentModeChangeLinkCauseCFPC6CActorPC6CActorPCv(const CTwoNameLinkCause* self, void* actor, void*, const char* name) {
    int result = 0;
    if (actor != 0) {
        const char* text = name;
        if (text == 0)
            text = lbl_8025C738;
        const char* actorName = ModeName__6CActorCFv(actor);
        if ((self->first.IsEmpty() || x_stricmp__FPCcT0(self->first.data, text) == 0) &&
            (self->second.IsEmpty() || x_stricmp__FPCcT0(self->second.data, actorName) == 0))
            result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E774 (72 bytes): __ct__14CNameLinkCauseFv
void* __ct__14CNameLinkCauseFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__14CNameLinkCause;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E7BC (104 bytes): ParseProperty__14CNameLinkCauseFR15CTextFileParser
int ParseProperty__14CNameLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB68) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E824 (48 bytes): ConditionIsTrue__14CNameLinkCauseCFPC6CActorPC6CActorPCv
int ConditionIsTrue__14CNameLinkCauseCFPC6CActorPC6CActorPCv(const char* self, void*, void*, const char* name) {
    return x_stricmp__FPCcT0(name, *reinterpret_cast<const char* const*>(self + 0x14)) == 0;
}
}

extern "C" {
// 0x8005E854 (92 bytes): fn_8005E854
void* fn_8005E854(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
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
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__17CDamagedLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E918 (84 bytes): fn_8005E918
void* fn_8005E918(void* memory) {
    char* self = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = __vt__27CRegionEntryOrExitLinkCause;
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
    __ct__10CLinkCauseFv(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = __vt__21CEmbarkationLinkCause;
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
    __ct__10CLinkCauseFv(object);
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = __vt__22CActorSpawnedLinkCause;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005EB18 (92 bytes): fn_8005EB18
extern const char __vt__14CDropLinkCause[];

void* fn_8005EB18(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__14CDropLinkCause;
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
    __ct__10CLinkCauseFv(object);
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(object);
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(object);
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
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__15CSoundLinkCause);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025CD78) != 0) {
            ++*reinterpret_cast<int*>(self + 0x18);
        }
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__21CVideoStreamLinkCause;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005EE90 (204 bytes): ParseProperty__21CVideoStreamLinkCauseFR15CTextFileParser
int ParseProperty__21CVideoStreamLinkCauseFR15CTextFileParser(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__21CVideoStreamLinkCause);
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EF5C (96 bytes): ConditionIsTrue__21CVideoStreamLinkCauseCFPC6CActorPC6CActorPCv
bool ConditionIsTrue__21CVideoStreamLinkCauseCFPC6CActorPC6CActorPCv(const char* self) {
    bool result = false;
    const char* name = *reinterpret_cast<const char* const*>(self + 0x14);
    int length = *reinterpret_cast<const int*>(name - 8);
    if (length == 0) {
        result = true;
    } else if (g_pStreamingVideoManager != 0) {
        result = x_strnicmp__FPCcT0i(name, g_pStreamingVideoManager + 0x1C, length - 4) == 0;
    }
    return result;
}
}

extern "C" {
// 0x8005EFBC (72 bytes): fn_8005EFBC
void* fn_8005EFBC(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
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
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__16CMemoryUnitCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
        if (self->change == 1 && state > 4)
            result = 1;
        else if (self->change == 2 && state > 3)
            result = 1;
        else if (state & self->change)
            result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F0C8 (68 bytes): fn_8005F0C8
void* fn_8005F0C8(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkCauseFv(object);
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
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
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
    __ct__10CLinkCauseFv(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = __vt__18CTestPathLinkCause;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005F1DC (104 bytes): ParseProperty__18CTestPathLinkCauseFR15CTextFileParser
int ParseProperty__18CTestPathLinkCauseFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__18CTestPathLinkCause) != 0) {
        result = 1;
    } else if (ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F244 (92 bytes): ConditionIsTrue__18CTestPathLinkCauseCFPC6CActorPC6CActorPCv
int ConditionIsTrue__18CTestPathLinkCauseCFPC6CActorPC6CActorPCv(const char* self, void*, void*, const char* target) {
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
