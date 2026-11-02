// GJXP51 0x8011E6D8: decode a face-index chunk into face pointers.
struct FaceListState {
    int vertexCount, faceCount, nodeCount, faceListCount;
    void* vertices;
    char* faceBlocks;
    int faceBlockCount;
    char unknown1c[4];
    void** faceListTable;
    char unknown24[0x40];
    int faceListBytes;
};
struct FaceListInit {
    volatile int first, second;
    char gap[8];
    volatile int third;
    char tail[12];
};
struct FaceListBuffers { unsigned char small[8], large[8]; };

extern int chunkLength(void*) __asm__("chunkLength__3IffFv");
extern void readCount(void*, int*, int) __asm__("readS32_pointer");
extern void readBytes(void*, void*, int) __asm__("readS32__3IffFPii");
extern void* allocateArray(unsigned) __asm__("__nwa__FUiPCci");
extern void copyBytes(void*, const void*, unsigned) __asm__("x_memcpy_pointer");

extern "C" void fn_8011E6D8(FaceListState* self, void* iff)
{
    FaceListInit init;
    register int faceCount __asm__("r8") = self->faceCount;
    __asm__("" : "+r"(faceCount));
    const bool smallIndices = faceCount <= 65535;
    register int a __asm__("r9") = 0;
    register int c __asm__("r11") = 0;
    register int b __asm__("r10") = 0;
    __asm__("" : "+r"(c) : "r"(faceCount));
    __asm__("" : "+r"(a), "+r"(b) : "r"(smallIndices));
    init.first = a;
    init.second = b;
    init.third = c;
    FaceListBuffers buffers;
    int bytes = chunkLength(iff);
    int count;
    readCount(iff, &count, 1);
    bytes -= 4;
    self->faceListCount = count;
    void** table = (void**)allocateArray(count * 4);
    self->faceListTable = table;
    self->faceListBytes += self->faceListCount * 4;

    if (smallIndices) {
        char* input = (char*)(table + self->faceListCount) - bytes;
        readBytes(iff, input, bytes);
        for (int i = 0; i < self->faceListCount; ++i) {
            copyBytes(buffers.small, input, 2);
            input += 2;
            int index = buffers.small[0] | (buffers.small[1] << 8);
            int block = index / 5357;
            self->faceListTable[i] = (char*)*(void**)(self->faceBlocks + block * 4) + (index % 5357) * 28;
        }
    } else {
        char* input = (char*)(table + self->faceListCount) - bytes;
        readBytes(iff, input, bytes);
        for (int i = 0; i < self->faceListCount; ++i) {
            copyBytes(buffers.large, input, 3);
            input += 3;
            int index = ((buffers.large[2] << 16) | (buffers.large[1] << 8)) | buffers.large[0];
            int block = index / 5357;
            self->faceListTable[i] = (char*)*(void**)(self->faceBlocks + block * 4) + (index % 5357) * 28;
        }
    }
}
