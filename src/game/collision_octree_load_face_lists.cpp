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
struct ZeroPair { int first, second; };
struct FaceListInit {
    ZeroPair pair;
    char gap[8];
    int third;
    char tail[12];
};
struct FaceListBuffers { unsigned char small[8], large[8]; };

extern "C" {
int chunkLength__3IffFv(void*);
void readS32_pointer(void*, int*, int);
void readS32__3IffFPii(void*, void*, int);
void* __nwa__FUiPCci(unsigned);
void x_memcpy_pointer(void*, const void*, unsigned);
}

extern "C" void LoadFaceLists__16CCollisionOctreeFP3Iff(FaceListState* self, void* iff)
{
    FaceListInit init;
    int faceCount = self->faceCount;
    const bool smallIndices = faceCount <= 65535;
    // Copy the two-word initializer as one aggregate.
    ZeroPair zero = { 0, 0 };
    init.pair = zero;
    init.third = 0;
    FaceListBuffers buffers;
    int bytes = chunkLength__3IffFv(iff);
    int count;
    readS32_pointer(iff, &count, 1);
    bytes -= 4;
    self->faceListCount = count;
    void** table = (void**)__nwa__FUiPCci(count * 4);
    self->faceListTable = table;
    self->faceListBytes += self->faceListCount * 4;

    if (smallIndices) {
        char* input = (char*)(table + self->faceListCount) - bytes;
        readS32__3IffFPii(iff, input, bytes);
        for (int i = 0; i < self->faceListCount; ++i) {
            x_memcpy_pointer(buffers.small, input, 2);
            input += 2;
            int index = buffers.small[0] | (buffers.small[1] << 8);
            int block = index / 5357;
            self->faceListTable[i] = (char*)*(void**)(self->faceBlocks + block * 4) + (index % 5357) * 28;
        }
    } else {
        char* input = (char*)(table + self->faceListCount) - bytes;
        readS32__3IffFPii(iff, input, bytes);
        for (int i = 0; i < self->faceListCount; ++i) {
            x_memcpy_pointer(buffers.large, input, 3);
            input += 3;
            int index = ((buffers.large[2] << 16) | (buffers.large[1] << 8)) | buffers.large[0];
            int block = index / 5357;
            self->faceListTable[i] = (char*)*(void**)(self->faceBlocks + block * 4) + (index % 5357) * 28;
        }
    }
}
