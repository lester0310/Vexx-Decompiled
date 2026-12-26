#ifndef GAME_EMIT_HPP
#define GAME_EMIT_HPP
#pragma interface

// CEmit: a particle that makes other particles, at a point or spread over a shape.
// Class and method names are from the PS2 build. Member names are descriptive.
#include "game/emit_shape.hpp"

class CEmit : public CParticle {
public:
    enum EmitFlag { IsFinished = 1, IsPaused = 2 };

    CSpawnParticleVars m_SpawnVars;     // 456
    CEmitDef* m_pEmitDef;       // 488
    float m_AlphaFadeOut;       // 492: -1 when it must be made again
    float m_LastEmitTime;       // 496
    int m_ChildCount;           // 500
    int m_EmittedCount;         // 504
    int m_ParticleCount;        // 508: emitted, less those that a pool took back
    float m_CullRadius;         // 512
    unsigned int m_EmitFlags;   // 516
    CParticle* m_pChildren;     // 520
    CEmitShapeData* m_pShape;   // 524
    float m_Interval;           // 528: seconds between two particles

    CEmit();
    virtual ~CEmit() {
        delete ShapeData();
    }
    virtual int GetChildCount() { return m_ChildCount; }
    virtual int GetEmittedCount() { return m_EmittedCount; }
    // Name INFERRED (not recovered): class from the PS2 build, method name is ours.
    CEmitShapeData* ShapeData() { return m_pShape; }
    virtual CActor* GetActor() { return m_SpawnVars.m_Actor; }
    virtual int IsFollowingActor() { return m_SpawnVars.m_Word4; }

    virtual void Delete();
    virtual void DePro_UpdateDebugAndProfileInfo();
    virtual int DePro_GetTypeOfParticle();
    virtual void Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters);  // counts them
    virtual void Validate();
    void AddVelocity(const vector3& velocity);
    void Place(const vector3& position, const radian3f& angles, float scale);
    virtual void SetGameSpecificData(unsigned int data);
    void DelayEmission(float time);
    virtual void Remove();
    virtual void CheckRemove();
    void AddChild(CParticle* particle);
    virtual CActor* GetActorFromRoot() const;
    virtual void SetRenderDisabled(int disabled);
    virtual void TellActorWeDied();
    virtual void Spawn(const CSpawnParticle& spawn);
    virtual void Advance(float time);
    virtual int EmitOne(float time, int hasMatrix, const matrix4& matrix);  // 176

    void UpdateAlphaFadeOut();
    void CheckEmit(float time);
    void EmitSome(unsigned int count, float interval, float time);
    int GetPosFromShape(matrix4& matrix);
    void SetEmitAngle(matrix4& matrix);
    int CameraDistanceAcceptable();
    // Each gives the place of the next particle. The two with a result can end the emitter.
    void ShapeLine(matrix4& matrix);
    void ShapeRect(matrix4& matrix);
    void ShapeRectEdge(matrix4& matrix);
    void ShapeCircle(matrix4& matrix);
    void ShapeCylinder(matrix4& matrix);
    void ShapeCone(matrix4& matrix);
    void ShapeConic(matrix4& matrix);
    void ShapePyramid(matrix4& matrix);
    void ShapeEnagon(matrix4& matrix);
    void ShapeBox(matrix4& matrix);
    void ShapeBoxEdge(matrix4& matrix);
    int ShapeSphere(matrix4& matrix);
    int ShapeSphereEdge(matrix4& matrix);
    void ShapeTri(matrix4& matrix);
    void ShapeTriCenter(matrix4& matrix);
    void ShapeTriEdge(matrix4& matrix);
};

// No member of CEmit, because Emit.cpp would then write a separate copy of it
static inline float CurrentAlphaFadeOut(CEmit* emitter) {
    if (emitter->m_AlphaFadeOut < 0.0f)
        emitter->UpdateAlphaFadeOut();
    return emitter->m_AlphaFadeOut;
}

#endif
