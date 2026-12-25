// Vexx (GJXP51) - Span Area 1: fn_801723ec
// Address: 0x801723EC - 0x8017283C (size 0x450)
// Symbol: DeathAdvance__13CPlayerObjectFR6CActorf (DeathAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
void SetRendered__6CLeveli(CLevel*, int);       // CLevel::SetRendered
void SetPendingReload__6CLeveli(CLevel*, int);  // CLevel::SetPendingReload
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
void AddFollowAdditionalMovement(void* cam, const vector3* move);

extern char *m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void *object);
void *__ct__Q25x_std6stringFPCc(void *object, const char *source);
}

static inline bool IsNull(const CPlayerObject* player) {
    return player->m_mode.Get() == 0;
}

static inline bool IsValid(const CPlayerObject* player) {
    return player->m_mode.Get() != 0;
}

static inline int GetMode(const CPlayerObject* player) {
    return !IsNull(player) ? player->m_mode->m_current : 0;
}

static inline float GetSubFloatP(const CPlayerObject* player, const float* p) {
    return !IsNull(player) ? player->m_mode->m_time : *p;
}

void CPlayerObject::DeathAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    union {
        struct {
            float vec[3];
            int pad[2];
        } f;
        char str_buf[4];
        float move[3];
    } frame;
    if (GetMode(self) != 124 && GetMode(self) != 119 && GetMode(self) != 209) {
        self->ReduceVelocity(dt);
    } else {
        if (self->m_isDead != 0) {
            if (self->m_physics == 0) {
                self->AddPhysics();
            }
            self->m_physics->m_velocity.y = lbl_8027A3A4;
        }
    }

    CLevel* cam = self->m_level;
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        const float* pZero = &lbl_8027A3AC;
        if (LivesLeft__13CPlayerObject(self) == 1) {
            SetLivesLeft__13CPlayerObjecti(self, LivesLeft__13CPlayerObject(self) - 1);
        } else if (LivesLeft__13CPlayerObject(self) > 0) {
            if (self->m_isDying != 0) {
                int cond = 0;
                int m1 = GetMode(self);
                if (m1 == 124 || m1 == 209) {
                    if (GetSubFloatP(self, pZero) > lbl_8027A3B8) {
                        cond = 1;
                    }
                } else {
                    cond = self->unknown2612;
                }
                if (cond != 0) {
                    self->m_isDying = 0;
                    float zero = lbl_8027A3AC;
                    if (IsValid(self)) {
                        self->m_mode->m_time = zero;
                    }
                    CLevel* cam2 = self->m_level;
                    vector3* vp = reinterpret_cast<vector3*>(frame.f.vec);
                    frame.f.vec[0] = zero;
                    vp->y = zero;
                    vp->z = zero;
                    float f4 = lbl_8027A3B8;
                    float f5 = lbl_8027A3B0;
                    float f6 = lbl_8027A3A8;
                    ActivateScreenFlash__6CLevelFffffffffRC7vector3PC7CCamera(cam2, vp, zero, zero, zero, f4, f5, f6, zero, zero, 0);
                } else {
                    float val = (self->m_mode.Get() != 0) ? self->m_mode->m_time : lbl_8027A3AC;
                    if (val >= lbl_8027A3B4) {
                        int m = (self->m_mode.Get() != 0) ? self->m_mode->m_current : 0;
                        if (m == 119) {
                            if (self->m_floatingPhysics.Get() == 0) {
                                AddFloatingPhysics__6CActor(self);
                            }
                            self->m_floatingPhysics->m_density = lbl_8027A3BC;
                            if (self->m_floatingPhysics.Get() == 0) {
                                AddFloatingPhysics__6CActor(self);
                            }
                            self->m_floatingPhysics->unknown8[1] = lbl_8027A3AC;
                        }
                    }
                }
            } else {
                float val = (self->m_mode.Get() != 0) ? self->m_mode->m_time : *pZero;
                if (val >= lbl_8027A3A8) {
                    if (LivesLeft__13CPlayerObject(self) > 1) {
                        void* game = _g_JinxedGame;
                        SetLivesLeft__13CPlayerObjecti(self, LivesLeft__13CPlayerObject(self) - 1);
                        CLevel* level = self->m_level;
                        SetRendered__6CLeveli(level, 1);
                        CleanLevels__5CGameFv(game);
                        fn_80155AA0(game);

                        const char* filename = self->m_level->m_name;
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
                                            RemoveLevel__5CGameFP6CLevel(game, self->m_level);
                                            __ct__Q25x_std6stringFPCc(frame.str_buf, DataFileName__5CGameCFPCc(game, lbl_8027A360));
                                            CLevel* foundLevel = (CLevel*)FindLevelByFileName__5CGameCFPCc(game, *(char**)frame.str_buf);
                                            if (foundLevel != 0) {
                                                foundLevel->SetUpdated(1);
                                                SetPendingReload__6CLeveli(foundLevel, 1);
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

    int m2 = (self->m_mode.Get() != 0) ? self->m_mode->m_current : 0;
    if (m2 == 124) {
        frame.move[0] = lbl_8027A3AC;
        vector3* mp = reinterpret_cast<vector3*>(frame.move);
        mp->y = dt;
        mp->z = lbl_8027A3AC;
        AddFollowAdditionalMovement(self->GetJinxedCamera(), mp);
    }
}
