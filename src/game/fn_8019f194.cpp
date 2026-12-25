
extern "C" {
extern const char* lbl_802A7B70;
extern const char* lbl_802A7B74;
extern const char* lbl_802A7B78;
extern const char* lbl_802A7B7C;
extern const char* lbl_802A7B80;
extern const char* lbl_802A7B84;
extern const char* lbl_802A7B88;
extern const char* lbl_802A7B8C;
extern const float lbl_8027DA48; // 1.0f

void Setup__Q28MiniGame16CMiniGameRefereeFv(void* self);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
int x_strcmp__FPCcT0(const char* a, const char* b);
void fn_802256C0(char** it);

static inline int HasActor(const void* p) {
    int v = 1;
    if (p == 0)
        v = 0;
    return v;
}

void Setup__Q28MiniGame17CRingsGameRefereeFv(char* self) {
    char* cur;
    char** pCur = &cur;
    char* sp = self + 0x3D8;
    Setup__Q28MiniGame16CMiniGameRefereeFv(self);

    for (int i = 0; i < 4; i++) {
        link__t8safe_ptr1Z6CActorP6CActor(sp, 0);
        sp += 12;
    }

    char* tree = *(char**)(*(char**)(self + 0x58) + 0xAC);
    char* c = 0;
    if (*(int*)(tree + 8) != 0) {
        c = *(char**)tree;
    }
    cur = c;

    while (HasActor(cur) != 0) {
        if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B70) == 0) {
            *(char**)(self + 0x360) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B74) == 0) {
            *(char**)(self + 0x364) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B78) == 0) {
            *(char**)(self + 0x368) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B7C) == 0) {
            *(char**)(self + 0x36C) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B80) == 0) {
            *(char**)(self + 0x370) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B84) == 0) {
            *(char**)(self + 0x374) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B88) == 0) {
            *(char**)(self + 0x3C8) = cur;
        } else if (x_strcmp__FPCcT0(*(const char**)(cur + 0x74), lbl_802A7B8C) == 0) {
            *(char**)(self + 0x408) = cur;
        }
        fn_802256C0(pCur);
    }

    if (*(void**)(self + 0x3C8) == 0) {
        *(float*)(self + 0x398) = lbl_8027DA48;
    }
}
}
