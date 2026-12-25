// Square render grids for props and the render optimizer's setup, 0x800EBD7C - 0x800EC8A8.
// Class names are suggestions from the PS2 build (CSquareRenderGrid, CSquareRenderGrids, CRenderOptimizer).


struct Vector3 {
    float x, y, z;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
// Two corners, padded to 16 bytes.
struct Vector4 { float x, y, z, w; };
struct Matrix {
    float rows[4][4];
    Vector3 position() const { return Vector3(rows[3][0], rows[3][1], rows[3][2]); }
};
struct Camera {
    char field0[72];
    Vector3 position;
    char field54[1004];
    Vector3 direction;
};
struct Prop {
    Prop* next;
    char field4[12];
    float farDistance;   // squared
    float viewLimit;     // INFERRED: largest distance along the view direction
    char field18[8];
    Matrix world;
};
struct Level;
struct GameSettings { char field0[48]; float propGridRadius; };  // INFERRED name
struct Game { char field0[156]; GameSettings* settings; };

extern "C" {
void fn_800E81E8(Prop*, float distance);
int fn_80244E74(const struct SquareRenderGrid*, int column, int row);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
const int& fn_80225DFC(const int&, const int&);  // x_max
float x_sqrt__Ff(float);
void x_printf__FPCce(const char*, ...);
void erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(Prop**, Prop*);  // erase
void push_front__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(Prop**, Prop*);  // push_front
extern int lbl_802A6320;          // INFERRED: bytes used by the prop grids
extern Game* _g_Game;
}
void getWorldLimits(const Level*, Vector4*, Vector4*) __asm__("getWorldLimits");

struct GridSquare { Prop* first; GridSquare() : first(0) {} };
struct Axis { int count; float low, high; };
struct SquareRenderGrid {
    Axis x, z;
    GridSquare* cells;
    float cellSize;
    float radius;
    unsigned char id;

    SquareRenderGrid(const Vector3& low, const Vector3& high, float size, unsigned char number) {
        cellSize = size;
        radius = 0.5f * cellSize;
        x.low = low.x;
        x.high = high.x;
        float margin = 0.999f * size;
        x.count = fn_80225DFC((int)((high.x - low.x + margin) / size), 1);
        z.low = low.z;
        z.high = high.z;
        z.count = fn_80225DFC((int)((high.z - low.z + margin) / size), 1);
        cells = new GridSquare[x.count * z.count];
        id = number;
    }
    ~SquareRenderGrid() {
        if (cells) delete[] cells;
        cells = 0;
    }
    bool holds(float r) const { return r <= radius; }
    void locate(const Vector3& p, int& column, int& row) const {
        float lowX = x.low, lowZ = z.low;
        column = (int)((p.x - lowX) / cellSize);
        row = (int)((p.z - lowZ) / cellSize);
        if (column < 0) column = 0;
        else if (column >= x.count) column = x.count - 1;
        if (row < 0) row = 0;
        else if (row >= z.count) row = z.count - 1;
    }
    GridSquare* cell(int column, int row) const { return cells + (row * x.count + column); }
    int memorySize() const { return x.count * z.count * sizeof(GridSquare) + sizeof(SquareRenderGrid); }
};

struct GridAllocator { GridAllocator() {} };
struct GridVector {
    int allocator;
    SquareRenderGrid** first;
    SquareRenderGrid** last;
    SquareRenderGrid** capacity;

    GridVector(const GridAllocator&);         // __ct__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCQ25x_std31allocator_P17CSquareRenderGrid_ (tools/sym_fixups.json)
    ~GridVector();                             // fn_80244CB4 (tools/sym_fixups.json)
    void push_back(SquareRenderGrid* const&) __asm__("push_back__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCP17CSquareRenderGrid");
    void pop_back() __asm__("pop_back__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__Fv");
    SquareRenderGrid** const& begin() const { return first; }
    SquareRenderGrid** const& end() const { return last; }
    SquareRenderGrid* const& at(unsigned index) const { return first[index]; }
};
struct SquareRenderGrids {
    GridVector grids;

    SquareRenderGrids(const Vector3& low, const Vector3& high, float size);  // __ct__18CSquareRenderGridsFRC7vector3RC7vector3f (tools/sym_fixups.json)
    ~SquareRenderGrids() {
        while (grids.end() > grids.begin()) {
            delete grids.end()[-1];
            grids.pop_back();
        }
    }
    int memorySize() const {
        int total = 0;
        for (SquareRenderGrid** it = grids.begin(); it != grids.end(); ++it) total += (*it)->memorySize();
        return total;
    }
    SquareRenderGrid* gridForRadius(float radius) const;  // fn_800EC828 (tools/sym_fixups.json)
    GridSquare* cell(unsigned key) { return grids.at((key >> 24) - 1)->cells + (key & 0xffffff); }
};
// INFERRED: an owning pointer, as x_std::auto_ptr.
struct GridsPointer {
    SquareRenderGrids* pointer;
    int isSet() const { if (!pointer) return 0; return 1; }
    SquareRenderGrids* operator->() const { return pointer; }
    void reset(SquareRenderGrids* value) { delete pointer; pointer = value; }
    ~GridsPointer() { delete pointer; }
};
struct RenderOptimizer {
    Level* level;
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

// CSquareRenderGrid::RenderProps(const CCamera&) const
void RenderProps__17CSquareRenderGridCFR7CCamera(const SquareRenderGrid* grid, const Camera* camera) {
    int column, row;
    grid->locate(camera->position, column, row);
    int right = column + 1;
    int bottom = row + 1;
    if (column) --column;
    if (row) --row;
    if (right >= grid->x.count) --right;
    if (bottom >= grid->z.count) --bottom;
    const Vector3& eye = camera->position;
    const Vector3& forward = camera->direction;
    int span = right - column;
    int width = grid->x.count;
    GridSquare* line = grid->cell(column, row);
    GridSquare* end = grid->cell(column, bottom);
    for (; line <= end; line += width) {
        GridSquare* stop = line + span;
        for (GridSquare* it = line; it <= stop; ++it) {
            for (Prop* prop = it->first; prop; prop = prop->next) {
                Vector3 p = prop->world.position();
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
                            fn_800E81E8(prop, distance);
                    }
                }
            }
        }
    }
}
}

SquareRenderGrids::SquareRenderGrids(const Vector3& low, const Vector3& high, float size) : grids(GridAllocator()) {
    unsigned char number = 1;
    size = max__H1Zf_5x_stdRCX01T1_RCX01(size, 0.01f);
    float width = high.x - low.x;
    float depth = high.z - low.z;
    float largest = max__H1Zf_5x_stdRCX01T1_RCX01(max__H1Zf_5x_stdRCX01T1_RCX01(width, depth), 100.0f);
    float limit = 0.3f * largest;
    x_printf__FPCce("Building prop grids for %7.2fx x %7.2fz\n", width, depth);
    for (float cell = size; cell <= limit; cell *= 1.25f) {
        grids.push_back(new SquareRenderGrid(low, high, cell, number));
        ++number;
    }
    grids.push_back(new SquareRenderGrid(low, high, largest, number));
}

extern "C" {
// CRenderOptimizer::~CRenderOptimizer
void fn_800EC2D4(RenderOptimizer* self, int flags) {
    if (self->grids.isSet()) lbl_802A6320 -= self->grids->memorySize();
    self->grids.~GridsPointer();
    if (flags & 1) operator delete(self);
}

// CRenderOptimizer::Setup(CLevel*)
void fn_800EC3FC(RenderOptimizer* self, Level* level) {
    self->level = level;
    if (self->grids.isSet()) lbl_802A6320 -= self->grids->memorySize();
    self->grids.reset(0);
    if (self->level) {
        Vector4 low, high;
        getWorldLimits(self->level, &low, &high);
        // Retail compares the X size with itself.
        float size = max__H1Zf_5x_stdRCX01T1_RCX01(high.x - low.x, high.x - low.x);
        float scale = (float)((int)(size / 1000.0f) + 1);
        float smallest = 0.81f * _g_Game->settings->propGridRadius * scale;
        self->grids.reset(new SquareRenderGrids((const Vector3&)low, (const Vector3&)high, smallest));
    }
    lbl_802A6320 += self->grids->memorySize();
}

// CRenderOptimizer::AddProp(CProp&, void*&)
void AddProp__16CRenderOptimizerFR5CPropRPCv(RenderOptimizer* self, Prop* prop, int& entry) {
    if (self->level) {
        int old = entry;
        SquareRenderGrid* grid = self->grids->gridForRadius(x_sqrt__Ff(prop->farDistance));
        Vector3 p = prop->world.position();
        int column, row;
        grid->locate(p, column, row);
        unsigned number = grid->id << 24;
        int key = number | fn_80244E74(grid, column, row);
        if (key != old) {
            if (old) erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(&self->grids->cell(old)->first, prop);
            push_front__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(&grid->cells[key & 0xffffff].first, prop);
            entry = key;
        }
    }
}
}

// The first grid whose radius is large enough, or the last grid.
SquareRenderGrid* SquareRenderGrids::gridForRadius(float size) const {
    SquareRenderGrid* result = *grids.begin();
    if (!result->holds(size)) {
        result = 0;
        SquareRenderGrid** it = grids.begin();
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
