// Vexx (GJXP51) - link
// Range: 0x80056184 - 0x80057438. Owns .rodata 0x8025B124-0x8025B290.
#include "game/link_types.hpp"

CTotalCount _m_TotalCount__5CLink;  // CLink::m_TotalCount

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8025B0DC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025B108[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
extern const char lbl_8025B124[] = "";   // the first string of the file in retail
int ExpandChoices__FRQ25x_std7stringsPCc(x_std::strings& list, const char* text);
}

enum { kMaxCauses = 10, kMaxEvents = 2000 };

// 0x80056184 (2764 bytes): ParseAndCreateLinks__5CLinkFR21CQuickVector<P5CLink>R15CTextFileParserQ25CLink18ParsingContextType
int CLink::ParseAndCreateLinks(CQuickVector<CLink*>& links, CTextFileParser& parser, int) {
    int created = 0;
    if (parser == "Link") {
        CLink* link = new CLink;
        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading link '%s'...\n", parser.Value());
        int indentation = parser.Indentation();
        parser.GetNext();
        CLinkEvent* eventBuffer[kMaxEvents];
        CLinkCause* causeBuffer[kMaxCauses];
        x_std::strings names;
        CQuickVector<CLinkEvent*> events;
        CQuickVector<CLinkCause*> causes;
        events.first = eventBuffer;
        events.last = eventBuffer;
        events.limit = eventBuffer + kMaxEvents;
        causes.first = causeBuffer;
        causes.last = causeBuffer;
        causes.limit = causeBuffer + kMaxCauses;
        while (!parser.IsDone() && parser.Indentation() >= indentation + 1) {
            if (parser == "Cause") {
                if (causes.empty()) {
                    if (ExpandChoices__FRQ25x_std7stringsPCc(names, parser.Value())) {
                        Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Permuting cause: '%s'\n", parser.Value());
                        for (int i = 0; i < int(names.size()); ++i) {
                            const char* name = names[i]->data;
                            CLinkCause* cause = _g_Game->CreateLinkCause(name);
                            if (cause) {
                                Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Link cause found: '%s'\n", name);
                                if (!causes.full())
                                    causes.push_back(cause);
                                else
                                    LogWarning__5CGameFPCce(_g_Game, "Too many causes in link: limit is %i", kMaxCauses);
                            } else {
                                LogWarning__5CGameFPCce(_g_Game, "** ERROR ** Unrecognized link cause: '%s'", name);
                            }
                        }
                    } else {
                        const char* name = parser.Value();
                        CLinkCause* cause = _g_Game->CreateLinkCause(name);
                        if (cause) {
                            Print__7CDebugIFiPCce(lbl_80309C16, 0, "  Link cause found: '%s'\n", name);
                            if (!causes.full())
                                causes.push_back(cause);
                            else
                                LogWarning__5CGameFPCce(_g_Game, "Too many causes in link: limit is %i", kMaxCauses);
                        } else {
                            LogWarning__5CGameFPCce(_g_Game, "** ERROR ** Unrecognized link cause: '%s'", name);
                        }
                    }
                }
                int causeIndentation = parser.Indentation();
                parser.GetNext();
                while (!parser.IsDone() && parser.Indentation() > causeIndentation) {
                    if (causes.empty()) {
                        parser.GetNext();
                    } else if (causes[0]->ParseProperty(parser)) {
                        parser.NoteSuccess(&lbl_8025B124[0]);
                        for (int i = 1; i < causes.size(); ++i) {
                            if (!causes[i]->ParseProperty(parser))
                                parser.NoteFailure("Replicated cause property");
                        }
                        parser.GetNext();
                    } else {
                        parser.NoteFailure("Cause property");
                        parser.GetNext();
                    }
                }
            } else if (parser == "Events") {
                if (parser.Count() > kMaxEvents)
                    LogWarning__5CGameFPCce(_g_Game, "Too many events in link: limit is %i", kMaxEvents);
                parser.GetNext();
            } else if (parser == "Event") {
                CLinkConditional* conditional = CLinkConditional::CreateByParsing(parser);
                if (conditional) {
                    link->AddConditionals();
                    link->conditionals->Add(conditional);
                } else {
                    CLinkEvent::ParseEvents(events, parser);
                }
            } else {
                parser.NoteFailure("Link property");
                parser.GetNext();
            }
        }

        int count = causes.size();
        if (count == 0) {
            created = 0;
            delete link;
        } else if (count == 1) {
            created = 1;
            link->cause.set(causes[0]);
            link->events.items.reserve(events.size());
            int eventCount = events.size();
            for (int i = 0; i < eventCount; ++i)
                link->events.Add(events[i]);
            links.push_back(link);
        } else {
            // One link for each pair of a cause and an event.
            int pairs = count;
            if (pairs > events.size())
                pairs = events.size();
            created = pairs;
            for (int i = 0; i < created; ++i) {
                CLink* pair = i ? new CLink : link;
                pair->cause.set(causes[i]);
                pair->events.Add(events[i]);
                links.push_back(pair);
            }
            if (causes.size() != events.size()) {
                LogWarning__5CGameFPCce(_g_Game, "Multiple cause/event mismatch in link. %i causes, %i links", causes.size(), events.size());
                for (int i = pairs; i < causes.size(); ++i) {
                    delete causes[i];
                    causes[i] = 0;
                }
                for (int i = pairs; i < events.size(); ++i) {
                    delete events[i];
                    events[i] = 0;
                }
            }
        }
    }
    return created;
}

// 0x80056C50 (356 bytes): ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType
void CLinks::ParseAndAddLinks(CTextFileParser& parser, int context) {
    while (parser == "Link") {
        CLink* buffer[256];
        CQuickVector<CLink*> links(buffer, 256);
        int count = CLink::ParseAndCreateLinks(links, parser, context);
        for (int i = 0; i < count; ++i) {
            CLink* link = links[i];
            link->events.RemoveUnusedEvents();
            if (int(link->events.items.size()) > 0 && link->cause->IsTriggeredOnThisHost())
                Add(link);
            else
                delete link;
        }
    }
}

// 0x80056DB4 (252 bytes): __dt__6CLinksFv
CLinks::~CLinks() {
    while (!items.empty()) {
        delete items.back();
        items.pop_back();
    }
}

// 0x80056EB0 (504 bytes): Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses
void CLinks::Trigger(short type, CLevel& level, CActor* first, CActor* second, const void* data,
                     CPendingLinkEvents** pending, CRechargingLinkCauses** recharging) const {
    // The links are in the order of their causes.
    x_std::vector<CLink*>::const_iterator end = items.end();
    for (x_std::vector<CLink*>::const_iterator it = items.begin(); it != end; ++it) {
        const CLink* link = *it;
        const CLinkCause* cause = link->cause.object;
        if (cause->type == type) {
            int isRecharging = 0;
            if (cause->Recharges() && recharging && *recharging && (*recharging)->HasCause(cause))
                isRecharging = 1;
            int happens = 0;
            if (!isRecharging && cause->IsForActor(second) && cause->ConditionIsTrue(first, second, data)) {
                if (!link->conditionals || link->conditionals->items.empty() ||
                    link->conditionals->IsTrue(level, cause->formula, first, second))
                    happens = 1;
            }
            if (happens) {
                if (cause->Recharges() && recharging) {
                    if (!*recharging)
                        *recharging = new CRechargingLinkCauses;
                    (*recharging)->push_back(CRechargingCause(cause, cause->rechargeTime));
                }
                link->events.Start(level, first, second, pending);
            }
        } else if (cause->type > type) {
            break;
        }
    }
}

// 0x800570A8 (160 bytes): __pp__18CLinkCauseIteratorFv
CLinkCauseIterator& CLinkCauseIterator::operator++() {
    if (links) {
        int count = links->items.size();
        ++index;
        int found = 0;
        while (!found && index < count) {
            CLink* link = links->items[index];
            if (type == 0 || link->cause->type == type) {
                current = link;
                found = 1;
            } else {
                ++index;
            }
        }
        if (!found)
            current = 0;
    }
    return *this;
}

extern "C" {
// 0x80057148 (48 bytes): __sinit_Link_cpp
void __sinit_Link_cpp(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        _m_TotalCount__5CLink.active = 0;
        _m_TotalCount__5CLink.highest = 0;
    }
}
}

#pragma implementation
#pragma interface
// 0x80057178 (68 bytes): AddConditionals__5CLinkFv
inline void CLink::AddConditionals() {
    if (conditionals == 0)
        conditionals = new CLinkConditionals;
}

// 0x800571BC (64 bytes): __ct__6CLinksFv
inline CLinks::CLinks() {
    causeBits = 0;
}

// 0x800571FC (172 bytes): Trigger__6CLinksFsR6CLevelP9CParticlePCv
inline void CLinks::Trigger(short type, CLevel& level, CParticle* particle, const void* data) const {
    x_std::vector<CLink*>::const_iterator end = items.end();
    for (x_std::vector<CLink*>::const_iterator it = items.begin(); it != end; ++it) {
        const CLink* link = *it;
        int current = link->cause->type;
        if (current == type && link->cause->ConditionIsTrue(particle, data))
            link->events.Trigger(level, particle);
        else if (current > type)
            break;
    }
}

// 0x800572A8 (184 bytes): Add__6CLinksFP5CLink
inline void CLinks::Add(CLink* link) {
    int type = link->cause->type;
    if (type < 32)
        causeBits |= 1 << type;
    int inserted = 0;
    x_std::vector<CLink*>::iterator it = items.begin();
    x_std::vector<CLink*>::iterator end = items.end();
    while (!inserted && it != end) {
        if ((*it)->cause->type > type) {
            inserted = 1;
            items.insert(it, link);
        }
        ++it;
    }
    if (!inserted)
        items.push_back(link);
}

// 0x80057360 (92 bytes): HasCause__6CLinksCFs
inline int CLinks::HasCause(short type) const {
    int found = 0;
    int count = items.size();
    for (int i = 0; !found && i < count; ++i)
        found = items[i]->cause->type == type;
    return found;
}

// 0x800573BC (80 bytes): Begin__18CLinkCauseIteratorFPC6CLinkss
inline int CLinkCauseIterator::Begin(const CLinks* links_, short type_) {
    index = -1;
    links = links_;
    type = type_;
    ++*this;
    return current != 0;
}

extern "C" {
// 0x8005740C (44 bytes): _GLOBAL__I_Link_cpp
inline void _GLOBAL__I_Link_cpp() {
    __sinit_Link_cpp(1, 0xFFFF);
}
}
