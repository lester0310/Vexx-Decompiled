// Vexx (GJXP51) - Span Area 1: fn_801723ec
// Address: 0x801723EC - 0x8017283C (size 0x450)
// Symbol: DeathAdvance__13CPlayerObjectFR6CActorf (DeathAdvance__13CPlayerObjectFR6CActorf)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A3A4; // -0.75f
extern const float lbl_8027A3A8; // 2.0f
extern const float lbl_8027A3AC; // 0.0f
extern const float lbl_8027A3B0; // 0.1f
extern const float lbl_8027A3B4; // 3.0f
extern const float lbl_8027A3B8; // 1.0f
extern const float lbl_8027A3BC; // 0.95f

extern const char lbl_8027A350[]; // "escher_"
extern const char lbl_8027A358[]; // ".atr"
extern const char lbl_8027A360[]; // "$\\data\\levels\\world5\\final\\level3\\pyramid_below\\pyramid_below.atr"
extern void* _g_JinxedGame;

float ReduceVelocity__13CPlayerObjectFf(void* self, float dt);
void AddPhysics__6CActorFv(void* self);
int FollowBehavior__13CJinxedCameraCFv(void* cam);
int LivesLeft__13CPlayerObject(void* self);
void SetLivesLeft__13CPlayerObjecti(void* self, int lives);
void ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(void* cam, vector3* p, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8, int arg);
void AddFloatingPhysics__6CActor(void* self);
void CleanLevels__5CGameFv(void* game);
void fn_80155AA0(void* game);
char* x_strstr__FPCcT0(const char*, const char*);
int x_strlen__FPCc(const char*);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
int x_stricmp__FPCcT0(const char*, const char*);
void RemoveLevel__5CGameFP6CLevel(void* game, void* level);
const char* DataFileName__5CGameCFPCc(void* game, const char* path);
void* FindLevelByFileName__5CGameCFPCc(void* game, const char* name);
void SetUpdated__6CLevelFi(void* level, int updated);
void* GetJinxedCamera__13CPlayerObjectFv(void* self);
void AddFollowAdditionalMovement(void* cam, const vector3* move);

extern char *m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void *object);
void *__ct__Q25x_std6stringFPCc(void *object, const char *source);
}

class CLevel {
public:
    void SetRendered(int bRender);
    void SetPendingReload(int pending);
};

struct PlayerSub {
    int mode;
    char pad[0xC];
    float value; // +0x10
};

struct Player {
    char pad[324];
    PlayerSub* sub;

    inline bool IsNull() const {
        return sub == 0;
    }

    inline bool IsValid() const {
        return sub != 0;
    }

    inline int GetMode() const {
        return !IsNull() ? sub->mode : 0;
    }

    inline float GetSubFloat() const {
        return !IsNull() ? sub->value : lbl_8027A3AC;
    }
    inline float GetSubFloatP(const float* p) const {
        return !IsNull() ? sub->value : *p;
    }
};

extern "C" void DeathAdvance__13CPlayerObjectFR6CActorf(Player* self, float dt) {
    union {
        struct {
            vector3 vec;
            int pad[2];
        } f;
        char str_buf[4];
        vector3 move;
    } frame;
    char* p = (char*)self;
    if (self->GetMode() != 124 && self->GetMode() != 119 && self->GetMode() != 209) {
        ReduceVelocity__13CPlayerObjectFf(self, dt);
    } else {
        if (*(int*)(p + 3244) != 0) {
            if (*(void**)(p + 276) == 0) {
                AddPhysics__6CActorFv(self);
            }
            *(float*)(*(char**)(p + 276) + 32) = lbl_8027A3A4;
        }
    }

    void* cam = *(void**)(p + 88);
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        const float* pZero = &lbl_8027A3AC;
        if (LivesLeft__13CPlayerObject(self) == 1) {
            SetLivesLeft__13CPlayerObjecti(self, LivesLeft__13CPlayerObject(self) - 1);
        } else if (LivesLeft__13CPlayerObject(self) > 0) {
            if (*(int*)(p + 2112) != 0) {
                int cond = 0;
                int m1 = self->GetMode();
                if (m1 == 124 || m1 == 209) {
                    if (self->GetSubFloatP(pZero) > lbl_8027A3B8) {
                        cond = 1;
                    }
                } else {
                    cond = *(int*)(p + 2612);
                }
                if (cond != 0) {
                    *(int*)(p + 2112) = 0;
                    float zero = lbl_8027A3AC;
                    if (self->IsValid()) {
                        self->sub->value = zero;
                    }
                    void* cam2 = *(void**)(p + 88);
                    vector3* vp = &frame.f.vec;
                    frame.f.vec.x = zero;
                    vp->y = zero;
                    vp->z = zero;
                    float f4 = lbl_8027A3B8;
                    float f5 = lbl_8027A3B0;
                    float f6 = lbl_8027A3A8;
                    ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(cam2, vp, zero, zero, zero, f4, f5, f6, zero, zero, 0);
                } else {
                    float val = (self->sub != 0) ? self->sub->value : lbl_8027A3AC;
                    if (val >= lbl_8027A3B4) {
                        int m = (self->sub != 0) ? self->sub->mode : 0;
                        if (m == 119) {
                            if (*(void**)(p + 280) == 0) {
                                AddFloatingPhysics__6CActor(self);
                            }
                            *(float*)(*(char**)(p + 280) + 24) = lbl_8027A3BC;
                            if (*(void**)(p + 280) == 0) {
                                AddFloatingPhysics__6CActor(self);
                            }
                            *(float*)(*(char**)(p + 280) + 12) = lbl_8027A3AC;
                        }
                    }
                }
            } else {
                float val = (self->sub != 0) ? self->sub->value : *pZero;
                if (val >= lbl_8027A3A8) {
                    if (LivesLeft__13CPlayerObject(self) > 1) {
                        void* game = _g_JinxedGame;
                        SetLivesLeft__13CPlayerObjecti(self, LivesLeft__13CPlayerObject(self) - 1);
                        void* level = *(void**)(p + 88);
                        ((CLevel*)level)->SetRendered(1);
                        CleanLevels__5CGameFv(game);
                        fn_80155AA0(game);

                        const char* filename = *(const char**)(*(char**)(p + 88) + 44);
                        if (x_strstr__FPCcT0(filename, lbl_8027A350) != 0) {
                            int len = x_strlen__FPCc(filename);
                            const char* end = filename + len;
                            const char* s = end - 12;
                            if (len > 11) {
                                if (x_strnicmp__FPCcT0i(s, lbl_8027A350, 7) == 0) {
                                    if (x_stricmp__FPCcT0(end - 4, lbl_8027A358) == 0) {
                                        int one = '1';
                                        int b = 0;
                                        if (s[7] >= one) {
                                            b = (s[7] <= '6');
                                        }
                                        if (b != 0) {
                                            RemoveLevel__5CGameFP6CLevel(game, *(void**)(p + 88));
                                            __ct__Q25x_std6stringFPCc(frame.str_buf, DataFileName__5CGameCFPCc(game, lbl_8027A360));
                                            void* foundLevel = FindLevelByFileName__5CGameCFPCc(game, *(char**)frame.str_buf);
                                            if (foundLevel != 0) {
                                                SetUpdated__6CLevelFi(foundLevel, 1);
                                                ((CLevel*)foundLevel)->SetPendingReload(1);
                                            }
                                            if (*(char**)frame.str_buf != m_EmptyData__Q25x_std6string) {
                                                Delete__Q25x_std6stringFv(frame.str_buf);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    int m2 = (self->sub != 0) ? self->sub->mode : 0;
    if (m2 == 124) {
        frame.move.x = lbl_8027A3AC;
        vector3* mp = &frame.move;
        mp->y = dt;
        mp->z = lbl_8027A3AC;
        AddFollowAdditionalMovement(GetJinxedCamera__13CPlayerObjectFv(self), mp);
    }
}
