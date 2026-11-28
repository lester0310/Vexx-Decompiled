// Vexx (GJXP51) - Span Area 1: fn_801adac0
// Address: 0x801ADAC0 - 0x801ADC5C (size 0x19C)
// Symbol: fn_801ADAC0

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8028110C; // 20.0f
extern const float lbl_80281110; // 35.0f
extern const float lbl_80281114; // 0.0f
extern const float lbl_80281118; // 0.0f
extern const float lbl_8028111C;
extern const float lbl_80281120;
extern const float lbl_80281124;
extern const float lbl_80281128;
extern const char lbl_802810F8[];
extern char lbl_80309C0C[];

char* fn_80116DA4(void* self);
float x_sqrt__Ff(float);
void PrintToScreen__7CDebugIFffPCce(void* debug, float x, float y, const char* fmt, ...);
void fn_801171C0(void*, float, void*, int);
void SetPosition__6CActorFRC7vector3(void* actor, const vector3& pos);

void fn_801ADAC0(char* self) {
    vector3 diff;
    vector3 selfPos;
    selfPos = *(vector3*)(self + 0x48);
    diff = selfPos;

    char* target = fn_80116DA4(self);
    vector3 targetPos = *(vector3*)(target + 0x54C);

    diff.x -= targetPos.x;
    diff.y -= targetPos.y;
    diff.z -= targetPos.z;

    float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    float dist = x_sqrt__Ff(distSq);

    float val;
    if (dist <= lbl_80281114) {
        val = lbl_80281110;
    } else if (dist <= lbl_8028110C) {
        val = lbl_8028110C;
    } else {
        float f0 = (dist - lbl_8028110C) / lbl_8028111C;
        val = lbl_8028110C + (f0 * f0) * lbl_80281120;
    }

    PrintToScreen__7CDebugIFffPCce(&lbl_80309C0C, lbl_80281114, lbl_80281124, lbl_802810F8, val);

    vector3 newPos;
    newPos.x = selfPos.x;
    newPos.y = val;
    newPos.z = selfPos.z;

    vector3 outPos;
    fn_801171C0(&outPos, lbl_80281128, &newPos, 1);
    SetPosition__6CActorFRC7vector3(self, outPos);
}
}
