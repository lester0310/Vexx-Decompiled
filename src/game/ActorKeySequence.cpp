// Vexx (GJXP51) - CActorKeySequence: tells when the pressed keys match a sequence
// INFERRED: the file name, from the class.
// Range: 0x800FE3F4 - 0x800FEAEC (1784 bytes, 9 functions)
//
// Both sequences are texts of key names with spaces between them.
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__17CActorKeySequence[]; // a_ksk, a_ks, a_ksf
int x_strnicmp__FPCcT0i(const char* a, const char* b, int count);
}

// One name in a text.
struct Word {
    const char* m_text;
    int m_length;

    // Returns whether there was a word.
    bool Read(const char*& position) {
        m_text = 0;
        m_length = 0;
        while (*position == ' ')
            ++position;
        if (*position) {
            m_text = position;
            while (*position && *position != ' ') {
                ++m_length;
                ++position;
            }
        }
        while (*position == ' ')
            ++position;
        return m_text != 0;
    }
    bool operator==(const Word& other) const {
        return m_length == other.m_length &&
               (m_text == 0 ? other.m_text == 0 : other.m_text != 0 && x_strnicmp__FPCcT0i(m_text, other.m_text, m_length) == 0);
    }
};

// Compares two texts up to the end of the shorter one.
inline int StartsAlike(const char* text, const char* wantedText) {
    Word word;
    const char* position = text;
    Word wanted;
    const char* wantedPosition = wantedText;
    int same = 1;
    do {
        if (!word.Read(position))
            break;
        if (!wanted.Read(wantedPosition))
            break;
        same = word == wanted;
    } while (same);
    return same;
}

inline int CountWords(const char* text) {
    int count = 0;
    if (text) {
        while (*text) {
            while (*text == ' ')
                ++text;
            if (!*text)
                break;
            ++count;
            while (*text && *text != ' ')
                ++text;
        }
    }
    return count;
}

inline void RemoveFirstWord(x_std::string& text) {
    const char* p = text.c_str();
    while (*p == ' ')
        ++p;
    if (*p) {
        while (*p && *p != ' ')
            ++p;
        while (*p == ' ')
            ++p;
        text.erase(0, p - text.c_str());
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CActorKeySequence::IsMatched() {
    int matched = 0;
    if (m_kind == 1) {
        while (m_sequenceKeys > m_triggerKeys) {
            RemoveFirstWord(m_sequence);
            --m_sequenceKeys;
        }
        if (m_sequenceKeys == m_triggerKeys && m_sequenceKeys > 0)
            matched = StartsAlike(m_sequence.c_str(), m_trigger.c_str());
    }
    return matched;
}

CActorKeySequence::CActorKeySequence() {
    m_kind = 0;
    m_flags = 0;
    m_wasMatched = 0;
    m_triggerKeys = 0;
    m_sequenceKeys = 0;
}

int CActorKeySequence::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__17CActorKeySequence)) {
        found = 1;
        m_triggerKeys = CountWords(m_trigger.c_str());
    }
    return found;
}

int CActorKeySequence::IsEmpty() const { return m_kind == 0; }

bool CActorKeySequence::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__17CActorKeySequence) != 0; }

// Returns whether these keys complete the sequence.
int CActorKeySequence::AddToSequence(const char* keys) {
    int result = 0;
    if (keys) {
        m_sequence += ' ';
        m_sequence += keys;
        m_sequenceKeys += CountWords(keys);
        int wasMatched = m_wasMatched;
        m_wasMatched = IsMatched();
        result = m_wasMatched && !wasMatched;
    }
    return result;
}

void CActorKeySequence::AddToTriggerSequence(const char* keys) {
    if (keys) {
        m_trigger += ' ';
        m_trigger += keys;
        m_triggerKeys += CountWords(keys);
    }
}

void CActorKeySequence::SetTriggerSequence(const char* keys) {
    m_trigger = keys;
    m_triggerKeys = CountWords(keys);
}

void CActorKeySequence::SetSequence(const char* keys) {
    m_sequence = keys;
    m_sequenceKeys = CountWords(keys);
}

extern "C" {
extern const char lbl_8026B418[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B444[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B460 = 0.0f;
extern const CProperty m_MemberProperties__17CActorKeySequence[] = {
    {"a_ksk", 14, 4, 0},
    {"a_ks", 15, 12, 0},
    {"a_ksf", 4, 8, 0},
    {0, 0, 0, 0},
};
}
