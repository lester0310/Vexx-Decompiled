// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80262838[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262864[] = "OS HALTED in DebugHalt()\n";
}

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A4B38 __attribute__((aligned(8))) = 0;

// CVisibility: retail 0x80083C48..0x8008417C.
// INFERRED: the file name, from the class.
extern "C" void* x_memset__FPvii(void*, int, int);
struct CBitArrayStub; extern "C" CBitArrayStub* __ct__9CBitArrayFi(CBitArrayStub*, int);
struct CBitArrayStub {
    unsigned char* data; // 0x00
    unsigned int pad[3]; // 0x04..0x0F -> sizeof == 0x10 (16)
    CBitArrayStub(int x) { __ct__9CBitArrayFi(this,x); }
};

struct COctreeNode {
    COctreeNode* children[8]; // 0x00..0x1F (32)
    float bbox[6];            // 0x20..0x37 (24)
    int sampleCount;          // 0x38 (56)
    CBitArrayStub bits;       // 0x3C..0x4B (16) -> sizeof == 0x4C (76)
    COctreeNode() : bits(0) { x_memset__FPvii(children,0,sizeof(children)); }
};

struct CVisibilityData {
    COctreeNode* m_root; // 0x00
    int m_isValid;       // 0x04
    int m_time;          // 0x08
    float m_camX;        // 0x0C
    float m_camY;        // 0x10
    float m_camZ;        // 0x14
    int m_camValid;      // 0x18
    int m_drawn;         // 0x1C
    int m_culled;        // 0x20
};

struct IffStub {
    unsigned int pad[266];
    IffStub(int); ~IffStub();
};

extern "C" {
extern int Show__13DebugSettings[];  // options object, 10 fields
int lbl_802A4B3C = 0;

int seekChunk__3IffFPCci(IffStub*, const char*, int);
void readF32__3IffFPfi(IffStub*, float*, int);
void exitChunk__3IffFv(IffStub*);
int seekForm__3IffFPCci(IffStub*, const char*, int);
void exitForm__3IffPointer(IffStub*);
int seekFirstForm__3IffFPCci(IffStub*, const char*, int);
int seekNextForm__3IffFPCci(IffStub*, const char*, int);
void readS32__3IffFPii(IffStub*, int*, int);
int chunkLength__3IffFv(IffStub*);
void Init__9CBitArrayFii(CBitArrayStub*, int, int);
void readU8__3IffFPUci(IffStub*, unsigned char*, int);
void* __nw__FUi(unsigned int);
CBitArrayStub* __ct__9CBitArrayFi(CBitArrayStub*, int);
void __dt__9CBitArrayFv(CBitArrayStub*, int);
void* x_memset__FPvii(void*, int, int);
void __builtin_delete(void*);
void __ct__3IffFi(IffStub*, int);
int open__3IffFPCci(IffStub*, const char*, int);
void close__3IffFv(IffStub*);
void __dt__3IffFv(IffStub*, int);
int x_printfxy__FiiPCce(int, int, const char*, ...);

int LoadData__11CVisibilityFPCc(CVisibilityData*, const char*);

void LoadNode__11CVisibilityFP3IffPQ211CVisibility11COctreeNode(
    CVisibilityData* self, IffStub* iff, COctreeNode* node) {
    seekChunk__3IffFPCci(iff, "BBOX", 1);
    readF32__3IffFPfi(iff, &node->bbox[0], 1);
    readF32__3IffFPfi(iff, &node->bbox[1], 1);
    readF32__3IffFPfi(iff, &node->bbox[2], 1);
    readF32__3IffFPfi(iff, &node->bbox[3], 1);
    readF32__3IffFPfi(iff, &node->bbox[4], 1);
    readF32__3IffFPfi(iff, &node->bbox[5], 1);
    exitChunk__3IffFv(iff);

    if (seekForm__3IffFPCci(iff, "NODE", 0) != 0) {
        exitForm__3IffPointer(iff);
        if (seekFirstForm__3IffFPCci(iff, "NODE", 0) != 0) {
            int i = 0;
            do {
                if (i <= 8) { // Retail allows index 8; verify content bounds before use.
                    COctreeNode* child = new COctreeNode;
                    node->children[i] = child;
                    LoadNode__11CVisibilityFP3IffPQ211CVisibility11COctreeNode(self, iff, child);
                }
                exitForm__3IffPointer(iff);
                ++i;
            } while (seekNextForm__3IffFPCci(iff, "NODE", 0) != 0);
        }
    } else {
        if (seekChunk__3IffFPCci(iff, "SCNT", 1) != 0) {
            readS32__3IffFPii(iff, &node->sampleCount, 1);
            exitChunk__3IffFv(iff);
        }
        if (seekChunk__3IffFPCci(iff, "BITS", 1) != 0) {
            Init__9CBitArrayFii(&node->bits, 0, chunkLength__3IffFv(iff) * 8);
            readU8__3IffFPUci(iff, node->bits.data, chunkLength__3IffFv(iff));
            exitChunk__3IffFv(iff);
        }
    }
}

void __dt__Q211CVisibility11COctreeNodeFv(COctreeNode* self, int flags) {
    for (int i = 0; i < 8; ++i) {
        if (self->children[i] != 0)
            __dt__Q211CVisibility11COctreeNodeFv(self->children[i], 3);
    }
    __dt__9CBitArrayFv(&self->bits, 2);
    if (flags & 1)
        __builtin_delete(self);
}

CVisibilityData* __ct__11CVisibilityFPCc(CVisibilityData* self, const char* filename) {
    self->m_root = 0;
    self->m_camValid = 0;
    self->m_isValid = LoadData__11CVisibilityFPCc(self, filename);
    return self;
}

void __dt__11CVisibilityFv(CVisibilityData* self, int flags) {
    COctreeNode* root = self->m_root;
    if (root != 0) {
        CBitArrayStub* bits = &root->bits;
        COctreeNode** p = root->children;
        int n = 8;
        do {
            COctreeNode* child = *p++;
            if (child != 0)
                __dt__Q211CVisibility11COctreeNodeFv(child, 3);
        } while (--n != 0);
        __dt__9CBitArrayFv(bits, 2);
        __builtin_delete(root);
    }
    if (flags & 1)
        __builtin_delete(self);
}

int isValid__11CVisibilityFv(CVisibilityData* self) {
    return self->m_isValid;
}

int LoadData__11CVisibilityFPCc(CVisibilityData* self, const char* filename) {
    IffStub iff(0);
    int ok = open__3IffFPCci(&iff, filename, 0);
    if (ok != 0) {
        seekForm__3IffFPCci(&iff, "PVS0", 1);
        if (seekChunk__3IffFPCci(&iff, "TIME", 0) != 0) {
            readS32__3IffFPii(&iff, &self->m_time, 1);
            exitChunk__3IffFv(&iff);
        } else {
            self->m_time = 0;
        }
        if (seekForm__3IffFPCci(&iff, "NODE", 0) != 0) {
            COctreeNode* root = new COctreeNode;
            self->m_root = root;
            LoadNode__11CVisibilityFP3IffPQ211CVisibility11COctreeNode(self, &iff, root);
            exitForm__3IffPointer(&iff);
        } else {
            ok = 0;
        }
        close__3IffFv(&iff);
    }
    return ok;
}

void CVisibility_DrawPVSStats(CVisibilityData* self) {
    if (Show__13DebugSettings[8] != 0) {
        int y = 13;
        x_printfxy__FiiPCce(2, y++, "(%3.2f,%3.2f,%3.2f)", self->m_camX, self->m_camY, self->m_camZ);
        x_printfxy__FiiPCce(2, y++, "Camera position is %s", self->m_camValid ? "valid" : "invalid");
        x_printfxy__FiiPCce(2, y++, "%i of %i drawn", self->m_drawn, self->m_drawn + self->m_culled);
        x_printfxy__FiiPCce(2, y++, "location had %i samples", lbl_802A4B3C);
    }
    self->m_drawn = 0;
    self->m_culled = 0;
}

}

// Nothing reads it. INFERRED: one of g_NODESAMPLES and g_NODEPTR, which the PS2 build has at this place.
extern "C" {
int lbl_803081F8;
}
