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

// True for an angle that is worth a rotation. INFERRED: the name.
inline int IsRotated(float angle) { return angle < -0.00001f || angle > 0.00001f; }

inline vector2 Rotate2D(float x, float y, float s, float c) { return vector2(c * x - s * y, c * y + s * x); }

// The rotation that turns a particle to the camera, as in CParticle::AlignCamera.
inline void AlignCamera(matrix4& result, const matrix4& camera) {
    result.m[0][0] = -camera.m[0][0];
    result.m[0][1] = -camera.m[0][1];
    result.m[0][2] = -camera.m[0][2];
    result.m[0][3] = camera.m[0][3];
    result.m[1][0] = camera.m[1][0];
    result.m[1][1] = camera.m[1][1];
    result.m[1][2] = camera.m[1][2];
    result.m[1][3] = camera.m[1][3];
    result.m[2][0] = -camera.m[2][0];
    result.m[2][1] = -camera.m[2][1];
    result.m[2][2] = -camera.m[2][2];
    result.m[2][3] = camera.m[2][3];
}

extern "C" {
// Draw one quad, the first with a part of the texture and the second with all of it.
void fn_801F8364(const matrix4& matrix, const x_color& color, const vector2& leftBottom, const vector2& rightBottom,
                 const vector2& rightTop, const vector2& leftTop, const vector2& first, const vector2& last);
void fn_801F84DC(const matrix4& matrix, const x_color& color, const vector2& leftBottom, const vector2& rightBottom,
                 const vector2& rightTop, const vector2& leftTop);

// Draws one particle.
void fn_8024A4C4(CEmitSimple* self, CSimpleParticle* particle, CPartDef* def) {
    if (!particle->m_Flags.IsSet(CParticle::IsAlive))
        return;
    if (self->System()->IsOutside(particle->CopyOfPosition(), particle->Scale().z * 1.4142f))
        return;
    ++self->m_pSystem->m_Word2776;
    if (def->m_MinDistance != 0.0f || def->m_MaxDistance != 0.0f) {
        vector3 away = self->m_pSystem->m_Camera.GetTranslation() - particle->CopyOfPosition();
        float distance = away.LengthSquared();
        if (distance < def->m_MinDistance)
            return;
        if (def->m_MaxDistance > 0.0f && distance > def->m_MaxDistance)
            return;
    }
    float scale = particle->Scale().z;
    float nearDistance = def->m_NearDistance;
    float farDistance = def->m_FarDistance;
    if (def->m_NearScale != 1.0f || def->m_FarScale != 1.0f) {
        float range = farDistance - nearDistance;
        if (range > 0.0f) {
            vector3 away = self->m_pSystem->m_Camera.GetTranslation() - particle->CopyOfPosition();
            float distance = away.Length();
            if (distance > farDistance)
                distance = farDistance;
            distance -= nearDistance;
            if (distance < 0.0f)
                distance = 0.0f;
            scale *= (def->m_FarScale - def->m_NearScale) * distance / range + def->m_NearScale;
        }
    }
    float left, right, top, bottom;
    if (def->m_TexAlignType == 4) {
        left = -(scale * 0.5f);
        right = scale * 0.5f;
        bottom = -(scale * 0.5f);
        top = scale * 0.5f;
    } else {
        switch (def->m_TexAlignType) {
        case 4:
        default:
            left = -(scale * 0.5f);
            right = scale * 0.5f;
            bottom = -(scale * 0.5f);
            top = scale * 0.5f;
            break;
        case 0:
            left = 0.0f;
            right = scale;
            bottom = -scale;
            top = 0.0f;
            break;
        case 1:
            left = -(scale * 0.5f);
            right = scale * 0.5f;
            bottom = -scale;
            top = 0.0f;
            break;
        case 2:
            left = -scale;
            right = 0.0f;
            bottom = -scale;
            top = 0.0f;
            break;
        case 3:
            left = 0.0f;
            bottom = -(scale * 0.5f);
            top = scale * 0.5f;
            right = scale;
            break;
        case 5:
            left = -scale;
            right = 0.0f;
            bottom = -(scale * 0.5f);
            top = scale * 0.5f;
            break;
        case 6:
            left = 0.0f;
            right = scale;
            bottom = 0.0f;
            top = scale;
            break;
        case 7:
            left = -(scale * 0.5f);
            right = scale * 0.5f;
            bottom = 0.0f;
            top = scale;
            break;
        case 8:
            left = -scale;
            right = 0.0f;
            bottom = 0.0f;
            top = scale;
            break;
        }
    }
    vector2 leftTop, leftBottom, rightTop, rightBottom;
    if (IsRotated(particle->m_Roll)) {
        float s = 0.0f, c = 0.0f;
        x_sincos(particle->m_Roll, s, c);
        leftTop = Rotate2D(left, top, s, c);
        leftBottom = Rotate2D(left, bottom, s, c);
        if (def->m_TexAlignType == 4) {
            rightBottom = -leftTop;
            rightTop = -leftBottom;
        } else {
            rightBottom = Rotate2D(right, bottom, s, c);
            rightTop = Rotate2D(right, top, s, c);
        }
    } else {
        leftBottom.Set(left, bottom);
        rightBottom.Set(right, bottom);
        rightTop.Set(right, top);
        leftTop.Set(left, top);
    }
    matrix4 matrix;
    AlignCamera(matrix, self->m_pSystem->m_Camera);
    matrix.SetTranslation(particle->CopyOfPosition());
    matrix.m[3][3] = 1.0f;
    int frames = def->m_FrameShift * def->m_FrameShift;
    if (frames > 1) {
        const TextureRect& rect = def->m_pFrameRects[particle->m_LastTexture & (frames - 1)];
        fn_801F8364(matrix, particle->m_Color, leftBottom, rightBottom, rightTop, leftTop, vector2(rect.left, rect.top),
                    vector2(rect.right, rect.bottom));
    } else {
        fn_801F84DC(matrix, particle->m_Color, leftBottom, rightBottom, rightTop, leftTop);
    }
}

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
