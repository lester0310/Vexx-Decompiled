struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A158;
extern const float lbl_8027A15C;
extern const float lbl_8027A160;
extern const float lbl_8027A164;
extern const float lbl_8027A168;
extern const float lbl_8027A16C;

void CalculateAirborneMovement__13CPlayerObjectFfi(void*, int);
void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void*);
float x_1oversqrt__Ff(float);
void fn_8017A108(void*, float);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void AddPhysics__6CActorFv(void*);
extern vector3 m_ZeroVector__6CActor;
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);
int AttemptCliffGrab__13CPlayerObjectFv(void*);
void Fall__13CPlayerObjectFi(void*, int);
void EnterWater__13CPlayerObjectFv(void*);

static inline void CopyNormalizedDirection(vector3* dst, char* parent) {
    vector3* d = dst;
    const vector3* src = (vector3*)(parent + 1472);
    int xx = *(int*)(parent + 1472);
    int yy = *(int*)&src->y;
    int zz = *(int*)&src->z;
    *(int*)&dst->x = xx;
    *(int*)&d->y = yy;
    *(int*)&d->z = zz;
    float inv = 0.0f;
    float x = dst->x;
    float y = d->y;
    float z = d->z;
    d = 0;
    vector3* normal = dst;
    float sq = x*x + y*y + z*z;
    float eps = lbl_8027A160;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        dst->x *= inv;
        float ny = normal->y * inv;
        float nz = normal->z * inv;
        normal->y = ny;
        normal->z = nz;
    } else {
        float scale = lbl_8027A164;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx*sx + sy*sy + sz*sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            dst->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}

static inline void ChangeMode(char* self, int code) {
    char* vtbl = *(char**)(self + 608);
    char* adj = self + *(short*)(vtbl + 608);
    (*(void (**)(void*, int))(vtbl + 612))(adj, code);
}

void JumpAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {

    // Reuse these temporaries after guarded reads to preserve the branch layout.
    int tmp;
    float threshold;
    if ((*(int*)(self + 2668) & 1) != 0) {
        if (*(float*)(self + 2816) <= lbl_8027A158) {
            CalculateAirborneMovement__13CPlayerObjectFfi(self, 0);
        }
    }

    if ((*(int*)(self + 2668) & 32) != 0) {
        CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);

        float turnStep = *(float*)(self + 736) * lbl_8027A15C * dt;
        void* modeData = *(void**)(self + 324);
        int initialMode = modeData ? *(int*)modeData : 0;

        if (initialMode == 83) {
            int idle = 0;
            if (*(float*)(self + 1444) == lbl_8027A158) idle = *(float*)(self + 1448) == lbl_8027A158;
            if (!idle) {
                vector3 v;
                CopyNormalizedDirection(&v, self);
                vector3* n = &v;
                vector3* reference = (vector3*)(self + 2596);
                float dot = *(float*)(self + 2596) * v.x + reference->y * n->y + reference->z * n->z;
                if (dot < lbl_8027A158) {
                    dot = -dot;
                    turnStep *= lbl_8027A168 - dot;
                }
            }
        }

        fn_8017A108(self, turnStep);
    }

    {
        if ((*(int*)(self + 2668) & 2) != 0) {
            if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self + 1328, 0) == 0) {
                if (*(void**)(self + 276) == 0) {
                    AddPhysics__6CActorFv(self);
                }
                void* phys = *(void**)(self + 276);
                vector3* velocity = (vector3*)((char*)phys + 28);
                velocity->y *= *(float*)(self + 732);
            }
        }

        void* obj324 = *(void**)(self + 324);
        int code = obj324 ? *(int*)obj324 : 0;
        if (code != 10) {
            void* phys = *(void**)(self + 276);
            vector3* vel = phys ? (vector3*)((char*)phys + 28) : &m_ZeroVector__6CActor;
            if (vel->y < *(float*)(self + 764)) {
                if (*(int*)(self + 2620) != 172) {
                    void* mode = *(void**)(self + 324);
                    int next;
                    if (mode) {
                        tmp = *(int*)mode;
                        next = tmp;
                    } else {
                        next = 0;
                    }
                    if (next != 85) {
                        *(int*)(self + 2620) = 172;
                        PlayAnyModeAnimationFrom__6CActorFi(self, 172);
                    }
                }
            }
        }

        void* phys2 = *(void**)(self + 276);
        vector3* vel2 = phys2 ? (vector3*)((char*)phys2 + 28) : &m_ZeroVector__6CActor;
        if (vel2->y <= lbl_8027A158) {
            *(float*)(self + 2196) = lbl_8027A158;
            if (AttemptCliffGrab__13CPlayerObjectFv(self) == 0) {
                void* o324 = *(void**)(self + 324);
                int c = o324 ? *(int*)o324 : 0;
                if (c == 31) goto switch32;
                if (c != 83) goto otherMode;
                ChangeMode(self, 84);
                return;
            switch32:
                ChangeMode(self, 32);
                return;
            otherMode:
                {
                    Fall__13CPlayerObjectFi(self, 1);
                    void* o324_2 = *(void**)(self + 324);
                    int c2 = o324_2 ? *(int*)o324_2 : 0;
                    if (c2 == 37) {
                        *(float*)(self + 2812) = lbl_8027A158;
                        *(float*)(self + 2816) = lbl_8027A16C;
                        *(int*)(self + 2820) = *(int*)((char*)*(void**)(self + 88) + 392);
                    }
                    return;
                }
            }
        } else {
            tmp = *(int*)(self + 2668);
            if ((tmp & 4) == 0) {
                *(float*)(self + 2196) = lbl_8027A168;
            }
            void* o324 = *(void**)(self + 324);
            float elapsed;
            if (o324) {
                threshold = *(float*)((char*)o324 + 16);
                elapsed = threshold;
            } else {
                elapsed = lbl_8027A158;
            }
            threshold = lbl_8027A16C;
            if (elapsed > threshold) {
                if ((*(char*)(self + 105) & 32) != 0) {
                    EnterWater__13CPlayerObjectFv(self);
                }
            }
        }
    }
}
}
