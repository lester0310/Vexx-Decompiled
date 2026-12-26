// Vexx (GJXP51) - vertex_format_setup
// Address: 0x801240EC - 0x80124384, 4 functions.

extern "C" {
extern void Update__7CWidgetFf(void*);
extern void* lbl_802A64E0;

// Retail re-evaluates size() in the loop condition.
struct FogPtrVector {
    void* alloc;
    char** first;
    char** last;

    unsigned int size() const { return (unsigned int)(last - first); }
    char*& operator[](unsigned int i) { return first[i]; }
};

// 0x801240EC (284 bytes): Update__18CTimedDebugMessageFf — advance timer at +0x2e0/+0x2e4,
// accumulate heights of matching entries in lbl_802A64E0 vector into +0x2a0/+0x2a4,
// and call Update__7CWidgetFf(self).
void Update__18CTimedDebugMessageFf(void* self, float dt) {
    char* s = (char*)self;
    float limit = 1.0f;
    if (*(float*)(s + 0x2e0) < limit) {
        float next = *(float*)(s + 0x2e0) + (dt + dt);
        float v = next <= limit ? next : limit;
        *(float*)(s + 0x2e0) = v;
        *(float*)(s + 0x2e4) = v;
    }
    char* mgr = (char*)lbl_802A64E0;
    if (mgr != 0) {
        const float heightScale = 0.05f;
        FogPtrVector* items = (FogPtrVector*)mgr;
        float before = 0.0f;
        float total = before;
        int found = 0;
        for (unsigned int i = 0; i < items->size(); i++) {
            char* elem = (*items)[i];
            if (*(int*)(elem + 0x58) == *(int*)(s + 0x58)) {
                float h = *(float*)(elem + 0x98) * heightScale;
                total += h;
                found = (found || elem == s);
                if (!found) {
                    before += h;
                }
            }
        }
        float* pos = (float*)(s + 0x2a0);
        pos[0] = (0.9f - total) + before;
        pos[1] = 0.0f;
    }
    Update__7CWidgetFf(self);
}
extern void __ct__7CWidgetFUiPCc(void*, int, void*);
extern void SetTimer__6CActorFf(void*, float);
extern int __vt__18CTimedDebugMessage[];
extern const float lbl_8026E8E0;
extern const float lbl_8026E8E4;
extern const float lbl_8026E8E8;
extern const float lbl_8026E8EC;
extern const float lbl_8026E8F0;

// 0x80124208 (156 bytes): __ct__18CTimedDebugMessageFPCcf — ctor calling base __ct__7CWidgetFUiPCc +
// SetTimer__6CActorFf, installing vtable __vt__18CTimedDebugMessage at +608, initializing 6 floats.
void* __ct__18CTimedDebugMessageFPCcf(void* self, void* a2, float f) {
    __ct__7CWidgetFUiPCc(self, 0x400000, a2);
    *(void**)((char*)self + 608) = __vt__18CTimedDebugMessage;
    SetTimer__6CActorFf(self, f);
    *(float*)((char*)self + 664) = lbl_8026E8E0;
    *(float*)((char*)self + 668) = lbl_8026E8E4;
    *(float*)((char*)self + 672) = lbl_8026E8E8;
    *(float*)((char*)self + 676) = lbl_8026E8EC;
    *(float*)((char*)self + 736) = lbl_8026E8F0;
    *(float*)((char*)self + 740) = lbl_8026E8F0;
    return self;
}
extern void* fn_80247A4C(void*, void*, void*);
extern void fn_80245294(void*, void*);
extern void fn_802451C4(void*, int);
extern void __dt__7CWidgetFv(void*, int);

// 0x801242A4 (172 bytes): __dt__18CTimedDebugMessageFv — dtor: restore vtable __vt__18CTimedDebugMessage,
// remove self from lbl_802A64E0 vector (deleting vector if empty), chain base
// dtor __dt__7CWidgetFv.
void __dt__18CTimedDebugMessageFv(void* self, int flags) {
    char* vec = (char*)lbl_802A64E0;
    *(void**)((char*)self + 608) = __vt__18CTimedDebugMessage;
    if (vec != 0) {
        void* begin = *(void**)(vec + 4);
        void* end = *(void**)(vec + 8);
        void* selfCopy = self;
        void* it = fn_80247A4C(begin, end, &selfCopy);
        if (it != *(void**)((char*)lbl_802A64E0 + 8)) {
            fn_80245294(lbl_802A64E0, it);
        }
        char* vec2 = (char*)lbl_802A64E0;
        if (*(unsigned int*)(vec2 + 8) <= *(unsigned int*)(vec2 + 4)) {
            if (vec2 != 0) {
                fn_802451C4(vec2, 3);
            }
            lbl_802A64E0 = 0;
        }
    }
    __dt__7CWidgetFv(self, flags);
}

// 0x80124350 (52 bytes): HandleTimer__18CTimedDebugMessageFv — virtual-call thunk through vtable at +0x260
void HandleTimer__18CTimedDebugMessageFv(void* self) {
    char* vt = *(char**)((char*)self + 608);
    short delta = *(short*)(vt + 440);
    void (*fn)(void*) = *(void (**)(void*))(vt + 444);
    fn((char*)self + delta);
}
}

// Per-file copy of an async-load header string; retail keeps it after the pool.
extern const char lbl_8026E8B8[] = "Blocking on an async load for CRC=%x.\n";
