// Vexx (GJXP51) - Span Area 1: bosses_csumo_801b4320
// Address: 0x801B4320 - 0x801B43A8 (size 0x88)
// Symbol: Bosses::CSumo::EnterBellyBounceMode (EnterBellyBounceMode)

extern "C" {
void ResetTargets__10CGeneralAiFv(void*);
void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);
}

namespace Bosses {
class CSumo {
public:
    void EnterBellyBounceMode();
};

void CSumo::EnterBellyBounceMode() {
    ResetTargets__10CGeneralAiFv(this);

    void* phys = *(void**)((char*)this + 0x144);
    int state = 0;
    if (phys != 0) {
        state = *(int*)phys;
    }
    if (state == 5) {
        void* level = *(void**)((char*)this + 0x58);
        void* target = (char*)this + 0x53C;
        void* player = Player__6CLevelCFi(level, 0);
        fn_801D3518(target, player);
    }

    void* phys2 = *(void**)((char*)this + 0x144);
    int hasPhys = (phys2 != 0);
    if (hasPhys) {
        *(int*)((char*)phys2 + 0x24) = 1;
    }
}
}
