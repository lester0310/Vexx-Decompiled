// Vexx (GJXP51) - Span Area 1: fn_801b2708
// Address: 0x801B2708 - 0x801B2C84 (size 0x57C)
// Symbol: fn_801B2708 (fn_801B2708)

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80281CE4; // 0.0f
extern const char* lbl_802A7BD8; // "player_knockout1"
extern const char* lbl_802A7BE4[]; // array of strings
extern const char* lbl_802A7C04; // "SumoScore"
extern const char* lbl_802A7C08; // "ReleasePlayer"
extern const char* lbl_802A7C0C; // "RemoveUserControl"
extern const char* lbl_802A7C10; // "PunchedPlayer"
extern const char* lbl_802A7C14; // "RestoreUserControl"
extern const char* lbl_802A7C18; // "ThrowPlayer"
extern const char* lbl_802A7C1C; // "GivePlayerThrowVelocity"
extern const Vec3 m_ZeroVector__6CActor;

void* Player__6CLevelCFi(void* level, int idx);
int x_strcmp__FPCcT0(const char*, const char*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void AddPhysics__6CActorFv(void* actor);
void BackwardInWorld__6CActorCFv(Vec3* out, const void* actor);
void fn_80182870(void* actor);
void* __rf__17safe_ptrCFv(void* ptr);
void* __cl__Ct8safe_ptr1Z6CActor(void* ptr);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int setting);
void fn_801B1644(void* self, void* r4, void* r5, const char* str, float f1);

typedef void (*VFunc3)(void*, int, void*, const char*);
typedef void (*VFunc1)(void*, int);
typedef int (*VFuncCheck)(void*, int);
typedef int (*VFuncInt)(void*);

void fn_801B2708(char* self, void* r4, void* r5, const char* r6, float f1) {
    Vec3 tmpRot; // 8(r1)
    
    if (r6 != 0) {
        void* level = *(void**)(self + 88);
        char* player = (char*)Player__6CLevelCFi(level, 0);

        if (x_strcmp__FPCcT0(r6, lbl_802A7C04) == 0) {
            char* vtbl = *(char**)(player + 608);
            short off = *(short*)(vtbl + 608);
            VFunc1 fn = *(VFunc1*)(vtbl + 612);
            fn(player + off, 0);

            vtbl = *(char**)(player + 608);
            off = *(short*)(vtbl + 608);
            fn = *(VFunc1*)(vtbl + 612);
            fn(player + off, 155);
        } else if (x_strcmp__FPCcT0(r6, lbl_802A7C08) == 0) {
            void* pLevel = *(void**)(self + 88);
            char* plyr = (char*)Player__6CLevelCFi(pLevel, 0);
            *(int*)(plyr + 2652) = 0x7FFFFFFF;

            char* vtbl = *(char**)(plyr + 608);
            short off = *(short*)(vtbl + 432);
            typedef void (*VFuncAnim)(void*, void*, int, int, int);
            VFuncAnim fnAnim = *(VFuncAnim*)(vtbl + 436);
            fnAnim(plyr + off, self, 9, 0, 0);

            char* sVtbl = *(char**)(self + 608);
            off = *(short*)(sVtbl + 104);
            VFunc3 sFn = *(VFunc3*)(sVtbl + 108);
            sFn(self + off, 6, self, lbl_802A7C10);

            char* pPhys = *(char**)(plyr + 276);
            const Vec3* pVel = pPhys ? (const Vec3*)(pPhys + 28) : &m_ZeroVector__6CActor;
            float velX = pVel->x;

            pPhys = *(char**)(plyr + 276);
            const Vec3* pVel2 = pPhys ? (const Vec3*)(pPhys + 28) : &m_ZeroVector__6CActor;
            float velY = pVel2->y;

            plyr[50] |= 2;
            if (*(int*)(plyr + 244) != 0) {
                *(int*)(plyr + 244) = 0;
                BuildAngles__15CSchizoRotationFRC10quaternion(&tmpRot, plyr + 248);
                *(Vec3*)(plyr + 264) = tmpRot;
            }

            plyr[50] |= 2;
            *(float*)(plyr + 264) = lbl_80281CE4;
            if (*(int*)(plyr + 244) != 0) {
                *(int*)(plyr + 244) = 0;
                BuildAngles__15CSchizoRotationFRC10quaternion(&tmpRot, plyr + 248);
                *(Vec3*)(plyr + 264) = tmpRot;
            }

            *(float*)(plyr + 272) = lbl_80281CE4;
            plyr[50] |= 2;
            if (*(int*)(plyr + 244) != 0) {
                *(int*)(plyr + 244) = 0;
                BuildAngles__15CSchizoRotationFRC10quaternion(&tmpRot, plyr + 248);
                *(Vec3*)(plyr + 264) = tmpRot;
            }

            if (*(int*)(self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&tmpRot, self + 248);
            } else {
                tmpRot = *(Vec3*)(self + 264);
            }
            *(float*)(plyr + 268) = tmpRot.y;

            if (*(void**)(plyr + 276) == 0) {
                AddPhysics__6CActorFv(plyr);
            }
            char* pPhysP = *(char**)(plyr + 276);
            Vec3 bwd;
            BackwardInWorld__6CActorCFv(&bwd, self);
            float f13 = (bwd.x < lbl_80281CE4) ? -velX : velX;
            *(float*)(pPhysP + 28) = f13;

            if (*(void**)(plyr + 276) == 0) {
                AddPhysics__6CActorFv(plyr);
            }
            pPhysP = *(char**)(plyr + 276);
            BackwardInWorld__6CActorCFv(&bwd, self);
            f13 = (bwd.z < lbl_80281CE4) ? -velX : velX;
            *(float*)(pPhysP + 36) = f13;

            if (*(void**)(plyr + 276) == 0) {
                AddPhysics__6CActorFv(plyr);
            }
            pPhysP = *(char**)(plyr + 276);
            *(void**)(pPhysP + 32) = player;
            fn_80182870(plyr);

            sVtbl = *(char**)(self + 608);
            off = *(short*)(sVtbl + 104);
            sFn = *(VFunc3*)(sVtbl + 108);
            sFn(self + off, 6, self, lbl_802A7C14);
        } else if (x_strcmp__FPCcT0(r6, lbl_802A7BD8) == 0) {
            char* target = (char*)__rf__17safe_ptrCFv(self + 1620);
            *(int*)(target + 540) |= 8;

            char* sVtbl = *(char**)(self + 608);
            short off = *(short*)(sVtbl + 104);
            VFunc3 sFn = *(VFunc3*)(sVtbl + 108);
            sFn(self + off, 6, self, lbl_802A7C18);
        } else if (*(int*)(self + 1572) != 0) {
            if (x_strcmp__FPCcT0(r6, lbl_802A7C0C) == 0) {
                char* sVtbl = *(char**)(self + 608);
                short off = *(short*)(sVtbl + 104);
                VFunc3 sFn = *(VFunc3*)(sVtbl + 108);
                sFn(self + off, 6, self, lbl_802A7C1C);

                *(int*)(self + 548) |= 8;
                if (*(int*)(self + 1596) == 0) {
                    sVtbl = *(char**)(self + 608);
                    off = *(short*)(sVtbl + 1712);
                    VFuncCheck chk = *(VFuncCheck*)(sVtbl + 1716);
                    char* st = *(char**)(self + 324);
                    int arg = st ? *(int*)st : 0;
                    if (chk(self + off, arg) == 0) {
                        void* sp = self + 1608;
                        if (*(int*)((char*)sp + 8) != 0) {
                            char* tgt = (char*)__rf__17safe_ptrCFv(sp);
                            char* tVtbl = *(char**)(tgt + 608);
                            short tOff = *(short*)(tVtbl + 104);
                            VFunc3 tFn = *(VFunc3*)(tVtbl + 108);
                            void* clRes = __cl__Ct8safe_ptr1Z6CActor(sp);
                            int idx = *(int*)(self + 1488);
                            const char* animName = lbl_802A7BE4[idx];
                            tFn(tgt + tOff, 6, clRes, animName);
                        }

                        char* pHealth = *(char**)(player + 512);
                        int flag = 0;
                        if (pHealth == 0 || *(float*)(pHealth + 4) <= lbl_80281CE4) {
                            flag = 1;
                        }
                        if (flag == 0) {
                            *(int*)(self + 1596) = 1;
                            char* state = *(char**)(self + 324);
                            if (state != 0) {
                                *(int*)(state + 36) = 0;
                            }
                            sVtbl = *(char**)(self + 608);
                            off = *(short*)(sVtbl + 608);
                            VFunc1 fn1 = *(VFunc1*)(sVtbl + 612);
                            fn1(self + off, 25);

                            sVtbl = *(char**)(self + 608);
                            off = *(short*)(sVtbl + 1704);
                            VFuncInt fnInt = *(VFuncInt*)(sVtbl + 1708);
                            if (fnInt(self + off) != 0) {
                                RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);
                            }
                        }
                    }
                }
            }
        }
    }

    fn_801B1644(self, r4, r5, r6, f1);
}
}
