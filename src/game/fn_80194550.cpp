// NONMATCHING: 100/104 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: Units assigned: fn_801a68c0, fn_801a9934, fn_801aca94, fn_80194550,

extern "C" {
extern float lbl_8027CD38;
extern float lbl_8027CD3C;
extern float lbl_8027CD40;
void* fn_80197AB0(void* self);
void fn_801AC824(void* self, float val);

void fn_80194550(void* self) {
    char* obj = (char*)fn_80197AB0(self);
    char* inner = *(char**)(obj + 0x260);
    void (*fn)(void*, float, float) =
        *(void (**)(void*, float, float))(inner + 0x36C);
    fn(obj + *(short*)(inner + 0x368), lbl_8027CD38, lbl_8027CD3C);
    void* p = self;
    fn_801AC824(p, lbl_8027CD40);
}
}
