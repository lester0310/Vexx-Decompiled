// Vexx (GJXP51) - Anim::CSkeleton and Anim::CSkeletonStream: 0x800F413C - 0x800F9464
// Owns .rodata 0x8026A798-0x8026A9E8, so the constants and strings must stay literals.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026A728[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026A754[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026A770[] = "Filename not saved in release builds.";
}
extern "C" {
void __builtin_delete(void*);
void __builtin_vec_delete(void*);
}
struct IffChunk { const char* name; };
float x_sqrt__Ff(float) __asm__("x_sqrt__Ff");
struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    float length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    void scale(float s) { x *= s; y *= s; z *= s; }
    Vector3 cross(const Vector3& b) const { return Vector3(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x); }
    Vector3 operator+(const Vector3& b) const { return Vector3(x + b.x, y + b.y, z + b.z); }
    Vector3& operator+=(const Vector3& b) { x += b.x; y += b.y; z += b.z; return *this; }
    void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
extern "C" {
void __ct__29AnimPtr_Q24Anim11CQuaternion_Fv(void*);
void __ct__11AnimPtr_Uc_Fv(void*);
void __dt__11AnimPtr_Uc_Fv(void*, int);
void __dt__29AnimPtr_Q24Anim11CQuaternion_Fv(void*, int);
int GetNextUniqueID__Q221UncompressedAnimation6CCacheFv(int);
void GCNFreeSPUMemory__FP6VAGMEM(void*);
void SMEM_StackPushMarker__Fv();
void* SMEM_StackAlloc__Fi(int);
void SMEM_StackPopToMarker__Fv();
void GCNCopyFromSPUMemory__FPvPvUi(void*, const void*, int);
void Log__FPCce(const char*, ...);
int x_printf__FPCce(const char*, ...);
void x_memcpy_pointer(void*, const void*, int);
}
struct Matrix16;
struct Quaternion {
    float x, y, z, w;
    Quaternion(const Matrix16& m) { setMatrix(m); }
    void setMatrix(const Matrix16& m) __asm__("SetMatrix__10quaternionFRC7matrix4");
    void set(const Matrix16& m) { setMatrix(m); }
    Quaternion() {}
    Quaternion(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    inline void normalize();
};
struct ShortQuaternion { short x, y, z, w; ShortQuaternion() {} };
struct Matrix16 {
    float m[16];
    inline void setRotation(const Quaternion& q);
    inline void translate(const Vector3& v);
    inline void invert();
    void addTranslation(const Vector3& v) { m[12] += v.x; m[13] += v.y; m[14] += v.z; }
    void setTranslation(const Vector3& v) { m[12] = v.x; m[13] = v.y; m[14] = v.z; }
    void scale(const Vector3& s) {
        m[0] *= s.x; m[1] *= s.y; m[2] *= s.z;
        m[4] *= s.x; m[5] *= s.y; m[6] *= s.z;
        m[8] *= s.x; m[9] *= s.y; m[10] *= s.z;
        m[12] *= s.x; m[13] *= s.y; m[14] *= s.z;
    }
    inline Vector3 transform(const Vector3& v) const;
};
struct Bone {
    unsigned name;
    short parent, flags, sibling, child;
    int pad;
    Vector3 offset;
    int pad2;
    Matrix16 inverseBind;
    ~Bone() {}
    const Matrix16& getInverseBind() const { return inverseBind; }
    Bone() { name = 0; parent = -1; flags = 0; sibling = -1; child = -1; }
};
struct MemoryPool {
    char field0[20];
    virtual void method8();
    virtual void* allocate(unsigned size, const char* file, int line);
    virtual void release(void* handle);
    virtual void method32();
    virtual void* resolve(void* handle);
};
struct AnimResourceManager { char field0[40]; MemoryPool* pool; };
struct Skeleton { int count; void* bones; int streams; void* handles; };
struct StreamData {
    int field0;
    float time, speed, rate;
    int mode;
    short field20, first, second, field26;
    float fraction, blend;
};
struct UncompressedFrame { Quaternion* rotations; Vector3* translations; UncompressedFrame() : rotations(0), translations(0) {} };
struct PoolBlock { void* handle; int size; PoolBlock() {} PoolBlock(void* h, int n) : handle(h), size(n) {} };
struct CacheMissInfo { PoolBlock rotations, translations; };
struct BitInStream {
    int position, remaining, field8;
    unsigned char* at;
    int field10[2];
    int peek(int bits) const {
        switch ((unsigned)(bits + position) / 8) {
        case 0: return at[0];
        case 1: return at[0] | at[1] << 8;
        case 2: return at[0] | at[1] << 8 | at[2] << 16;
        default: return 0;
        }
    }
    int peek4() const {
        switch ((unsigned)(position + 4) / 8) {
        case 0: return at[0];
        case 1: return at[0] | at[1] << 8;
        default: return 0;
        }
    }
    void skip(int bits) {
        int end = bits + position;
        at += end >> 3;
        position = end & 7;
        remaining -= bits;
        position &= 7;
    }
    int read(int bits, int mask) {
        int value = peek(bits) >> position & mask;
        skip(bits);
        return value;
    }
    int read4() {
        int value = peek4() >> position & 15;
        skip(4);
        return value;
    }
    int read3() {
        int value = peek(3) >> position & 7;
        skip(3);
        return value;
    }
};
extern int gUncompressedAnimationCache;
extern "C" {
extern MemoryPool* m_MemoryManager__11CMeshLoader;
extern AnimResourceManager* _gAnimResourceManager;
int s_nAnimsLoaded_1612 = 0;
extern const char g_kSkelId__4Anim[], g_kBonesId__4Anim[], g_kBlockByteIndex__4Anim[];
extern const char g_kAnimId__4Anim[], g_kTypeId__4Anim[], g_kVersionId__4Anim[], g_kDateId__4Anim[], g_kHdrId__4Anim[], g_kStreamId__4Anim[], g_kDofId__4Anim[];
int seekForm__3IffFPCci(IffChunk&, const char*, int);
int seekChunk__3IffFPCci(IffChunk&, const char*, int);
void exitChunk__3IffFv(IffChunk&);
void exitForm__3IffPointer(IffChunk&);
void readF32__3IffFPfi(IffChunk&, float*, int);
void readS32__3IffFPii(IffChunk&, int*, int);
void readU8__3IffFPUci(IffChunk&, void*, int);
void readMisc__3IffFPvi(IffChunk&, void*, int);
void readU32__3IffFPUii(IffChunk&, unsigned*, int);
void readS16__3IffFPsi(IffChunk&, short*, int);
int empty__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___CFv(const MemoryPool*);
unsigned* top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(MemoryPool*);
void* GCNAllocateSPUMemory__Fii(int size, int, const char* name, int);
void GCNCopyToSPUMemory__FPvPvUii(const void* from, void* to, int size, int);
BitInStream* __ct__12CBitInStreamFPCUci(BitInStream*, const void*, int bits);
}
inline void* operator new(unsigned, void* at) { return at; }
struct OwnedPointer { void* pointer; ~OwnedPointer() { if (pointer) __builtin_vec_delete(pointer); pointer = 0; } };
template<class T> inline void destroyArray(MemoryPool* pool, void* handle, unsigned count) {
    if (handle) {
        T* items = (T*)pool->resolve(handle);
        for (; count > 0; --count) items[count - 1].~T();
        pool->release(handle);
    }
}
inline void destroyPointers(MemoryPool* pool, void* handle, unsigned count) {
    if (handle) {
        OwnedPointer* items = (OwnedPointer*)pool->resolve(handle);
        for (; count > 0; --count) { OwnedPointer& it = items[count - 1]; if (it.pointer) __builtin_vec_delete(it.pointer); it.pointer = 0; }
        pool->release(handle);
    }
}
template<class T> inline void* createArray(MemoryPool* pool, unsigned count, const char* file, int line) {
    unsigned size = count * sizeof(T);
    void* handle = pool->allocate(size, file, line);
    if (!empty__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___CFv(pool)) *top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(pool) += size;
    T* items = (T*)pool->resolve(handle);
    for (unsigned i = 0; i < count; ++i) new (&items[i]) T;
    return handle;
}
template<class T> struct CacheArray {
    void* handle;
    int count;
    void allocate(unsigned size) {
        void* items = createArray<T>(_gAnimResourceManager->pool, size, "C:/Projects/NewTech/Shared/World/anim.h", 98);
        handle = items;
        count = size;
    }
    T* at(int i) const { if (count == -1) return (T*)handle + i; return (T*)_gAnimResourceManager->pool->resolve(handle) + i; }
    T* get() const { if (count == -1) return (T*)handle; return (T*)_gAnimResourceManager->pool->resolve(handle); }
};
struct SkeletonStream {
    int flags, bones, field8, frames;
    void* rotations;
    void* blocks;
    unsigned char ownsData;
    void* translations;
    CacheArray<short> translationIndex;
    short translated;
    CacheArray<int> blockOffsets;
    unsigned char* tracks;
    float rotationScale, translationScale;
    short blockFrames, compressed;
    int blockSize, id;
    float duration;
    int rate, format;
    bool onlyRootMoves() const { bool only = false; if (flags & 1) only = true; return only; }
};
inline void* alignDown(const void* p) { return (void*)((unsigned)p & ~31); }
inline void* alignUp(const void* p) { return (void*)(((unsigned)p + 31) & ~31); }
inline int alignUp(int size) { return (size + 31) & ~31; }
inline const char* alignedSource(const char* p) { if (p != alignUp(p)) return (const char*)alignDown(p - 1); return p; }
inline float absolute(float a) { if (a < 0.0f) a = -a; return a; }
inline void Quaternion::normalize() {
    float square = x * x + y * y + z * z + w * w;
    float scale = 2.043719f - square * 1.611413f + square * 0.56835127f * square;
    set(x * scale, y * scale, z * scale, w * scale);
}
struct AlignedVector3 : Vector3 { float w; AlignedVector3() {} AlignedVector3(float a, float b, float c) : Vector3(a, b, c), w(0.0f) {} void clear() { x = y = z = w = 0.0f; } };
struct EvaluatedStream { Quaternion rotation; AlignedVector3 position; };
// Rotation and position of a bone, as separate values
struct BoneTransform {
    Quaternion rotation;
    float x, y, z, w;
    void set(const Quaternion& q, const Vector3& v) { rotation = q; x = v.x; y = v.y; z = v.z; w = 1.0f; }
};
extern "C" Matrix16 __ml__FRC7matrix4RC7matrix4(const Matrix16& a, const Matrix16& b);
inline Matrix16 operator*(const Matrix16& a, const Matrix16& b) { return __ml__FRC7matrix4RC7matrix4(a, b); }
inline Quaternion operator*(const Quaternion& a, const Quaternion& b) {
    Quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}
inline Vector3 operator*(const Quaternion& q, const Vector3& v) {
    Vector3 axis(q.x, q.y, q.z);
    Vector3 once, twice;
    once = axis.cross(v);
    twice = axis.cross(once);
    once.scale(2.0f * q.w);
    twice.scale(2.0f);
    axis = v + once;
    axis += twice;
    return axis;
}
inline void blendLinear(Vector3& out, const Vector3& a, const Vector3& b, float t) { out.set(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z + t * (b.z - a.z)); }
inline void blendLinear(AlignedVector3& out, const AlignedVector3& a, const AlignedVector3& b, float t) {
    out.x = a.x + t * (b.x - a.x);
    out.y = a.y + t * (b.y - a.y);
    out.z = a.z + t * (b.z - a.z);
    out.w = 0.0f;
}
inline void blend(Quaternion& out, const Quaternion& a, const Quaternion& b, float t) {
    if (a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w < 0.0f)
    {
        out.x = a.x + t * (-b.x - a.x);
        out.y = a.y + t * (-b.y - a.y);
        out.z = a.z + t * (-b.z - a.z);
        out.w = a.w + t * (-b.w - a.w);
    } else {
        out.x = a.x + t * (b.x - a.x);
        out.y = a.y + t * (b.y - a.y);
        out.z = a.z + t * (b.z - a.z);
        out.w = a.w + t * (b.w - a.w);
    }
}
inline void blendSpherical(Quaternion& out, const Quaternion& a, const Quaternion& b, float t) {
    blend(out, a, b, t);
    out.normalize();
}
inline void Matrix16::setRotation(const Quaternion& q) {
    float x2 = q.x + q.x, y2 = q.y + q.y, z2 = q.z + q.z;
    float wx = x2 * q.w, wy = y2 * q.w, wz = z2 * q.w;
    float xx = x2 * q.x, xy = y2 * q.x, xz = z2 * q.x;
    float yy = y2 * q.y, yz = z2 * q.y, zz = z2 * q.z;
    m[0] = 1.0f - (yy + zz);
    m[4] = xy - wz;
    m[8] = xz + wy;
    m[1] = xy + wz;
    m[5] = 1.0f - (xx + zz);
    m[9] = yz - wx;
    m[2] = xz - wy;
    m[6] = yz + wx;
    m[10] = 1.0f - (xx + yy);
    m[3] = m[7] = m[11] = 0.0f;
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
}
inline void Matrix16::translate(const Vector3& v) {
    m[12] = m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12];
    m[13] = m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13];
    m[14] = m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14];
    m[15] = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];
}
inline Vector3 Matrix16::transform(const Vector3& v) const {
    return Vector3(m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12], m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13], m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]);
}
inline void Matrix16::invert() {
    Matrix16 c = *this;
    float xx = m[5] * m[10] - m[6] * m[9];
    float xy = m[4] * m[10] - m[6] * m[8];
    float xz = m[4] * m[9] - m[5] * m[8];
    float determinant = m[0] * xx - m[1] * xy + m[2] * xz;
    if (!(absolute(determinant) < 0.0001f)) {
        determinant = 1.0f / determinant;
        m[0] = determinant * xx;
        m[1] = -determinant * (c.m[1] * c.m[10] - c.m[2] * c.m[9]);
        m[2] = determinant * (c.m[1] * c.m[6] - c.m[2] * c.m[5]);
        m[3] = 0.0f;
        m[4] = -determinant * xy;
        m[5] = determinant * (c.m[0] * c.m[10] - c.m[2] * c.m[8]);
        m[6] = -determinant * (c.m[0] * c.m[6] - c.m[2] * c.m[4]);
        m[7] = 0.0f;
        m[8] = determinant * xz;
        m[9] = -determinant * (c.m[0] * c.m[9] - c.m[1] * c.m[8]);
        m[10] = determinant * (c.m[0] * c.m[5] - c.m[1] * c.m[4]);
        m[11] = 0.0f;
        m[12] = -(c.m[12] * m[0] + c.m[13] * m[4] + c.m[14] * m[8]);
        m[13] = -(c.m[12] * m[1] + c.m[13] * m[5] + c.m[14] * m[9]);
        m[14] = -(c.m[12] * m[2] + c.m[13] * m[6] + c.m[14] * m[10]);
        m[15] = 1.0f;
    }
}
// A callback that replaces the matrix of a bone
struct BoneCallback {
    int active, field4;
    void* data;
    const Matrix16& (*function)(const Matrix16& parent, Matrix16& local, const Vector3& offset, int bone, void* data);
};
// out = a * b for affine matrices, row by row, with paired singles; out can be a or b. Approved assembly, see docs/asm-exceptions.md.
// A port needs a plain loop: out.m[4 * r + c] = a.m[c] * b.m[4 * r] + a.m[4 + c] * b.m[4 * r + 1] + a.m[8 + c] * b.m[4 * r + 2] (+ a.m[12 + c] in row 3).
inline void multiply(Matrix16& out, const Matrix16& a, const Matrix16& b) {
    const Matrix16* pb = &b;
    __asm__ __volatile__(
        "li 0,0\n"
        "mtspr 919,0\n"
        "psq_l 4,0(%0),0,7\n"
        "psq_l 5,8(%0),1,7\n"
        "psq_l 6,0(%1),0,7\n"
        "psq_l 7,8(%1),1,7\n"
        "ps_muls0 0,6,4\n"
        "psq_l 8,16(%1),0,7\n"
        "ps_muls0 1,7,4\n"
        "psq_l 9,24(%1),1,7\n"
        "ps_madds1 0,8,4,0\n"
        "psq_l 10,32(%1),0,7\n"
        "ps_madds1 1,9,4,1\n"
        "psq_l 11,40(%1),1,7\n"
        "ps_madds0 0,10,5,0\n"
        "psq_l 12,16(%0),0,7\n"
        "ps_madds0 1,11,5,1\n"
        "psq_st 0,0(%2),0,7\n"
        "ps_muls0 2,6,12\n"
        "psq_st 1,8(%2),1,7\n"
        "ps_muls0 3,7,12\n"
        "psq_l 13,24(%0),1,7\n"
        "ps_madds1 2,8,12,2\n"
        "psq_l 4,32(%0),0,7\n"
        "ps_madds1 3,9,12,3\n"
        "psq_l 5,40(%0),1,7\n"
        "ps_madds0 2,10,13,2\n"
        "ps_muls0 0,6,4\n"
        "psq_st 2,16(%2),0,7\n"
        "ps_madds0 3,11,13,3\n"
        "ps_muls0 1,7,4\n"
        "psq_st 3,24(%2),1,7\n"
        "ps_madds1 0,8,4,0\n"
        "ps_madds1 1,9,4,1\n"
        "psq_l 2,48(%1),0,7\n"
        "ps_madds0 0,10,5,0\n"
        "psq_l 12,48(%0),0,7\n"
        "ps_madds0 1,11,5,1\n"
        "psq_l 3,56(%1),1,7\n"
        "ps_madds0 2,6,12,2\n"
        "psq_l 13,56(%0),1,7\n"
        "ps_madds0 3,7,12,3\n"
        "ps_madds1 2,8,12,2\n"
        "psq_st 0,32(%2),0,7\n"
        "ps_madds1 3,9,12,3\n"
        "ps_madds0 2,10,13,2\n"
        "psq_st 1,40(%2),1,7\n"
        "psq_st 2,48(%2),0,7\n"
        "ps_madds0 3,11,13,3\n"
        "psq_st 3,56(%2),1,7"
        : : "b"(pb), "b"(&a), "b"(&out) : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13");
}
inline void readCompressed(void* const to, const char* from, const int size) {
    const char* aligned = alignedSource(from);
    int offset = from - aligned;
    char* buffer = new char[alignUp(size + offset)];
    GCNCopyFromSPUMemory__FPvPvUi(buffer, aligned, 32);
    x_memcpy_pointer(to, buffer + offset, size);
    delete[] buffer;
}
extern "C" {
int LoadPackedDOF__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file);
int LoadUnpackedDOF__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file);
int DecompressBlock__19AnimationCompressorFR12CBitInStreamiiiffPCUcP10quaternionP7vector3(BitInStream&, int bones, int translated, int frames, float, float, const unsigned char* tracks, Quaternion*, Vector3*);
void CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
void GetUncompressedFrame__Q221UncompressedAnimation6CCacheCFUiiiiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPvRQ221UncompressedAnimation18CUncompressedFrame(int manager, int id, int block, int frame, int bones, int translated, void (*miss)(SkeletonStream*, int, MemoryPool&, CacheMissInfo&), const SkeletonStream*, UncompressedFrame&);
int GetAnimationID__Q24Anim15CSkeletonStreamCFv(const SkeletonStream* self);
int GetBlockTranslationBufferSize__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int block);
int GetBlockRotationBufferSize__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int block);

Quaternion* GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int frame);
void GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(const SkeletonStream* self, int bone, int frame, Quaternion& result);
void GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(const SkeletonStream* self, int bone, int frame, Vector3& result);

// 0x800F413C Anim::CSkeleton::~CSkeleton
void __dt__Q24Anim9CSkeletonFv(Skeleton* self, int flags) {
    destroyArray<Bone>(m_MemoryManager__11CMeshLoader, self->bones, self->count);
    destroyPointers(m_MemoryManager__11CMeshLoader, self->handles, self->streams);
    if (flags & 1) __builtin_delete(self);
}

// 0x800F4260 Anim::CSkeleton::GetBindMatrix
void GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(const Skeleton* self, int bone, Matrix16& result) {
    const Bone* at = (const Bone*)m_MemoryManager__11CMeshLoader->resolve(self->bones);
    at += bone;
    result = at->getInverseBind();
    result.invert();
}

// 0x800F452C Anim::CSkeleton::Load
int Load__Q24Anim9CSkeletonFR3Iff(Skeleton* self, IffChunk& file) {
    float version;
    seekForm__3IffFPCci(file, g_kSkelId__4Anim, 0);
    seekChunk__3IffFPCci(file, g_kTypeId__4Anim, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, g_kVersionId__4Anim, 0);
    readF32__3IffFPfi(file, &version, 1);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, g_kDateId__4Anim, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, g_kHdrId__4Anim, 0);
    readS32__3IffFPii(file, &self->count, 1);
    exitChunk__3IffFv(file);
    self->bones = createArray<Bone>(m_MemoryManager__11CMeshLoader, self->count, "C:/Projects/NewTech/Shared/World/Anim.cpp", 1682);
    Bone* bones = (Bone*)m_MemoryManager__11CMeshLoader->resolve(self->bones);
    seekChunk__3IffFPCci(file, g_kBonesId__4Anim, 0);
    for (int i = 0; i < self->count; ++i) {
        Vector3 position;
        Quaternion rotation;
        readU32__3IffFPUii(file, &bones[i].name, 1);
        readF32__3IffFPfi(file, &position.x, 3);
        readF32__3IffFPfi(file, &bones[i].offset.x, 3);
        readF32__3IffFPfi(file, &rotation.x, 4);
        bones[i].inverseBind.setRotation(rotation);
        bones[i].inverseBind.translate(position);
        readS16__3IffFPsi(file, &bones[i].parent, 1);
        readS16__3IffFPsi(file, &bones[i].flags, 1);
        readS16__3IffFPsi(file, &bones[i].sibling, 1);
        readS16__3IffFPsi(file, &bones[i].child, 1);
    }
    exitChunk__3IffFv(file);
    exitForm__3IffPointer(file);
    return 1;
}

// 0x800F4938 Anim::CSkeleton::BuildDummySkeleton
void BuildDummySkeleton__Q24Anim9CSkeletonFRC10quaternion(Skeleton* self, const Quaternion& rotation) {
    self->count = 1;
    self->bones = createArray<Bone>(m_MemoryManager__11CMeshLoader, self->count, "C:/Projects/NewTech/Shared/World/Anim.cpp", 1763);
    Bone* bones = (Bone*)m_MemoryManager__11CMeshLoader->resolve(self->bones);
    bones->offset.clear();
    bones->inverseBind.setRotation(rotation);
}

// 0x800F4B08 Anim::CSkeleton::EvaluateLocalRoot
void EvaluateLocalRoot__Q24Anim9CSkeletonCFR7vector3R10quaternioniPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamf(const Skeleton* self, Vector3& position, Quaternion& rotation, int count, const SkeletonStream** streams, const StreamData** datas, EvaluatedStream* out, const EvaluatedStream* previous, float t) {
    Quaternion a, b;
    Vector3 from, to, between;
    if (count == 1) {
        const StreamData* data = datas[0];
        const SkeletonStream* stream = streams[0];
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, data->first, a);
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream, 0, data->second, b);
        blendSpherical(out->rotation, a, b, data->fraction);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, data->first, from);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, 0, data->second, to);
        blendLinear(between, from, to, data->fraction);
        out->position = AlignedVector3(between.x, between.y, between.z);
    } else if (count == 2) {
        const StreamData* data1 = datas[0];
        const StreamData* data2 = datas[1];
        const SkeletonStream* stream1 = streams[0];
        const SkeletonStream* stream2 = streams[1];
        Quaternion q1, q2;
        AlignedVector3 v1, v2;
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream1, 0, data1->first, a);
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream1, 0, data1->second, b);
        blendSpherical(q1, a, b, data1->fraction);
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream2, 0, data2->first, a);
        GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(stream2, 0, data2->second, b);
        blendSpherical(q2, a, b, data2->fraction);
        blendSpherical(out->rotation, q1, q2, data1->blend);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream1, 0, data1->first, from);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream1, 0, data1->second, to);
        blendLinear(between, from, to, data1->fraction);
        v1 = AlignedVector3(between.x, between.y, between.z);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream2, 0, data2->first, from);
        GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream2, 0, data2->second, to);
        blendLinear(between, from, to, data2->fraction);
        v2 = AlignedVector3(between.x, between.y, between.z);
        blendLinear(out->position, v1, v2, data1->blend);
    }
    rotation = out->rotation;
    position = Vector3(out->position.x, out->position.y, out->position.z);
    if (t < 1.0f) {
        blendSpherical(rotation, previous->rotation, rotation, t);
        Vector3 last(previous->position.x, previous->position.y, previous->position.z);
        blendLinear(position, last, position, t);
    }
}

// 0x800F5454 Anim::CSkeleton::Evaluate
void Evaluate__Q24Anim9CSkeletonCFP7matrix4RC7matrix4iPPCQ24Anim15CSkeletonStreamPPCQ24Anim11CStreamDataPQ24Anim16CEvaluatedStreamPQ24Anim16CEvaluatedStreamfPQ24Anim13CBoneOverride(const Skeleton* self, Matrix16* out, const Matrix16& base, int count, const SkeletonStream** streams, const StreamData** datas, EvaluatedStream* local, const EvaluatedStream* previous, float t, const BoneCallback* callbacks) {
    const Bone* bones = (const Bone*)m_MemoryManager__11CMeshLoader->resolve(self->bones);
    SMEM_StackPushMarker__Fv();
    Quaternion a, b;
    Vector3 from, to, between;
    Matrix16* matrix;
    const Bone* bone;
    EvaluatedStream* at;
    const Matrix16* parent;
    int i;
    if (count == 1) {
        const StreamData* data = datas[0];
        const SkeletonStream* stream = streams[0];
        const Quaternion* first = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream, data->first);
        const Quaternion* second = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream, data->second);
        bone = bones + 1;
        at = local + 1;
        if (stream->onlyRootMoves()) {
            for (i = 1; i < self->count; ++bone, ++at, ++i) {
                a = first[i];
                b = second[i];
                blendSpherical(at->rotation, a, b, data->fraction);
                at->position.clear();
            }
        } else {
            for (i = 1; i < self->count; ++bone, ++at, ++i) {
                a = first[i];
                b = second[i];
                blendSpherical(at->rotation, a, b, data->fraction);
                if (!(stream->tracks[i] & 4)) {
                    at->position.clear();
                } else {
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, i, data->first, from);
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream, i, data->second, to);
                    blendLinear(between, from, to, data->fraction);
                    at->position = AlignedVector3(between.x, between.y, between.z);
                }
            }
        }
    } else if (count == 2) {
        const StreamData* data1 = datas[0];
        const SkeletonStream* stream1 = streams[0];
        const Quaternion* first1 = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream1, data1->first);
        const Quaternion* second1 = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream1, data1->second);
        const StreamData* data2 = datas[1];
        const SkeletonStream* stream2 = streams[1];
        const Quaternion* first2 = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream2, data2->first);
        const Quaternion* second2 = GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(stream2, data2->second);
        bone = bones + 1;
        at = local + 1;
        Quaternion q1, q2;
        if (stream1->onlyRootMoves()) {
            for (i = 1; i < self->count; ++bone, ++at, ++i) {
                a = first1[i];
                b = second1[i];
                blendSpherical(q1, a, b, data1->fraction);
                a = first2[i];
                b = second2[i];
                blendSpherical(q2, a, b, data2->fraction);
                blendSpherical(at->rotation, q1, q2, data1->blend);
                at->position.clear();
            }
        } else {
            AlignedVector3 v1, v2;
            for (i = 1; i < self->count; ++bone, ++at, ++i) {
                a = first1[i];
                b = second1[i];
                blendSpherical(q1, a, b, data1->fraction);
                a = first2[i];
                b = second2[i];
                blendSpherical(q2, a, b, data2->fraction);
                blendSpherical(at->rotation, q1, q2, data1->blend);
                if (!(stream1->tracks[i] & 4)) {
                    v1.clear();
                } else {
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream1, i, data1->first, from);
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream1, i, data1->second, to);
                    blendLinear(between, from, to, data1->fraction);
                    v1 = AlignedVector3(between.x, between.y, between.z);
                }
                if (!(stream2->tracks[i] & 4)) {
                    v2.clear();
                } else {
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream2, i, data2->first, from);
                    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(stream2, i, data2->second, to);
                    blendLinear(between, from, to, data2->fraction);
                    v2 = AlignedVector3(between.x, between.y, between.z);
                }
                blendLinear(at->position, v1, v2, data1->blend);
            }
        }
    }
    if (t < 1.0f) {
        at = local;
        for (i = 0; i < self->count; ++at, ++i) {
            blendSpherical(at->rotation, previous[i].rotation, at->rotation, t);
            blendLinear(at->position, previous[i].position, at->position, t);
        }
    }
    matrix = out + 1;
    bone = bones + 1;
    at = local + 1;
    if (!callbacks) {
        out->setRotation(local->rotation);
        out->addTranslation(Vector3(base.m[12], base.m[13], base.m[14]));
        for (i = 1; i < self->count; ++i) {
            parent = &out[bone->parent];
            matrix->setRotation(at->rotation);
            matrix->setTranslation(Vector3(at->position.x, at->position.y, at->position.z));
            matrix->addTranslation(bone->offset);
            multiply(*matrix, *parent, *matrix);
            ++bone;
            ++at;
            ++matrix;
        }
    } else {
        out->setRotation(local->rotation);
        if (callbacks->active) *out = callbacks->function(base, *out, bones->offset, 0, callbacks->data);
        out->addTranslation(Vector3(base.m[12], base.m[13], base.m[14]));
        const BoneCallback* callback = callbacks + 1;
        for (i = 1; i < self->count; ++i) {
            parent = &out[bone->parent];
            matrix->setRotation(at->rotation);
            matrix->setTranslation(Vector3(at->position.x, at->position.y, at->position.z));
            if (callback->active) *matrix = callback->function(*parent, *matrix, bone->offset, i, callback->data);
            matrix->addTranslation(bone->offset);
            multiply(*matrix, *parent, *matrix);
            ++bone;
            ++at;
            ++matrix;
            ++callback;
        }
    }
    matrix = out;
    bone = bones;
    for (i = 0; i < self->count; ++i, ++bone, ++matrix) multiply(*matrix, *matrix, bone->getInverseBind());
    SMEM_StackPopToMarker__Fv();
}

// 0x800F6FA8 Anim::CSkeleton::EvaluateZeroPose
void EvaluateZeroPose__Q24Anim9CSkeletonCFP7matrix4RC7matrix4(const Skeleton* self, Matrix16* out, const Matrix16& base) {
    const Bone* bones = (const Bone*)m_MemoryManager__11CMeshLoader->resolve(self->bones);
    SMEM_StackPushMarker__Fv();
    Quaternion* rotations = (Quaternion*)SMEM_StackAlloc__Fi(self->count * sizeof(Quaternion));
    Vector3* positions = (Vector3*)SMEM_StackAlloc__Fi(self->count * sizeof(Vector3));
    positions[0].clear();
    Quaternion rotation;
    int i;
    for (i = 0; i < self->count; ++i) {
        Quaternion& conjugate = rotations[i];
        rotation.set(bones[i].inverseBind);
        conjugate = rotation;
        conjugate.w = -conjugate.w;
    }
    const Bone* bone = bones;
    BoneTransform root;
    rotation.set(base);
    root.set(rotation, Vector3(base.m[12], base.m[13], base.m[14]));
    Vector3 axisX, axisY, axisZ;
    axisX.x = base.m[0];
    axisY.x = base.m[1];
    axisZ.x = base.m[2];
    axisX.y = base.m[4];
    axisY.y = base.m[5];
    axisZ.y = base.m[6];
    axisX.z = base.m[8];
    axisY.z = base.m[9];
    axisZ.z = base.m[10];
    Vector3 scale(axisX.length(), axisY.length(), axisZ.length());
    if (scale.x > 1.0f) {
        axisX.scale(1.0f / scale.x);
        axisY.scale(1.0f / scale.y);
        axisZ.scale(1.0f / scale.z);
        Matrix16 unscaled;
        unscaled.m[0] = axisX.x;
        unscaled.m[4] = axisX.y;
        unscaled.m[8] = axisX.z;
        unscaled.m[1] = axisY.x;
        unscaled.m[5] = axisY.y;
        unscaled.m[9] = axisY.z;
        unscaled.m[2] = axisZ.x;
        unscaled.m[6] = axisZ.y;
        unscaled.m[10] = axisZ.z;
        root.rotation = Quaternion(unscaled);
    }
    Vector3 offset(0.0f, 0.0f, 0.0f);
    if (scale.x > 1.2f) {
        root.x = root.y = root.z = root.w = 0.0f;
        offset = Vector3(base.m[12], base.m[13], base.m[14]);
    }
    Matrix16* matrix = out;
    const Quaternion* parentRotation = rotations;
    const Vector3* parentPosition = positions;
    for (i = 0; i < self->count; ++i) {
        Matrix16 inverseBind;
        if (i != 0) {
            int parent = bone->parent;
            parentRotation = &rotations[parent];
            parentPosition = &positions[parent];
        }
        rotations[i] = *parentRotation * rotations[i];
        positions[i] = *parentRotation * bone->offset + *parentPosition;
        matrix->setRotation(rotations[i]);
        matrix->setTranslation(positions[i]);
        inverseBind = bone->inverseBind;
        *matrix = *matrix * inverseBind;
        matrix->scale(scale);
        matrix->m[12] += offset.x;
        matrix->m[13] += offset.y;
        matrix->m[14] += offset.z;
        ++matrix;
        ++bone;
    }
    SMEM_StackPopToMarker__Fv();
}

// 0x800F78C8 Anim::CSkeletonStream::LoadHeaderInformation
int LoadHeaderInformation__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    float version;
    int format;
    ++s_nAnimsLoaded_1612;
    seekForm__3IffFPCci(file, g_kAnimId__4Anim, 0);
    seekChunk__3IffFPCci(file, g_kTypeId__4Anim, 0);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, g_kVersionId__4Anim, 0);
    readF32__3IffFPfi(file, &version, 1);
    exitChunk__3IffFv(file);
    seekChunk__3IffFPCci(file, g_kHdrId__4Anim, 0);
    readS32__3IffFPii(file, &self->bones, 1);
    readF32__3IffFPfi(file, &self->duration, 1);
    readS32__3IffFPii(file, &self->frames, 1);
    readS32__3IffFPii(file, &self->rate, 1);
    readS32__3IffFPii(file, &format, 1);
    self->format = format;
    exitChunk__3IffFv(file);
    self->tracks = new unsigned char[self->bones];
    switch (self->format) {
    case 0:
        if (!LoadUnpackedDOF__Q24Anim15CSkeletonStreamFR3Iff(self, file)) return 0;
        break;
    case 1:
        if (!LoadPackedDOF__Q24Anim15CSkeletonStreamFR3Iff(self, file)) return 0;
        break;
    default:
        Log__FPCce("Skeleton Stream (%s) has unknown compression type %d\n", file.name, self->format);
        return 0;
    }
    self->duration = (float)(self->frames - 1) / (float)self->rate;
    int i;
    for (i = 1; i < self->bones; ++i)
        if (self->tracks[i] & 4) break;
    if (i == self->bones) self->flags |= 1;
    return 1;
}

// 0x800F7AF0 Anim::CSkeletonStream::LoadPackedDOF
int LoadPackedDOF__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    SMEM_StackPushMarker__Fv();
    int bits = self->bones * 3;
    int size = (bits + 7) >> 3;
    void* buffer = SMEM_StackAlloc__Fi(size);
    seekChunk__3IffFPCci(file, g_kDofId__4Anim, 0);
    readU8__3IffFPUci(file, buffer, size);
    BitInStream stream;
    __ct__12CBitInStreamFPCUci(&stream, buffer, bits);
    for (int i = 0; i < self->bones; ++i) self->tracks[i] = stream.read3();
    exitChunk__3IffFv(file);
    SMEM_StackPopToMarker__Fv();
    int count;
    seekChunk__3IffFPCci(file, g_kBlockByteIndex__4Anim, 0);
    readS32__3IffFPii(file, &count, 1);
    if ((unsigned)count > 8192) {
        x_printf__FPCce("ERROR:compressedBlockByteIndexSize in CED data for (%s) is out of expected range\n", file.name);
        return 0;
    }
    self->blockOffsets.allocate(count + 4);
    readS32__3IffFPii(file, self->blockOffsets.get(), count);
    exitChunk__3IffFv(file);
    self->translationIndex.allocate(self->bones);
    short* index = self->translationIndex.get();
    self->translated = 0;
    for (int i = 0; i < self->bones; ++i) {
        if (self->tracks[i] & 4) index[i] = self->translated++;
        else index[i] = -1;
    }
    return 1;
}

// 0x800F7EE4 Anim::CSkeletonStream::LoadUnpackedDOF
int LoadUnpackedDOF__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, g_kDofId__4Anim, 0);
    readU8__3IffFPUci(file, self->tracks, self->bones);
    exitChunk__3IffFv(file);
    self->translationIndex.allocate(self->bones);
    short* index = self->translationIndex.get();
    self->translated = 0;
    for (int i = 0; i < self->bones; ++i) {
        if (self->tracks[i] & 4) index[i] = self->translated++;
        else index[i] = -1;
    }
    return 1;
}

// 0x800F807C Anim::CSkeletonStream::LoadUncompressed
int LoadUncompressed__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, g_kStreamId__4Anim, 0);
    int row = self->frames * sizeof(ShortQuaternion);
    int size = self->bones * row;
    self->rotations = GCNAllocateSPUMemory__Fii(alignUp(size), 0, "", 0);
    ShortQuaternion* rotations = new ShortQuaternion[self->bones * self->frames + 2];
    ShortQuaternion* rotation = rotations;
    for (int i = 0; i < self->frames; ++i) {
        readMisc__3IffFPvi(file, rotation, self->bones * sizeof(ShortQuaternion));
        rotation += self->bones;
    }
    GCNCopyToSPUMemory__FPvPvUii(rotations, self->rotations, alignUp(size), 0);
    delete[] rotations;
    size = self->frames * self->translated * sizeof(Vector3);
    self->translations = GCNAllocateSPUMemory__Fii(alignUp(size), 0, "", 0);
    Vector3* translations = new Vector3[self->frames * self->translated + 2];
    Vector3* translation = translations;
    for (int i = 0; i < self->bones; ++i) {
        if (self->tracks[i] & 4) {
            readMisc__3IffFPvi(file, translation, self->frames * sizeof(Vector3));
            translation += self->frames;
        }
    }
    GCNCopyToSPUMemory__FPvPvUii(translations, self->translations, alignUp(size), 0);
    delete[] translations;
    exitChunk__3IffFv(file);
    return 1;
}

// 0x800F8288 Anim::CSkeletonStream::LoadDeltaCompressed
int LoadDeltaCompressed__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    seekChunk__3IffFPCci(file, g_kStreamId__4Anim, 0);
    readS16__3IffFPsi(file, &self->blockFrames, 1);
    readS16__3IffFPsi(file, &self->compressed, 1);
    readF32__3IffFPfi(file, &self->rotationScale, 1);
    readF32__3IffFPfi(file, &self->translationScale, 1);
    if (self->rotationScale <= 0.0f) {
        x_printf__FPCce("ERROR:rotation scale for (%s) is not valid\n", file.name);
        return 0;
    }
    if (self->translationScale <= 0.0f) {
        x_printf__FPCce("ERROR:translation scale for (%s) is not valid\n", file.name);
        return 0;
    }
    readS32__3IffFPii(file, &self->blockSize, 1);
    if (self->blockSize < 0) {
        x_printf__FPCce("ERROR:compressed data size in CED data for (%s) is out of expected range\n", file.name);
        return 0;
    }
    SMEM_StackPushMarker__Fv();
    self->blocks = GCNAllocateSPUMemory__Fii(alignUp(self->blockSize), 0, "", 0);
    void* buffer = SMEM_StackAlloc__Fi(alignUp(self->blockSize));
    readU8__3IffFPUci(file, buffer, self->blockSize);
    GCNCopyToSPUMemory__FPvPvUii(buffer, self->blocks, alignUp(self->blockSize), 0);
    SMEM_StackPopToMarker__Fv();
    exitChunk__3IffFv(file);
    return 1;
}

// 0x800F8400 Anim::CSkeletonStream::UncompressBlock
void UncompressBlock__Q24Anim15CSkeletonStreamCFiP10quaternionP7vector3(const SkeletonStream* self, int block, Quaternion* rotations, Vector3* translations) {
    const int* offsets = self->blockOffsets.get();
    int start = offsets[block];
    int frames = (block + 1) * self->blockFrames - 1 < self->frames ? self->blockFrames : self->frames - block * self->blockFrames;
    int size = offsets[block + 1] - offsets[block];
    SMEM_StackPushMarker__Fv();
    int bits = size * 8;
    const char* source = (const char*)self->blocks + start;
    const char* aligned = source;
    int offset = 0;
    if (source != alignUp(source)) aligned = (const char*)alignDown(source - 1);
    offset = source - aligned;
    int bytes = alignUp(size + offset);
    char* buffer = (char*)SMEM_StackAlloc__Fi(bytes);
    GCNCopyFromSPUMemory__FPvPvUi(buffer, aligned, bytes);
    BitInStream stream;
    __ct__12CBitInStreamFPCUci(&stream, buffer + offset, bits);
    DecompressBlock__19AnimationCompressorFR12CBitInStreamiiiffPCUcP10quaternionP7vector3(stream, self->bones, self->translated, frames, self->rotationScale, self->translationScale, self->tracks, rotations, translations);
    SMEM_StackPopToMarker__Fv();
}

// 0x800F8548 Anim::CSkeletonStream::UpdateTime
int UpdateTime__Q24Anim15CSkeletonStreamCFRQ24Anim11CStreamDataf(const SkeletonStream* self, StreamData& data, float seconds) {
    int event = 0;
    if (self->frames > 1) {
        seconds *= data.speed;
        seconds *= data.rate;
        switch (data.mode) {
        case 0:
            data.time += seconds;
            if (data.time >= self->duration) {
                while (data.time >= self->duration) data.time -= self->duration;
                event = 1;
            }
            break;
        case 1: {
            data.time += seconds;
            float last = self->duration - 1.0f / (float)self->rate;
            if (data.time >= last) {
                data.time = last;
                event = 3;
            }
            break;
        }
        case 2:
            data.time -= seconds;
            if (data.time < 0.0f) {
                while (data.time < 0.0f) data.time += self->duration;
                event = 2;
            }
            break;
        case 3:
            data.time -= seconds;
            if (data.time <= 0.0f) {
                data.time = 0.0f;
                event = 4;
            }
            break;
        }
        float frame = data.time * (float)self->rate;
        int first = (int)frame;
        data.first = first;
        data.second = first + 1;
        data.fraction = frame - (float)first;
    } else {
        data.first = data.second = 0;
        data.fraction = 0.0f;
    }
    return event;
}

// 0x800F873C Anim::CSkeletonStream::GetRotateKey
void GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(const SkeletonStream* self, int bone, int frame, Quaternion& result) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        GetUncompressedFrame__Q221UncompressedAnimation6CCacheCFUiiiiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPvRQ221UncompressedAnimation18CUncompressedFrame(gUncompressedAnimationCache, GetAnimationID__Q24Anim15CSkeletonStreamCFv(self), block, index, self->bones, self->translated, CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo, self, keys);
        result = keys.rotations[bone];
    } else {
        const char* from = (const char*)self->rotations + (frame * self->bones * 8 + bone);
        ShortQuaternion key;
        const char* aligned = alignedSource(from);
        int offset = from - aligned;
        char* buffer = new char[alignUp(sizeof(key) + offset)];
        GCNCopyFromSPUMemory__FPvPvUi(buffer, aligned, 32);
        x_memcpy_pointer(&key, buffer + offset, sizeof(key));
        delete[] buffer;
        float x = key.x * 0.00003051851f, y = key.y * 0.00003051851f, z = key.z * 0.00003051851f, w = key.w * 0.00003051851f;
        Quaternion value; value.x = x; value.y = y; value.z = z; value.w = w;
        result = value;
    }
}

// 0x800F8950 Anim::CSkeletonStream::GetRotateKeysPtr
Quaternion* GetRotateKeysPtr__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int frame) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        GetUncompressedFrame__Q221UncompressedAnimation6CCacheCFUiiiiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPvRQ221UncompressedAnimation18CUncompressedFrame(gUncompressedAnimationCache, GetAnimationID__Q24Anim15CSkeletonStreamCFv(self), block, index, self->bones, self->translated, CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo, self, keys);
        return keys.rotations;
    }
    SMEM_StackPushMarker__Fv();
    ShortQuaternion* keys = new ShortQuaternion[self->bones + 4];
    int bones = self->bones;
    int size = bones * 8;
    const char* source = (const char*)self->rotations + bones * frame * 8;
    const char* aligned = (const char*)alignDown(source - 1);
    char* buffer = (char*)alignUp(SMEM_StackAlloc__Fi((bones + 8) * 8));
    int offset = source - aligned;
    GCNCopyFromSPUMemory__FPvPvUi(buffer, aligned, alignUp(size + offset));
    x_memcpy_pointer(keys, buffer + offset, self->bones * 8);
    SMEM_StackPopToMarker__Fv();
    Quaternion* result = (Quaternion*)SMEM_StackAlloc__Fi(self->bones * sizeof(Quaternion));
    Quaternion* to = result;
    const ShortQuaternion* key = keys;
    for (int i = 0; i < self->bones; ++i) {
        const ShortQuaternion& from = *key++;
        Quaternion value;
        Quaternion& out = *to++;
        value.x = from.x * 0.00003051851f; value.y = from.y * 0.00003051851f; value.z = from.z * 0.00003051851f; value.w = from.w * 0.00003051851f;
        out = value;
    }
    delete[] keys;
    return result;
}

// 0x800F8BA8 Anim::CSkeletonStream::GetTranslateKey
void GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(const SkeletonStream* self, int bone, int frame, Vector3& result) {
    if (self->compressed) {
        UncompressedFrame keys;
        int frames = self->blockFrames;
        int block = frame / frames;
        int index = frame - block * frames;
        GetUncompressedFrame__Q221UncompressedAnimation6CCacheCFUiiiiiPFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo_vPvRQ221UncompressedAnimation18CUncompressedFrame(gUncompressedAnimationCache, GetAnimationID__Q24Anim15CSkeletonStreamCFv(self), block, index, self->bones, self->translated, CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo, self, keys);
        const Vector3& key = keys.translations[*self->translationIndex.at(bone)];
        result = Vector3(key.x, key.y, key.z);
    } else {
        int index = (*self->translationIndex.at(bone) * self->frames + frame) * 12;
        readCompressed(&result, (const char*)self->translations + index, sizeof(Vector3));
    }
}

// 0x800F8DA0 Anim::CSkeletonStream::EvaluateRoot
void EvaluateRoot__Q24Anim15CSkeletonStreamCFR10quaternionR7vector3RCQ24Anim11CStreamData(const SkeletonStream* self, Quaternion& rotation, Vector3& position, const StreamData& data) {
    Quaternion a, b;
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(self, 0, data.first, a);
    GetRotateKey__Q24Anim15CSkeletonStreamCFiiR10quaternion(self, 0, data.second, b);
    blend(rotation, a, b, data.fraction);
    rotation.normalize();
    Vector3 from, to, between;
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(self, 0, data.first, from);
    GetTranslateKey__Q24Anim15CSkeletonStreamCFiiRQ24Anim8CVector3(self, 0, data.second, to);
    blendLinear(between, from, to, data.fraction);
    position = Vector3(between.x, between.y, between.z);
}

// 0x800F8F8C Anim::CSkeleton::TransformByBindMatrix
Vector3 TransformByBindMatrix__Q24Anim9CSkeletonCFiRC7vector3(const Skeleton* self, int bone, const Vector3& position) {
    Matrix16 matrix;
    GetBindMatrix__Q24Anim9CSkeletonCFiR7matrix4(self, bone, matrix);
    return matrix.transform(position);
}

// Constants that no function here reads. The first four belong to SetMatrix__10quaternionFRC7matrix4 (quaternion from a matrix), an inline function whose code the linker
// placed after all files; the last two belong to a function that the original linker removed.
extern const float lbl_8026A9C4 = 1.0f;
extern const float lbl_8026A9C8 = 0.25f;
extern const float lbl_8026A9CC = 0.5f;
extern const float lbl_8026A9D0 = 0.0f;
extern const float lbl_8026A9D4[] = {3.0f, 0.5f};

// 0x800F9048 Anim::CSkeletonStream::CSkeletonStream
SkeletonStream* __ct__Q24Anim15CSkeletonStreamFv(SkeletonStream* self) {
    self->flags = 0;
    self->bones = 0;
    self->field8 = -1;
    self->frames = 0;
    self->rotations = 0;
    self->blocks = 0;
    self->ownsData = 1;
    self->translations = 0;
    __ct__29AnimPtr_Q24Anim11CQuaternion_Fv(&self->translationIndex);
    self->translated = 0;
    __ct__11AnimPtr_Uc_Fv(&self->blockOffsets);
    self->tracks = 0;
    self->rotationScale = 0.0f;
    self->translationScale = 0.0f;
    self->blockFrames = 0;
    self->compressed = 0;
    self->blockSize = 0;
    self->id = 0;
    self->duration = 0.0f;
    self->rate = 0;
    self->format = 0;
    self->id = GetNextUniqueID__Q221UncompressedAnimation6CCacheFv(gUncompressedAnimationCache);
    return self;
}

// Read by Normalize__10quaternionFv (Quaternion::Normalize), an inline function whose code the linker placed after all files.
extern const float lbl_8026A9E0 = 1.0f;

// 0x800F90F4 Anim::CSkeletonStream::~CSkeletonStream
void __dt__Q24Anim15CSkeletonStreamFv(SkeletonStream* self, int flags) {
    if (self->tracks) __builtin_vec_delete(self->tracks);
    self->tracks = 0;
    if (self->ownsData == 1) {
        if (self->rotations) GCNFreeSPUMemory__FP6VAGMEM(self->rotations);
        if (self->translations) GCNFreeSPUMemory__FP6VAGMEM(self->translations);
        if (self->blocks) GCNFreeSPUMemory__FP6VAGMEM(self->blocks);
    }
    __dt__11AnimPtr_Uc_Fv(&self->blockOffsets, 2);
    __dt__29AnimPtr_Q24Anim11CQuaternion_Fv(&self->translationIndex, 2);
    if (flags & 1) __builtin_delete(self);
}

// 0x800F919C Anim::CSkeletonStream::SetData
int SetData__Q24Anim15CSkeletonStreamFPv(SkeletonStream* self, char* data) {
    char* at = data;
    self->ownsData = 0;
    switch (self->format) {
    case 0:
        self->rotations = data;
        at += self->frames * self->bones * 8;
        self->translations = at;
        at += self->frames * self->translated * 12;
        break;
    case 1:
        SMEM_StackPushMarker__Fv();
        at = (char*)SMEM_StackAlloc__Fi(32);
        GCNCopyFromSPUMemory__FPvPvUi(at, data, 32);
        self->blockFrames = *(short*)at;
        at += 2;
        self->compressed = *(short*)at;
        at += 2;
        self->rotationScale = *(float*)at;
        at += 4;
        self->translationScale = *(float*)at;
        at += 4;
        self->blockSize = *(int*)at;
        at = data + 16;
        SMEM_StackPopToMarker__Fv();
        self->blocks = at;
        at += self->blockSize;
        break;
    }
    return at - data;
}

// 0x800F9274 Anim::CSkeletonStream::Load
int LoadHeaderInformation__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file);
int LoadUncompressed__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file);
int LoadDeltaCompressed__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file);
int Load__Q24Anim15CSkeletonStreamFR3Iff(SkeletonStream* self, IffChunk& file) {
    int result = LoadHeaderInformation__Q24Anim15CSkeletonStreamFR3Iff(self, file);
    if (result == 1) {
        switch (self->format) {
        case 0: return LoadUncompressed__Q24Anim15CSkeletonStreamFR3Iff(self, file);
        case 1: return LoadDeltaCompressed__Q24Anim15CSkeletonStreamFR3Iff(self, file);
        default:
            Log__FPCce("Skeleton Stream (%s) has unknown compression type %d\n", file.name, self->format);
            return 0;
        }
    }
    return result;
}

// 0x800F9300 CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo
void UncompressedCacheMiss__Q24Anim15CSkeletonStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info);
void CacheMissCallback__4AnimFPviR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info) { UncompressedCacheMiss__Q24Anim15CSkeletonStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(self, block, pool, info); }

// 0x800F9320 Anim::CSkeletonStream::UncompressedCacheMiss
void UncompressedCacheMiss__Q24Anim15CSkeletonStreamFiR14CMemoryManagerRQ221UncompressedAnimation14CCacheMissInfo(SkeletonStream* self, int block, MemoryPool& pool, CacheMissInfo& info) {
    int size = GetBlockRotationBufferSize__Q24Anim15CSkeletonStreamCFi(self, block);
    void* handle = pool.allocate(size, "C:/Projects/NewTech/Shared/World/Anim.cpp", 3307);
    info.rotations.handle = handle;
    info.rotations.size = size;
    Quaternion* rotations = (Quaternion*)pool.resolve(handle);
    Vector3* translations = 0;
    if (self->translated > 0) {
        int bytes = GetBlockTranslationBufferSize__Q24Anim15CSkeletonStreamCFi(self, block);
        void* handle = pool.allocate(bytes, "C:/Projects/NewTech/Shared/World/Anim.cpp", 3323);
        info.translations.handle = handle;
        info.translations.size = bytes;
        translations = (Vector3*)pool.resolve(handle);
    }
    UncompressBlock__Q24Anim15CSkeletonStreamCFiP10quaternionP7vector3(self, block, rotations, translations);
}

// 0x800F9428 GetAnimationID__Q24Anim15CSkeletonStreamCFv
int GetAnimationID__Q24Anim15CSkeletonStreamCFv(const SkeletonStream* self) { return self->id; }

// 0x800F9430 Anim::CSkeletonStream::GetBlockTranslationBufferSize
int GetBlockTranslationBufferSize__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int block) {
    int frames = self->blockFrames;
    if ((block + 1) * frames - 1 >= self->frames) frames = self->frames - block * frames;
    int size = frames * 12;
    return self->translated * size;
}
}
