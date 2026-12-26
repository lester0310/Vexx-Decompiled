// Vexx (GJXP51) - the grids of the actors: for collisions, updates and drawing
// Range: 0x800D7084 - 0x800D90D4 (8272 bytes, 25 functions). INFERRED: the file name, from the class CActorGrid.
// Built with -mps-float. Owns .rodata 0x80267CD0-0x80267F18, so the constants must stay literals.
// The last constants of Actor.cpp. They are here because the first needs a multiple of 8, and actor_constants.cpp starts between two.
// Read by the copy of an inline function that the linker kept (__ct__7fcolor3F5color in actor_inlines.cpp).
extern "C" {
extern const double lbl_80267CD0 = 4503599627370496.0;  // converts a whole number
extern const float lbl_80267CD8 = 255.0f;
}

// Strings of the inline functions in x_debug.hpp, not used in this build. They come from another source file, which has no code
// The constants of this file begin here. The attribute gives the retail address, a multiple of 8; a port can drop it.
extern const char lbl_80267CE0[] __attribute__((aligned(8))) = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267D0C[] = "OS HALTED in DebugHalt()\n";

struct Vector3 { float x, y, z; };
// Centre and radius.
struct Sphere { float x, y, z, radius; };
struct GridActor;
extern "C" int HasPublicSettings__6CActorCFUi(const GridActor*, unsigned);
struct ActorTimer { char field0[8]; float remaining; };
struct Flags {
    unsigned bits;
    bool test(unsigned mask) const { return (bits & mask) != 0; }
};
// INFERRED: the grouping. Retail reads the kinds a second time for the test of a trigger, and shares them everywhere else. The compiler
// does that when the second test goes through a member object that starts before the field.
struct ActorTraits {
    signed char type;
    char field29[5];
    unsigned char active;
    char field2F[2];
    unsigned char trigger;
    char field32[2];
    unsigned kinds;
    int has(unsigned mask) const { return (kinds & mask) != 0; }
};
struct GridActor {
    char field0[8];
    GridActor* nextCollision;
    int fieldC;
    GridActor* nextUpdate;
    int field14;
    GridActor* nextRender;
    int field1C;
    char field20[8];
    ActorTraits traits;
    char field38[8];
    Flags state;
    Flags options;
    Sphere bounds;
    char field58[4];
    float updateRadius;
    char field60[4];
    float drawRadius;
    char field68[60];
    void* collision;
    char fieldA8[348];
    ActorTimer* timer;

    int is(unsigned mask) const { return (traits.kinds & mask) != 0; }
    int inState(unsigned mask) const { return state.test(mask); }
    GridActor** updateLink() { return this ? &nextUpdate : 0; }
    bool isLive() const { return !HasPublicSettings__6CActorCFUi(this, 0x4000) && traits.active; }
    float timeLeft() const {
        return !timer ? (traits.active ? 0.0f : -1.0f) : timer->remaining;
    }
    bool inUpdateRange(const Vector3& p) const {
        bool near = false;
        if (!inState(0x4000)) {
            if (inState(0x80000)) near = true;
            else {
                const Sphere& c = bounds;
                float limit = updateRadius * updateRadius;
                float sum = (c.x - p.x) * (c.x - p.x);
                if (sum <= limit) {
                    sum += (c.z - p.z) * (c.z - p.z);
                    if (sum <= limit) {
                        sum += (c.y - p.y) * (c.y - p.y);
                        if (sum <= limit) near = true;
                    }
                }
            }
        }
        return near;
    }
    GridActor** renderLink() { return this ? &nextRender : 0; }
    // INFERRED meaning: the actor can be drawn this frame.
    bool isVisible() const { return inState(0x40) && traits.active; }
    bool inDrawRange(const Vector3& p) const {
        bool near = options.test(0x2000);
        if (!near) {
            const Sphere& c = bounds;
            float limit = drawRadius * drawRadius;
            float sum = (c.x - p.x) * (c.x - p.x);
            if (sum <= limit) {
                sum += (c.z - p.z) * (c.z - p.z);
                if (sum <= limit) {
                    sum += (c.y - p.y) * (c.y - p.y);
                    if (sum <= limit) near = true;
                }
            }
        }
        return near;
    }
    GridActor** collisionLink() { return this ? &nextCollision : 0; }
    int has(unsigned mask) const { if (!(options.bits & mask)) return 0; return 1; }
    const Sphere& position() const { return bounds; }
    signed char order() const { return traits.type; }

    int hasCollision() const { if (!collision) return 0; return 1; }
    bool isSolid() const { return inState(0x80) && traits.active && hasCollision(); }
};
struct Box {
    Vector3 low, high;
    bool touches(const Sphere& s) const {
        return s.x - s.radius < high.x && s.x + s.radius > low.x
            && s.z - s.radius < high.z && s.z + s.radius > low.z
            && s.y - s.radius < high.y && s.y + s.radius > low.y;
    }
};
struct GridResults {
    GridActor **first, **last, **limit;
    void add(GridActor* actor) {
        if (last < limit) {
            *last = actor;
            ++last;
        }
    }
};
extern "C" {
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
const int& max_i___5x_stdFRCiRCi(const int&, const int&);  // x_max
void x_printf__FPCce(const char*, ...);
}
struct GridSquare { GridActor* first; GridSquare() : first(0) {} };
struct Axis { int count; float low, high; };
struct ActorGrid {
    Axis x, z;
    GridSquare* cells;
    float cellSize;
    float radius;
    unsigned char id;

    ActorGrid(const Sphere& low, const Sphere& high, float size, unsigned char number) {
        cellSize = size;
        radius = cellSize;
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

    bool holds(float r) const { return r <= radius; }
    // Column and row of a point, limited to the grid.
    void locate(float px, float pz, int& column, int& row) const {
        float lowX = x.low, lowZ = z.low;
        column = (int)((px - lowX) / cellSize);
        row = (int)((pz - lowZ) / cellSize);
        if (column < 0) column = 0;
        else if (column >= x.count) column = x.count - 1;
        if (row < 0) row = 0;
        else if (row >= z.count) row = z.count - 1;
    }
    GridActor** cell(int column, int row) const { return &cells[row * x.count + column].first; }
};
struct GridAllocator { GridAllocator() {} };
struct Level;
// A key holds the grid number in its top byte and the cell number below it.
struct GridSet {
    int allocator;
    ActorGrid** first;
    ActorGrid** last;
    ActorGrid** capacity;
    Level* level;
    GridActor* overflow;

    ActorGrid** const& begin() const { return first; }
    ActorGrid** const& end() const { return last; }
    ActorGrid* const& at(unsigned index) const { return first[index]; }
    GridActor** cell(unsigned key) {
        unsigned grid = (key >> 24) - 1;
        return &at(grid)->cells[key & 0xffffff].first;
    }
};

extern "C" {
// Constants that only functions removed by the linker used: strings of x_debug.hpp, the bias of an
// integer conversion (INFERRED) and 0.5f.
extern const char lbl_80267D28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267D54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80267D70[] = "Filename not saved in release builds.";
extern const double lbl_80267D98 = 4503601774854144.0;
extern const float lbl_80267DA0 = 0.5f;

void __builtin_delete(void*);
void __builtin_vec_delete(void*);
void __ct__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCQ25x_std24allocator_P10CActorGrid_(GridSet*, const GridAllocator&);
void __dt__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(GridSet*, int);
void pop_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(GridSet*);
void push_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCP10CActorGrid(GridSet*, ActorGrid* const&);  // push_back
void getWorldLimits(const Level*, Sphere*, Sphere*);
unsigned CellIndex__10CActorGridCFii(const ActorGrid*, int, int);
void eraseCollision(GridActor**, GridActor*);
void pushCollision(GridActor**, GridActor*);
void eraseRender(GridActor**, GridActor*);
void pushRender(GridActor**, GridActor*);
void erase__62CSimpleInlineFrontList_6CActor_28CActorsInSameUpdateGridLinks_FRP6CActorP6CActor(GridActor**, GridActor*);
void push_front__62CSimpleInlineFrontList_6CActor_28CActorsInSameUpdateGridLinks_FRP6CActorP6CActor(GridActor**, GridActor*);
ActorGrid* GridForRadius__13CActorGridSetFf(const GridSet*, float);
void Clear__13CActorGridSetFv(GridSet*);

// CActorGrid::ListCollidingActors(CQuickVector<CActor*>&, const Intersection::CBox&, int) const
void ListCollidingActors__10CActorGridCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(const ActorGrid* grid, GridResults* results, const Box* box, unsigned mask) {
    int left, top, right, bottom;
    grid->locate(box->low.x - grid->cellSize, box->low.z - grid->cellSize, left, top);
    grid->locate(box->high.x + grid->cellSize, box->high.z + grid->cellSize, right, bottom);
    int span = right - left;
    int width = grid->x.count;
    GridActor** row = grid->cell(left, top);
    GridActor** end = grid->cell(left, bottom);
    for (; row <= end; row += width) {
        GridActor** stop = row + span;
        for (GridActor** it = row; it <= stop; ++it) {
            for (GridActor* actor = *it; actor; actor = *actor->collisionLink()) {
                if (actor->is(mask) && (actor->isSolid() || (actor->traits.has(0x80) && actor->traits.trigger))
                    && box->touches(actor->bounds))
                    results->add(actor);
            }
        }
    }
}

// CActorGrid::ListCollidingActors(CQuickVector<CActor*>&, const vector3&, int) const
void ListCollidingActors__10CActorGridCFR22CQuickVector_P6CActor_RC7vector3i(const ActorGrid* grid, GridResults* results, const Vector3* point, unsigned mask) {
    int left, top, right, bottom;
    grid->locate(point->x - grid->cellSize, point->z - grid->cellSize, left, top);
    grid->locate(point->x + grid->cellSize, point->z + grid->cellSize, right, bottom);
    int span = right - left;
    int width = grid->x.count;
    GridActor** row = grid->cell(left, top);
    GridActor** end = grid->cell(left, bottom);
    for (; row <= end; row += width) {
        GridActor** stop = row + span;
        for (GridActor** it = row; it <= stop; ++it) {
            for (GridActor* actor = *it; actor; actor = *actor->collisionLink()) {
                if (actor->is(mask) && (actor->isSolid() || (actor->traits.has(0x80) && actor->traits.trigger)))
                    results->add(actor);
            }
        }
    }
}

// CActorGrid::ListUpdatingActors
struct ActorStatistics { char field0[24]; int updateChecks; };
extern ActorStatistics ActorUpdateChecks__18DebugEventCounters;
extern void* _g_Game;
void LogWarning__5CGameFPCce(void*, const char*, ...);
void ListUpdatingActors__10CActorGridCFR22CQuickVector_P6CActor_RC7vector3(const ActorGrid* grid, GridResults* results, const Vector3* point) {
    int left, top, right, bottom;
    grid->locate(point->x - grid->cellSize, point->z - grid->cellSize, left, top);
    grid->locate(point->x + grid->cellSize, point->z + grid->cellSize, right, bottom);
    int span = right - left;
    int width = grid->x.count;
    GridActor** row = grid->cell(left, top);
    GridActor** end = grid->cell(left, bottom);
    for (; row <= end; row += width) {
        GridActor** stop = row + span;
        for (GridActor** it = row; it <= stop; ++it) {
            for (GridActor* actor = *it; actor; actor = *actor->updateLink()) {
                ++ActorUpdateChecks__18DebugEventCounters.updateChecks;
                if ((actor->isLive() || actor->timeLeft() > 0.0f) && actor->inUpdateRange(*point)) {
                    if (results->last < results->limit) {
                        *results->last = actor;
                        ++results->last;
                    } else LogWarning__5CGameFPCce(_g_Game, "Too many updating actors. Was expecting at most: %i", results->limit - results->first);
                }
            }
        }
    }
}
// InsertByRenderOrder
void x_memcpy__FPvPCvi(void*, const void*, int);
static inline bool isSpecial(signed char type) { return type >= 112 && type <= 118; }
static inline void insertAt(GridResults* results, GridActor** at, GridActor* actor) {
    x_memcpy__FPvPCvi(at + 1, at, (int)((unsigned)(results->last - at) * sizeof(GridActor*)));
    *at = actor;
    ++results->last;
}
static inline void append(GridResults* results, GridActor* actor) {
    *results->last = actor;
    ++results->last;
}
static inline bool sortsBefore(const GridActor* a, const GridActor* b) {
    return a->order() < b->order()
        || (a->order() == b->order() && a->position().z <= b->position().z);
}
// Keeps the list sorted by type; types 112 to 118 are also sorted by depth.
void InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(GridResults* results, GridActor* actor) {
    signed char order = actor->order();
    bool done = false;
    GridActor** it = results->first;
    while (!done && it != results->last) {
        if (order < (*it)->order()) {
            insertAt(results, it, actor);
            done = true;
        } else if (order == (*it)->order()) {
            if (isSpecial(order)) {
                GridActor** at = it;
                while (it != results->last && isSpecial((*it)->order()) && !done) {
                    if (actor->order() < (*it)->order() || (actor->order() == (*it)->order() && actor->position().z <= (*it)->position().z)) {
                        at = it;
                        done = true;
                    }
                    ++it;
                }
                if (done) insertAt(results, at, actor);
                else append(results, actor);
            } else insertAt(results, it, actor);
            done = true;
        }
        ++it;
    }
    if (!done) append(results, actor);
}
struct RenderStatistics { char field0[24]; int checks; };
extern RenderStatistics ActorRenderChecks__18DebugEventCounters;
// CActorGrid::ListNearPortalRenderingActors(CQuickVector<CActor*>&, CQuickVector<CActor*>&, const vector3&) const
void ListNearPortalRenderingActors__10CActorGridCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(const ActorGrid* grid, GridResults* normal, GridResults* special, const Vector3* point) {
    int left, top, right, bottom;
    grid->locate(point->x - grid->cellSize, point->z - grid->cellSize, left, top);
    grid->locate(point->x + grid->cellSize, point->z + grid->cellSize, right, bottom);
    int span = right - left;
    int width = grid->x.count;
    GridActor** row = grid->cell(left, top);
    GridActor** end = grid->cell(left, bottom);
    for (; row <= end; row += width) {
        GridActor** stop = row + span;
        for (GridActor** it = row; it <= stop; ++it) {
            for (GridActor* actor = *it; actor; actor = *actor->renderLink()) {
                ++ActorRenderChecks__18DebugEventCounters.checks;
                if (actor->isVisible() && actor->inState(0x800000) && actor->inDrawRange(*point)) {
                    if (actor->traits.type == 0) {
                        if (normal->last < normal->limit) {
                            *normal->last = actor;
                            ++normal->last;
                        } else LogWarning__5CGameFPCce(_g_Game, "Too many normal-order rendering actors. Was expecting at most: %i", normal->limit - normal->first);
                    } else {
                        if (special->last < special->limit) InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(special, actor);
                        else LogWarning__5CGameFPCce(_g_Game, "Too many special-order rendering actors. Was expecting at most: %i", special->limit - special->first);
                    }
                }
            }
        }
    }
}

// CActorGrid::ListFarPortalRenderingActors(CQuickVector<CActor*>&, CQuickVector<CActor*>&, const vector3&) const
void ListFarPortalRenderingActors__10CActorGridCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(const ActorGrid* grid, GridResults* normal, GridResults* special, const Vector3* point) {
    int left, top, right, bottom;
    grid->locate(point->x - grid->cellSize, point->z - grid->cellSize, left, top);
    grid->locate(point->x + grid->cellSize, point->z + grid->cellSize, right, bottom);
    int span = right - left;
    int width = grid->x.count;
    GridActor** row = grid->cell(left, top);
    GridActor** end = grid->cell(left, bottom);
    for (; row <= end; row += width) {
        GridActor** stop = row + span;
        for (GridActor** it = row; it <= stop; ++it) {
            for (GridActor* actor = *it; actor; actor = *actor->renderLink()) {
                ++ActorRenderChecks__18DebugEventCounters.checks;
                if (actor->isVisible() && actor->inState(0x1000000) && actor->inDrawRange(*point)) {
                    if (actor->traits.type == 0) {
                        if (normal->last < normal->limit) {
                            *normal->last = actor;
                            ++normal->last;
                        } else LogWarning__5CGameFPCce(_g_Game, "Too many normal-order rendering actors. Was expecting at most: %i", normal->limit - normal->first);
                    } else {
                        if (special->last < special->limit) InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(special, actor);
                        else LogWarning__5CGameFPCce(_g_Game, "Too many special-order rendering actors. Was expecting at most: %i", special->limit - special->first);
                    }
                }
            }
        }
    }
}

// CActorGridSet::Make(const vector3&, const vector3&, float, float)
void Make__13CActorGridSetFRC7vector3RC7vector3ff(GridSet* grids, const Sphere* low, const Sphere* high, float size, float growth) {
    unsigned char number = 1;
    size = max__H1Zf_5x_stdRCX01T1_RCX01(size, 0.01f);
    float width = high->x - low->x;
    float depth = high->z - low->z;
    float largest = max__H1Zf_5x_stdRCX01T1_RCX01(max__H1Zf_5x_stdRCX01T1_RCX01(width, depth), 100.0f);
    float limit = 0.3f * largest;
    x_printf__FPCce("Building collision grids for %7.2fx x %7.2fz\n", width, depth);
    for (float cell = size; cell <= limit; cell *= growth) {
        push_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCP10CActorGrid(grids, new ActorGrid(*low, *high, cell, number));
        ++number;
    }
    push_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCP10CActorGrid(grids, new ActorGrid(*low, *high, largest, number));
}

static inline unsigned keyFor(const ActorGrid* grid, const Sphere& bounds) {
    int column, row;
    grid->locate(bounds.x, bounds.z, column, row);
    unsigned number = grid->id << 24;
    return number | CellIndex__10CActorGridCFii(grid, column, row);
}

void AddActor__20CActorCollisionGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, int& entry) {
    if (grids->level) {
        const Sphere& bounds = actor->bounds;
        int old = entry;
        ActorGrid* grid = GridForRadius__13CActorGridSetFf(grids, bounds.radius);
        int key = keyFor(grid, bounds);
        if (key != old) {
            if (old) eraseCollision(grids->cell(old), actor);
            pushCollision(&grid->cells[key & 0xffffff].first, actor);
            entry = key;
        }
    }
}

void AddActor__17CActorUpdateGridsFR6CActorfRPCv(GridSet* grids, GridActor* actor, float radius, int& entry) {
    if (grids->level) {
        int old = entry;
        ActorGrid* grid = GridForRadius__13CActorGridSetFf(grids, radius);
        int key = keyFor(grid, actor->bounds);
        if (key != old) {
            if (old) erase__62CSimpleInlineFrontList_6CActor_28CActorsInSameUpdateGridLinks_FRP6CActorP6CActor(grids->cell(old), actor);
            push_front__62CSimpleInlineFrontList_6CActor_28CActorsInSameUpdateGridLinks_FRP6CActorP6CActor(&grid->cells[key & 0xffffff].first, actor);
            entry = key;
        }
    }
}

void AddActor__17CActorRenderGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, int& entry) {
    const int overflowKey = 0x7fffffff;
    int old = entry;
    int key;
    if ((unsigned char)actor->traits.type >= 112 && (unsigned char)actor->traits.type <= 118) {
        if (old == overflowKey) return;
        if (old) eraseRender(grids->cell(old), actor);
        pushRender(&grids->overflow, actor);
        entry = key = overflowKey;
    } else {
        if (!(grids->last > grids->first)) return;
        float radius;
        if (actor->has(0x2000)) radius = 1e28f;
        else radius = actor->drawRadius;
        ActorGrid* grid = GridForRadius__13CActorGridSetFf(grids, radius);
        key = keyFor(grid, actor->bounds);
        if (key != old) {
            if (old) eraseRender(grids->cell(old), actor);
            pushRender(&grid->cells[key & 0xffffff].first, actor);
        }
        entry = key;
    }
}

GridSet* __ct__13CActorGridSetFv(GridSet* grids) {
    __ct__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCQ25x_std24allocator_P10CActorGrid_(grids, GridAllocator());
    grids->level = 0;
    return grids;
}

// The first grid whose radius is large enough, or the last grid.
ActorGrid* GridForRadius__13CActorGridSetFf(const GridSet* grids, float radius) {
    ActorGrid* result = *grids->begin();
    if (!result->holds(radius)) {
        result = 0;
        ActorGrid** it = grids->begin();
        for (++it; !result && it != grids->end(); ++it)
            if ((*it)->holds(radius)) result = *it;
        if (!result) result = grids->end()[-1];
    }
    return result;
}

static inline void destroy(ActorGrid* grid) {
    if (grid) {
        if (grid->cells) __builtin_vec_delete(grid->cells);
        grid->cells = 0;
        __builtin_delete(grid);
    }
}
static inline void clear(GridSet* grids) {
    while (grids->end() > grids->begin()) {
        ActorGrid* grid = grids->end()[-1];
        pop_back__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(grids);
        destroy(grid);
    }
}

// CActorGridSet::~CActorGridSet
void __dt__13CActorGridSetFv(GridSet* grids, int flags) {
    Clear__13CActorGridSetFv(grids);
    __dt__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__Fv(grids, 2);
    if (flags & 1) __builtin_delete(grids);
}

// CActorGridSet::Clear
void Clear__13CActorGridSetFv(GridSet* grids) { clear(grids); }

// Text of ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_ in actor_grid_traversal.cpp: retail stores it before the constants of Setup.
extern const char lbl_80267EAC[] = "Too many overlay actors: at most %i were expected";
// Left by functions that the linker removed.
extern const char lbl_80267EE0[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80267F08 = 0.999f;

// CActorGridSet::Setup
void Setup__13CActorGridSetFP6CLevelffPCc(GridSet* grids, Level* level, float radius, float growth, const char*) {
    grids->level = level;
    clear(grids);
    if (grids->level) {
        Sphere low, high;
        getWorldLimits(grids->level, &low, &high);
        // Retail compares the X size with itself.
        float size = max__H1Zf_5x_stdRCX01T1_RCX01(high.x - low.x, high.x - low.x);
        Make__13CActorGridSetFRC7vector3RC7vector3ff(grids, &low, &high, radius * (float)((int)(size / 1000.0f) + 1), growth);
    }
}
}

// The functions of the three sets of grids
extern "C" {

void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->level) {
        eraseCollision(grids->cell(reinterpret_cast<unsigned>(entry)), actor);
        entry = 0;
    }
}

void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(GridSet* grids, GridResults* results, const Box* bounds, unsigned options) {
    ActorGrid** end = grids->last;
    for (ActorGrid** it = grids->first; it != end; ++it)
        ListCollidingActors__10CActorGridCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(*it, results, bounds, options);
}

void ListActors__20CActorCollisionGridsCFR22CQuickVector_P6CActor_RC7vector3i(GridSet* grids, GridResults* results, const Vector3* bounds, unsigned options) {
    ActorGrid** end = grids->last;
    for (ActorGrid** it = grids->first; it != end; ++it)
        ListCollidingActors__10CActorGridCFR22CQuickVector_P6CActor_RC7vector3i(*it, results, bounds, options);
}

void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->level) {
        erase__62CSimpleInlineFrontList_6CActor_28CActorsInSameUpdateGridLinks_FRP6CActorP6CActor(grids->cell(reinterpret_cast<unsigned>(entry)), actor);
        entry = 0;
    }
}

void ListUpdatingActors__17CActorUpdateGridsCFR22CQuickVector_P6CActor_RC7vector3(GridSet* grids, GridResults* results, const Vector3* bounds) {
    ActorGrid** end = grids->last;
    for (ActorGrid** it = grids->first; it != end; ++it)
        ListUpdatingActors__10CActorGridCFR22CQuickVector_P6CActor_RC7vector3(*it, results, bounds);
}

GridSet* __ct__17CActorRenderGridsFP6CLevel(GridSet* grids, Level* context) {
    __ct__Q25x_std56vector_P10CActorGrid_Q25x_std24allocator_P10CActorGrid__FRCQ25x_std24allocator_P10CActorGrid_(grids, GridAllocator());
    grids->level = context;
    grids->overflow = 0;
    return grids;
}

void RemoveActor__17CActorRenderGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, void*& entry) {
    if (entry && grids->level) {
        unsigned key = reinterpret_cast<unsigned>(entry);
        if (key == 0x7fffffff) eraseRender(&grids->overflow, actor);
        else eraseRender(grids->cell(key), actor);
        entry = 0;
    }
}

void ListNearPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(GridSet* grids, GridResults* results, GridResults* bounds, const Vector3* options) {
    ActorGrid** end = grids->last;
    for (ActorGrid** it = grids->first; it != end; ++it)
        ListNearPortalRenderingActors__10CActorGridCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(*it, results, bounds, options);
}

void ListFarPortalRenderingActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(GridSet* grids, GridResults* results, GridResults* bounds, const Vector3* options) {
    ActorGrid** end = grids->last;
    for (ActorGrid** it = grids->first; it != end; ++it)
        ListFarPortalRenderingActors__10CActorGridCFR22CQuickVector_P6CActor_R22CQuickVector_P6CActor_RC7vector3(*it, results, bounds, options);
}

void ListOverlayActors__17CActorRenderGridsCFR22CQuickVector_P6CActor_(GridSet* grids, GridResults* results) {
    for (GridActor* actor = grids->overflow; actor; actor = *actor->renderLink()) {
        if (results->last < results->limit) InsertByRenderOrder__FR22CQuickVector_P6CActor_P6CActor(results, actor);
        else LogWarning__5CGameFPCce(_g_Game, lbl_80267EAC, results->limit - results->first);
    }
}
}
