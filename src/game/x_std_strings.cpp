// x_files: x_std::strings, a list that owns its strings (0x8013AD14-0x8013B0B8).

extern "C" char* m_EmptyData__Q25x_std6string;

namespace x_std {

class string {
public:
    char* data;

    string(const string& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    int compare(const char* text) const __asm__("compare__Q25x_std6stringCFPCc");
};

struct allocator {
    allocator() {}
};

// vector<string*>
class string_vector {
public:
    allocator m_Allocator;
    string** m_First;
    string** m_Last;
    string** m_End;

    string_vector(const allocator& a = allocator()) __asm__("__ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_");
    ~string_vector();
    int size() const { return m_Last - m_First; }
    bool empty() const { return !(m_Last > m_First); }
    string** begin() { return m_First; }
    string*& operator[](int index) { return m_First[index]; }
    string* const& operator[](int index) const { return m_First[index]; }
    string*& back() { return m_Last[-1]; }
    void reserve(int count) __asm__("reserve__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FUi");
    void push_back(string* const& text) __asm__("push_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCPQ25x_std6string");
    void pop_back() __asm__("pop_back__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__Fv");
    void insert(string** position, string* const& text) __asm__("insert__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FPPQ25x_std6stringRCPQ25x_std6string");
    void erase(string** position) __asm__("erase__Q25x_std7stringsFi");
};

class strings {
public:
    string_vector m_Strings;

    strings(const strings& other);
    strings& operator=(const strings& other);
    ~strings();
    void clear();
    void pop_back();
    strings& insert(int index, string* text);
    int erase(int index, int count);
    int find(const char* text, int start) const;
    void push_back(string* text);

    int size() const { return m_Strings.size(); }
    string* get(int index) const { return m_Strings[index]; }

    void eraseOne(int index) {
        if (index < size()) {
            string* text = m_Strings[index];
            m_Strings.erase(m_Strings.begin() + index);
            delete text;
            text = 0;
        }
    }
};

strings::strings(const strings& other) {
    *this = other;
}

strings& strings::operator=(const strings& other) {
    clear();
    m_Strings.reserve(other.size());
    for (int i = 0; i < other.size(); i++) {
        const string* text = other.get(i);
        push_back(new string(*text));
    }
    return *this;
}

strings::~strings() {
    clear();
}

void strings::clear() {
    while (!m_Strings.empty())
        pop_back();
}

void strings::pop_back() {
    string* text = m_Strings.back();
    m_Strings.pop_back();
    delete text;
}

strings& strings::insert(int index, string* text) {
    m_Strings.insert(m_Strings.begin() + index, text);
    return *this;
}

int strings::erase(int index, int count) {
    while (index < size() && count > 0) {
        eraseOne(index);
        count--;
    }
    return index;
}

// The index of a text from `start` on, or -1.
int strings::find(const char* text, int start) const {
    int found = -1;
    int count = size();
    for (int i = start; found < 0 && i < count; i++) {
        if (get(i)->compare(text) == 0)
            found = i;
    }
    return found;
}

void strings::push_back(string* text) {
    m_Strings.push_back(text);
}
}
