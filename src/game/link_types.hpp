#ifndef GAME_LINK_TYPES_HPP
#define GAME_LINK_TYPES_HPP
// Links between actors: a cause, its conditions and the events that follow. Class and method names are from the PS2
// release. Field names are inferred.
#include "game/text_file_parser.hpp"

class CActor;
class CLevel;
class CParticle;
class CLinkCause;
class CLinkConditional;
class CLinkEvent;

extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void* memory);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
void LogWarning__5CGameFPCce(class CGame* game, const char* format, ...);
void Print__7CDebugIFiPCce(void* debug, int channel, const char* format, ...);
CActor* DrivingMachinePart__6CActorCFv(const CActor* actor);         // DrivingMachinePart__6CActorCFv
int DrivenMachinePartCount__6CActorCFv(const CActor* actor);             // DrivenMachinePartCount__6CActorCFv
const char* ModeName__6CActorCFv(const CActor* actor);     // ModeName__6CActorCFv
int AnimationLoopNumber__6CActorCFv(const CActor* actor);
CActor* DrivenMachinePart__6CActorCFi(const CActor* actor, int index);
CActor* Player__6CLevelCFi(const CLevel* level, int index);
CActor* Camera__6CLevelCFi(const CLevel* level, int index);
float x_frand__Fff(float low, float high);
extern class CGame* _g_Game;
extern char lbl_80309C16[];
}

#pragma interface

namespace x_std {
template <class T> class allocator {
public:
    allocator() {}
};

// The members are separate functions in another part of the original file.
template <class T, class Allocator = allocator<T> > class vector {
public:
    typedef T* iterator;
    typedef const T* const_iterator;

    Allocator alloc;
    T* first;
    T* last;
    T* limit;

    vector(const Allocator& allocator = Allocator());
    ~vector();
    void reserve(unsigned int count);
    void resize(unsigned int count, T value);
    void push_back(const T& value);
    void pop_back();
    iterator erase(iterator position);
    iterator insert(iterator position, const T& value);

    iterator begin() { return first; }
    iterator end() { return last; }
    const_iterator begin() const { return first; }
    const_iterator end() const { return last; }
    unsigned int size() const { return last - first; }
    bool empty() const { return last <= first; }
    T& back() { return last[-1]; }
    T& operator[](unsigned int index) { return first[index]; }
    const T& operator[](unsigned int index) const { return first[index]; }
};
}

namespace x_std {
class strings : public vector<string*> {
public:
    ~strings();
    void clear();
    void push_back(string* text);
    void push_back(const char* text) { push_back(new string(text)); }
};
}

template <class T> class safe_ptr {
public:
    int words[3];

    safe_ptr();
    ~safe_ptr();
    void link(T* target);
    operator T*() const;
};

// A list in a buffer of the caller. It cannot grow.
template <class T> class CQuickVector {
public:
    T* first;
    T* last;
    T* limit;

    CQuickVector() {}
    CQuickVector(T* buffer, int count) : first(buffer), last(buffer), limit(buffer + count) {}
    int size() const { return last - first; }
    int capacity() const { return limit - first; }
    bool empty() const { return last <= first; }
    bool full() const { return last >= limit; }
    void push_back(const T& value) {
        *last = value;
        ++last;
    }
    T& operator[](int index) { return first[index]; }
    const T& operator[](int index) const { return first[index]; }
};

class CGameClassAllocator {
public:
    static void* operator new(unsigned int size) { return __nw__19CGameClassAllocatorUi(size); }
    static void operator delete(void* memory) { __dl__19CGameClassAllocatorPv(memory); }
};

// The number of live objects of a class, and the highest number so far.
struct CTotalCount {
    int active;
    int highest;

    void Add() {
        ++active;
        if (active > highest)
            highest = active;
    }
    void Remove() { --active; }
};
extern "C" {
extern CTotalCount m_TotalCount__10CLinkCause;                // CLinkCause
extern CTotalCount m_TotalCount__16CLinkConditional;                // CLinkConditional
extern CTotalCount m_TotalCount__10CLinkEvent;                // CLinkEvent
extern CTotalCount _m_TotalCount__5CLink;
}

struct CHostState {
    char field0[4];
    unsigned char mask;                         // 4: bit of this host
};

class CGame {
public:
    char field0[0x98];
    CHostState* host;                           // 0x98
    char field9C[0x68];

    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual CLinkCause* CreateLinkCause(const char* name);              // 184
    virtual CLinkEvent* CreateLinkEvent(const char* name);              // 192
    virtual CLinkConditional* CreateLinkConditional(const char* name);  // 200
};

// The other actors that an actor knows by its links.
struct CActorRelations {
    char field0[0x24];
    safe_ptr<CActor> parent;                    // 0x24
    safe_ptr<CActor> second;                    // 0x30
};

class CActor {
public:
    struct dynamic_cast_info_type {
        const dynamic_cast_info_type* m_parent;
    };

    char field0[0x58];
    CLevel* level;                              // 0x58
    char field5C[0x16C];
    CActor* nextSameName;                       // 0x1C8
    char field1CC[8];
    unsigned int number;                        // 0x1D4
    char field1D8[0x30];
    CActorRelations* relations;                 // 0x208
    char field20C[0x54];

    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void HandleSentEvent(int type, CActor* target);  // 112

    CActor* Parent() const { return relations ? static_cast<CActor*>(relations->parent) : 0; }
    CActor* Second() const { return relations ? static_cast<CActor*>(relations->second) : 0; }
    CActor* DrivingPart() const { return DrivingMachinePart__6CActorCFv(this); }
    CActor* DrivenPart() const { return DrivenMachinePartCount__6CActorCFv(this) ? DrivenMachinePart__6CActorCFi(this, 0) : 0; }
};

class CLevel {
public:
    char field0[0xAC];
    void* actorTree;                            // 0xAC
    char fieldB0[0x10];
    x_std::vector<CActor*> actorsByNumber;      // 0xC0
    char fieldD0[0xD0];
    CActor* actor1A0;                           // 0x1A0
    char field1A4[0x58];
    safe_ptr<CActor> actor1FC;                  // 0x1FC
    char field208[0x60];
    safe_ptr<CActor> actor268;                  // 0x268
    char field274[0x60];
    safe_ptr<CActor> actors2D4[5];              // 0x2D4

    CActor* ActorByNumber(unsigned int number) const {
        const x_std::vector<CActor*>& actors = actorsByNumber;
        return number < actors.size() ? actors[number] : 0;
    }
    // The actor itself if it has the number, or if the number is 0.
    CActor* ActorByNumber(unsigned int number, CActor* actor) const {
        if (number) {
            if (actor && actor->number == number)
                return actor;
            return ActorByNumber(number);
        }
        return actor;
    }
};

// An entry of a table of names that is in alphabetical order.
template <class T, class Value> struct CPredefined {
    const char* name;
    Value value;
    T* (*create)();
};

class CLinkCause : public CGameClassAllocator {
public:
    enum ConditionalFormulaType { kAll, kAny, kNone };

    x_std::string mode;                         // 4
    float rechargeTime;                         // 8
    short type;                                 // 12
    unsigned char hosts;                        // 14
    unsigned char formula;                      // 15

    CLinkCause();
    void SetType(int value) { type = value; }
    virtual ~CLinkCause();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
    virtual int ConditionIsTrue(const CParticle* particle, const void* data) const;
    int IsTriggeredOnThisHost() const;  // IsTriggeredOnThisHost__10CLinkCauseCFv
    int ModeMatches(const CActor& actor) const;  // ModeMatches__10CLinkCauseCFRC6CActor
    int ModeLength() const { return reinterpret_cast<const int*>(mode.data)[-2]; }
    int IsForActor(const CActor* actor) const {
        int result = 0;
        if (!actor || !ModeLength() || ModeMatches(*actor))
            result = 1;
        return result;
    }
    bool Recharges() const { return rechargeTime != 0.0f; }
};

// A cause that has only a type.
class CSimpleLinkCause : public CLinkCause {
public:
    virtual ~CSimpleLinkCause();
    virtual int ConditionIsTrue(const CActor* first, const CActor* second, const void* data) const;
};

struct CRechargingCause {
    float time;
    const CLinkCause* cause;

    CRechargingCause(const CLinkCause* cause_, float time_) {
        cause = cause_;
        time = time_;
    }
};
class CRechargingLinkCauses : public x_std::vector<CRechargingCause> {
public:
    void Update(float time);  // Update__21CRechargingLinkCausesFf
    int HasCause(const CLinkCause* cause) const;  // HasCause__21CRechargingLinkCausesCFPC10CLinkCause
};

class CLinkConditional : public CGameClassAllocator {
public:
    x_std::string name;                         // 4
    int type;                                   // 8
    int target;                                 // 12
    int source;                                 // 16
    int targetNumber;                           // 20

    CLinkConditional();
    virtual ~CLinkConditional();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int IsTrue(CActor* target, CActor* first, CActor* second) const;
    static CLinkConditional* CreateByParsing(CTextFileParser& parser);  // CreateByParsing__16CLinkConditionalFR15CTextFileParser
};

class CLinkConditionals : public CGameClassAllocator {
public:
    x_std::vector<CLinkConditional*> items;     // 4

    CLinkConditionals();
    ~CLinkConditionals();
    void Add(CLinkConditional* conditional);  // Add__17CLinkConditionalsFP16CLinkConditional
    int IsTrue(CLevel& level, int formula, CActor* first, CActor* second) const;  // IsTrue__17CLinkConditionalsCFR6CLevelQ210CLinkCause22ConditionalFormulaTypeP6CActorP6CActor
    int IsTrue(CLevel& level, int formula, int source, CActor* first, CActor* second) const;  // IsTrue__17CLinkConditionalsCFR6CLevelQ210CLinkCause22ConditionalFormulaTypeiP6CActorP6CActor
};

class CLinkEvent : public CGameClassAllocator {
public:
    float delay;                                // 4
    float delayRange;                           // 8
    unsigned int targetNumber;                  // 12
    x_std::string mode;                         // 16
    x_std::string field14;                      // 20
    float chance;                               // 24: percent; below 0 for each repetition by itself
    x_std::string targetName;                   // 28
    short field20;                              // 32
    unsigned char type;                         // 34
    signed char repeat;                         // 35
    signed char state;                          // 36
    unsigned char target;                       // 37
    unsigned char hosts;                        // 38
    unsigned char source;                       // 39

    CLinkEvent();
    virtual ~CLinkEvent();
    virtual void Apply(CActor* first, CActor* source, CActor* target) const;
    virtual void Apply(CParticle* particle) const;
    virtual int ParseProperty(CTextFileParser& parser);
    void SetType(int value) { type = value; }
    int IsForState(int current) const { return state > 0 ? current == state : current <= -state; }
    bool Happens() const { return chance >= 0.0f || -chance >= x_frand__Fff(0.0f, 100.0f); }
    static CActor* FindSource(int type, CLevel& level, CActor* first, CActor* second, CActor* target);  // FindSource__10CLinkEventFQ210CLinkEvent17SpecialSourceTypeR6CLevelP6CActorP6CActorP6CActor
    static CActor* FindTarget(int type, unsigned int number, CLevel& level, CActor* first, CActor* second);  // FindTarget__10CLinkEventFQ210CLinkEvent17SpecialTargetTypeUiR6CLevelP6CActorP6CActor
    static int ParseEvents(CQuickVector<CLinkEvent*>& events, CTextFileParser& parser);  // ParseEvents__10CLinkEventFR27CQuickVector_P10CLinkEvent_R15CTextFileParser
    int IsUsedOnThisHost() const {
        int result = 0;
        if (hosts == 0 || ((_g_Game->host->mask & (hosts >> 1)) && (hosts & 1) == 0))
            result = 1;
        return result;
    }
};

// An event that waits.
class CLinkEventState : public CGameClassAllocator {
public:
    const CLinkEvent* event;                    // 4
    float time;                                 // 8
    safe_ptr<CActor> first;                     // 12
    int repeat;                                 // 24

    CLinkEventState(const CLinkEvent* event_, CActor* first_, int repeat_) {
        event = event_;
        time = event_->delay;
        first.link(first_);
        repeat = repeat_;
        if (event_->delayRange > 0.0f)
            time += x_frand__Fff(-event_->delayRange, event_->delayRange);
    }
    int Update(float time, CLevel& level, CActor* second);  // Update__15CLinkEventStateFfR6CLevelP6CActor
};

class CPendingLinkEvents : public x_std::vector<CLinkEventState*>, public CGameClassAllocator {
public:
    CPendingLinkEvents() {}
    ~CPendingLinkEvents();
    void Add(CLinkEventState* state) { push_back(state); }
    void Update(float time, CLevel& level, CActor* actor);  // Update__18CPendingLinkEventsFfR6CLevelP6CActor
    void clear();  // clear__18CPendingLinkEventsFv
};

class CLinkEvents {
public:
    x_std::vector<CLinkEvent*> items;

    CLinkEvents();
    ~CLinkEvents();
    void RemoveUnusedEvents();  // RemoveUnsedEvents__11CLinkEventsFv
    void Add(CLinkEvent* event);  // Add__11CLinkEventsFP10CLinkEvent
    void Start(CLevel& level, CActor* first, CActor* second, CPendingLinkEvents** pending) const;  // Start__11CLinkEventsFR6CLevelP6CActorP6CActorPP18CPendingLinkEvents
    void Trigger(CLevel& level, CParticle* particle) const;  // Trigger__5CLinkFR6CLevelP9CParticle
};

template <class T> class auto_ptr {
public:
    T* object;
    int owns;

    auto_ptr() : object(0), owns(0) {}
    ~auto_ptr() { clear(); }
    void clear() {
        if (owns && object)
            delete object;
    }
    void set(T* value) {
        clear();
        object = value;
        owns = 1;
    }
    T* operator->() const { return object; }
};

class CLink : public CGameClassAllocator {
public:
    int field4;                                 // 4
    auto_ptr<CLinkCause> cause;                 // 8
    CLinkEvents events;                         // 16
    CLinkConditionals* conditionals;            // 32

    CLink() {
        field4 = 0;
        cause.set(0);
        conditionals = 0;
        _m_TotalCount__5CLink.Add();
    }
    ~CLink() {
        delete conditionals;
        conditionals = 0;
        _m_TotalCount__5CLink.Remove();
    }
    static int ParseAndCreateLinks(CQuickVector<CLink*>& links, CTextFileParser& parser, int context);  // ParseAndCreateLinks__5CLinkFR21CQuickVector_P5CLink_R15CTextFileParserQ25CLink18ParsingContextType
    void AddConditionals();  // AddConditionals__5CLinkFv
};

class CLinks : public CGameClassAllocator {
public:
    unsigned int causeBits;                     // 4: types up to 31
    x_std::vector<CLink*> items;                // 8

    CLinks();
    ~CLinks();
    void Add(CLink* link);  // Add__6CLinksFP5CLink
    void ParseAndAddLinks(CTextFileParser& parser, int context);
    void Trigger(short type, CLevel& level, CActor* first, CActor* second, const void* data, CPendingLinkEvents** pending,
                 CRechargingLinkCauses** recharging) const;  // Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses
    void Trigger(short type, CLevel& level, CParticle* particle, const void* data) const;
    int HasCause(short type) const;  // HasCause__6CLinksCFs
};

// Visits the links with one type of cause, or all of them for type 0.
class CLinkCauseIterator {
public:
    const CLinks* links;
    short type;
    int index;
    CLink* current;

    CLinkCauseIterator& operator++();
    int Begin(const CLinks* links, short type);
};
#endif
