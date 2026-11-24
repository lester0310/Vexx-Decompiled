struct Pair {
    int a;
    void* b;
};

extern "C" {
extern void* _g_JinxedGame;

void fn_801ABF44();
void* fn_801ACA04(void* self);
void fn_80115C74(void* self, void* arg);
void fn_801ABAA0(void* self);
int FollowBehavior__13CJinxedCameraCFv(void* cam);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
int fn_800D2424(void* act);
void* fn_800D24B4(void* act);
void fn_80253ECC(void* self, void* target, float dt);
void fn_801AB75C(void* self, float dt);
void fn_8011A228(void* self, float dt);

void fn_801ABC10(char* self, float dt) {
    Pair pair;
    if (*(int*)(self + 2016) == 0) {
        *(int*)(self + 2016) = 1;
        fn_801ABF44();
    }

    void* jinxed = *(void**)&_g_JinxedGame;
    if (fn_801ACA04(self) != 0) {
        char* target = (char*)fn_801ACA04(self);
        *(void**)(target + 664) = *(void**)((char*)jinxed + 300);
        target = (char*)fn_801ACA04(self);
        *(void**)(target + 1768) = *(void**)((char*)jinxed + 308);
    }

    char* game = *(char**)&_g_JinxedGame;
    *(void**)(self + 1368) = *(void**)(game + 312);
    *(void**)(self + 1424) = *(void**)(game + 316);
    fn_80115C74(self, *(void**)(game + 320));

    fn_801ABAA0(self);

    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 88)) & 16) == 0) {
        void* sp = self + 1784;
        if (__opP6CActor__Ct8safe_ptr1Z6CActor(sp) != 0) {
            int active = 0;
            char* act = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(sp);
            if (*(int*)(act + 552) != 0) {
                if (fn_800D2424(act) != 0) {
                    active = 1;
                }
            }
            if (active != 0) {
                void* act2 = __opP6CActor__Ct8safe_ptr1Z6CActor(sp);
                pair.b = fn_800D24B4(act2);
                char* p1892 = self + 1892;
                *(Pair*)(p1892 + 36) = pair;
                fn_80253ECC(p1892, self, dt);
            }
        }
    }

    fn_801AB75C(self, dt);
    fn_8011A228(self, dt);
}
}
