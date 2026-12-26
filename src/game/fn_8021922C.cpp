// Vexx (GJXP51) - Dolphin SDK: send a display list to the graphics processor
// Range: 0x8021922C - 0x8021929C
struct GXData {
    unsigned int hasNoPrimitive;    // 0
    unsigned int unknown4[(1268 - 4) / 4];
    unsigned int dirtyState;        // 1268
};
union WriteGatherPipe {
    unsigned char u8;
    unsigned int u32;
};

extern "C" {
extern GXData* gx;
void __GXSetDirtyState();
void __GXSendFlushPrim();

#define WRITE_PIPE (*reinterpret_cast<volatile WriteGatherPipe*>(0xCC008000))

// Name from the official library, identified by use; not in the PS2 symbols.
void GXCallDisplayList(void* list, unsigned int size) {
    if (gx->dirtyState)
        __GXSetDirtyState();
    if (!gx->hasNoPrimitive)
        __GXSendFlushPrim();
    WRITE_PIPE.u8 = 0x40;
    WRITE_PIPE.u32 = reinterpret_cast<unsigned int>(list);
    WRITE_PIPE.u32 = size;
}
}
