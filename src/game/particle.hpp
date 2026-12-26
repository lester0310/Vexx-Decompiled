#ifndef GAME_PARTICLE_HPP
#define GAME_PARTICLE_HPP
// CParticle: one particle, and the base class of the emitters. Particle.cpp writes the class table.
// particle_types.hpp includes this after CSimpleParticle, CPartDef and CParticleSystem.
#pragma interface

class CParticle : public CSimpleParticle {
public:
    enum Flag {
        IsParticle = 1,
        HasParent = 4,
        Bounces = 8,
        IsPlaced = 16,
        HasExtraMatrix = 32,
        HasLocalMatrix = 64,
        Follow = 0x80,
        DidPhysics = 0x100,
        WaitForChildren = 0x200,
        IsHeld = 0x400,
        FollowsActor = 0x800,
        FollowsParent = 0x1000,
        HitGround = 0x2000,
        Bounced = 0x4000,
        IsReady = 0x8000,
        RenderDisabled = 0x10000,
        IsScaled = 0x20000,
        ColorDone = 0x40000,
        AlphaDone = 0x80000,
        AnimationDone = 0x100000,
        PlaysBackwards = 0x200000,
        InTrigger = 0x400000,
        IsTransparent = 0x800000,
        HasExtraScale = 0x1000000,
        IsAlive = 0x40000000
    };

    CPartDef* m_pDef;           // 68
    CParticleSystem* m_pSystem; // 72
    CEmit* m_pParent;           // 76
    float m_Lifetime;           // 80
    unsigned int m_EmitIndex;   // 84
    float m_EmitFraction;       // 88: 0 to 1 over the particles that were emitted together
    float m_FrameRate;          // 92
    int m_Texture;              // 96
    float m_PulseRandom;        // 100
    unsigned char m_StartRed, m_StartGreen, m_StartBlue;        // 104
    unsigned char m_EndRed, m_EndGreen, m_EndBlue;              // 107
    short m_Generation;         // 110: number of particles above this one
    float m_PulseStart;         // 112
    int m_Word116;
    matrix4 m_Base;             // 120
    int m_LastFrame;            // 184
    unsigned int m_GameSpecificData;    // 188
    float m_GravityScale;       // 192
    float m_Gravity;            // 196
    vector3 m_NewPosition;      // 200
    vector3 m_Force;            // 212
    radian3f m_Rotation;        // 224
    float m_Float236;
    float m_Float240;
    vector3 m_Move;             // 244: the part of the move that is still to do
    float m_TimeScale;          // 256
    float m_Age;                // 260
    float m_EffectiveTime;      // 264: age after the time scale and formula, -1 when it must be made again
    vector3 m_ExtraScale;       // 268
    void* m_pSwoosh;            // 280
    matrix4* m_pSharedMatrix;   // 284
    matrix4 m_ExtraMatrix;      // 288
    matrix4 m_LocalMatrix;      // 352
    CPrevList* m_pPrevList;     // 416
    CParticle* m_pPrevRoot;     // 420
    CParticle* m_pNextRoot;     // 424
    CParticle* m_pPrevPriority; // 428
    CParticle* m_pNextPriority; // 432
    CParticle* m_pPrevRender;   // 436
    CParticle* m_pNextRender;   // 440
    CSounds* m_pSounds;         // 444
    CParentAlign* m_pParentAlign; // 448
    // 452: virtual table

    CParticle();
    virtual ~CParticle();
    virtual void SetGameSpecificData(unsigned int data);
    virtual void SetRenderDisabled(int disabled);
    virtual void TellActorWeDied();
    virtual void DePro_UpdateDebugAndProfileInfo();
    virtual void Validate();
    virtual int DePro_GetTypeOfParticle();
    virtual void Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters);  // counts them
    virtual void Render();
    virtual void Advance(float time);
    virtual void Remove();
    virtual void Delete();
    virtual void CheckRemove();
    virtual void Spawn(const CSpawnParticle& spawn);
    virtual int GetChildCount();
    virtual int GetEmittedCount();
    virtual CActor* GetActorFromRoot() const;
    virtual CActor* GetActor();
    virtual int IsFollowingActor();
    virtual void LoadSound(const void* info, int id);
    virtual void SetSounds(CSounds* sounds);

    void RemoveParticleReferences();
    int ClipToCollisionSurface();
    void UpdateEffectiveTime();
    void UpdateAlpha();
    void UpdateColor();
    int AdvanceColorSingle(float time, int first, int second, int third);
    void UpdateScale();
    void AdvancePhysics(float time, const matrix4* base, const vector3* offset);
    int SetNewPhyPos(float time);
    void BounceEvent(const CCollision* collision, float a, float b);
    void BouncePhysics(const CCollision* collision, float a, float b, float& c);
    void AdvanceBaseNotFollow(int& changed);
    void AdvanceBaseFollow(int& changed, const matrix4& base);
    void AdvanceBaseFollowActor(int& changed);
    void SetupAnimation();
    void UpdateAnimation();
    void ApplyFormulas(CPartDef* def, matrix4& matrix);
    unsigned int CountSiblings() const;
    void Place(const vector3& position, const radian3f& angles, float scale);
    void Setup_ParentAlign();
    void AlignDirection();
    int CollideNonBounce();
    void KillButWaitForChildren();
    int Direction(vector3& direction);
    void SetEmitIndex(unsigned int index);
    void AddVelocity(const vector3& velocity);
    void SetIsAlive(int alive);
    void TellSwooshWeDied();
    vector2 Rotate2D(float x, float y, float s, float c);
    void Align(matrix4& result, const matrix4& base);
    void AlignCamera(matrix4& result, const matrix4& base);
    void AlignAxis(matrix4& result, const matrix4& base);
    void AlignCameraUp(matrix4& result, const matrix4& base);
    void AlignFlat(matrix4& result, const matrix4& base);
    void AlignFlatDown(matrix4& result, const matrix4& base);
    void AlignBase(matrix4& result, const matrix4& base);
    void AlignParent1(matrix4& result, const matrix4& base);
    void AlignParent2(matrix4& result, const matrix4& base);
    void AlignWorld(matrix4& result, const matrix4& base);
    void AlignDefault(matrix4& result, const matrix4& base);
    vector3 CameraPosition() const;
    CLevel* Level() const;
    void RotateZ(matrix4& result, float angle);
    void RotateY(matrix4& result, float angle);
    int GetTrackingId() const;
    void SetTrackingId(int id);
    CParticle* GetRoot() const;
    void RenderOne(matrix4& matrix);

    bool Is(Flag flag) const;
    int Texture();
    void SetColor(unsigned char r, unsigned char g, unsigned char b);
    void SetNewPosition(const vector3& position);
    void SetForce(const vector3& force);
    void SetExtraMatrix(const matrix4& matrix);
    void StopMoving();
    const vector3& NewPosition() const;
    const matrix4& Base() const;
    const vector3& Force() const;
    void SetAngles(const radian3f& angles);
    void SetMove(const vector3& move);
    const radian3f& Angles() const;
    CParticleSystem* System() const;
    CRenderParticleTable* RenderTable() const;
    int AbsoluteTexture(const CPartDef* def);
    void SetAge(float age);
    // How far the particle fell because of gravity alone.
    float FallDistance(float age) const;
    float Lifetime() const;
    float EffectiveTime();
    float EvaluateFormulaTime();
    float EvaluateFormulaAlpha();
    float EvaluateFormulaXScale();
    float EvaluateFormulaYScale();
    float EvaluateFormulaZScale();
    float EvaluateFormulaXRot();
    float EvaluateFormulaYRot();
    float EvaluateFormulaZRot();
    float EvaluateFormulaX();
    float EvaluateFormulaY();
    float EvaluateFormulaZ();
};

// Retail has no separate copies of these functions
#pragma interface "particle_inlines"
inline bool CParticle::Is(Flag flag) const { return m_Flags.IsSet(flag); }
inline int CParticle::Texture() {
    if (!Is(AnimationDone))
        UpdateAnimation();
    return m_Texture;
}
inline void CParticle::SetColor(unsigned char r, unsigned char g, unsigned char b) {
    m_Color.r = r;
    m_Color.g = g;
    m_Color.b = b;
}
inline void CParticle::SetNewPosition(const vector3& position) { m_NewPosition = position; }
inline void CParticle::SetForce(const vector3& force) { m_Force = force; }
inline void CParticle::SetExtraMatrix(const matrix4& matrix) { m_ExtraMatrix = matrix; }
inline void CParticle::StopMoving() {
    m_Move.Zero();
    m_Velocity.Zero();
    m_Force.Zero();
    m_Gravity = 0.0f;
    m_Float236 = 0.0f;
    m_Float240 = 0.0f;
    m_RollSpeed = 0.0f;
}
inline const vector3& CParticle::NewPosition() const { return m_NewPosition; }
inline const matrix4& CParticle::Base() const { return m_Base; }
inline const vector3& CParticle::Force() const { return m_Force; }
inline void CParticle::SetAngles(const radian3f& angles) { m_Rotation = angles; }
inline void CParticle::SetMove(const vector3& move) { m_Move = move; }
inline const radian3f& CParticle::Angles() const { return m_Rotation; }
inline CParticleSystem* CParticle::System() const { return m_pSystem; }
inline CRenderParticleTable* CParticle::RenderTable() const { return m_pSystem->m_pRenderTable; }
inline int CParticle::AbsoluteTexture(const CPartDef* def) { return def->m_BaseTexture + Texture(); }
inline void CParticle::SetAge(float age) {
    m_Age = age;
    if (m_Age < 0.0f)
        m_Age = 0.0f;
    m_EffectiveTime = -1.0f;
}
inline float CParticle::FallDistance(float age) const {
    float distance = m_Gravity * 0.5f;
    distance *= age;
    distance *= age;
    return distance;
}
inline float CParticle::Lifetime() const { return m_Lifetime; }
inline float CParticle::EffectiveTime() {
    if (m_EffectiveTime < 0.0f)
        UpdateEffectiveTime();
    return m_EffectiveTime;
}
#define EVALUATE_FORMULA(what)                                                                                         \
    inline float CParticle::EvaluateFormula##what() {                                                                  \
        CParticleFormulaHandler::SetParticle(this, m_Age);                                                             \
        int used;                                                                                                      \
        if (m_pDef->m_p##what##Function)                                                                               \
            return m_pDef->m_p##what##Function();                                                                      \
        return CParticleFormulaHandler::Evaluate(m_pDef->m_##what##Formula, &used);                                    \
    }
EVALUATE_FORMULA(Time)
EVALUATE_FORMULA(Alpha)
EVALUATE_FORMULA(XScale)
EVALUATE_FORMULA(YScale)
EVALUATE_FORMULA(ZScale)
EVALUATE_FORMULA(XRot)
EVALUATE_FORMULA(YRot)
EVALUATE_FORMULA(ZRot)
EVALUATE_FORMULA(X)
EVALUATE_FORMULA(Y)
EVALUATE_FORMULA(Z)
#undef EVALUATE_FORMULA
#pragma interface

#endif
