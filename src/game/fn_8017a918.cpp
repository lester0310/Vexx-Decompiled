static inline void set114(int& st, double a, float b) { if (a >= b) st = 114; else st = 112; }
// Vexx (GJXP51) - Span Area 1: fn_8017a918
// Address: 0x8017A918 - 0x8017AC60 (size 0x348)

struct vector3 {
    float x, y, z;
    inline float Dot(const vector3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct FlagHelper {
    int val;
    bool IsNonZero() const { return val != 0; }
};

extern "C" {
extern const float lbl_8027A65C;
extern const float lbl_8027A660;
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void*);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void*);
void AddPhysics__6CActorFv(void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void* GetJinxedCamera__13CPlayerObjectFv(void*);
void PlayerLanded__13CJinxedCameraFv(void*);

void LandFromFallMode__13CPlayerObjectFv(void* self) {
    vector3 stack_add;
    *(float*)((char*)self + 2116) = lbl_8027A65C;
    *(float*)((char*)self + 2808) = lbl_8027A660;
    int state = 1;

    *(vector3*)((char*)self + 2444) = *(vector3*)((char*)self + 2368);

    int cond = 0;
    if (*(float*)((char*)self + 1444) == lbl_8027A65C) {
        cond = (*(float*)((char*)self + 1448) == lbl_8027A65C);
    }
    if (!cond) {
        float f1_1 = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
        *(float*)((char*)self + 2120) = f1_1;
        float f1_2 = CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
        *(float*)((char*)self + 2120) *= f1_2;

        if (*(void**)((char*)self + 276) == 0) {
            AddPhysics__6CActorFv(self);
        }
        void* sub = *(void**)((char*)self + 276);
        const vector3* pDir = (const vector3*)((char*)self + 2356);
        vector3* pTarget = (vector3*)((char*)sub + 28);
        float dot = pTarget->Dot(*pDir);
        float diff = *(float*)((char*)self + 2120) - dot;
        stack_add.x = pDir->x * diff;
        stack_add.y = pDir->y * diff;
        stack_add.z = pDir->z * diff;
        pTarget->x += stack_add.x;
        pTarget->y += stack_add.y;
        pTarget->z += stack_add.z;
    }

    void* cam = *(void**)((char*)self + 88);
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        float v644 = *(float*)((char*)self + 644);
        double v644_d = v644;
        float v800 = *(float*)((char*)self + 800);
        if (v644 >= v800) {
            void* obj324 = *(void**)((char*)self + 324);
            int code324 = obj324 ? *(int*)obj324 : 0;
            if (code324 != 92) {
                set114(state, v644_d, *(float*)((char*)self + 804));
            } else {
                state = 115;
            }
        } else {
            int cond2 = 0;
            if (*(float*)((char*)self + 1444) == lbl_8027A65C) {
                cond2 = (*(float*)((char*)self + 1448) == lbl_8027A65C);
            }
            if (cond2) {
                *(int*)((char*)self + 2616) = 109;
            }
        }
    }

    if (state == 1) {
        if (((FlagHelper*)((char*)self + 3376))->IsNonZero()) {
            state = 8;
        } else if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction((char*)self + 1328, 7) != 0) {
            void* obj = *(void**)((char*)self + 324);
            int val = obj ? *(int*)((char*)obj + 4) : 0;
            if (val == 37) {
                *(int*)((char*)self + 2828) = 1;
            }
            state = 25;
        } else {
            float spd = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self) * CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
            if (!(spd < *(float*)((char*)self + 656))) {
                if (spd < *(float*)((char*)self + 660)) {
                    state = 2;
                } else if (spd < *(float*)((char*)self + 664)) {
                    state = 3;
                } else if (spd < *(float*)((char*)self + 668)) {
                    state = 4;
                } else if (*(int*)((char*)self + 2220) == 2) {
                    if (spd > *(float*)((char*)self + 672)) {
                        state = 36;
                    }
                } else {
                    state = 5;
                }
            }
        }
    }

    cam = *(void**)((char*)self + 88);
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        void* obj = *(void**)((char*)self + 324);
        int code = obj ? *(int*)obj : 0;
        if (code != 92) {
            if (code == 110) {
                state = 114;
            }
        } else {
            state = 115;
        }
    }

    char* vtbl = *(char**)((char*)self + 608);
    char* desc = vtbl + 608;
    char* adj = (char*)self + *(short*)desc;
    (*(void (**)(void*, int))(desc + 4))(adj, state);

    if (GetJinxedCamera__13CPlayerObjectFv(self) != 0) {
        PlayerLanded__13CJinxedCameraFv(GetJinxedCamera__13CPlayerObjectFv(self));
    }
}
}
