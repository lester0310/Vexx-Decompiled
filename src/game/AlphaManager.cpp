// Alpha manager, 0x800F3958 - 0x800F413C.
// INFERRED: the file name, from the class.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026A690[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A6BC[] = "OS HALTED in DebugHalt()\n";
}
class CAlphaManager { public: void SetBlinkingStatus(int status); };
extern "C" {
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
extern "C" {
void SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
void* __nwa__FUi(unsigned);
}
struct ByteColor { unsigned char r, g, b, a; ByteColor() {} ByteColor(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { a = w; b = z; g = y; r = x; } void set(int x, int y, int z, int w) { a = w; r = x; g = y; b = z; } void setRgba(unsigned char x, unsigned char y, unsigned char z, unsigned char w) { r = x; g = y; b = z; a = w; } void fromFloats(float x, float y, float z, float w) { r = (int)(x * 255.0f); g = (int)(y * 255.0f); b = (int)(z * 255.0f); a = (int)(w * 255.0f); } ByteColor(unsigned char x, unsigned char y, unsigned char z, unsigned char w, void*) { r = x; g = y; b = z; a = w; } };
struct AlphaTri { char field0[4]; char points[96]; char normals[52]; int matrix; };
struct AlphaEntry { AlphaTri* tri; int fields[2]; float depth; };
struct MatrixData { float rows[4][4]; };
extern "C" {
void DRAW_SetL2W__FPC7matrix4PC7matrix4(const MatrixData*, int);
void DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(int, const void*, const void*, const void*, const void*);
int x_printf__FPCce(const char*, ...);
extern const char __vt__7CWidget[], __vt__13CAlphaManager[];
}
// The alpha manager sorts transparent triangles and draws them.
struct AlphaManager {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixData matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    virtual void systemDraw(const MatrixData& view);
};
struct AlphaState {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixData matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    const void* methods;
};
struct MatrixObject { float rows[4][4]; MatrixObject() {} };
struct AlphaObject {
    int count, matrixCount, blinking, highest;
    AlphaEntry entries[2048];
    MatrixObject matrices[256];
    int *order, *scratch, *depths;
    int depth, level;
    int savedCount[2], savedMatrixCount[2];
    virtual void systemDraw(const MatrixData& view);
    AlphaObject();
};
struct SortEntry { int depth, index; };
struct DepthEntry { int depth, index; };
struct AlphaSource { char field0[136]; Vector3 center; };

extern const char lbl_8026A6D8[] = "WARNING: TOO MANY ALPHA TRIANGLES IN THIS SCENE. SOME WILL BE DROPPED\n";

// 0x800F3958 CAlphaManager::CAlphaManager
AlphaObject::AlphaObject() : count(0), matrixCount(0), blinking(0), highest(0) {
    order = (int*)__nwa__FUi(16384);
    scratch = (int*)__nwa__FUi(8192);
    depths = (int*)__nwa__FUi(65536);
    depth = 0;
    level = 0;
    savedCount[level] = count;
    savedMatrixCount[level] = matrixCount;
}
// The alpha manager of the game. INFERRED: `level_tail` passes it to Push__13CAlphaManagerFv, and it stands between the data of the neighbour units.
AlphaState* g_pAlphaManager;

extern "C" {

// 0x800F3A08 fn_800F3A08
void fn_800F3A08(AlphaState* self, SortEntry* entries, int count) {
    int counts[8];
    int i, next, shift = 0;
    for (i = 0; i < count; ++i) ((SortEntry**)self->scratch)[i] = entries++;
    int digit;
    for (int pass = 0; pass <= 7; ++pass) {
        for (digit = 0; digit < 8; ++digit) counts[digit] = 0;
        for (i = 0; i < count; ++i) {
            SortEntry* entry = ((SortEntry**)self->scratch)[i];
            digit = (entry->depth >> shift) & 7;
            ((SortEntry**)self->depths)[digit * 2048 + counts[digit]] = entry;
            ++counts[digit];
        }
        next = 0;
        for (digit = 7; digit >= 0; --digit)
            for (i = 0; i < counts[digit]; ++i) ((SortEntry**)self->scratch)[next++] = ((SortEntry**)self->depths)[digit * 2048 + i];
        shift += 3;
    }
}

// 0x800F3B58 CAlphaManager::Sort
static inline void multiply(MatrixData& out, const MatrixData& a, const MatrixData& b) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out.rows[i][j] = b.rows[0][j] * a.rows[i][0] + b.rows[1][j] * a.rows[i][1] + b.rows[2][j] * a.rows[i][2] + b.rows[3][j] * a.rows[i][3];
}
static inline void multiplyRows(MatrixData& out, const MatrixData& a, const MatrixData& b) {
    for (int i = 0; i < 4; ++i) {
        out.rows[i][0] = b.rows[0][0] * a.rows[i][0] + b.rows[1][0] * a.rows[i][1] + b.rows[2][0] * a.rows[i][2] + b.rows[3][0] * a.rows[i][3];
        out.rows[i][1] = b.rows[0][1] * a.rows[i][0] + b.rows[1][1] * a.rows[i][1] + b.rows[2][1] * a.rows[i][2] + b.rows[3][1] * a.rows[i][3];
        out.rows[i][2] = b.rows[0][2] * a.rows[i][0] + b.rows[1][2] * a.rows[i][1] + b.rows[2][2] * a.rows[i][2] + b.rows[3][2] * a.rows[i][3];
        out.rows[i][3] = b.rows[0][3] * a.rows[i][0] + b.rows[1][3] * a.rows[i][1] + b.rows[2][3] * a.rows[i][2] + b.rows[3][3] * a.rows[i][3];
    }
}
void fn_800F3B58(AlphaManager* self, const MatrixData& view) {
    SMEM_StackPushMarker__Fv();
    MatrixData* matrices = (MatrixData*)SMEM_StackAlloc__Fi(self->matrixCount * sizeof(MatrixData));
    for (int i = self->savedMatrixCount[self->level]; i < self->matrixCount; ++i) multiplyRows(matrices[i], self->matrices[i], view);
    for (int i = self->savedCount[self->level]; i < self->count; ++i) {
        ((DepthEntry*)self->order)[i - self->savedCount[self->level]].index = i;
        const Vector3& center = ((AlphaSource*)self->entries[i].tri)->center;
        const MatrixData& matrix = matrices[self->entries[i].fields[0]];
        ((DepthEntry*)self->order)[i - self->savedCount[self->level]].depth = (int)((matrix.rows[0][2] * center.x + matrix.rows[1][2] * center.y + matrix.rows[2][2] * center.z + matrix.rows[3][2]) * 10000.0f + 1.0e7f);
    }
    SMEM_StackPopToMarker__Fv();
    fn_800F3A08((AlphaState*)self, (SortEntry*)self->order, self->count - self->savedCount[self->level]);
}

// 0x800F3DD0 Push__13CAlphaManagerFv
void Push__13CAlphaManagerFv(AlphaState* self) {
    if (++self->depth <= 1) {
        self->level = self->depth;
        self->savedCount[self->level] = self->count;
        self->savedMatrixCount[self->level] = self->matrixCount;
    }
}

// 0x800F3E14 Pop__13CAlphaManagerFv
void Pop__13CAlphaManagerFv(AlphaState* self) {
    if (self->depth > 0) {
        --self->depth;
        if (self->depth <= 1) self->level = self->depth;
    }
}

// 0x800F3E3C CAlphaManager::~CAlphaManager
void __dt__13CAlphaManagerFv(AlphaState* self, int flags) {
    self->methods = __vt__13CAlphaManager;
    if (self->depths) __builtin_vec_delete(self->depths);
    if (self->order) __builtin_vec_delete(self->order);
    if (self->scratch) __builtin_vec_delete(self->scratch);
    if (flags & 1) __builtin_delete(self);
}
}

// 0x800F3EB8 CAlphaManager::SetBlinkingStatus
void CAlphaManager::SetBlinkingStatus(int status) {
    reinterpret_cast<int*>(this)[2] = status;
}
extern "C" {

// 0x800F3EC0 CAlphaManager::AddAlphaTris
void AddAlphaTris__13CAlphaManagerFP8AlphaTriiiif(AlphaState* self, AlphaTri* tris, int a, int count, int b, float depth) {
    if (count + self->count < 2048) {
        for (int i = 0; i < count; ++i) {
            AlphaEntry& entry = self->entries[self->count];
            entry.tri = tris++;
            entry.fields[0] = a;
            entry.fields[1] = b;
            entry.depth = depth;
            ++self->count;
        }
    } else x_printf__FPCce(lbl_8026A6D8);
}

// 0x800F3F40 CAlphaManager::Render
void fn_800F3B58(AlphaManager* self, const MatrixData& view);
void Render__13CAlphaManagerFRC7matrix4(AlphaManager* self, const MatrixData& view) {
    if (self->count > self->highest) self->highest = self->count;
    fn_800F3B58(self, view);
    self->systemDraw(view);
    self->count = self->savedCount[self->level];
    self->matrixCount = self->savedMatrixCount[self->level];
}

// 0x800F3FD4 CAlphaManager::AddMatrix
int RegisterMatrixForUse__13CAlphaManagerFPC7matrix4(AlphaState* self, const MatrixData& matrix) {
    int index = self->matrixCount;
    if (index > 255) return 0;
    self->matrices[index] = matrix;
    ++self->matrixCount;
    return index;
}

// 0x800F4070 CAlphaManager::SystemDraw
void SystemDraw__13CAlphaManagerFRC7matrix4(AlphaState* self) {
    int matrix = -1;
    for (int i = self->savedCount[self->level]; i < self->count; ++i) {
        AlphaTri* tri = self->entries[self->order[i * 2 + 1]].tri;
        if (matrix != tri->matrix) {
            matrix = tri->matrix;
            DRAW_SetL2W__FPC7matrix4PC7matrix4(&self->matrices[matrix], 0);
        }
        DRAW_Triangles__FiPC7vector3PC5colorPC7vector2PC7vector3(3, tri->field0 + 4, tri->field0 + 40, tri->field0 + 52, tri->field0 + 100);
    }
    DRAW_SetL2W__FPC7matrix4PC7matrix4(0, 0);
}
}
