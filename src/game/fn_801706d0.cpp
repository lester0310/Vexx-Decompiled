// Vexx (GJXP51) - Span Area 1: fn_801706d0
// Address: 0x801706D0 - 0x80170988 (size 0x2B8)
// Symbol: PoleIdleAdvance__13CPlayerObjectFR6CActorf
// Needs .rodata split 0x8027A27C-0x8027A294 (0.0f, 0.01f, 0.3f, 0.017453292f,
// 0.7f, 0.1f — owned exclusively by this unit).

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

struct radian3 {
    float X, Y, Z;
};

struct CState {
    int m_Header[4];
    float m_Timer;        // 0x10
};

struct CPole {
    char m_Header[46];
    char m_Active;        // 0x2E
};

struct CCollision {
    char m_Data[112];
};

struct CActor {
    char m_Base0[72];
    vector3 m_Pos;        // 0x48
    int m_Field54;
    void* m_Level;        // 0x58
    char m_Base5C[324 - 92];
    CState* m_State;      // 0x144
    char m_Base148[608 - 328];
    // GCC 2.95 places CActor's vptr at +0x260 (608)
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void SetMode(int mode); // vtable +0x260
};

struct CPlayerObject : CActor {
    char m_Body264[1444 - 612];
    float m_StickX;       // 0x5A4
    float m_StickY;       // 0x5A8
    char m_Body5AC[2660 - 1452];
    int m_ClimbState;     // 0xA64
    char m_BodyA68[2704 - 2664];
    CPole* m_Pole;        // 0xA90
    char m_BodyA94[2748 - 2708];
    float m_PoleAngle;    // 0xABC
};

extern "C" {
    extern const float lbl_802A7B04; // 360.0f

    int KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(void*, float);
    void TurnPlayerByRadians__13CPlayerObjectFf(void*, float);
    vector3 PositionBetweenHandsOnPole__13CPlayerObjectCFv(void*);
    int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);
    void GetRotations__6CActorCFP7radian3(void*, radian3*);
    float fn_80196DEC(void*, void*);
    void SetRotations__6CActorFRC7radian3(void*, const radian3&);
    void SetPosition__6CActorFRC7vector3(void*, const vector3&);
    float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(void*, void*);
    int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        void*, CCollision&, void*, int, const vector3&, const vector3&, float);
}

static inline float AbsF(float x) {
    return x < 0.0f ? -x : x;
}

extern "C" void PoleIdleAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self, float dt) {
    int res = (KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(self, dt) == 0);

    CState* pState = self->m_State;
    float timer = pState ? pState->m_Timer : 0.0f;
    if (timer < 0.01f) {
        return;
    }

    if (self->m_Pole->m_Active == 0) {
        self->SetMode(1);
        return;
    }

    if (self->m_StickY > 0.3f) {
        switch (self->m_ClimbState) {
        case 0:
            self->SetMode(74);
            break;
        case 1:
            self->SetMode(75);
            break;
        case 2:
        default:
            self->m_ClimbState = 0;
            self->SetMode(74);
            break;
        }
        return;
    }

    float stickX = self->m_StickX;
    if (AbsF(stickX) > 0.3f) {
        TurnPlayerByRadians__13CPlayerObjectFf(self, stickX * (lbl_802A7B04 * 0.017453292f) * dt);

        vector3 newPos = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
        vector3 delta = newPos;
        const vector3& pos = self->m_Pos;
        delta.X -= pos.X;
        delta.Y -= pos.Y;
        delta.Z -= pos.Z;

        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, delta, 0, 0) == 0) {
            radian3 rot;
            GetRotations__6CActorCFP7radian3(self, &rot);
            rot.Y = fn_80196DEC(self, self->m_Pole);
            SetRotations__6CActorFRC7radian3(self, rot);

            vector3 pos2 = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
            SetPosition__6CActorFRC7vector3(self, pos2);
        }

        self->m_PoleAngle = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(self, self->m_Pole);
    }

    if (AbsF(self->m_StickY) > 0.3f && res == 0) {
        vector3 start = self->m_Pos;
        vector3 dir(0.0f, 0.7f, 0.0f);
        CCollision col;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->m_Level, col, self, 3, start, dir, 0.1f) == 0) {
            self->SetMode(73);
        }
    }
}
