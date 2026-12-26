// Vexx (GJXP51) - particle_emitter_base
// INFERRED: the file name, from the class.
// Address: 0x8012AEDC - 0x8012B0B4, 4 functions.

extern "C" {
extern void* _g_Game;
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);

struct XStrMember {
    int data;
    XStrMember() : data(m_EmptyData__Q25x_std6string) {}
    ~XStrMember() {
        if (data != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(this);
        }
    }
};
extern void __as__11CStringHashFRCQ25x_std6string(void*, void*);
extern void fn_80236174(void*, int, int);
extern const float lbl_8026F890;
extern const float lbl_8026F894;
extern const float lbl_8026F898;

// 0x8012AEDC (244 bytes): Clear__8CEmitDefFv — reset string hash, float fields, and
// four flag bits via fn_80236174.
void Clear__8CEmitDefFv(void* self) {
    int* ip = (int*)self;
    float* fp = (float*)self;
    ip[2] = 0;
    {
        XStrMember tmp;
        __as__11CStringHashFRCQ25x_std6string(self, &tmp);
    }
    float f31 = lbl_8026F890;
    float f0 = lbl_8026F894;
    ip[3] = 0;
    ip[4] = 0;
    fp[5] = f31;
    ip[1] = 0;
    fp[7] = f31;
    fp[8] = f31;
    fp[6] = f0;
    ip[46] = 1;
    fn_80236174(self, 1, 0);
    fn_80236174(self, 2, 0);
    ip[15] = 0;
    fp[11] = f31;
    fp[12] = lbl_8026F898;
    fn_80236174(self, 4, 1);
    fp[47] = f31;
    fn_80236174(self, 8, 1);
}

struct EmitterBase {
    int field0;
    int fields4[12];
    int field34;
    int field38;
};

// 0x8012AFD0 (64 bytes): __ct__8CEmitDefFv — zero three fields, call the unit-local
// helper Clear__8CEmitDefFv, return self.
void* __ct__8CEmitDefFv(EmitterBase* self) {
    self->field0 = 0;
    self->field34 = 0;
    self->field38 = 0;
    Clear__8CEmitDefFv(self);
    return self;
}
extern float lbl_8026F8C4;
extern float lbl_8026F8C8;

// 0x8012B010 (64 bytes): StreamlineData__8CEmitDefFv — if self->f[6] <= lbl_8026F8C4, compute
// (g_Game->p9c->f28 * lbl_8026F8C8)^2 and store to self->f[6].
void StreamlineData__8CEmitDefFv(void* self) {
    if (*(float*)((char*)self + 24) <= lbl_8026F8C4) {
        char* p = *(char**)((char*)_g_Game + 156);
        float v = *(float*)(p + 40) * lbl_8026F8C8;
        *(float*)((char*)self + 24) = v * v;
    }
}
extern const char lbl_802A6530[];
extern int shapeList__8CEmitDef[];
extern int x_strcmp__FPCcT0(const char*, const char*);

// 0x8012B050 (100 bytes): GetShapeType__8CEmitDefFPc — scan the 8-byte (name, value)
// table at lbl_802A6530 for 168 bytes; return the matching value, else
// the fallback word at shapeList__8CEmitDef.
int GetShapeType__8CEmitDefFPc(const char* name) {
    const char* const* entry = (const char* const*)lbl_802A6530;
    const char* end = lbl_802A6530 + 168;
    do {
        if (x_strcmp__FPCcT0(name, entry[0]) != 0) {
            entry += 2;
        } else {
            return (int)entry[1];
        }
    } while ((const char*)entry <= end);
    return shapeList__8CEmitDef[0];
}
}
