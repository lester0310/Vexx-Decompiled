// Face loading candidate; retained as NonMatching until object comparison passes.
struct Init1 { volatile int a; Init1():a(0) {} };
struct FaceLoaderState;
struct InitBlock {
    long long u64; char gap[8]; int z30; char tail[12];
    InitBlock(FaceLoaderState* s) {
        register long long z __asm__("r9") = 0;
        __asm__("" : "+r"(z) : "r"(s));
        u64 = z;
        register int r30 __asm__("r30") = 0;
        z30 = r30;
    }
};
struct LoadedFace { char bytes[28]; LoadedFace() {} };
struct FaceLoaderState {
    int vertexCount, faceCount, nodeCount, faceListCount;
    void* vertices;
    LoadedFace** faceBlocks;
    int faceBlockCount;
    char unknown1c[0x40];
    int faceUsageCount, faceUsageBytes;
};
extern int chunkLength(void*) __asm__("chunkLength__3IffFv");
extern void readCount(void*, int*, int) __asm__("readS32_pointer");
extern void readBytes(void*, void*, int) __asm__("readS32__3IffFPii");
extern void* allocateArray(unsigned) __asm__("__nwa__FUiPCci");
extern void fillPointers(LoadedFace**, LoadedFace**, LoadedFace* const*) __asm__("fn_802477C8");
extern const int& minimum(const int&, const int&) __asm__("fn_8022F1F8");
extern void emptyHelper(void*) __asm__("fn_80247728");
struct Packed { char bytes[16]; Packed(){ emptyHelper(this); } };
struct Scratch { char bytes[16]; Scratch() { emptyHelper(this); } ~Scratch() { emptyHelper(this); } };
extern void copyBytes(void*, const void*, unsigned) __asm__("x_memcpy_pointer");
extern void loadFace(LoadedFace*, const void*, const void*) __asm__("fn_8011D854");
extern void dumpHeap() __asm__("x_DumpHeapInfo2");
extern int warningCount __asm__("lbl_802A64B8");
extern void* game __asm__("_g_Game");
extern char warningText[] __asm__("lbl_8026DF70");
extern void logWarning(void*, const char*, ...) __asm__("LogWarning__5CGameFPCce");
extern "C" void fn_8011E4E4(FaceLoaderState* self, void* iff)
{
    InitBlock init(self);
    __asm__("" : "+r"(iff) : "r"(init.u64));
    chunkLength(iff);
    __asm__ volatile("");
    int block = 0;
    __asm__ volatile("" : "+r"(block));
    int count;
    readCount(iff, &count, 1);
    self->faceCount = count;
    self->faceBlockCount = (count + 5356) / 5357;
    self->faceBlocks = (LoadedFace**)allocateArray(self->faceBlockCount * 4);
    LoadedFace* zero = 0;
    fillPointers(self->faceBlocks, self->faceBlocks + self->faceBlockCount, &zero);
    int remaining = self->faceCount;
    self->faceUsageBytes += remaining * 28;
    self->faceUsageCount += remaining;
    while (remaining > 0) {
        int n = minimum(remaining, 5357);
        LoadedFace* faces = (LoadedFace*)allocateArray(n * 28);
        __asm__("" : "+r"(faces)); for (unsigned k = n - 1; k != (unsigned)-1; --k) {}
        __asm__("" : "+r"(faces)); __asm__("" : : "r"(block)); self->faceBlocks[block] = faces;
        remaining -= n;
        if (!faces) dumpHeap();
        Packed packed;
        char* input = (char*)(faces + n) - n * 13;
        readBytes(iff, input, n * 13);
        if (n > 0) do {
            Scratch temporary;
            __asm__("" : : "m"(packed)); copyBytes(&packed, input, 13);
            input += 13;
            __asm__("" : : "m"(packed)); loadFace(faces++, &packed, self->vertices);
        } while (--n);
        ++block;
    }
    if (warningCount > 0) {
        logWarning(game, warningText, warningCount, *(void**)iff);
        warningCount = 0;
    }
}
