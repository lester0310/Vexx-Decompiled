// Vexx (GJXP51): the morph targets of a dynamic mesh
// INFERRED: the file name, from the class.
// Range: 0x802046AC - 0x8020492C. Owns .rodata 0x80289250-0x80289300, so the constants must stay literals.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80289250[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028927C[] = "OS HALTED in DebugHalt()\n";
}

template <class T> inline T* ReadArray(Iff& iff, int count) {
    T* list = new T[count];
    iff.read((int*)list, count * sizeof(T));
    return list;
}

// 0x802046AC (508 bytes)
int CMorphTargets::LoadTargetData(Iff& iff) {
    float version;
    u16 count;
    iff.read(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(
            _g_Game, "CMorphTargets::LoadTargetData - unsupported version (supports %.1f, attempting %.1f)", 1.3f, version);
        return 0;
    }
    readU16(iff, &count, 1);
    points = (MorphPoint*)new char[count * sizeof(MorphPoint)];
    readS32(iff, points, count * sizeof(MorphPoint));
    readU16(iff, &setCount, 1);
    sets = new MorphPoints[setCount];
    readS32(iff, sets, setCount * sizeof(MorphPoints));
    for (u16 i = 0; i < setCount; ++i)
        sets[i].points = (int)&points[sets[i].points];
    targets = new MorphPoints[targetCount];
    readS32(iff, targets, targetCount * sizeof(MorphPoints));
    for (int j = 0; j < targetCount; ++j)
        targets[j].points = (int)&sets[targets[j].points];
    return 1;
}

// 0x802048A8 (132 bytes)
CMorphTargets::~CMorphTargets() {
    delete[] points;
    points = 0;
    delete[] sets;
    sets = 0;
    delete[] targets;
    targets = 0;
}
