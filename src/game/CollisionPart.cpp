// Vexx (GJXP51) - CCollisionPart: the base class of the collision shapes, and the description that makes them
// Range: 0x8012223C - 0x80122848 (1548 bytes, 9 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8026E140-0x8026E2BC, so the constants must stay literals.
#include "game/Q_Collision.hpp"
#include "game/game_allocator.hpp"

// The zero of an inline constructor. The original linker kept the copy of a later file (engine_audio_render_context_suite.cpp), which reads it here.
extern "C" {
extern const float lbl_8026E140 = 0.0f;
}

inline void* operator new(game_size_t, void* p) { return p; }

extern "C" void* __as__Q25x_std6stringFRCQ25x_std6string(void* self, const void* other);

namespace x_std {
class string {
public:
    string() : m_Data(m_EmptyData) {}
    ~string() {
        if (m_Data != m_EmptyData)
            Delete();
    }
    string& operator=(const string& other) {
        __as__Q25x_std6stringFRCQ25x_std6string(this, &other);
        return *this;
    }
    void Delete();
    static char* m_EmptyData;

private:
    char* m_Data;
};
}

class CCollisionOctree;
#include "game/collision_part_kinds.hpp"

struct CProperty {
    const char* m_name;
    int m_type;
    int m_offset;
    const float* m_scale;
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026E144[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E170[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E18C[] = "";

extern const CProperty MemberProperties__Q214CCollisionPart9CPartInfo[] = {
    {"Pos", 18, 0, 0},
    {"Size", 18, 12, 0},
    {"c_mt", 4, 32, 0},
    {"c_n", 15, 36, 0},
    {0, 0, 0, 0},
};
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* object, const CProperty* properties);
}

class CTextFileParser
{
public:
        virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual const char* GetValue();               // +0x50
    virtual int IsKey(const char* name);          // +0x58
        virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void
    Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual
    void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void
    Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual
    void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45();
    virtual int ReadInt(const char* name, int* out); // +0x170
};

// 0x8012223C (528 bytes): flags, number of the bone, and the kind of the shape
extern "C" bool ParseProperty__Q214CCollisionPart9CPartInfoFR15CTextFileParser(
    CCollisionPart::CPartInfo* self, CTextFileParser& parser)
{
    bool handled = false;
    int value = 0;

    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, self, MemberProperties__Q214CCollisionPart9CPartInfo) != 0)
    {
        handled = true;
    }
    else if (parser.ReadInt("Flag", &value) != 0)
    {
        self->m_flags = (u8)value;
        if ((self->m_flags & 0x7B) == 0)
        {
            self->m_flags |= 0x78;
        }
        if ((self->m_flags & 0x01) != 0)
        {
            self->m_flags = (self->m_flags | 0x78) & ~0x08;
        }
        if ((self->m_flags & 0x02) != 0)
        {
            self->m_flags = (self->m_flags & ~0x78) | 0x08;
        }
    }
    else if (parser.ReadInt("Bone", &value) != 0)
    {
        self->m_bone = (s16)value;
    }
    else if (parser.IsKey("Type") != 0)
    {
        if (parser.GetValue()[0] != '\0' && parser.GetValue()[1] == '\0')
        {
            handled = true;
            switch (parser.GetValue()[0])
            {
            case 'S':
            case 's':
                self->m_kind = CCollisionPart::KIND_SPHERE;
                break;
            case 'C':
            case 'c':
                self->m_kind = CCollisionPart::KIND_CYLINDER;
                break;
            case 'B':
            case 'b':
                self->m_kind = CCollisionPart::KIND_BOX;
                break;
            default:
                handled = false;
                break;
            }
        }
    }
    return handled;
}

// 0x8012244C (500 bytes): makes the shape that this description asks for
CCollisionPart* CCollisionPart::CPartInfo::New() const {
    CCollisionPart* part = 0;
    switch (m_kind) {
    case KIND_NONE:
        break;
    case KIND_SPHERE: {
        CSphereCollisionPart* sphere = new CSphereCollisionPart;
        sphere->SetRadius(m_size.X * 0.5f);
        part = sphere;
        break;
    }
    case KIND_BOX: {
        CBoxCollisionPart* box = new CBoxCollisionPart;
        box->m_halfSize = m_size;
        box->m_halfSize *= 0.5f;
        part = box;
        break;
    }
    case KIND_CYLINDER: {
        CCylinderCollisionPart* cylinder = new CCylinderCollisionPart;
        cylinder->m_size = m_size;
        part = cylinder;
        break;
    }
    case KIND_OCTREE:
        part = new COctreeCollisionPart(0);
        break;
    default:
        break;
    }
    if (part != 0) {
        part->m_info = *this;
        part->m_info.m_position = m_position;
        part->SetRadius();
    }
    return part;
}

inline CCollisionPart::CPartInfo::CPartInfo() {
    m_kind = KIND_NONE;
    m_flags = 0x78;
    m_position.Zero();
    m_size.Zero();
    m_bone = -1;
    m_hotPoint = -1;
    m_materialTypes = 0;
}

void CCollisionPart::SetRadius(float radius) { m_radius = radius; }

// The separate copy of the inline constructor
extern "C" CCollisionPart::CPartInfo* CPartInfo_ct(CCollisionPart::CPartInfo* self) { return ::new (self) CCollisionPart::CPartInfo; }

CCollisionPart::CCollisionPart(KindType kind) {
    Initialize();
    m_info.m_kind = kind;
}

CCollisionPart::~CCollisionPart() {}

void CCollisionPart::Initialize() {
    m_isActive = 1;
    m_radius = 0.0f;
    m_isSolid = 1;
}

bool CCollisionPart::ContainsPoint(const vector3& point) const { return SignedDistanceToBoundary(point) <= 0.0f; }

bool CCollisionPart::TestIntersectionWithSphere(const vector3& center, float radius) const {
    vector3 closest;
    return FindIntersectionWithSphere(closest, center, radius);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026E224[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E250[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026E26C[] = "Filename not saved in release builds.";
extern const char lbl_8026E294[] = "Blocking on an async load for CRC=%x.\n";
}
