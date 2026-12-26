// Vexx (GJXP51) - link_event
// Range: 0x80058134 - 0x8005A3BC. Owns .rodata 0x8025B9D4-0x8025BCBC. Its table of event names is in link_event_names.cpp.
#pragma implementation "link_event.hpp"
#pragma implementation "jinxed_game.hpp"
#include "game/link_types.hpp"

CTotalCount m_TotalCount__10CLinkEvent;  // CLinkEvent::m_TotalCount

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8025B964[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025B990[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025B9AC[] = "Filename not saved in release builds.";
}

// A pointer to a member function of CActor, as the compiler stores it.
struct CActorCall {
    short offset;
    short index;                                // -1: not virtual
    void (*function)(CActor*);
};

// The actors with one name.
class CActorIterator {
public:
    CActor* actor;
    CActor* operator*() const { return actor; }

    CActorIterator& operator++() {
        actor = actor->nextSameName;
        return *this;
    }
};

extern "C" {
typedef CPredefined<CLinkEvent, unsigned char> PredefinedEvent;
extern const PredefinedEvent PredefinedEvents[84];  // in link_event_names.cpp

void Fall__6CActorFv(CActor* actor);  // Fall__6CActorFv
void Hold__6CActorFf(CActor* actor);
void Release__6CActorFv(CActor* actor);

const char* x_strchr__FPCcc(const char* text, char character);
CActorIterator FirstActorByName__10CActorTreeCFPCc(void* tree, const char* name, ...);
const char* ModeName__6CActorCFv(const CActor* actor);
int AnimationLoopNumber__6CActorCFv(const CActor* actor);

CLinkEvent* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPv_v(void* memory, const CActorCall* descriptor);
CLinkEvent* __ct__24CLinkEventToCallFunctionFM6CActorFPCvPvf_v(void* memory, const CActorCall* descriptor);
CLinkEvent* __ct__28CLinkEventToStartOrStopTimerFi(void* memory, int);
CLinkEvent* __ct__20CLinkEventToActivateFi(void* memory, int);
CLinkEvent* __ct__28CLinkEventToChangeVisibilityFi(void* memory, int);
CLinkEvent* __ct__27CLinkEventToChangeCollisionFi(void* memory, int);
CLinkEvent* __ct__23CLinkEventToTurnOnOrOffFi(void* memory, int);
CLinkEvent* __ct__29CLinkEventToChangeHistoryItemFv(void* memory);

// The first constants of the file in retail
extern const char lbl_8025B9D4[] = "";
extern const CActorCall lbl_8025B9D8 = {0, -1, Fall__6CActorFv};
extern const CActorCall lbl_8025B9E0 = {0, -1, Hold__6CActorFf};
extern const CActorCall lbl_8025B9E8 = {0, -1, Release__6CActorFv};

// 0x80058134 (284 bytes): writes one text for each "<...>" part, without the other "<...>" parts
// Name INFERRED (not recovered): describes what the code does.
int ExpandEventChoices__FRQ25x_std7stringsPCc(x_std::strings& list, const char* text) {
    list.clear();
    const char* start = x_strchr__FPCcc(text, '<');
    while (start) {
        char buffer[104];
        char* out = buffer;
        int skipping = 0;
        int copying = 0;
        const char* in = text;
        while (*in) {
            if (copying) {
                if (*in == '>')
                    copying = 0;
                else
                    *out++ = *in;
            } else if (skipping) {
                if (*in == '>')
                    skipping = 0;
            } else if (in == start) {
                copying = 1;
            } else if (*in == '<') {
                skipping = 1;
            } else {
                *out++ = *in;
            }
            ++in;
        }
        *out = 0;
        list.push_back(buffer);
        start = x_strchr__FPCcc(start + 1, '<');
    }
    return list.last - list.first;
}
}

// 0x80058250 (544 bytes): FindSource__10CLinkEventFQ210CLinkEvent17SpecialSourceTypeR6CLevelP6CActorP6CActorP6CActor
CActor* CLinkEvent::FindSource(int type, CLevel& level, CActor* first, CActor* second, CActor* target) {
    switch (type) {
    case 0:
        return second;
    case 1:
        return first;
    case 2:
        return Player__6CLevelCFi(&level, 0);
    case 3:
        return Camera__6CLevelCFi(&level, 0);
    case 4:
        return level.actor1A0;
    case 5:
        if (second && second->relations)
            return second->relations->parent;
        return 0;
    case 6:
        if (target && target->relations)
            return target->relations->parent;
        return 0;
    case 7:
        if (second && second->relations)
            return second->relations->second;
        return 0;
    case 8:
        if (target && target->relations)
            return target->relations->second;
        return 0;
    case 9:
        if (second)
            return second->DrivingPart();
        break;
    case 10:
        if (second && DrivenMachinePartCount__6CActorCFv(second))
            return DrivenMachinePart__6CActorCFi(second, 0);
        break;
    case 11:
        if (target)
            return target->DrivingPart();
        break;
    case 12:
        if (target && DrivenMachinePartCount__6CActorCFv(target))
            return DrivenMachinePart__6CActorCFi(target, 0);
        break;
    case 13:
        return level.actors2D4[0];
    case 14:
        return level.actors2D4[1];
    case 15:
        return level.actors2D4[2];
    case 16:
        return level.actors2D4[3];
    case 17:
        return level.actors2D4[4];
    }
    return 0;
}

// 0x80058470 (1092 bytes): FindTarget__10CLinkEventFQ210CLinkEvent17SpecialTargetTypeUiR6CLevelP6CActorP6CActor
CActor* CLinkEvent::FindTarget(int type, unsigned int number, CLevel& level, CActor* first, CActor* second) {
    CActor* result = 0;
    switch (type) {
    case 0:
        result = level.ActorByNumber(number, second);
        if (!result)
            LogWarning__5CGameFPCce(_g_Game, "Link was triggered but target object (id=%x) did not exist", number);
        break;
    case 1:
        result = first;
        break;
    case 2:
        result = Player__6CLevelCFi(&level, 0);
        break;
    case 3:
        result = Camera__6CLevelCFi(&level, 0);
        break;
    case 4:
        result = level.actor1A0;
        break;
    case 5:
        if (second && second->relations)
            result = second->relations->parent;
        break;
    case 6:
        result = level.ActorByNumber(number, second);
        result = result ? result->Parent() : 0;
        break;
    case 7:
        if (second && second->relations)
            result = second->relations->second;
        break;
    case 8:
        result = level.ActorByNumber(number, second);
        result = result ? result->Second() : 0;
        break;
    case 9:
        if (second)
            result = second->DrivingPart();
        break;
    case 10:
        if (second && DrivenMachinePartCount__6CActorCFv(second))
            result = DrivenMachinePart__6CActorCFi(second, 0);
        break;
    case 11:
        result = level.ActorByNumber(number, second);
        result = result ? result->DrivingPart() : 0;
        break;
    case 12:
        result = level.ActorByNumber(number, second);
        result = result ? result->DrivenPart() : 0;
        break;
    case 13:
        result = level.actors2D4[0];
        break;
    case 14:
        result = level.actors2D4[1];
        break;
    case 15:
        result = level.actors2D4[2];
        break;
    case 16:
        result = level.actors2D4[3];
        break;
    case 17:
        result = level.actors2D4[4];
        break;
    case 18:
        result = level.actor1FC;
        break;
    case 19:
        result = level.actor268;
        break;
    case 20:
    case 21:
        break;  // more than one target: see Send
    }
    return result;
}

inline bool IsInRange(int value, int low, int high) { return value >= low && value <= high; }

extern "C" {
extern const CProperty MemberProperties__10CLinkEvent[9] = {
    {"eD", 13, 4, 0},
    {"eX", 13, 8, 0},
    {"eP", 13, 24, 0},
    {"TargetId", 4, 12, 0},
    {"HPX", 3, 32, 0},
    {"HotP", 15, 16, 0},
    {"Mode", 15, 20, 0},
    {"eA", 15, 28, 0},
    {0, 0, 0, 0},
};
}

// 0x800588B4 (736 bytes): ParseProperty__10CLinkEventFR15CTextFileParser
int CLinkEvent::ParseProperty(CTextFileParser& parser) {
    int result = 0;
    int value = result;
    if (parser.GetProperty(this, MemberProperties__10CLinkEvent)) {
        result = 1;
        if (parser == "eD") {
            if (delay < 0.0f)
                delay *= (-1.0f / 60.0f);
        } else if (parser == "eX") {
            if (delayRange < 0.0f)
                delayRange *= (-1.0f / 60.0f);
        }
    } else if (parser.Get("eR", &value)) {
        result = 1;
        if (value > 127)
            LogWarning__5CGameFPCce(_g_Game, "Error: Event has repeat count of %i (must be <= 127)", value);
        repeat = value >= 0 ? (value > 1 ? value - 1 : 0) : -1;
    } else if (parser.Get("eL", &value)) {
        result = 1;
        if (!IsInRange(value, -128, 127))
            LogWarning__5CGameFPCce(_g_Game, "Error: Event has loop count of %i (must be in -128..127)", value);
        state = value;
    } else if (parser.Get("eS", &value)) {
        result = 1;
        target = value;
    } else if (parser.Get("eE", &value)) {
        result = 1;
        source = value;
    } else if (parser.Get("eF", &value)) {
        result = 1;
        hosts = value;
    } else if (parser == "TargetName") {
        result = 1;
    }
    return result;
}

// 0x80058B94 (1180 bytes): ParseEvents__10CLinkEventFR27CQuickVector<P10CLinkEvent>R15CTextFileParser
int CLinkEvent::ParseEvents(CQuickVector<CLinkEvent*>& events, CTextFileParser& parser) {
    int start = events.size();
    x_std::strings names;
    int last = start - 1;
    CLinkEvent* event;
    const char* name = 0;
    if (ExpandEventChoices__FRQ25x_std7stringsPCc(names, parser.Value())) {
        Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Permuting event: '%s'\n", parser.Value());
        for (int i = 0; i < int(names.size()); ++i) {
            name = names[i]->data;
            CLinkEvent* event = _g_Game->CreateLinkEvent(name);
            if (event) {
                Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Link event found: '%s'\n", name);
                if (!events.full()) {
                    last = events.size();
                    events.push_back(event);
                } else {
                    LogWarning__5CGameFPCce(_g_Game, "Too many events: limit is %i", events.capacity());
                }
            } else {
                LogWarning__5CGameFPCce(_g_Game, "** ERROR ** Unrecognized link event: '%s'", name);
            }
        }
    } else {
        name = parser.Value();
        CLinkEvent* event = _g_Game->CreateLinkEvent(name);
        if (event) {
            Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Link event found: '%s'\n", name);
            if (!events.full()) {
                last = events.size();
                events.push_back(event);
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Too many events: limit is %i", events.capacity());
                delete event;
            }
        } else {
            LogWarning__5CGameFPCce(_g_Game, "** ERROR ** Unrecognized link event: '%s'", name);
        }
    }

    int indentation = parser.Indentation();
    parser.SavePosition();
    int count = last - start + 1;
    if (count <= 0) {
        do {
            parser.GetNext();
        } while (!parser.IsDone() && parser.Indentation() >= indentation + 1);
    }
    for (int index = start; index <= last; ++index) {
        event = events[index];
        parser.RestorePosition();
        parser.GetNext();
        while (!parser.IsDone() && parser.Indentation() == indentation + 1) {
            if (!event) {
                parser.GetNext();
            } else if (event->ParseProperty(parser)) {
                parser.NoteSuccess(&lbl_8025B9D4[0]);
                parser.GetNext();
            } else {
                parser.NoteFailure("Link property");
                parser.GetNext();
            }
        }
    }
    return count;
}

#pragma implementation
#pragma interface
// 0x80059CCC (136 bytes): __ct__10CLinkEventFv
inline CLinkEvent::CLinkEvent() {
    target = 0;
    delay = 0.0f;
    delayRange = 0.0f;
    repeat = 0;
    state = 0;
    targetNumber = 0;
    type = 0;
    hosts = 0;
    hotPoint = -1;
    chance = 0.0f;
    source = 0;
    m_TotalCount__10CLinkEvent.Add();
}

extern "C" {
// 0x80059030 (320 bytes): CreatePredefinedEvent__10CLinkEventFPCc
CLinkEvent* CreatePredefinedEvent__10CLinkEventFPCc(const char* name) {
    CLinkEvent* result = 0;
    const PredefinedEvent* found = 0;
    int low = 0;
    int high = 83;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order = x_stricmp(name, PredefinedEvents[middle].name);
        if (order < 0)
            high = middle - 1;
        else if (order > 0)
            low = middle + 1;
        else {
            found = &PredefinedEvents[middle];
            low = high + 1;
        }
    }
    if (found) {
        if (found->create == 0)
            result = new CLinkEvent;
        else
            result = found->create();
        result->SetType(found->value);
    }
    return result;
}
}

// Applies an event to one target. In the PS2 release these two are methods (CLinkEvent::Send). Here they are functions of this file:
// retail has no separate copies of them, and as methods the compiler would write them.
static inline void Send(const CLinkEvent* event, CLevel& level, CActor* first, CActor* second, CActor* target, int times) {
    CActor* sender = event->source && target ? CLinkEvent::FindSource(event->source, level, first, second, target) : second;
    if (sender) {
        // Retail counts here without doing anything.
        for (int i = times; i > 0; --i) {
        }
        event->Apply(first, sender, target);
        if (sender)
            sender->HandleSentEvent(event->type, target);
    }
}

// Applies an event to all its targets.
static inline void Send(const CLinkEvent* event, CLevel& level, CActor* first, CActor* second, int times) {
    CActor* found = CLinkEvent::FindTarget(event->target, event->targetNumber, level, first, second);
    if (found) {
        Send(event, level, first, second, found, times);
    } else if (event->target == 21) {
        const char* name = event->targetName.data;
        if (*name == 0) {
            LogWarning__5CGameFPCce(_g_Game, "Link event did not specify target actor name.");
        } else {
            CActorIterator it = FirstActorByName__10CActorTreeCFPCc(level.actorTree, name);
            if (!*it)
                LogWarning__5CGameFPCce(_g_Game, "Could not find '%s' named as target of link.", name);
            while (*it) {
                Send(event, level, first, second, *it, times);
                ++it;
            }
        }
    } else if (event->target == 20) {
        CActor* const start = level.ActorByNumber(event->targetNumber, second);
        if (start) {
            CActor* actor = start;
            do {
                Send(event, level, first, second, actor, times);
                actor = actor->Parent();
            } while (actor && actor != start);
        }
    }
}

// 0x80059170 (1100 bytes): Update__15CLinkEventStateFfR6CLevelP6CActor
int CLinkEventState::Update(float elapsed, CLevel& level, CActor* second) {
    int alive = 1;
    time -= elapsed;
    while (time <= 0.0f && alive) {
        if (event->Happens())
            Send(event, level, first, second, 1);
        if (repeat > 0)
            --repeat;
        if (repeat != 0) {
            time += event->delay;
            if (event->delayRange > 0.0f)
                time += x_frand__Fff(-event->delayRange, event->delayRange);
        } else {
            alive = 0;
        }
    }
    return alive;
}

// 0x800595BC (1556 bytes): Start__11CLinkEventsFR6CLevelP6CActorP6CActorPP18CPendingLinkEvents
void CLinkEvents::Start(CLevel& level, CActor* first, CActor* second, CPendingLinkEvents** pending) const {
    float total = 0.0f;
    int chosen = 0;
    float roll = total;
    for (int i = 0; i < int(items.size()); ++i) {
        const CLinkEvent* event = items[i];
        int happens = 1;
        if (reinterpret_cast<const int*>(event->field14.data)[-2])
            happens = x_stricmp(event->field14.data, ModeName__6CActorCFv(second)) == 0;
        if (event->state && second)
            happens = event->IsForState(AnimationLoopNumber__6CActorCFv(second));
        if (happens && event->chance != 0.0f) {
            if (event->chance > 0.0f) {
                if (chosen) {
                    happens = 0;
                } else {
                    if (total == 0.0f)
                        roll = x_frand__Fff(0.0f, 100.0f);
                    total += event->chance;
                    happens = total >= roll;
                    chosen = happens;
                }
            } else {
                happens = 1;
            }
        }
        if (happens) {
            int times;
            if (event->delay == 0.0f)
                times = event->repeat + 1;
            else
                times = event->repeat != 0;
            int left;
            if (event->repeat >= 0) {
                int used = times - 1;
                left = event->repeat - used;
            } else {
                left = -1;
            }
            if (left != 0 && pending) {
                if (!*pending)
                    *pending = new CPendingLinkEvents;
                (*pending)->Add(new CLinkEventState(event, first, left));
            }
            const float chance = event->chance;
            if (chance < 0.0f)
                times = -chance >= x_frand__Fff(0.0f, 100.0f);
            if (times > 0)
                Send(event, level, first, second, times);
        }
    }
}

// 0x80059BD0 (204 bytes): RemoveUnsedEvents__11CLinkEventsFv
void CLinkEvents::RemoveUnusedEvents() {
    for (x_std::vector<CLinkEvent*>::iterator it = items.begin(); it != items.end();) {
        if (!(*it)->IsUsedOnThisHost()) {
            delete *it;
            it = items.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" {
// 0x80059C9C (48 bytes): __sinit_LinkEvent_cpp
void __sinit_LinkEvent_cpp(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        m_TotalCount__10CLinkEvent.active = 0;
        m_TotalCount__10CLinkEvent.highest = 0;
    }
}
}

// 0x80059D54 (164 bytes): __dt__10CLinkEventFv
inline CLinkEvent::~CLinkEvent() {
    m_TotalCount__10CLinkEvent.Remove();
}

// 0x80059DF8 (4 bytes): Apply__10CLinkEventCFP6CActorP6CActorP6CActor
inline void CLinkEvent::Apply(CActor*, CActor*, CActor*) const {}

// 0x80059DFC (4 bytes): Apply__10CLinkEventCFP9CParticle
inline void CLinkEvent::Apply(CParticle*) const {}

// 0x80059E00 (52 bytes): __ct__11CLinkEventsFv
inline CLinkEvents::CLinkEvents() {}

// 0x80059E34 (144 bytes): __dt__11CLinkEventsFv
inline CLinkEvents::~CLinkEvents() {
    while (!items.empty()) {
        delete items.back();
        items.pop_back();
    }
}

// 0x80059EC4 (140 bytes): Trigger__5CLinkFR6CLevelP9CParticle
inline void CLinkEvents::Trigger(CLevel&, CParticle* particle) const {
    for (int i = 0; i < int(items.size()); ++i)
        items[i]->Apply(particle);
}

// 0x80059F50 (184 bytes): Update__18CPendingLinkEventsFfR6CLevelP6CActor
inline void CPendingLinkEvents::Update(float time, CLevel& level, CActor* actor) {
    int index = 0;
    for (int left = size(); left > 0; --left) {
        CLinkEventState* state = (*this)[index];
        if (state->Update(time, level, actor)) {
            ++index;
        } else {
            delete state;
            erase(begin() + index);
        }
    }
}

// 0x8005A008 (76 bytes): __dt__18CPendingLinkEventsFv
inline CPendingLinkEvents::~CPendingLinkEvents() {
    clear();
}

// 0x8005A054 (104 bytes): clear__18CPendingLinkEventsFv
inline void CPendingLinkEvents::clear() {
    while (!empty()) {
        delete back();
        pop_back();
    }
}

// 0x8005A0BC (40 bytes): Add__11CLinkEventsFP10CLinkEvent
inline void CLinkEvents::Add(CLinkEvent* event) {
    items.push_back(event);
}

extern "C" {
// 0x8005A0E4 (68 bytes): MakeEventToFall__Fv
inline CLinkEvent* MakeEventToFall__Fv() {
    CActorCall descriptor = lbl_8025B9D8;
    return __ct__24CLinkEventToCallFunctionFM6CActorFPCvPv_v(__nw__19CGameClassAllocatorUi(0x40), &descriptor);
}

// 0x8005A128 (44 bytes): MakeEventToHide__Fv
inline CLinkEvent* MakeEventToHide__Fv() {
    return __ct__20CLinkEventToActivateFi(__nw__19CGameClassAllocatorUi(0x38), 0);
}

// 0x8005A154 (68 bytes): MakeEventToHold__Fv
inline CLinkEvent* MakeEventToHold__Fv() {
    CActorCall descriptor = lbl_8025B9E0;
    return __ct__24CLinkEventToCallFunctionFM6CActorFPCvPvf_v(__nw__19CGameClassAllocatorUi(0x40), &descriptor);
}

// 0x8005A198 (68 bytes): MakeEventToRelease__Fv
inline CLinkEvent* MakeEventToRelease__Fv() {
    CActorCall descriptor = lbl_8025B9E8;
    return __ct__24CLinkEventToCallFunctionFM6CActorFPCvPv_v(__nw__19CGameClassAllocatorUi(0x40), &descriptor);
}

// 0x8005A1DC (44 bytes): MakeEventToStartTimer__Fv
inline CLinkEvent* MakeEventToStartTimer__Fv() {
    return __ct__28CLinkEventToStartOrStopTimerFi(__nw__19CGameClassAllocatorUi(0x34), 1);
}

// 0x8005A208 (44 bytes): MakeEventToStopTimer__Fv
inline CLinkEvent* MakeEventToStopTimer__Fv() {
    return __ct__28CLinkEventToStartOrStopTimerFi(__nw__19CGameClassAllocatorUi(0x34), 0);
}

// 0x8005A234 (44 bytes): MakeEventToTurnInvisible__Fv
inline CLinkEvent* MakeEventToTurnInvisible__Fv() {
    return __ct__28CLinkEventToChangeVisibilityFi(__nw__19CGameClassAllocatorUi(0x30), 0);
}

// 0x8005A260 (44 bytes): MakeEventToTurnOffCollision__Fv
inline CLinkEvent* MakeEventToTurnOffCollision__Fv() {
    return __ct__27CLinkEventToChangeCollisionFi(__nw__19CGameClassAllocatorUi(0x30), 0);
}

// 0x8005A28C (44 bytes): MakeEventToTurnOff__Fv
inline CLinkEvent* MakeEventToTurnOff__Fv() {
    return __ct__23CLinkEventToTurnOnOrOffFi(__nw__19CGameClassAllocatorUi(0x30), 0);
}

// 0x8005A2B8 (44 bytes): MakeEventToTurnOnCollision__Fv
inline CLinkEvent* MakeEventToTurnOnCollision__Fv() {
    return __ct__27CLinkEventToChangeCollisionFi(__nw__19CGameClassAllocatorUi(0x30), 1);
}

// 0x8005A2E4 (44 bytes): MakeEventToTurnOn__Fv
inline CLinkEvent* MakeEventToTurnOn__Fv() {
    return __ct__23CLinkEventToTurnOnOrOffFi(__nw__19CGameClassAllocatorUi(0x30), 1);
}

// 0x8005A310 (44 bytes): MakeEventToTurnVisible__Fv
inline CLinkEvent* MakeEventToTurnVisible__Fv() {
    return __ct__28CLinkEventToChangeVisibilityFi(__nw__19CGameClassAllocatorUi(0x30), 1);
}

// 0x8005A33C (44 bytes): MakeEventToUnhide__Fv
inline CLinkEvent* MakeEventToUnhide__Fv() {
    return __ct__20CLinkEventToActivateFi(__nw__19CGameClassAllocatorUi(0x38), 1);
}

// 0x8005A368 (40 bytes): MakeEventToChangeHistory__Fv
inline CLinkEvent* MakeEventToChangeHistory__Fv() {
    return __ct__29CLinkEventToChangeHistoryItemFv(__nw__19CGameClassAllocatorUi(0x40));
}

// 0x8005A390 (44 bytes): _GLOBAL__I_LinkEvent_cpp
inline void _GLOBAL__I_LinkEvent_cpp() {
    __sinit_LinkEvent_cpp(1, 0xFFFF);
}
}

extern "C" {
// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8025BC90[] = "Blocking on an async load for CRC=%x.\n";
}
