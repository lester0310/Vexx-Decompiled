#ifndef GAME_ACTOR_PARTS_HPP
#define GAME_ACTOR_PARTS_HPP

// The optional parts of an actor (span 5). CActorSpecialties owns most of them through pointers, so that an actor pays only for the
// parts that it uses. Class names are from the PS2 build; member names are descriptive or come from the property names in the
// level files. A function without a PS2 name keeps its address.
#include "game/camera_behaviors.hpp"
#include "game/game_allocator.hpp"

struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

class CTextFileParser {
public:
    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
    int IsProperty(const CProperty* properties) const __asm__("FindProperty__15CTextFileParserFPC9CProperty");

#define SLOT(n) virtual void Slot##n();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10)
    virtual int IsName(const char* name);
#undef SLOT
};

namespace x_std {
class string {
public:
    string() : m_data(m_EmptyData) {}
    ~string() {
        if (m_data != m_EmptyData)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& operator+=(char letter) __asm__("__apl__Q25x_std6stringFc");
    string& operator+=(const char* text) __asm__("__apl__Q25x_std6stringFPCc");
    void erase(unsigned int start, unsigned int count) __asm__("erase__Q25x_std6stringFUiUi");
    const char* c_str() const { return m_data; }

private:
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    char* m_data;
    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};
}

// Owns an object made with new.
template <class T>
class OwnedPtr {
public:
    OwnedPtr() : m_object(0) {}
    ~OwnedPtr() { delete m_object; }
    bool IsSet() const { return m_object != 0; }
    T* Get() const { return m_object; }
    T* operator->() const { return m_object; }
    T& operator*() const { return *m_object; }
    void Set(T* object) {
        delete m_object;
        m_object = object;
    }
    T* Release() {
        T* object = m_object;
        m_object = 0;
        return object;
    }

private:
    T* m_object;
};

struct CMaterialChange {
    int m_from;
    int m_to;
};
// x_std::vector of CMaterialChange
struct MaterialChangeStorage {
    struct Allocator {
        Allocator() {}
    };
    MaterialChangeStorage(const Allocator& allocator) __asm__("__ct__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRCQ25x_std28allocator_15CMaterialChange_");
};
class CMaterialChanges : public MaterialChangeStorage {
public:
    CMaterialChanges(const Allocator& allocator = Allocator()) : MaterialChangeStorage(allocator) {}
    ~CMaterialChanges();
    void Add(const CMaterialChange& change) __asm__("push_back__Q25x_std64vector_15CMaterialChange_Q25x_std28allocator_15CMaterialChange__FRC15CMaterialChange");
    int words[3];
};

class CActorDrawInfo : public CGameClassAllocator {
public:
    CActorDrawInfo();
    ~CActorDrawInfo();
    void Initialize();
    CActorDrawInfo& operator=(const CActorDrawInfo& other);
    bool IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);
    void Add(const CMaterialChange& change);

    struct Look {
        float m_alpha;
        int m_renderFlags;
    };
    Look m_look;                             // 4
    OwnedPtr<CMaterialChanges> m_materials;  // 12
};

class CActorHealth : public CGameClassAllocator {
public:
    CActorHealth();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_health;           // 4
    float m_maximumHealth;    // 8
    float m_minimumDamage;    // 12
    int m_damageKinds;        // 16
    float m_hitStunTime;      // 20
    float m_hitStunLeft;      // 24
};

// Watches the names of the pressed keys for one sequence.
class CActorKeySequence : public CGameClassAllocator {
public:
    CActorKeySequence();
    ~CActorKeySequence() {}
    int IsMatched();
    int ParseProperty(CTextFileParser& parser);
    int IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);
    int AddToSequence(const char* keys);
    void AddToTriggerSequence(const char* keys);
    void SetTriggerSequence(const char* keys);
    void SetSequence(const char* keys);

    int m_kind;               // 4
    int m_flags;              // 8
    x_std::string m_trigger;  // 12
    x_std::string m_sequence; // 16
    int m_triggerKeys;        // 20
    int m_sequenceKeys;       // 24
    int m_wasMatched;         // 28
};

class CActorMotion : public CGameClassAllocator {
public:
    CActorMotion();
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    int m_kind;                // 4
    float m_forwardSpeed;      // 8
    float m_backwardSpeed;     // 12
    float m_leftSpeed;         // 16
    float m_verticalSpeed;     // 20
    vector3 m_turnSpeeds;      // 24
    float m_stepHeight;        // 36
    float m_wallHeight;        // 40
    float m_fallHeight;        // 44
    float m_jumpHeight;        // 48
    float m_jumpDistance;      // 52
};

class CActorShadow : public CGameClassAllocator {
public:
    CActorShadow();
    ~CActorShadow();
    bool IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_length;            // 4
    float m_width;             // 8
    float m_strength;          // 12
    float m_height;            // 16
};

class CActorTimers : public CGameClassAllocator {
public:
    struct Allocator {
        Allocator() {}
    };
    struct Timers {
        Timers(const Allocator& allocator = Allocator()) __asm__("__ct__Q25x_std32vector_f_Q25x_std12allocator_f__FRCQ25x_std12allocator_f_");
        bool IsEmpty() const { return m_last <= m_first; }
        Allocator m_allocator;
        int* m_first;
        int* m_last;
        int* m_capacity;
    };
    CActorTimers();
    bool IsEmpty() const;
    int ParseProperty(CTextFileParser& parser);
    static bool IsProperty(const CTextFileParser& parser);

    float m_hold;              // 4
    float m_hide;              // 8
    float m_time;              // 12
    Timers m_timers;           // 16
};

class CActorUpdateInfo : public CGameClassAllocator {
public:
    CActorUpdateInfo();
    int ParseProperty(CTextFileParser& parser);

    int m_flags;               // 4
    float m_activeRange;       // 8
};

// Gives an actor the values of its properties in a level file.
template <class T>
inline int ReadProperties(T* object, CTextFileParser& parser, const CProperty* properties) {
    int found = 0;
    if (parser.GetProperty(object, properties))
        found = 1;
    return found;
}

#endif
