// Vexx (GJXP51) - CRenderOptimizer: finds the props near the camera through grids of squares, one grid for each range of drawing distances
// Range: 0x800EBD7C - 0x800EC998 (3100 bytes, 9 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80269AB0-0x80269BB8, so the strings and constants must stay literals.
// Class and function names are from the PS2 build. Member names are descriptive.

struct vector3 {
    float x, y, z;
    vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
// Two corners, padded to 16 bytes.
struct Vector4 { float x, y, z, w; };
struct Matrix {
    float rows[4][4];
    vector3 position() const { return vector3(rows[3][0], rows[3][1], rows[3][2]); }
};
struct CCamera {
    char field0[72];
    vector3 position;
    char field54[1004];
    vector3 direction;
};
struct CProp {
    CProp* next;
    char field4[12];
    float farDistance;   // squared
    float viewLimit;     // INFERRED: largest distance along the view direction
    char field18[8];
    Matrix world;
};
struct CLevel;
struct GameSettings { char field0[48]; float propGridRadius; };  // INFERRED name
struct CGame { char field0[156]; GameSettings* settings; };

extern "C" {
void RenderProp__5CPropCFf(CProp*, float distance);
int CellIndex__17CSquareRenderGridCFii(const struct CSquareRenderGrid*, int column, int row);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
const int& max_i___5x_stdFRCiRCi(const int&, const int&);  // x_max
float x_sqrt__Ff(float);
void x_printf__FPCce(const char*, ...);
void erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(CProp**, CProp*);  // erase
void push_front__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(CProp**, CProp*);  // push_front
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int m_total_memory_size__16CRenderOptimizer __attribute__((aligned(8))) = 0;          // INFERRED: bytes used by the prop grids
extern CGame* _g_Game;
}
void getWorldLimits(const CLevel*, Vector4*, Vector4*) __asm__("getWorldLimits");

struct GridSquare { CProp* first; GridSquare() : first(0) {} };
struct Axis { int count; float low, high; };
struct CSquareRenderGrid {
    Axis x, z;
    GridSquare* cells;
    float cellSize;
    float radius;
    unsigned char id;

    CSquareRenderGrid(const vector3& low, const vector3& high, float size, unsigned char number) {
        cellSize = size;
        radius = 0.5f * cellSize;
        x.low = low.x;
        x.high = high.x;
        float margin = 0.999f * size;
        x.count = max_i___5x_stdFRCiRCi((int)((high.x - low.x + margin) / size), 1);
        z.low = low.z;
        z.high = high.z;
        z.count = max_i___5x_stdFRCiRCi((int)((high.z - low.z + margin) / size), 1);
        cells = new GridSquare[x.count * z.count];
        id = number;
    }
    void RenderProps(const CCamera& camera) const;
    ~CSquareRenderGrid() {
        if (cells) delete[] cells;
        cells = 0;
    }
    bool holds(float r) const { return r <= radius; }
    void locate(const vector3& p, int& column, int& row) const {
        float lowX = x.low, lowZ = z.low;
        column = (int)((p.x - lowX) / cellSize);
        row = (int)((p.z - lowZ) / cellSize);
        if (column < 0) column = 0;
        else if (column >= x.count) column = x.count - 1;
        if (row < 0) row = 0;
        else if (row >= z.count) row = z.count - 1;
    }
    GridSquare* cell(int column, int row) const { return cells + (row * x.count + column); }
    int memorySize() const { return x.count * z.count * sizeof(GridSquare) + sizeof(CSquareRenderGrid); }
};

struct GridAllocator { GridAllocator() {} };
struct GridVector {
    int allocator;
    CSquareRenderGrid** first;
    CSquareRenderGrid** last;
    CSquareRenderGrid** capacity;

    GridVector(const GridAllocator&);         // __ct__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCQ25x_std31allocator_P17CSquareRenderGrid_ (tools/sym_fixups.json)
    ~GridVector();                             // __dt__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__Fv (tools/sym_fixups.json)
    void push_back(CSquareRenderGrid* const&) __asm__("push_back__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCP17CSquareRenderGrid");
    void pop_back() __asm__("pop_back__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__Fv");
    CSquareRenderGrid** const& begin() const { return first; }
    CSquareRenderGrid** const& end() const { return last; }
    CSquareRenderGrid* const& at(unsigned index) const { return first[index]; }
};
struct CSquareRenderGrids {
    GridVector grids;

    CSquareRenderGrids(const vector3& low, const vector3& high, float size);  // __ct__18CSquareRenderGridsFRC7vector3RC7vector3f (tools/sym_fixups.json)
    ~CSquareRenderGrids() {
        while (grids.end() > grids.begin()) {
            delete grids.end()[-1];
            grids.pop_back();
        }
    }
    int memorySize() const {
        int total = 0;
        for (CSquareRenderGrid** it = grids.begin(); it != grids.end(); ++it) total += (*it)->memorySize();
        return total;
    }
    CSquareRenderGrid* gridForRadius(float radius) const;  // GridForRadius__18CSquareRenderGridsCFf (tools/sym_fixups.json)
    GridSquare* cell(unsigned key) { return grids.at((key >> 24) - 1)->cells + (key & 0xffffff); }
};
// INFERRED: an owning pointer, as x_std::auto_ptr.
struct GridsPointer {
    CSquareRenderGrids* pointer;
    GridsPointer() : pointer(0) {}
    int isSet() const { if (!pointer) return 0; return 1; }
    CSquareRenderGrids* operator->() const { return pointer; }
    void reset(CSquareRenderGrids* value) { delete pointer; pointer = value; }
    ~GridsPointer() { delete pointer; }
};
class CRenderOptimizer {
public:
    CRenderOptimizer();
    ~CRenderOptimizer();          // __dt__16CRenderOptimizerFv
    void SetLevel(CLevel* newLevel);  // makes the grids for a level, or for none
    void AddProp(CProp& prop, int& entry);
    void RemoveProp(CProp& prop, int& entry);
    void RenderProps(const CCamera& camera) const;

    CLevel* level;
    GridsPointer grids;
};

extern "C" {
// Constants that only functions removed by the linker used: strings of x_debug.hpp, the bias of an
// integer conversion (INFERRED) and 0.5f.
extern const char lbl_80269AB0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80269ADC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80269AF8[] = "Filename not saved in release builds.";
extern const double lbl_80269B20 = 4503601774854144.0;
extern const float lbl_80269B28 = 0.5f;
}

// 0x800EBD7C (528 bytes)
void CSquareRenderGrid::RenderProps(const CCamera& camera) const {
    int column, row;
    locate(camera.position, column, row);
    int right = column + 1;
    int bottom = row + 1;
    if (column) --column;
    if (row) --row;
    if (right >= x.count) --right;
    if (bottom >= z.count) --bottom;
    const vector3& eye = camera.position;
    const vector3& forward = camera.direction;
    int span = right - column;
    int width = x.count;
    GridSquare* line = cell(column, row);
    GridSquare* end = cell(column, bottom);
    for (; line <= end; line += width) {
        GridSquare* stop = line + span;
        for (GridSquare* it = line; it <= stop; ++it) {
            for (CProp* prop = it->first; prop; prop = prop->next) {
                vector3 p = prop->world.position();
                float dx = eye.x - p.x;
                float distance = dx * dx;
                if (distance < prop->farDistance) {
                    float dz = eye.z - p.z;
                    distance += dz * dz;
                    if (distance < prop->farDistance) {
                        float dy = eye.y - p.y;
                        distance += dy * dy;
                        if (distance < prop->farDistance
                            && forward.x * dx + forward.y * dy + forward.z * dz < prop->viewLimit)
                            RenderProp__5CPropCFf(prop, distance);
                    }
                }
            }
        }
    }
}

// 0x800EBF8C (840 bytes)
CSquareRenderGrids::CSquareRenderGrids(const vector3& low, const vector3& high, float size) : grids(GridAllocator()) {
    unsigned char number = 1;
    size = max__H1Zf_5x_stdRCX01T1_RCX01(size, 0.01f);
    float width = high.x - low.x;
    float depth = high.z - low.z;
    float largest = max__H1Zf_5x_stdRCX01T1_RCX01(max__H1Zf_5x_stdRCX01T1_RCX01(width, depth), 100.0f);
    float limit = 0.3f * largest;
    x_printf__FPCce("Building prop grids for %7.2fx x %7.2fz\n", width, depth);
    for (float cell = size; cell <= limit; cell *= 1.25f) {
        grids.push_back(new CSquareRenderGrid(low, high, cell, number));
        ++number;
    }
    grids.push_back(new CSquareRenderGrid(low, high, largest, number));
}

// 0x800EC2D4 (296 bytes)
CRenderOptimizer::~CRenderOptimizer() {
    if (grids.isSet()) m_total_memory_size__16CRenderOptimizer -= grids->memorySize();
}

// 0x800EC3FC (708 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CRenderOptimizer::SetLevel(CLevel* newLevel) {
    level = newLevel;
    if (grids.isSet()) m_total_memory_size__16CRenderOptimizer -= grids->memorySize();
    grids.reset(0);
    if (level) {
        Vector4 low, high;
        getWorldLimits(level, &low, &high);
        // Retail compares the X size with itself.
        float size = max__H1Zf_5x_stdRCX01T1_RCX01(high.x - low.x, high.x - low.x);
        float scale = (float)((int)(size / 1000.0f) + 1);
        float smallest = 0.81f * _g_Game->settings->propGridRadius * scale;
        grids.reset(new CSquareRenderGrids((const vector3&)low, (const vector3&)high, smallest));
    }
    m_total_memory_size__16CRenderOptimizer += grids->memorySize();
}

// 0x800EC6C0 (360 bytes): the entry says in which square the prop is
void CRenderOptimizer::AddProp(CProp& prop, int& entry) {
    if (level) {
        int old = entry;
        CSquareRenderGrid* grid = grids->gridForRadius(x_sqrt__Ff(prop.farDistance));
        vector3 p = prop.world.position();
        int column, row;
        grid->locate(p, column, row);
        unsigned number = grid->id << 24;
        int key = number | CellIndex__17CSquareRenderGridCFii(grid, column, row);
        if (key != old) {
            if (old) erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(&grids->cell(old)->first, &prop);
            push_front__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(&grid->cells[key & 0xffffff].first, &prop);
            entry = key;
        }
    }
}

// 0x800EC828 (128 bytes): the first grid whose radius is large enough, or the last grid.
CSquareRenderGrid* CSquareRenderGrids::gridForRadius(float size) const {
    CSquareRenderGrid* result = *grids.begin();
    if (!result->holds(size)) {
        result = 0;
        CSquareRenderGrid** it = grids.begin();
        for (++it; !result && it != grids.end(); ++it)
            if ((*it)->holds(size)) result = *it;
        if (!result) result = grids.end()[-1];
    }
    return result;
}

// Also left by functions that the linker removed.
extern const char lbl_80269B84[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80269BAC = 0.5f;
extern const float lbl_80269BB0 = 0.999f;

// 0x800EC8A8 (20 bytes)
CRenderOptimizer::CRenderOptimizer() { level = 0; }

// 0x800EC8BC (108 bytes)
void CRenderOptimizer::RemoveProp(CProp& prop, int& entry) {
    int key = entry;
    if (key && level) {
        erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(&grids->cell(key)->first, &prop);
        entry = 0;
    }
}

// 0x800EC928 (112 bytes)
void CRenderOptimizer::RenderProps(const CCamera& camera) const {
    int count = grids->grids.end() - grids->grids.begin();
    for (int i = 0; i < count; ++i) grids->grids.at(i)->RenderProps(camera);
}
