#ifndef GAME_MATERIALS_PATHS_TYPES_HPP
#define GAME_MATERIALS_PATHS_TYPES_HPP

// The class tables are linked from the retail data section, not emitted here.
#pragma interface

// Types shared by the navigation, path and performance group sources (0x800756FC - 0x8007A734).
// Class and method names come from the PS2 build's symbols. Asm labels give the retail symbol names.

class CActor;
class CLevel;
class CNavData;
class CNavLink;
class CNavNode;
class CPathNode;
class CPath;
class CTextFileParser;

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

inline vector3 operator-(const vector3& a, const vector3& b) { return vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator*(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }

struct quaternion {
    float x, y, z, w;

    float Length() const __asm__("Length__10quaternionCFv");
};

// One row of a property table. The table ends with a row of zeros.
struct CProperty {
    const char* name;
    int type;            // 1 flag word, 4 integer, 13 float
    int offset;          // of the field in the object
    const float* scale;
};

class CTextFileParser {
public:
    virtual ~CTextFileParser();
    virtual void Slot2();
    virtual void Slot3();
    virtual int AtEnd();                                     // +32
    virtual int GetNext();                                   // +40
    virtual int Depth();                                     // +48
    virtual void Slot7();
    virtual void Slot8();
    virtual int ValueCount();                                // +72
    virtual const char* GetValue();                          // +80
    virtual int IsKey(const char* name);                     // +88
    virtual void Slot12();
    virtual int IsValue(const char* text);                   // +104
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual int ReadInt(int* value);                         // +280
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual int GetVector(const char* name, vector3* value); // +336
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void PropertyUsed(const char* text);             // +456
    virtual void UnknownProperty(const char* text);          // +464

    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
};

class CGame {
public:
    char unknown0[260];
    // 260: virtual table
    virtual ~CGame();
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
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual CPath* CreatePath() const;                       // +240
    virtual CPathNode* CreatePathNode() const;               // +248
    virtual CNavNode* CreateNavigationNode() const;          // +256
    virtual CNavLink* CreateNavigationLink() const;          // +264
    virtual CNavData* CreateNavigationData() const;          // +272

    const char* DataFileName(const char* name) const __asm__("DataFileName__5CGameCFPCc");
    void LogWarning(const char* format, ...) __asm__("LogWarning__5CGameFPCce");
};

struct CDebug {
    void Print(int level, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
extern CGame* _g_Game;
extern CDebug lbl_80309C16;
extern CDebug lbl_80309C00;
extern int m_EmptyData__Q25x_std6string;
float x_sqrt__Ff(float);
void __builtin_delete(void*);
}

class CGameClassAllocator {
public:
    static void operator delete(void* block);
};

struct string {
    const char* text;

    string() : text(reinterpret_cast<const char*>(m_EmptyData__Q25x_std6string)) {}
    ~string() {
        if (text != reinterpret_cast<const char*>(m_EmptyData__Q25x_std6string))
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    void operator=(const char* source) __asm__("__as__Q25x_std6stringFPCc");
};

template <class T> class safe_ptr;
template <> class safe_ptr<CActor> {
public:
    safe_ptr() __asm__("__t8safe_ptr1Z6CActor");
    ~safe_ptr() __asm__("_._t8safe_ptr1Z6CActor");
    operator CActor*() const __asm__("__opP6CActor__Ct8safe_ptr1Z6CActor");
    void link(CActor* actor) __asm__("link__t8safe_ptr1Z6CActorP6CActor");

    safe_ptr* previous;
    safe_ptr* next;
    CActor* target;
};

struct ListAllocator {
    ListAllocator() {}
};

// Data and inline members of x_std::vector. The other members are out of line, one symbol per element type.
template <class T> struct List {
    ListAllocator alloc;
    T* first;
    T* last;
    T* capacity;

    int size() const { return last - first; }
    bool empty() const { return static_cast<unsigned int>(last - first) == 0; }
    T& operator[](int index) { return first[index]; }
    const T& operator[](int index) const { return first[index]; }
    T* begin() { return first; }
    T* end() { return last; }
    T& back() { return *(last - 1); }
};

struct IntList : List<int> {
    IntList(const ListAllocator& a = ListAllocator()) __asm__("__ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_");
    ~IntList();
    void push_back(const int& value) __asm__("push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi");
};

#endif
