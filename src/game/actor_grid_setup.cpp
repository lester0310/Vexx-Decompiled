// Actor grid queries and setup, 0x800D7084 - 0x800D8CD0.
struct Vector3 { float x, y, z; };
// Centre and radius.
struct Sphere { float x, y, z, radius; };
struct GridActor;
extern "C" int fn_800D2358(const GridActor*, unsigned);
struct ActorTimer { char field0[8]; float remaining; };
struct Flags {
    unsigned bits;
    bool test(unsigned mask) const { return (bits & mask) != 0; }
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
    signed char type;
    char field29[5];
    unsigned char active;
    char field2F[2];
    unsigned char trigger;
    char field32[2];
    Flags flags;
    char field38[8];
    Flags state;
    unsigned options;
    Sphere bounds;
    char field58[4];
    float updateRadius;
    char field60[4];
    float drawRadius;
    char field68[60];
    void* collision;
    char fieldA8[348];
    ActorTimer* timer;

    int is(unsigned mask) const { return flags.test(mask); }
    int inState(unsigned mask) const { return state.test(mask); }
    GridActor** updateLink() { return this ? &nextUpdate : 0; }
    bool isLive() const { return !fn_800D2358(this, 0x4000) && active; }
    float timeLeft() const {
        return !timer ? (active ? 0.0f : -1.0f) : timer->remaining;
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
    GridActor** collisionLink() { return this ? &nextCollision : 0; }
    int has(unsigned mask) const { if (!(options & mask)) return 0; return 1; }
    const Sphere& position() const { return bounds; }
    signed char order() const { return type; }

    int hasCollision() const { if (!collision) return 0; return 1; }
    bool isSolid() const { return inState(0x80) && active && hasCollision(); }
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
struct Axis { int count; float low, high; };
struct ActorGrid {
    Axis x, z;
    GridActor** cells;
    float cellSize;
    float radius;
    unsigned char id;

    bool holds(float r) const { return r <= radius; }
    // Column and row of a point, limited to the grid.
    void locate(float px, float pz, int& column, int& row) const {
        column = (int)((px - x.low) / cellSize);
        row = (int)((pz - z.low) / cellSize);
        if (column < 0) column = 0;
        else if (column >= x.count) column = x.count - 1;
        if (row < 0) row = 0;
        else if (row >= z.count) row = z.count - 1;
    }
    GridActor** cell(int column, int row) const { return cells + (row * x.count + column); }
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
        return at(grid)->cells + (key & 0xffffff);
    }
};

extern "C" {
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
void fn_8023F99C(GridSet*, const GridAllocator&);
void fn_8023F57C(GridSet*, int);
void fn_8023F9C4(GridSet*);
void getWorldLimits(const Level*, Sphere*, Sphere*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
unsigned fn_8023F73C(const ActorGrid*, int, int);
void eraseCollision(GridActor**, GridActor*);
void pushCollision(GridActor**, GridActor*);
void eraseRender(GridActor**, GridActor*);
void pushRender(GridActor**, GridActor*);
void fn_8023F85C(GridActor**, GridActor*);
void fn_8023F8B8(GridActor**, GridActor*);
void fn_800D828C(GridSet*, const Sphere*, const Sphere*, float, float);
ActorGrid* GridForRadius__13CActorGridSetFf(const GridSet*, float);
void fn_800D8B18(GridSet*);

// CActorGrid::ListCollidingActors(CQuickVector<CActor*>&, const Intersection::CBox&, int) const
void fn_800D7084(const ActorGrid* grid, GridResults* results, const Box* box, unsigned mask) {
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
                if (actor->is(mask) && (actor->isSolid() || (actor->is(0x80) && actor->trigger))
                    && box->touches(actor->bounds))
                    results->add(actor);
            }
        }
    }
}

// CActorGrid::ListCollidingActors(CQuickVector<CActor*>&, const vector3&, int) const
void fn_800D739C(const ActorGrid* grid, GridResults* results, const Vector3* point, unsigned mask) {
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
                if (actor->is(mask) && (actor->isSolid() || (actor->is(0x80) && actor->trigger)))
                    results->add(actor);
            }
        }
    }
}

// CActorGrid::ListUpdatingActors
struct ActorStatistics { char field0[24]; int updateChecks; };
extern ActorStatistics lbl_8030A5F8;
extern void* _g_Game;
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_800D7630(const ActorGrid* grid, GridResults* results, const Vector3* point) {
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
                ++lbl_8030A5F8.updateChecks;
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
void fn_800D79A0(GridResults* results, GridActor* actor) {
    signed char order = actor->order();
    bool done = false;
    GridActor** it = results->first;
    while (it != results->last) {
        GridActor* other = *it;
        signed char otherOrder = other->order();
        if (order < otherOrder) {
            insertAt(results, it, actor);
            done = true;
        } else if (order == otherOrder) {
            if (isSpecial(order)) {
                GridActor** at = it;
                while (it != results->last && isSpecial((*it)->order()) && !done) {
                    if (sortsBefore(actor, *it)) {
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
        if (done) break;
    }
    if (!done) append(results, actor);
}
// Not written yet: the next three functions.
// CActorGrid::ListNearPortalRenderingActors
void fn_800D7B8C() {}
// CActorGrid::ListFarPortalRenderingActors
void fn_800D7F0C() {}
// CActorGridSet::Make
void fn_800D828C(GridSet*, const Sphere*, const Sphere*, float, float) {}

static inline unsigned keyFor(const ActorGrid* grid, const Sphere& bounds) {
    int column, row;
    grid->locate(bounds.x, bounds.z, column, row);
    unsigned number = grid->id << 24;
    return number | fn_8023F73C(grid, column, row);
}

void AddActor__20CActorCollisionGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, int& entry) {
    if (grids->level) {
        const Sphere& bounds = actor->bounds;
        int old = entry;
        ActorGrid* grid = GridForRadius__13CActorGridSetFf(grids, bounds.radius);
        int key = keyFor(grid, bounds);
        if (key != old) {
            if (old) eraseCollision(grids->cell(old), actor);
            pushCollision(grid->cells + (key & 0xffffff), actor);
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
            if (old) fn_8023F85C(grids->cell(old), actor);
            fn_8023F8B8(grid->cells + (key & 0xffffff), actor);
            entry = key;
        }
    }
}

void AddActor__17CActorRenderGridsFR6CActorRPCv(GridSet* grids, GridActor* actor, int& entry) {
    const int overflowKey = 0x7fffffff;
    int old = entry;
    int key;
    if ((unsigned char)actor->type >= 112 && (unsigned char)actor->type <= 118) {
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
            pushRender(grid->cells + (key & 0xffffff), actor);
        }
        entry = key;
    }
}

GridSet* fn_800D8A10(GridSet* grids) {
    fn_8023F99C(grids, GridAllocator());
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
        fn_8023F9C4(grids);
        destroy(grid);
    }
}

// CActorGridSet::~CActorGridSet
void fn_800D8ACC(GridSet* grids, int flags) {
    fn_800D8B18(grids);
    fn_8023F57C(grids, 2);
    if (flags & 1) __builtin_delete(grids);
}

// CActorGridSet::Clear
void fn_800D8B18(GridSet* grids) { clear(grids); }

// CActorGridSet::Setup
void fn_800D8B98(GridSet* grids, Level* level, float radius, float growth, const char*) {
    grids->level = level;
    clear(grids);
    if (grids->level) {
        Sphere low, high;
        getWorldLimits(grids->level, &low, &high);
        // Retail compares the X size with itself.
        float size = *max__H1Zf_5x_stdRCX01T1_RCX01(high.x - low.x, high.x - low.x);
        fn_800D828C(grids, &low, &high, radius * (float)((int)(size / 1000.0f) + 1), growth);
    }
}
}
