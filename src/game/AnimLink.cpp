// Vexx (GJXP51) - CAnimLinkToken and CAnimLink: which animation follows another one
// INFERRED: the file name, from the class.
// Range: 0x8013031C - 0x80130958 (1596 bytes, 14 functions). Built with -mps-float. Owns .rodata 0x80270340-0x802703A0.
#pragma implementation "anim_link.hpp"
#include "game/anim_link.hpp"

extern "C" int x_rand__Fv();

// A random number from 0 to 1
static inline float RandomPart() {
    const float scale = 1.0f / 32767.0f;
    return (float)x_rand__Fv() * scale;
}

// 0x8013031C (336 bytes)
// Gives the next animation, or 0 if there is none.
CAnimLinkToken* CAnimLink::GetNext() {
    CAnimLinkToken* next = 0;
    if (m_order == kSame) {
        next = m_links[m_index];
    } else if (m_order == kRandom) {
        CTokens& links = m_links;
        if (links.end() > links.begin()) {
            m_index = (int)(RandomPart() * (float)(unsigned int)links.size()) % (unsigned int)links.size();
            next = links[m_index];
        }
    } else if (m_order == kInTurn) {
        CTokens& links = m_links;
        next = links[m_index];
        if (links.end() > links.begin()) {
            m_index = (m_index + 1) % (unsigned int)links.size();
        } else {
            m_index = 0;
        }
    }
    return next;
}

// 0x8013046C (28 bytes)
CAnimLinkToken::CAnimLinkToken() : m_link(0) {}

// 0x80130488 (92 bytes)
CAnimLinkToken::~CAnimLinkToken() { delete m_link; }

// 0x801304E4 (12 bytes)
void CAnimLinkToken::Init() { m_link = 0; }

// 0x801304F0 (88 bytes)
void CAnimLinkToken::AddLink(CAnimLinkToken* next) {
    if (m_link == 0) m_link = new CAnimLink;
    m_link->AddLink(next, 100);
}

// 0x80130548 (68 bytes)
void CAnimLinkToken::CancelLink() {
    delete m_link;
    m_link = 0;
}

// 0x8013058C (72 bytes)
CAnimLink::CAnimLink() : m_order(kSame), m_index(0), m_flags(0) {}

// 0x801305D4 (76 bytes)
CAnimLink::~CAnimLink() { RemoveLinks(); }

// 0x80130620 (148 bytes)
void CAnimLink::RemoveLinks() {
    if (m_flags & kIsCircular) ClearCircularLinks();
    while (m_links.end() > m_links.begin()) {
        delete m_links.back();
        pop_back__Q25x_std64vector_P14CAnimLinkToken_Q25x_std28allocator_P14CAnimLinkToken__Fv(&m_links);
    }
}

// 0x801306B4 (92 bytes)
// Returns the number of links. `weight` is not used.
int CAnimLink::AddLink(CAnimLinkToken* next, unsigned int weight) {
    if (next != 0) m_links.push_back(next);
    CheckForCircularLinks();
    return m_links.size();
}

// 0x80130710 (128 bytes)
void CAnimLink::CheckForCircularLinks() {
    m_flags &= ~kIsCircular;
    for (CAnimLinkToken** it = m_links.begin(); it != m_links.end(); it++) {
        CAnimLink* link = (*it)->m_link;
        if (link == this || link->FindLink(this) != 0) {
            m_flags |= kIsCircular;
            break;
        }
    }
}

// 0x80130790 (128 bytes)
void CAnimLink::ClearCircularLinks() {
    for (CAnimLinkToken** it = m_links.begin(); it != m_links.end(); it++) {
        CAnimLinkToken* token = *it;
        CAnimLink* link = token->m_link;
        if (link == this) {
            token->m_link = 0;
        } else {
            link->BreakLink(this);
        }
    }
    m_flags &= ~kIsCircular;
}

// 0x80130810 (176 bytes)
// Returns 1 if `wanted` can be reached from here.
int CAnimLink::FindLink(const CAnimLink* wanted) {
    unsigned int flags = m_flags;
    int isFound = 0;
    if (flags & kIsVisited) return wanted == this;
    m_flags = flags | kIsVisited;
    if (wanted == this) {
        isFound = 1;
    } else {
        for (CAnimLinkToken** it = m_links.begin(); !isFound && it != m_links.end(); it++) isFound = (*it)->m_link->FindLink(wanted);
    }
    m_flags &= ~kIsVisited;
    return isFound;
}

// 0x801308C0 (152 bytes)
// Goes over the links of `wanted`, not over its own: most likely a mistake in the original.
void CAnimLink::BreakLink(const CAnimLink* wanted) {
    unsigned int flags = m_flags;
    if ((flags & kIsVisited) == 0) {
        m_flags = flags | kIsVisited;
        for (CAnimLinkToken** it = wanted->m_links.begin(); it != wanted->m_links.end(); it++) {
            CAnimLinkToken* token = *it;
            if (token->m_link == wanted) {
                token->m_link = 0;
            } else {
                token->m_link->BreakLink(wanted);
            }
        }
        m_flags &= ~kIsVisited;
    }
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_80270358[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80270384[] = "OS HALTED in DebugHalt()\n";
}
