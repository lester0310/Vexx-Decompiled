// Vexx (GJXP51) - the particles of CEmitSimple: start, update and drawing of one particle
// Address: 0x80249334 - 0x8024ACFC (without KillSimpleParticle), 3 functions.
// The constants follow those of emit_simple.cpp in retail, so these are its separate copies of inline functions.

#include "game/particle_types.hpp"

int x_rand2(int, int);

class CEmitSimple;
struct SimpleParticleChunk;
extern "C" void KillSimpleParticle(CEmitSimple* emitter, CSimpleParticle* particle, CPartDef* def, SimpleParticleChunk* chunk);

// Draws many particles without an object for each. INFERRED: the member names.
class CEmitSimple : public CEmit {
public:
    char m_Bytes524[12];
    int m_ChunkCount;               // 536
    SimpleParticleChunk* m_pChunks; // 540
    float m_LastTime;               // 544
    float m_Gravity;                // 548
    float m_Alpha;                  // 552: 0 to 255
};

// INFERRED: a flag of CSimpleParticle.
enum { PlaysForwards = 0x20000000 };

// INFERRED: the name. Retail loads the first value before the others.
inline float AddProduct(float value, float speed, float time) { return value + speed * time; }

// Keeps the time in the range from 0 to 1 and returns the number of frames that passed. INFERRED: the name.
inline int TakeWholeFrames(float& time) {
    int count = 0;
    while (time >= 1.0f) {
        time -= 1.0f;
        ++count;
    }
    while (time < 0.0f) {
        time += 1.0f;
        --count;
    }
    return count;
}

inline int Smaller(int a, int b) {
    if (a < b)
        return a;
    return b;
}

extern "C" {
// Moves one particle, and changes its size, alpha and texture.
void fn_80249F18(CEmitSimple* self, CSimpleParticle* particle, CPartDef* def, float time, SimpleParticleChunk* chunk) {
    float step = time - particle->m_Float64;
    if (step < 0.0f)
        step = 0.0f;
    const vector3& velocity = particle->Velocity();
    particle->SetPosition(vector3(particle->CopyOfPosition().x + velocity.x * step,
                                  particle->CopyOfPosition().y + velocity.y * step + self->m_Gravity * 0.5f * step * step,
                                  particle->CopyOfPosition().z + velocity.z * step));
    particle->m_Velocity.y = AddProduct(particle->m_Velocity.y, self->m_Gravity, step);
    particle->m_Roll = AddProduct(particle->m_Roll, particle->m_RollSpeed, step);
    if (def->m_EndScale.z >= 0.0f) {
        float left = particle->m_SpawnTime + def->m_Lifetime - particle->m_Float64;
        if (left < 0.44721)
            particle->m_Scale.z = def->m_EndScale.z;
        else {
            vector3& scale = particle->m_Scale;
            scale.z += (def->m_EndScale.z - scale.z) * step / left;
        }
    }
    if (def->FadeIn() != 0.0f || def->FadeOut() != 0.0f) {
        float age = time - particle->m_SpawnTime;
        float fadeIn;
        if (def->FadeIn() > 0.0f && age <= def->FadeIn()) {
            fadeIn = age / def->FadeIn();
            if (fadeIn < 0.0f)
                fadeIn = 0.0f;
            if (fadeIn > 1.0f)
                fadeIn = 1.0f;
        } else {
            fadeIn = 1.0f;
        }
        float fadeOut;
        if (def->FadeOut() > 0.0f && def->IsSet(4) && def->FadeOut() > def->m_Lifetime - age) {
            fadeOut = (def->m_Lifetime - age) / def->FadeOut();
            if (fadeOut < 0.0f)
                fadeOut = 0.0f;
            if (fadeOut > 1.0f)
                fadeOut = 1.0f;
        } else {
            fadeOut = 1.0f;
        }
        if (def->IsSet(0x400000))
            fadeOut *= self->AlphaFadeOut();
        float alpha = self->m_Alpha * fadeIn * fadeOut;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (alpha > 255.0f)
            alpha = 255.0f;
        particle->m_Color.a = static_cast<unsigned char>(alpha);
    }
    if (def->m_TextureCount > 1 && def->m_FrameShift * def->m_FrameShift > 1) {
        int& texture = particle->m_LastTexture;
        particle->m_AnimationStart = particle->m_AnimationStart + step * def->FrameRate();
        int frames = TakeWholeFrames(particle->m_AnimationStart);
        if (frames != 0) {
            switch (def->m_PlayType) {
            case 2:
            case 3:
                if (frames >= 0) {
                    texture += frames;
                    if (texture >= def->m_FirstTexture + def->m_TextureCount) {
                        KillSimpleParticle(self, particle, def, chunk);
                        texture = def->m_FirstTexture + def->m_TextureCount - 1;
                    }
                } else {
                    _g_Game->LogWarning("PLAY_ONCE animation mode cannot handle negative texture frame rate.");
                }
                break;
            case 4:
            case 5:
            case 9:
            case 10:
                if (frames >= 0)
                    texture = Smaller(texture + frames, def->m_FirstTexture + def->m_TextureCount - 1);
                else
                    _g_Game->LogWarning("Particle: PLAY_LIFE & PLAY_TOEND animation modes cannot handle negative texture frame rate");
                break;
            case 0:
            case 1:
                texture = texture + frames;
                while (texture < def->m_FirstTexture) {
                    int count = def->m_TextureCount;
                    texture += count;
                }
                for (; texture > def->m_FirstTexture + def->m_TextureCount - 1; texture -= def->m_TextureCount)
                    ;
                break;
            case 6:
            case 7: {
                int frame = texture;
                if (particle->m_Flags.IsSet(PlaysForwards))
                    frame += frames;
                else
                    frame -= frames;
                int first = def->m_FirstTexture;
                int last = first + def->m_TextureCount - 1;
                while (frame < first || frame > last) {
                    if (frame > last) {
                        frame = last - (frame - last);
                        particle->m_Flags.Clear(PlaysForwards);
                    }
                    if (frame < first) {
                        frame = first + first - frame;
                        particle->m_Flags.Set(PlaysForwards);
                    }
                }
                texture = frame;
                break;
            }
            case 8:
                texture = x_rand2(0, def->m_TextureCount - 1);
                break;
            }
        }
    }
    particle->m_Float64 = time;
}
}
