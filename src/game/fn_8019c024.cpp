// Vexx (GJXP51) - Span Area 1: fn_8019c024
// Address: 0x8019C024 - 0x8019C2AC (size 0x288)
// Symbol: fn_8019C024

extern "C" {
extern const char lbl_8027D648[]; // "region"
extern const float lbl_8027D650; // 0.0f
extern const float lbl_8027D730; // 3.0f

void fn_8019D5DC(void*);
int fn_8019E9F4(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void fn_802256C0(void*);
void fn_8019CA44(void*);
void fn_8019C594(void*, float);
void* fn_80198314(void*);
void fn_8024EC04(void*);
void fn_801F039C(void*);
void SetRendered__6CActorFi(void*, int);
void fn_8019EC60(void*, void*);

void fn_8019C024(char* self, float dt) {
    fn_8019D5DC(self);
    if (*(int*)(self + 708) == 0) {
        return;
    }

    int r24 = fn_8019E9F4(self);
    if (r24 != 0) {
        if (*(int*)(self + 904) != 0) {
            return;
        }
        *(int*)(self + 904) = 1;

        char* level = *(char**)(self + 88);
        char* list = *(char**)(level + 172);
        char* it = (list && *(int*)(list + 8) != 0) ? *(char**)list : 0;
        char* itCopy = it;

        while (itCopy != 0) {
            const char* name = *(const char**)(itCopy + 116);
            if (x_strcmp__FPCcT0(name, lbl_8027D648) == 0) {
                typedef void (*Virt)(void*);
                char* vtbl = *(char**)(itCopy + 608);
                short adj = *(short*)(vtbl + 440);
                Virt fn = *(Virt*)(vtbl + 444);
                fn(itCopy + adj);
                break;
            }
            fn_802256C0(&itCopy);
        }

        fn_8019CA44(*(void**)(self + 900));
        return;
    }

    fn_8019C594(*(void**)(self + 900), dt);
    int count = *(int*)(self + 676);
    if (count <= 0) {
        return;
    }

    for (int i = 0; i < count; ++i) {
        char* actor = *(char**)(self + 788 + i * 4);
        if (r24 != 0) {
            continue;
        }

        char* p512 = *(char**)(actor + 512);
        if (p512 && *(float*)(p512 + 4) < lbl_8027D650) {
            continue;
        }

        typedef int (*Virt)(void*, void*);
        char* vtbl = *(char**)(self + 608);
        short adj = *(short*)(vtbl + 792);
        Virt fn = *(Virt*)(vtbl + 796);
        if (fn(self + adj, actor) == 0) {
            continue;
        }

        int slot = *(int*)(actor + 1468);
        float* pTimer = (float*)(self + 880 + slot * 4);
        if (*pTimer < lbl_8027D650) {
            *pTimer = lbl_8027D650;
            if (*(void**)(actor + 648) != 0) {
                char* p688 = (char*)fn_80198314(actor) + 688;
                if (*(unsigned int*)(p688 + 8) > *(unsigned int*)(p688 + 4)) {
                    fn_8024EC04(p688);
                }
                fn_801F039C(*(void**)(actor + 648));
            }
            if (actor == *(char**)(self + 856)) {
                SetRendered__6CActorFi(*(void**)(self + 856 + 4), 0);
            }
        }

        *pTimer += dt;
        if (*pTimer >= lbl_8027D730) {
            typedef int (*Virt2)(void*, void*);
            short adj2 = *(short*)(vtbl + 848);
            Virt2 fn2 = *(Virt2*)(vtbl + 852);
            if (fn2(self + adj2, actor) != 0) {
                if (actor == *(char**)(self + 856)) {
                    SetRendered__6CActorFi(*(void**)(self + 856 + 4), 1);
                }
                fn_8019EC60(self, actor);
            }
        }
    }
}
}
