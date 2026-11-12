// NONMATCHING: 248/252 instructions (+16 bytes)
// BLOCKER: bool-idiom
// NOTES: `fn_801a3bbc` | 248/252 B, 62/63 insns | Target reserves 16 B more stack (local area 0x8–0x17) and uses `f31` 

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F998;
extern const float lbl_8027F99C;
extern const float lbl_8027F9A0;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A3BBC(void) {
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);

    if (firstTime < lbl_8027F998)
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    firstTime = *(float *)(firstParticle + 0x108);
    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float secondTime = *(float *)(secondParticle + 0x108);

    if (secondTime < lbl_8027F998) {
        UpdateEffectiveTime__9CParticleFv(secondParticle);
        secondTime = *(float *)(secondParticle + 0x108);
    }

    float result;
    if (!(secondTime <= lbl_8027F99C)) {
        result = firstTime * lbl_8027F998;
        result = result * lbl_8027F9A0;
    } else {
        result = firstTime * lbl_8027F9A0;
    }

    char *currentParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float currentTime = *(float *)(currentParticle + 0x108);
    if (currentTime < lbl_8027F998) {
        UpdateEffectiveTime__9CParticleFv(currentParticle);
        currentTime = *(float *)(currentParticle + 0x108);
    }

    if (currentTime > lbl_8027F99C)
        result = result + lbl_8027F9A0;
    else
        result = result + lbl_8027F998;

    return result;
}
}
