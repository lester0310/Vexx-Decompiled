struct Curve { float samples[24]; };

extern "C" {
extern void* _g_pMaterialManager;

extern const float lbl_80280B20;
extern const Curve lbl_80280AAC;

void* Mesh__6CActorFv(void*);
void* GetBaseTextureStageFromMaterial__16CMaterialManagerCFiii(void*, int, int, int);
void* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, int, int);
float x_ceil__Ff(float);

void Update__15CSkyColorSphereFf(char* self) {
    void* obj = Mesh__6CActorFv(self);
    if (obj == 0) return;

    if (*(int*)Mesh__6CActorFv(self) != 1) return;

    char* owner = *(char**)((char*)obj + 92);
    char* list = owner + 16;
    char* cur = *(char**)(list + 4);
    char* end = *(char**)(list + 8);
    if (((unsigned)(end - cur) >> 4) == 0) return;

    char* level = *(char**)(self + 88);
    char* info = *(char**)(level + 420);

    int materialId = *(int*)(cur + 4);

    char* values = info + 16;
    int unitsPerCycle = *(int*)(info + 4);
    int cycles = *(int*)(values + 8);
    int units = *(int*)(values + 4);
    int ticksPerUnit = *(int*)(info + 8);
    int cycleCount = *(int*)info;
    float ticks = *(float*)(info + 16);

    float num = (float)(ticksPerUnit * (units + unitsPerCycle * cycles));
    float den = (float)(ticksPerUnit * unitsPerCycle * cycleCount);
    float phase = (ticks + num) / den;

    char* mat = (char*)GetBaseTextureStageFromMaterial__16CMaterialManagerCFiii(_g_pMaterialManager, materialId, 0, 0);

    float offset = phase + 0.5f;
    *(short*)(mat + 20) = 1;
    *(float*)(mat + 52) = 0.0f;
    *(float*)(mat + 36) = 0.0f;
    *(float*)(mat + 32) = 0.0f;
    *(float*)(mat + 48) = offset;

    Curve curve = lbl_80280AAC;
    float sample = phase * lbl_80280B20;
    float ceilVal = x_ceil__Ff(sample);
    float frac = sample - ceilVal;

    int idx = (int)ceilVal;
    if (idx > 23) {
        idx = 23;
    }

    float v1 = curve.samples[idx];
    float v2 = curve.samples[(idx + 1) % 24];
    float finalVal = frac * (v2 - v1) + v1;

    char* matInfo = (char*)GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, materialId, 0);
    if (*(short*)(matInfo + 8) > 1) {
        char* sub = *(char**)(matInfo + 12);
        if (sub != 0) {
            *(float*)(sub + 68) = finalVal;
        }
    }
}
}
