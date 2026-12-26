// INFERRED: the file name, from the class.

// No code of the game reads these
extern "C" {
extern const char lbl_8026A9E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026AA14[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026AA30 = 0.0f;
extern const float lbl_8026AA34 = 0.0f;
extern const double lbl_8026AA38 = 4503601774854144.0;  // of the conversion from int to float
extern const float lbl_8026AA40 = 1.0f;
extern const float lbl_8026AA44 = 0.0f;
}
struct Vector3 { float x, y, z; Vector3() {} Vector3(float a, float b, float c) : x(a), y(b), z(c) {} void set(float a, float b, float c) { x = a; y = b; z = c; } void clear() { x = y = z = 0.0f; } void add(const Vector3& v, float s) { set(x + v.x * s, y + v.y * s, z + v.z * s); } void add(const Vector3& v) { set(x + v.x, y + v.y, z + v.z); } };
extern "C" {
float x_sqrt__Ff(float);
}
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void set(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    inline void normalize();
};
struct MemoryPool {
    char field0[20];
    virtual void method8();
    virtual void* allocate(unsigned size, const char* file, int line);
    virtual void release(void* handle);
    virtual void method32();
    virtual void* resolve(void* handle);
};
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
    // Skips any number of bits. The step over whole bytes is INFERRED (exception approved on 2026-12-23): in DecompressS16__19AnimationCompressorFR12CBitInStreamiPs retail shows
    // that something was compiled away before the skip, but not what. With 4 bits the loop does nothing, so a port can call skip().
    void skipAny(int bits) {
        while (bits >= 8) {
            ++at;
            remaining -= 8;
            bits -= 8;
        }
        skip(bits);
    }
    int read(int bits) {
        int value = peek(bits);
        int shift = position;
        skip(bits);
        return value >> shift & ~(-1 << bits);
    }
    int read4() {
        int value = peek4();
        int shift = position;
        skip(4);
        return value >> shift & 15;
    }
    int read3() {
        int value = peek(3) >> position & 7;
        skip(3);
        return value;
    }
};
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
        void* items = createArray<T>(_gAnimResourceManager->pool, size, lbl_8026A8AC, 98);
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
};
extern "C" {
int ReadS16__12CBitInStreamFi(BitInStream* stream, int bits);

// 0x800F9464 Anim::CSkeletonStream::GetBlockRotationBufferSize
int GetBlockRotationBufferSize__Q24Anim15CSkeletonStreamCFi(const SkeletonStream* self, int block) {
    int frames = (block + 1) * self->blockFrames - 1 < self->frames ? self->blockFrames : self->frames - block * self->blockFrames;
    int row = frames * sizeof(Quaternion);
    int size = self->bones;
    size *= row;
    return size;
}

// 0x800F94A4 AnimationCompressor::DecompressS16
int DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(BitInStream& stream, int count, short* out) {
    short value = ReadS16__12CBitInStreamFi(&stream, 16);
    short delta = 0;
    int i;
    short change;
    if ((stream.peek4() >> stream.position & 15) == 0) {
        stream.skipAny(4);
        for (i = 0; i < count; ++i) {
            change = ReadS16__12CBitInStreamFi(&stream, 16);
            delta += change;
            value += delta;
            *out++ = value;
        }
    } else {
        i = 0;
        while (i < count) {
            short bits = stream.read4();
            unsigned short low = ~(0xFFFF << (bits - 1));
            unsigned short sign = 1 << (bits - 1);
            while (true) {
                change = stream.read(bits);
                if (change & sign) {
                    if (change == sign) break;
                    change = -(low & change);
                }
                delta += change;
                ++i;
                value += delta;
                *out++ = value;
            }
        }
    }
    return 1;
}

// 0x800F9750 AnimationCompressor::DecompressBlock
int DecompressBlock__19AnimationCompressorFR12CBitInStreamiiiffPCUcP10quaternionP7vector3(BitInStream& stream, int bones, int translated, int frames, float rotationScale, float translationScale, const unsigned char* tracks, Quaternion* rotations, Vector3* translations) {
    short first[64], second[64], third[64];
    short flags[64];
    int track = 0;
    const unsigned char* next = tracks;
    for (int i = 0; i < bones; ++i) {
        short* to = flags;
        for (int j = 0; j < frames; ++j) *to++ = stream.read3();
        DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, first);
        DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, second);
        DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, third);
        Quaternion* q = &rotations[i];
        int j;
        for (j = 0; j < frames; ++j) {
            short flag = flags[j];
            short x, y, z, w;
            switch (flags[j] & 3)
            {
            case 0:
                y = first[j];
                z = second[j];
                w = third[j];
                q->y = rotationScale * y;
                q->z = rotationScale * z;
                q->w = rotationScale * w;
                {
                    float square = 1.0f - q->w * q->w - q->y * q->y - q->z * q->z;
                    if (flag & 4) q->x = -x_sqrt__Ff(square);
                    else q->x = x_sqrt__Ff(square);
                }
                break;
            case 1:
                x = first[j];
                z = second[j];
                w = third[j];
                q->x = rotationScale * x;
                q->z = rotationScale * z;
                q->w = rotationScale * w;
                {
                    float square = 1.0f - q->w * q->w - q->x * q->x - q->z * q->z;
                    if (flag & 4) q->y = -x_sqrt__Ff(square);
                    else q->y = x_sqrt__Ff(square);
                }
                break;
            case 2:
                x = first[j];
                y = second[j];
                w = third[j];
                q->x = rotationScale * x;
                q->y = rotationScale * y;
                q->w = rotationScale * w;
                {
                    float square = 1.0f - q->x * q->x - q->y * q->y - q->w * q->w;
                    if (flag & 4) q->z = -x_sqrt__Ff(square);
                    else q->z = x_sqrt__Ff(square);
                }
                break;
            case 3:
                x = first[j];
                y = second[j];
                z = third[j];
                q->x = rotationScale * x;
                q->y = rotationScale * y;
                q->z = rotationScale * z;
                {
                    float square = 1.0f - q->x * q->x - q->y * q->y - q->z * q->z;
                    if (flag & 4) q->w = -x_sqrt__Ff(square);
                    else q->w = x_sqrt__Ff(square);
                }
                break;
            }
            q += bones;
        }
        if (*next & 4) {
            DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, first);
            DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, second);
            DecompressS16__19AnimationCompressorFR12CBitInStreamiPs(stream, frames, third);
            const short *nextX = first, *nextY = second, *nextZ = third;
            Vector3* v = &translations[track];
            for (j = 0; j < frames; ++j) {
                v->x = *nextX * translationScale;
                v->y = *nextY * translationScale;
                v->z = *nextZ * translationScale;
                ++nextZ; ++nextY; ++nextX;
                v += translated;
            }
            ++track;
        }
        ++next;
    }
}
}
