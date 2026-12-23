// 0x8011E4E4 (0x1F4 bytes): reads the faces of a collision octree from an IFF file.
// The names of the types and members are ours, except CGame.
typedef unsigned int uint;

class Vertex;

class IffFile {
public:
    int name;                               // 0
    int chunkLength();
    void readS32(int* values, int count);
    void readBytes(void* destination, int count);
};

class CGame {
public:
    void LogWarning(const char* format, ...);
};

void* operator new[](uint size);

extern "C" {
extern int lbl_802A64B8;                    // number of warnings about the faces
extern CGame* _g_Game;
extern const char lbl_8026DF70[];           // text of the warning
void* x_memcpy_pointer(void* destination, const void* source, int count);
void x_DumpHeapInfo2();
const int& fn_8022F1F8(const int& a, const int& b);     // x_min
}

template <class T> void fill(T* first, T* last, const T& value);

// Not read here. Only its constructor leaves instructions; the layout looks like a timer.
struct Timer {
    long long total;                        // 0
    long long start;                        // 8
    int running;                            // 16
    int samples;                            // 20
    int unknown24[2];

    Timer() {
        total = 0;
        running = 0;
    }
};

// A face as it is in the file, without padding. Touch() is an empty function in the retail game.
struct PackedFace {
    char bytes[13];

    PackedFace() { Touch(); }
    void Touch();
    void Set(const PackedFace* source) { x_memcpy_pointer(this, source, sizeof(PackedFace)); }
};
struct ScopedFace : PackedFace {
    ~ScopedFace() { Touch(); }
};

struct Face {
    char bytes[28];

    Face() {}
    void Load(const PackedFace& packed, const Vertex* vertices);
};

class CollisionOctree {
public:
    void LoadFaces(IffFile& iff);
private:
    enum { FACES_PER_BLOCK = 5357 };        // 28 bytes each: just under 150,000 bytes

    int vertexCount;                        // 0
    int faceCount;                          // 4
    int nodeCount;                          // 8
    int faceListCount;                      // 12
    Vertex* vertices;                       // 16
    Face** faceBlocks;                      // 20
    int faceBlockCount;                     // 24
    char unknown28[64];
    int facesInUse;                         // 92
    int faceBytesInUse;                     // 96
};

void CollisionOctree::LoadFaces(IffFile& iff)
{
    Timer timer;
    iff.chunkLength();
    int count;
    iff.readS32(&count, 1);
    faceCount = count;
    faceBlockCount = (count + FACES_PER_BLOCK - 1) / FACES_PER_BLOCK;
    faceBlocks = new Face*[faceBlockCount];
    fill(faceBlocks, faceBlocks + faceBlockCount, (Face*)0);

    int left = faceCount;
    faceBytesInUse += left * sizeof(Face);
    facesInUse += left;
    int block = 0;
    while (left > 0) {
        int n = fn_8022F1F8(left, FACES_PER_BLOCK);
        Face* faces = new Face[n];
        faceBlocks[block] = faces;
        left -= n;
        if (!faces)
            x_DumpHeapInfo2();

        // Read the packed faces into the end of the block, then expand them from the start.
        PackedFace packed;
        PackedFace* in = reinterpret_cast<PackedFace*>(faces + n) - n;
        iff.readBytes(in, n * sizeof(PackedFace));
        for (int i = 0; i < n; ++i, ++in) {
            ScopedFace unused;
            packed.Set(in);
            faces[i].Load(packed, vertices);
        }
        ++block;
    }

    if (lbl_802A64B8 > 0) {
        _g_Game->LogWarning(lbl_8026DF70, lbl_802A64B8, iff.name);
        lbl_802A64B8 = 0;
    }
}
