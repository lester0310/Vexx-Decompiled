// Vexx (GJXP51) - types that ambient_volume_manager.cpp and material.cpp share
// The class names CMaterial, CMaterials and CAmbientVolumeManager are from the game. The names of most members are INFERRED.
#ifndef GAME_SCENE_MATERIALS_TYPES_HPP
#define GAME_SCENE_MATERIALS_TYPES_HPP

// The virtual tables are linked from the retail data section, not emitted by the units.
#pragma interface

typedef unsigned int uint;
typedef __SIZE_TYPE__ size_t;

class CTextFileParser;
struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};

extern "C" {
extern const CProperty MemberProperties__9CMaterial[];      // the properties of CMaterial
void* memset(void* to, int value, int size, ...);
}
void x_memset(void* to, int value, int size) __asm__("x_memset__FPvii");
void* operator new[](size_t size) __asm__("__nwa__FUi");

struct CDebugI {
    void Print(int level, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
extern CDebugI lbl_80309C16;
extern const char lbl_80260920[];           // ""
}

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
struct vector4 {
    float x, y, z, w;
    vector4() {}
    vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};

class CGameClassAllocator {
public:
    void* operator new(size_t size);
    void operator delete(void* memory);
};

namespace x_std {
extern "C" char* m_EmptyData__Q25x_std6string;
class string {
public:
    string() : data(m_EmptyData__Q25x_std6string) {}
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    const char* c_str() const { return data; }
private:
    char* data;
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};

struct allocator {
    allocator() {}
};
}

#define UNUSED(n) virtual void unused##n();
#define UNUSED5(a, b, c, d, e) UNUSED(a) UNUSED(b) UNUSED(c) UNUSED(d) UNUSED(e)

// One cell of the tree of volumes.
struct CVolumeNode {
    char unknown0[32];
    int* data;                              // 32
    CVolumeNode* children[8];               // 36

    ~CVolumeNode();
};

#include "game/ambient_volume_manager.hpp"
#pragma interface

class CActor;
class CDamageInfo {
public:
    CDamageInfo(float amount, int kind) __asm__("__11CDamageInfofi");
private:
    char unknown0[20];
};
class CActor {
public:
    char unknown0[52];
    uint types;                             // 52
    char unknown56[8];
    uint unknown64 : 18;
    uint isInvulnerable : 1;
    uint unknown64c : 13;
    char unknown68[540];
    // 608: table of virtual functions
    UNUSED5(1, 2, 3, 4, 5) UNUSED5(6, 7, 8, 9, 10) UNUSED5(11, 12, 13, 14, 15) UNUSED5(16, 17, 18, 19, 20)
    UNUSED5(21, 22, 23, 24, 25) UNUSED5(26, 27, 28, 29, 30) UNUSED5(31, 32, 33, 34, 35) UNUSED5(36, 37, 38, 39, 40)
    UNUSED5(41, 42, 43, 44, 45) UNUSED5(46, 47, 48, 49, 50) UNUSED5(51, 52, 53, 54, 55) UNUSED(56) UNUSED(57)
    virtual void Heal(int, float amount, int);                              // 58
    virtual void Damage(const CDamageInfo& info, int);                      // 59

    int CanBeDamaged() const { return !isInvulnerable; }
    bool IsType(uint mask) const { return (types & mask) != 0; }
};

class CTextFileParser {
public:
    // 0: table of virtual functions
    UNUSED(1) UNUSED(2) UNUSED(3)
    virtual int IsEnd();                                                    // 4
    virtual void GetNext();                                                 // 5
    virtual int Level();                                                    // 6
    UNUSED(7) UNUSED(8) UNUSED(9)
    virtual const char* Value();                                            // 10
    UNUSED(11) UNUSED(12) UNUSED(13) UNUSED(14) UNUSED(15)
    UNUSED5(16, 17, 18, 19, 20) UNUSED5(21, 22, 23, 24, 25) UNUSED5(26, 27, 28, 29, 30) UNUSED5(31, 32, 33, 34, 35)
    UNUSED5(36, 37, 38, 39, 40) UNUSED5(41, 42, 43, 44, 45) UNUSED5(46, 47, 48, 49, 50) UNUSED5(51, 52, 53, 54, 55) UNUSED(56)
    virtual void PropertyFound(const char* text);                           // 57
    virtual void PropertyUnknown(const char* text);                         // 58
    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
};

class CBounceBehaviour {
public:
    int isSet;
    int unknown4[28];
    CBounceBehaviour() __asm__("__ct__16CBounceBehaviourFv");
    int ParseProperty(CTextFileParser& parser) __asm__("ParseProperty__16CBounceBehaviourFR15CTextFileParser");
    int IsEmpty() const { return !isSet; }
};

#include "game/material.hpp"
#pragma interface

class CGame {
public:
    char unknown0[132];
    float frameTime;                        // 132
    char unknown136[124];
    // 260: table of virtual functions
    UNUSED5(1, 2, 3, 4, 5) UNUSED5(6, 7, 8, 9, 10) UNUSED5(11, 12, 13, 14, 15) UNUSED5(16, 17, 18, 19, 20)
    UNUSED5(21, 22, 23, 24, 25) UNUSED(26)
    virtual CMaterial* CreateMaterial(const char* name);                    // 27
};
extern CGame* _g_Game;

namespace x_std {
class materials_base {
public:
    allocator alloc;
    CMaterial** first;                      // 4
    CMaterial** last;                       // 8
    CMaterial** capacity;                   // 12

    materials_base(const allocator& a = allocator());
    ~materials_base();
    void pop_back() __asm__("pop_back__Q25x_std52vector_P9CMaterial_Q25x_std22allocator_P9CMaterial__Fv");
    bool empty() const { return !(last > first); }
    CMaterial*& back() { return *(last - 1); }
};
}
class CMaterials {
public:
    x_std::materials_base list;
    CMaterials();
    ~CMaterials();
};

#endif
