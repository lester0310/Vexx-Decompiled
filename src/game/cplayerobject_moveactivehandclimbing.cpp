// Vexx (GJXP51) - 0x80175974 - 0x80175A7C (size 0x108)
#include "game/view.hpp"

extern "C" {
extern const vector3 lbl_80309FDC;
extern const float lbl_8027A4B0;

void SetCollides__6CActorFi(void*, int);
void* Move__12CWallClimberFffRC7vector3(void*, vector3*, float, float);

struct CPlayerObjectLayout {
    char pad[0x9B4];
    void* climbers[1];
};

class CWallClimber {
public:
    vector3 Normal();
};

void* MoveActiveHandClimbing__13CPlayerObject(void* self, const vector3* pos)
{
    char* p = (char*)self;
    CPlayerObjectLayout* layout = (CPlayerObjectLayout*)p;
    void* climber = layout->climbers[*(int*)(p + 0xA64)];
    SetCollides__6CActorFi(self, 0);
    vector3 n = ((CWallClimber*)climber)->Normal();
    vector3 c = lbl_80309FDC.Cross(n);
    vector3 b = n.Cross(c);
    float len = b.SquaredLength();
    if (len < lbl_8027A4B0) {
        return 0;
    }
    void* result = Move__12CWallClimberFffRC7vector3(climber, &b, pos->X, pos->Y);
    SetCollides__6CActorFi(self, 1);
    return result;
}
}
