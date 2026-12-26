// Vexx (GJXP51) - CEmitSimple: an emitter that draws many particles without an object for each
// INFERRED: the file name, from the class.
// Range: 0x8012B0B4 - 0x8012BD28 (3188 bytes, 13 functions). Built with -mps-float. Owns .rodata
// 0x8026F8D0-0x8026FA78.
#pragma implementation "emit_simple.hpp"
#include "game/emit_simple.hpp"

extern "C" {
// quad_renderer.cpp: before and after the simple particles. Both are empty on GameCube.
void RenderSetSimpleVars__FQ28CPartDef18PART_TEXBLEND_TYPEi(int renderFlags, void* texture);
void RenderResetSimpleVars__Fv();

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026F8D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026F8FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026F918[] = "Filename not saved in release builds.";
}
void* operator new(unsigned int size, x_std_PlacementNewDummy* memory);

static inline int Lives(const CSimpleParticle* particle) {
    int isAlive = 1;
    if ((particle->m_Flags.bits & CParticle::IsAlive) == 0) isAlive = 0;
    return isAlive;
}

// Retail has no separate copy of this function
#pragma interface "emit_simple_inlines"
inline void CEmitSimple::Free(SimpleParticleChunk* chunk) {
    CSimpleParticle* particle = chunk->begin();
    CSimpleParticle* end = chunk->end();
    for (; particle < end; particle++) particle->~CSimpleParticle();
    m_pSystem->m_pMemory->DeleteBuffer(chunk);
}
#pragma interface

// 0x8012B0B4 (284 bytes)
CEmitSimple::~CEmitSimple() {
    if (m_pEmitDef != 0) {
        CPartDef* def = m_pEmitDef->FirstParticle();
        while (m_pChunks != 0) {
            SimpleParticleChunk* chunk = m_pChunks;
            CSimpleParticle* end = chunk->end();
            for (CSimpleParticle* particle = chunk->begin(); particle != end; particle++) {
                if (Lives(particle)) KillSimpleParticle(this, particle, def, m_pChunks);
            }
            SimpleParticleChunk* first = m_pChunks;
            m_pChunks = first->m_pNext;
            DeleteChunk(first);
            m_ChunkCount--;
        }
    }
}

// 0x8012B1D0 (292 bytes)
void CEmitSimple::DePro_UpdateDebugAndProfileInfo() {
    CPartDef* def = m_pEmitDef->FirstParticle();
    m_pDef->ConsiderPossibleOldestParticle(this, m_pSystem->m_TimeStep - m_SpawnTime);
    m_pDef->m_DebugCount++;
    m_pSystem->m_DebugEmitters++;
    m_pEmitDef->m_EmitterCount++;
    for (SimpleParticleChunk* chunk = m_pChunks; chunk != 0; chunk = chunk->m_pNext) {
        CSimpleParticle* particle = chunk->begin();
        CSimpleParticle* end = chunk->end();
        for (; particle != end; particle++) {
            if (Lives(particle)) def->m_DebugCount++;
        }
    }
    for (CParticle* child = m_pChildren; child != 0; child = child->m_pNextRoot) child->DePro_UpdateDebugAndProfileInfo();
}

// 0x8012B2F4 (280 bytes)
void CEmitSimple::Spawn(const CSpawnParticle& spawn) {
    CEmit::Spawn(spawn);
    CPartDef* def = m_pEmitDef->FirstParticle();
    m_pEmitDef->SetFlag(64, 1);
    m_ChunkCount = 0;
    m_pChunks = 0;
    if (def->IsSet(64)) {
        m_Gravity = m_pSystem->m_Gravity;
    } else {
        m_Gravity = -9.81f;
    }
    m_Gravity *= def->m_Gravity;
    m_Gravity *= def->m_GravityScale;
    const char* formula = def->m_AlphaFormula;
    if (formula[0] == 0) {
        m_Alpha = 1.0f;
    } else {
        int used;
        float alpha = CParticleFormulaHandler::Evaluate(formula, &used);
        m_Alpha = alpha;
        if (alpha < 0.0f) {
            m_Alpha = 0.0f;
        } else if (alpha > 1.0f) {
            m_Alpha = 1.0f;
        }
    }
    m_Alpha *= 255.0f;
    m_LastTime = m_SpawnTime;
}

// 0x8012B40C (340 bytes)
// Makes room: removes one chunk or one particle, chosen by chance. Returns 1 if it removed a particle.
// Name INFERRED (not recovered): describes what the code does.
int CEmitSimple::FreeRandom(int wholeChunk) {
    CPartDef* def = m_pEmitDef->FirstParticle();
    if (m_pChunks != 0) {
        SimpleParticleChunk* at;
        if (wholeChunk != 0) {
            int number = x_rand() % m_ChunkCount;
            SimpleParticleChunk* chunk;
            if (number == 0) {
                chunk = m_pChunks;
                m_pChunks = chunk->m_pNext;
            } else {
                at = m_pChunks;
                SimpleParticleChunk* previous = 0;
                while (number > 0) {
                    previous = at;
                    at = at->m_pNext;
                    number--;
                }
                chunk = at;
                previous->m_pNext = chunk->m_pNext;
            }
            DeleteChunk(chunk);
            m_ChunkCount--;
        } else {
            int number = x_rand() % m_ParticleCount;
            at = m_pChunks;
            while (at != 0) {
                CSimpleParticle* particle = at->begin();
                CSimpleParticle* end = at->end();
                while (particle != end) {
                    if (Lives(particle)) {
                        if (number == 0) {
                            KillSimpleParticle(this, particle, def, at);
                            return 1;
                        }
                        number--;
                    }
                    particle++;
                }
                at = at->m_pNext;
            }
        }
    }
    return 0;
}

// Retail has no separate copy of this function
#pragma interface "emit_simple_inlines"
inline SimpleParticleChunk* CEmitSimple::NewChunk(int priority) {
    SimpleParticleChunk* chunk = static_cast<SimpleParticleChunk*>(m_pSystem->m_pMemory->NewBuffer());
    if (chunk == 0) {
        // The memory that this frees is only used by the next particle.
        if (priority != 4 && m_pSystem->KillForPriority(priority, 1, 1) != 0) m_pSystem->m_pMemory->NewBuffer();
        return 0;
    }
    chunk->m_Count = 0;
    CSimpleParticle* particle = chunk->begin();
    CSimpleParticle* end = chunk->end();
    for (; particle < end; particle++)
        new (reinterpret_cast<x_std_PlacementNewDummy*>(particle)) CSimpleParticle;
    return chunk;
}
#pragma interface

// 0x8012B560 (328 bytes)
// Gives the first free place, in a new chunk if all are full.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CSimpleParticle* CEmitSimple::NewParticle(int priority) {
    if (m_ParticleCount == m_ChunkCount * SimpleParticleChunk::kSize) {
        SimpleParticleChunk* added = NewChunk(priority);
        if (added == 0) return 0;
        added->m_pNext = m_pChunks;
        m_pChunks = added;
        m_ChunkCount++;
    }
    SimpleParticleChunk* chunk = m_pChunks;
    int count;
    for (; chunk != 0; chunk = chunk->m_pNext) {
        count = chunk->m_Count;
        if (count != SimpleParticleChunk::kSize) break;
    }
    if (chunk == 0) return 0;
    CSimpleParticle* particle = chunk->begin();
    while (Lives(particle)) particle++;
    chunk->m_Count++;
    return particle;
}

// 0x8012B6A8 (288 bytes)
int CEmitSimple::EmitOne(float time, int hasMatrix, const matrix4& matrix) {
    CPartDef* def = m_pEmitDef->FirstParticle();
    if (m_pEmitDef->m_Chance > 0.0f) {
        if (x_frand(0.0f, 1.0f) > m_pEmitDef->m_Chance) return 1;
    }
    if (m_pSystem->CheckPriorityBlockSpawning(def->m_Priority, 1) != 0) return 1;
    CParticleSystem* system = m_pSystem;
    if (static_cast<int>(system->m_Particles) + system->m_SimpleParticles >= static_cast<int>(system->m_MaxParticles)) {
        int priority = def->m_Priority;
        if (priority != 4) {
            if (system->KillForPriority(priority, 0, 1) == 0) return 1;
        }
    }
    CSimpleParticle* particle = NewParticle(def->m_Priority);
    if (particle == 0) return 0;
    InitializeSimpleParticle__11CEmitSimpleFP15CSimpleParticleP8CPartDeffiPC7matrix4(this, particle, def, time, hasMatrix, &matrix);
    return 1;
}

// 0x8012B7C8 (404 bytes)
void CEmitSimple::Advance(float time) {
    CPartDef* def = m_pEmitDef->FirstParticle();
    CEmit::Advance(time);
    SimpleParticleChunk* first = m_pChunks;
    if (first != 0) {
        SimpleParticleChunk* chunk = first;
        SimpleParticleChunk* previous = 0;
        SimpleParticleChunk* empty = 0;
        do {
            CSimpleParticle* particle = chunk->begin();
            CSimpleParticle* end = chunk->end();
            while (particle != end) {
                if (Lives(particle)) {
                    if (def->IsSet(4) && time - particle->m_SpawnTime > def->m_Lifetime) {
                        KillSimpleParticle(this, particle, def, chunk);
                    } else {
                        UpdateSimpleParticle__FP11CEmitSimpleP15CSimpleParticleP8CPartDeff(this, particle, def, time, chunk);
                    }
                }
                particle++;
            }
            if (chunk->m_Count == 0) {
                empty = chunk;
            } else {
                previous = chunk;
            }
            chunk = chunk->m_pNext;
            if (empty != 0) {
                if (previous != 0) {
                    previous->m_pNext = chunk;
                } else {
                    m_pChunks = chunk;
                }
                Free(empty);
                empty = 0;
                m_ChunkCount--;
            }
        } while (chunk != 0);
        m_LastTime = time;
    }
}

// 0x8012B95C (328 bytes)
// Adds one entry for all particles to the table of things to draw.
void CEmitSimple::Render() {
    CPartDef* def = m_pEmitDef->FirstParticle();
    CRenderParticleTable* table = m_pSystem->m_pRenderTable;
    CParticle::Render();
    int isHidden = 1;
    if ((m_Flags.bits & RenderDisabled) == 0) isHidden = 0;
    if (!isHidden && m_pChunks != 0 && m_ParticleCount != 0) {
        if (!table->IsFull()) {
            table->m_Entries[table->m_Count].m_Flags = 8;
            int index = table->m_Count++;
            CRenderEntry& entry = table->m_Entries[index];
            entry.m_Flags |= def->m_RenderFlags;
            CPartDef* textured = m_pEmitDef->FirstParticle();
            CParticleTextures* textures = m_pSystem->m_pTextures;
            textured->m_pTexture = textures->Texture(textured->m_BaseTexture);
            table->AttachEntry(index, def->m_BaseTexture);
            entry.m_pParticle = this;
        }
    }
}

// 0x8012BAA4 (84 bytes)
CEmitSimple::CEmitSimple() {
    m_pChunks = 0;
    m_ChunkCount = 0;
    m_Flags.bits |= 2;
}

// 0x8012BAF8 (60 bytes)
void CEmitSimple::Delete() {
    RemoveParticleReferences();
    m_pSystem->m_pMemory->Delete(this);
}

// 0x8012BB34 (232 bytes)
// Counts the particles and emitters below this one.
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CEmitSimple::Virtual64(int* simpleParticles, int* particles, int* emitters, int* simpleEmitters) {
    ++*simpleEmitters;
    int count = 0;
    for (SimpleParticleChunk* chunk = m_pChunks; chunk != 0; chunk = chunk->m_pNext) {
        CSimpleParticle* particle = chunk->begin();
        CSimpleParticle* end = chunk->end();
        for (; particle != end; particle++) {
            if (Lives(particle)) count++;
        }
    }
    *simpleParticles += count;
    for (CParticle* child = m_pChildren; child != 0; child = child->m_pNextRoot)
        child->Virtual64(simpleParticles, particles, emitters, simpleEmitters);
}

// 0x8012BC1C (100 bytes)
void CEmitSimple::DeleteChunk(SimpleParticleChunk* chunk) { Free(chunk); }

// 0x8012BC80 (168 bytes)
void CEmitSimple::RenderSimples() {
    CPartDef* def = m_pEmitDef->FirstParticle();
    if (m_pChunks != 0) {
        RenderSetSimpleVars__FQ28CPartDef18PART_TEXBLEND_TYPEi(def->m_RenderFlags, def->m_pTexture);
        for (SimpleParticleChunk* chunk = m_pChunks; chunk != 0; chunk = chunk->m_pNext) {
            CSimpleParticle* particle = chunk->begin();
            CSimpleParticle* end = chunk->end();
            for (; particle != end; particle++) RenderSimpleParticle__FP11CEmitSimpleP15CSimpleParticleP8CPartDef(this, particle, def);
        }
        RenderResetSimpleVars__Fv();
    }
}

// The constants of the inline functions of emit_simple.hpp that start, move and draw one particle. The original linker kept the constants of this
// file and the functions of a later one: simple_particle.cpp (0x80249334). Those read them here.
extern "C" {
extern const char lbl_8026F958[] = "PLAY_ONCE animation mode cannot handle negative texture frame rate.";
extern const char lbl_8026F99C[] = "Particle: PLAY_LIFE & PLAY_TOEND animation modes cannot handle negative texture frame rate";
extern const char lbl_8026F9F8[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8026FA20 = 0.0f;
extern const float lbl_8026FA24 = 1.0f;
extern const float lbl_8026FA28 = -1.0f;
extern const float lbl_8026FA2C = 0.0001f;
extern const float lbl_8026FA30 = -0.0001f;
extern const double lbl_8026FA38 = 4503601774854144.0;
extern const float lbl_8026FA40 = 4.656613e-10f;
extern const float lbl_8026FA44 = 0.99999f;
extern const float lbl_8026FA48 = 0.0f;
extern const float lbl_8026FA4C = 0.5f;
extern const double lbl_8026FA50 = 1e-05;
extern const float lbl_8026FA58 = 1.0f;
extern const float lbl_8026FA5C = 255.0f;
extern const float lbl_8026FA60 = 1.4142f;
extern const float lbl_8026FA64 = 0.0f;
extern const float lbl_8026FA68 = 1.0f;
extern const float lbl_8026FA6C = 0.5f;
extern const float lbl_8026FA70 = -1e-05f;
extern const float lbl_8026FA74 = 1e-05f;
}
