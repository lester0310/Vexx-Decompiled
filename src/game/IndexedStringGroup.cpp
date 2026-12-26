// Hash of a name without regard to case, and groups of strings in one block of text (0x800AD6C0-0x800ADB3C).
// INFERRED: the file name, from the class.
// Class names and the names of Add and Compact are from the PS2 release; other names are guesses.

// Strings of the inline functions in x_debug.hpp, not used in this build

// No code of the game reads these
extern "C" {
extern const char lbl_80266910[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80266938[] = "rb";
extern const char lbl_8026693C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266968[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266984[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802669B0[] = "OS HALTED in DebugHalt()\n";
}
extern "C" {
extern const char lbl_802669CC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802669F8[] = "OS HALTED in DebugHalt()\n";
}
int x_strlen(const char* text) __asm__("x_strlen__FPCc");
extern "C" char* m_EmptyData__Q25x_std6string;

namespace x_std {
const unsigned int& max(const unsigned int& a, const unsigned int& b) __asm__("maximum_unsigned__FRCUiRCUi");

class string {
public:
    struct Header {
        unsigned int length;
        unsigned int capacity;
    };
    char* text;

    string() : text(m_EmptyData__Q25x_std6string) {}
    string(const string& other);
    ~string() {
        if (text != m_EmptyData__Q25x_std6string)
            Delete();
    }
    unsigned int size() const { return reinterpret_cast<Header*>(text)[-1].length; }
    unsigned int capacity() const { return reinterpret_cast<Header*>(text)[-1].capacity; }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    string& operator=(const char* from) __asm__("__as__Q25x_std6stringFPCc");
    void ToLower() __asm__("x_to_lower__Q25x_std6stringFv");
    void clear() __asm__("clear__Q25x_std6stringFv");
    void reserve(unsigned int size) __asm__("reserve__Q25x_std6stringFUi");
    void Grow(unsigned int more) { reserve(capacity() + more); }
    void swap(string& other) __asm__("swap__Q25x_std6stringFRQ25x_std6string");
    string& append(const char* from, unsigned int size) __asm__("append__Q25x_std6stringFPCcUi");
    string& append(unsigned int count, char c) __asm__("append__Q25x_std6stringFUic");
};

struct allocator {
    allocator() {}
};

// vector<unsigned int>
class vector {
public:
    allocator memory;
    unsigned int* first;
    unsigned int* last;
    unsigned int* limit;

    vector(const allocator& newMemory = allocator());
    vector(const vector& other);
    ~vector();
    unsigned int size() const { return last - first; }
    unsigned int capacity() const { return limit - first; }
    unsigned int& operator[](unsigned int i) { return first[i]; }
    unsigned int& back() { return *(last - 1); }
    void push_back(const unsigned int& value) __asm__("push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi");
    void resize(unsigned int count, unsigned int value);
    void swap(vector& other);
    void clear() __asm__("clear__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv");
};
}

static inline unsigned int HashOf(const char* text) {
    unsigned int hash = 0;
    const char* next = text;
    int c = *next;
    while (c) {
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        hash = (hash << 7) | (c ^ (hash >> 25));
        c = *++next;
    }
    return hash;
}

static inline void SetHash(unsigned int& hash, const char* text) {
    hash = 0;
    if (text)
        hash = HashOf(text);
}

#pragma implementation
#pragma interface

class CStringHash {
public:
    unsigned int hash;

    CStringHash& operator=(const char* text);
    CStringHash& operator=(const x_std::string& text);
};

// The hash together with the name.
class CNamedStringHash {
public:
    CStringHash hash;
    x_std::string name;  // 4

    CNamedStringHash& operator=(const char* text);
};

// Strings one after another in one text; a string is known by its offset.
class CStringGroup {
public:
    x_std::string text;

    unsigned int Add(const char* string);
};

class CIndexedStringGroup : public CStringGroup {
public:
    x_std::vector offsets;  // 4

    CIndexedStringGroup() {}
    ~CIndexedStringGroup() {}
    // Adds a string under a number from 1; 0 takes the next number.
    unsigned int Add(const char* string, unsigned int index) {
        const unsigned int offset = CStringGroup::Add(string);
        if (index == 0) {
            offsets.push_back(offset);
            index = offsets.size();
        } else if (index > offsets.size()) {
            offsets.resize(index, 0);
            offsets.back() = offset;
        } else {
            offsets[index - 1] = offset;
        }
        return index;
    }
    void Compact(unsigned int spareText, unsigned int spareOffsets) {
        if (text.capacity() - text.size() > spareText) {
            x_std::string packed(text);
            text.swap(packed);
        }
        if (offsets.capacity() - offsets.size() > spareOffsets) {
            x_std::vector packed(offsets);
            offsets.swap(packed);
        }
    }
    void Clear() {
        text.clear();
        offsets.clear();
    }
};

CStringHash& CStringHash::operator=(const char* text) {
    hash = 0;
    if (text)
        hash = HashOf(text);
    return *this;
}

CStringHash& CStringHash::operator=(const x_std::string& text) {
    hash = HashOf(text.text);
    return *this;
}

CNamedStringHash& CNamedStringHash::operator=(const char* text) {
    SetHash(hash.hash, text);
    name = text;
    name.ToLower();
    return *this;
}

unsigned int CStringGroup::Add(const char* string) {
    if (!string)
        string = "";
    unsigned int size = x_strlen(string) + 1;
    if (size > text.capacity() - text.size())
        text.Grow(x_std::max(x_std::max(size - (text.capacity() - text.size()), text.size() / 2), 100u) + 1);
    if (text.size() == 0)
        text.append(1, '\0');
    unsigned int offset = text.size();
    text.append(string, size);
    return offset;
}
