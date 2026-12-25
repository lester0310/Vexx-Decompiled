
// Vexx (GJXP51) - Span Area 1: BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox
// Address: 0x80166104 - 0x80166250 (size 0x14C)
// Symbol: BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox (BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox)

extern "C" {
extern const float lbl_80276FC4;
extern const float lbl_80276FC8;

float* fn_0x8022DBB4(float*, const float*);
const float* max__H1Zf_5x_stdRCX01T1_RCX01(const float*, const float*);

void BuildBoundingBox__20CRecentPlayerAttacksCFRQ212Intersection4CBox(char* list, float* out) {
    out[0] = lbl_80276FC4;
    out[1] = lbl_80276FC4;
    out[2] = lbl_80276FC4;
    float* upper=out+3; upper[0]=lbl_80276FC8; upper[1]=lbl_80276FC8; upper[2]=lbl_80276FC8;

    char* node = *(char**)(list + 4);
    if (node != *(char**)(list + 8)) do {
        char* sphere = *(char**)(node + 4);
        float* center=(float*)(node+0x18);
        float radius = *(float*)(sphere + 4);

        float loStorage[3]; float* lo=loStorage;
        float hi[3];
        float lx=center[0]-radius, ly=center[1]-radius, lz=center[2]-radius;
        lo[0]=lx;lo[1]=ly;lo[2]=lz;
        float hx=center[0]+radius, hy=center[1]+radius, hz=center[2]+radius;
        hi[0]=hx;hi[1]=hy;hi[2]=hz;

        out[0] = *fn_0x8022DBB4(&out[0], &lo[0]);
        out[1] = *fn_0x8022DBB4(&out[1], &lo[1]);
        out[2] = *fn_0x8022DBB4(&out[2], &loStorage[2]);
        out[3] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[3], &hi[0]);
        out[4] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[4], &hi[1]);
        out[5] = *max__H1Zf_5x_stdRCX01T1_RCX01(&out[5], &hi[2]);

        node += 0x28;
    } while(node != *(char**)(list+8));
}
}
