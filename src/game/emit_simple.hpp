#ifndef GAME_EMIT_SIMPLE_HPP
#define GAME_EMIT_SIMPLE_HPP
#pragma interface

// CEmitSimple: an emitter that draws many particles without an object for each. Its particles stand in blocks of six.
// INFERRED: the member names.
#include "game/emit.hpp"

// Six particles
struct SimpleParticleChunk {
    enum { kSize = 6 };

    SimpleParticleChunk* m_pNext;       // 0
    int m_Count;                        // 4
    CSimpleParticle m_Particles[kSize]; // 8

    CSimpleParticle* begin();
    CSimpleParticle* end();
};

// Retail has no separate copies of these functions
#pragma interface "emit_simple_inlines"
inline CSimpleParticle* SimpleParticleChunk::begin() { return m_Particles; }
inline CSimpleParticle* SimpleParticleChunk::end() { return m_Particles + kSize; }
#pragma interface

class CEmitSimple : public CEmit {
public:
    int m_Word532;
    int m_ChunkCount;               // 536
    SimpleParticleChunk* m_pChunks; // 540
    float m_LastTime;               // 544
    float m_Gravity;                // 548
    float m_Alpha;                  // 552: 0 to 255

    CEmitSimple();
    virtual ~CEmitSimple();
    virtual void DePro_UpdateDebugAndProfileInfo();
    virtual void Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters);  // counts them
    virtual void Render();
    virtual void Advance(float time);
    virtual void Delete();
    virtual void Spawn(const CSpawnParticle& spawn);
    virtual int EmitOne(float time, int hasMatrix, const matrix4& matrix);

    int FreeRandom(int wholeChunk);                            // INFERRED: the name
    CSimpleParticle* NewParticle(int priority);                // INFERRED: the name
    void DeleteChunk(SimpleParticleChunk* chunk);              // the PS2 name is Delete
    void RenderSimples();

private:
    void Free(SimpleParticleChunk* chunk);                     // INFERRED: the name
    SimpleParticleChunk* NewChunk(int priority);               // INFERRED: the name
};

extern "C" {
// simple_particle.cpp
void InitializeSimpleParticle__11CEmitSimpleFP15CSimpleParticleP8CPartDeffiPC7matrix4(CEmitSimple* self, CSimpleParticle* particle, CPartDef* def, float time, int hasMatrix, const matrix4* spawnMatrix);
void KillSimpleParticle(CEmitSimple* emitter, CSimpleParticle* particle, CPartDef* def, SimpleParticleChunk* chunk);
void UpdateSimpleParticle__FP11CEmitSimpleP15CSimpleParticleP8CPartDeff(CEmitSimple* self, CSimpleParticle* particle, CPartDef* def, float time, SimpleParticleChunk* chunk);
void RenderSimpleParticle__FP11CEmitSimpleP15CSimpleParticleP8CPartDef(CEmitSimple* self, CSimpleParticle* particle, CPartDef* def);
}

#endif
