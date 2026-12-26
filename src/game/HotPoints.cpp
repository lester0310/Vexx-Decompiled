// Vexx (GJXP51) - CHotPoint and CHotPoints: the named places on the mesh of an actor
// INFERRED: the file name, from the class.
// Range: 0x80127114 - 0x8012757C (1128 bytes, 9 functions). Built with -mps-float.
#include "game/x_std_string.hpp"
#include "game/actor_components.hpp"
#include "game/library_vector.hpp"
#include "game/property_parser.hpp"

class CDebugIF;
extern "C" {
extern CDebugIF lbl_80309C16;
void Print__7CDebugIFiPCce(CDebugIF*, int, const char*, ...);
extern const CProperty MemberProperties__9CHotPoint[];
}

LIBRARY_VECTOR(CHotPointVector, CHotPoint*, "Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__", "Q25x_std22allocator_P9CHotPoint_",
               "P9CHotPoint");

class CHotPoints {
public:
    CHotPoints();
    ~CHotPoints();
    void Clear();
    void Reserve(unsigned int count);
    void Add(CHotPoint* point);
    int FindIndex(const char* name) const;
    int AddByParsing(CTextFileParser& parser);

private:
    void Append(CHotPoint* point) { m_points.push_back(point); }  // INFERRED: the name

    CHotPointVector m_points;
};
extern "C" void pop_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(CHotPointVector*);  // pop_back

static inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }

inline CHotPoint::CHotPoint() { Zero(m_position); }

extern "C" {
extern const float lbl_8026EFB8 = 0.0f;
extern const CProperty MemberProperties__9CHotPoint[] = {
    {"Bone", 1, 8, 0},
    {"Pos", 18, 12, 0},
    {0, 0, 0, 0},
};
}

// 0x80127114 (384 bytes)
CHotPoint* CHotPoint::CreateByParsing(CTextFileParser& parser) {
    CHotPoint* point = new CHotPoint;
    point->m_name = parser.Value();
    Print__7CDebugIFiPCce(&lbl_80309C16, 0, "Loading hot-point '%s'...\n", point->Name());
    int depth = parser.Indentation() + 1;
    parser.GetNext();
    while (1) {
        if (parser.IsDone()) break;
        if (parser.Indentation() < depth) break;
        int isKnown = 0;
        if (parser.GetProperty(point, MemberProperties__9CHotPoint) != 0) isKnown = 1;
        if (!isKnown) parser.NoteFailure("HotPoint property");
        parser.GetNext();
    }
    return point;
}

// 0x80127294 (52 bytes)
CHotPoint::CHotPoint(int bone, const vector3& position) : m_bone(bone), m_position(position) {}

// 0x801272C8 (52 bytes)
CHotPoints::CHotPoints() {}

// 0x801272FC (76 bytes)
CHotPoints::~CHotPoints() { Clear(); }

// 0x80127348 (132 bytes)
void CHotPoints::Clear() {
    while (m_points.end() > m_points.begin()) {
        delete m_points.back();
        pop_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(&m_points);
    }
}

// 0x801273CC (32 bytes)
// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
void CHotPoints::Reserve(unsigned int count) { m_points.reserve(count); }

// 0x801273EC (40 bytes)
void CHotPoints::Add(CHotPoint* point) { Append(point); }

// 0x80127414 (168 bytes)
// Returns -1 when no point has the name.
int CHotPoints::FindIndex(const char* name) const {
    int isFound = 0;
    for (int i = 0; !isFound && i < m_points.size(); i++) {
        if (x_stricmp(m_points[i]->Name(), name) == 0) return i;
    }
    return -1;
}

// 0x801274BC (192 bytes)
// Reads the hot points that follow each other in the file. Returns their number.
int CHotPoints::AddByParsing(CTextFileParser& parser) {
    int count = 0;
    int depth = parser.Indentation();
    for (;;) {
        if (!(parser == "HotP")) break;
        if (parser.Indentation() != depth) break;
        CHotPoint* point = CHotPoint::CreateByParsing(parser);
        if (point != 0) {
            Append(point);
            count++;
        }
    }
    return count;
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8026F034[] = "";
extern const char lbl_8026F038[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F064[] = "OS HALTED in DebugHalt()\n";
}
