// Vexx (GJXP51): the morph targets of a dynamic mesh
// INFERRED: the file name, from the class.
// Range: 0x802046AC - 0x8020492C. Owns .rodata 0x80289250-0x80289300, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/morph_targets.hpp"

extern "C" {
extern void* _g_Game;
void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
}

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80289250[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028927C[] = "OS HALTED in DebugHalt()\n";
}

// 0x802046AC (508 bytes)
int CMorphTargets::LoadTargetData(Iff& iff) {
    float version;
    unsigned short count;
    iff.readF32(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(
            _g_Game, "CMorphTargets::LoadTargetData - unsupported version (supports %.1f, attempting %.1f)", 1.3f, version);
        return 0;
    }
    iff.readU16(&count, 1);
    m_points = (MorphPoint*)new char[count * sizeof(MorphPoint)];
    iff.readMisc(m_points, count * sizeof(MorphPoint));
    iff.readU16(&m_setCount, 1);
    m_sets = new MorphPoints[m_setCount];
    iff.readMisc(m_sets, m_setCount * sizeof(MorphPoints));
    for (unsigned short i = 0; i < m_setCount; ++i)
        m_sets[i].points = (int)&m_points[m_sets[i].points];
    m_targets = new MorphPoints[m_count];
    iff.readMisc(m_targets, m_count * sizeof(MorphPoints));
    for (int j = 0; j < m_count; ++j)
        m_targets[j].points = (int)&m_sets[m_targets[j].points];
    return 1;
}

// 0x802048A8 (132 bytes)
CMorphTargets::~CMorphTargets() {
    delete[] m_points;
    m_points = 0;
    delete[] m_sets;
    m_sets = 0;
    delete[] m_targets;
    m_targets = 0;
}
