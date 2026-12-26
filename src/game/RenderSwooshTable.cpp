// Vexx (GJXP51) - CRenderSwooshTable: the swooshes to draw
// Range: 0x800A57D0 - 0x800A5860 (144 bytes, 3 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x80265AF0-0x80265B38.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80265AF0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80265B1C[] = "OS HALTED in DebugHalt()\n";

class CSwoosh;

// Two points of the cross section, joined into one quad per edge.
struct SwooshVector {
    float x, y, z;
    SwooshVector() {}
};
struct SwooshEdge {
    int firstOfRing;
    unsigned int colors[2];         // 4
    float u0, u1, v;                // 12
    SwooshVector from;              // 24
    SwooshVector to;                // 36
};
struct SwooshPointData {
    CSwoosh* swoosh;
    int edgeCount;                  // 4
    SwooshEdge edges[8];            // 8
};
struct SwooshPointVector {
    int word0;
    SwooshPointData* first;         // 4
    SwooshPointData* last;          // 8
    SwooshPointData* capacity;      // 12
    int size() const { return last - first; }
};
class CRenderSwooshTable {
public:
    int count;
    SwooshPointVector points;       // 4
    void Clear();
};
extern "C" {
void resize__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUi18CRenderSwooshPoint(SwooshPointVector*, unsigned int count, const SwooshPointData& value);  // resize

// 0x800A57D0 (76 bytes): Initialise__18CRenderSwooshTableFi
void Initialise__18CRenderSwooshTableFi(CRenderSwooshTable* self, int count) {
    self->Clear();
    SwooshPointData blank;
    resize__Q25x_std70vector_18CRenderSwooshPoint_Q25x_std31allocator_18CRenderSwooshPoint__FUi18CRenderSwooshPoint(&self->points, count, blank);
}
}

// 0x800A581C (12 bytes)
void CRenderSwooshTable::Clear() { count = 0; }

extern "C" {
// 0x800A5828 (56 bytes): AddOk__18CRenderSwooshTableFv
bool AddOk__18CRenderSwooshTableFv(CRenderSwooshTable* self) { return self->count < static_cast<unsigned int>(self->points.size() - 2); }
}
