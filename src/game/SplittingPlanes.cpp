// Splitting plane data and lookup
// INFERRED: the file name, from the class.
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026B028[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B054[] = "OS HALTED in DebugHalt()\n";

struct Plane {
    char* name;
    float x, y, z, distance;
    int frontCount, backCount;
    int* front;
    int* back;
};

struct CSplittingPlanes {
    int count;
    Plane* planes;
    static CSplittingPlanes* Load(void*);
};

extern "C" {
extern const char lbl_8026B070[], lbl_8026B078[], lbl_8026B080[], lbl_8026B090[];
extern const float lbl_8026B0D4;
extern char* m_EmptyData__Q25x_std6string;
void* __nw__FUi(unsigned);
void* __nwa__FUi(unsigned);
void __builtin_vec_delete(void*);
void __builtin_delete(void*);
int seekChunk__3IffFPCci(void*, const char*, int);
void exitChunk__3IffFv(void*);
void readS32__3IffFPii(void*, int*, int);
void readF32__3IffFPfi(void*, float*, int);
void readString__3IffFPci(void*, char*, int);
void x_printf__FPCce(const char*, ...);
void x_memset__FPvii(void*, int, int);
void __ct__Q25x_std6stringFPCc(char**, const char*);
void __as__Q25x_std6stringFPCc(char**, const char*);
void Delete__Q25x_std6stringFv(char**);
int x_strcmp__FPCcT0(const char*, const char*);
void SetName__Q216CSplittingPlanes5PlaneFPCc(Plane*, const char*);
}

static inline void allocateSide(int*& side, int& count, int size) {
    if (side) __builtin_vec_delete(side);
    count = size;
    if (size > 0) {
        side = static_cast<int*>(__nwa__FUi(size * sizeof(int)));
        x_memset__FPvii(side, 0, count * sizeof(int));
    } else {
        side = 0;
    }
}

static inline void seek(void* iff, const char* chunk) {
    seekChunk__3IffFPCci(iff, chunk, 1);
}

static inline void seekPlane(void* iff) {
    seekChunk__3IffFPCci(iff, lbl_8026B078, 1);
}

CSplittingPlanes* CSplittingPlanes::Load(void* iff) {
    char name[1024];
    int version, count, length;
    float x, y, z, distance;
    int front, back, value;
    CSplittingPlanes* result = static_cast<CSplittingPlanes*>(__nw__FUi(sizeof(CSplittingPlanes)));
    result->count = 0;
    result->planes = 0;
    seek(iff, lbl_8026B070);
    readS32__3IffFPii(iff, &version, 1);
    readS32__3IffFPii(iff, &count, 1);
    exitChunk__3IffFv(iff);
    unsigned n = count;
    result->count = n;
    char* allocation = static_cast<char*>(__nwa__FUi(n * sizeof(Plane) + 8));
    Plane* planes = reinterpret_cast<Plane*>(allocation + 8);
    reinterpret_cast<unsigned*>(planes)[-2] = n;
    Plane* cursor = planes;
    for (unsigned j = n; j--; ++cursor) {
        __ct__Q25x_std6stringFPCc(&cursor->name, 0);
        cursor->x = lbl_8026B0D4;
        cursor->y = lbl_8026B0D4;
        cursor->z = lbl_8026B0D4;
        cursor->distance = lbl_8026B0D4;
        cursor->frontCount = 0;
        cursor->backCount = 0;
        cursor->front = 0;
        cursor->back = 0;
    }
    int limit = count;
    result->planes = planes;
    for (int i = 0; i < limit; ++i, limit = count) {
        seekPlane(iff);
        readS32__3IffFPii(iff, &length, 1);
        readString__3IffFPci(iff, name, length);
        readF32__3IffFPfi(iff, &x, 1);
        readF32__3IffFPfi(iff, &y, 1);
        readF32__3IffFPfi(iff, &z, 1);
        readF32__3IffFPfi(iff, &distance, 1);
        readS32__3IffFPii(iff, &front, 1);
        readS32__3IffFPii(iff, &back, 1);
        x_printf__FPCce(lbl_8026B080, name);
        if (!front || !back) x_printf__FPCce(lbl_8026B090, name);
        Plane* plane = &result->planes[i];
        SetName__Q216CSplittingPlanes5PlaneFPCc(plane, name);
        float a = x, b = y, c = z, d = distance;
        plane->x = a;
        plane->y = b;
        plane->z = c;
        plane->distance = d;
        allocateSide(plane->front, plane->frontCount, front);
        for (int j = 0; j < front; ++j) {
            readS32__3IffFPii(iff, &value, 1);
            int index = value;
            if (j >= 0 && j < plane->frontCount) plane->front[j] = index;
        }
        allocateSide(plane->back, plane->backCount, back);
        for (int j = 0; j < back; ++j) {
            readS32__3IffFPii(iff, &value, 1);
            int index = value;
            if (j >= 0 && j < plane->backCount) plane->back[j] = index;
        }
        exitChunk__3IffFv(iff);
    }
    return result;
}

extern "C" {
void SetName__Q216CSplittingPlanes5PlaneFPCc(Plane* plane, const char* name) {
    __as__Q25x_std6stringFPCc(&plane->name, name);
}

Plane* GetPlaneByName__16CSplittingPlanesCFPCc(CSplittingPlanes* self, const char* name) {
    int i = 0;
    while (i < self->count && x_strcmp__FPCcT0(self->planes[i].name, name)) ++i;
    if (i < self->count) return &self->planes[i];
    return 0;
}

void __dt__16CSplittingPlanesFv(CSplittingPlanes* self, int flags) {
    if (self->planes) {
        Plane* cursor = self->planes + reinterpret_cast<unsigned*>(self->planes)[-2];
        while (self->planes != cursor) {
            --cursor;
            if (cursor->front) {
                __builtin_vec_delete(cursor->front);
                cursor->front = 0;
            }
            if (cursor->back) {
                __builtin_vec_delete(cursor->back);
                cursor->back = 0;
            }
            if (cursor->name != m_EmptyData__Q25x_std6string)
                Delete__Q25x_std6stringFv(&cursor->name);
        }
        __builtin_vec_delete(reinterpret_cast<char*>(self->planes) - 8);
    }
    self->planes = 0;
    if (flags & 1) __builtin_delete(self);
}
}

// The constants of this file
extern "C" {
extern const char lbl_8026B070[] = "INFO";
extern const char lbl_8026B078[] = "PLAN";
extern const char lbl_8026B080[] = "PLANE: '%s'\n";
extern const char lbl_8026B090[] = "PLANE: WARNING! Actor has broken splitting planes, recompile it\n";
extern const float lbl_8026B0D4 = 0.0f;
}
