// Vexx (GJXP51) - Span Area 1: bosses_csumo_801b3f54
// Address: 0x801B3F54 - 0x801B4008 (size 0xB4)
// Symbol: Bosses::CSumo::EnterTauntMode (EnterTauntMode)

extern "C" {
extern const float lbl_80281ED0;

void* Player__6CLevelCFi(void*, int);
void fn_801D3518(void*, void*);
}

namespace Bosses {
class CSumo {
public:
    void EnterTauntMode();
};

void CSumo::EnterTauntMode() {
    char* self = (char*)this;
    float five = lbl_80281ED0;
    void* phys = *(void**)(self + 324);
    int hasPhys = 1;
    *(float*)(self + 900) = five;
    if (phys == 0) {
        hasPhys = 0;
    }
    if (hasPhys != 0) {
        *(int*)((char*)phys + 36) = 1;
    }

    fn_801D3518(self + 1340, 0);

    if (*(int*)(self + 1592) == 0) {
        if (*(int*)(self + 1588) == 0) {
            char* target = self + 1368;
            void* player = Player__6CLevelCFi(*(void**)(self + 88), 0);
            fn_801D3518(target, player);
            (void)target;
        } else {
            fn_801D3518(self + 1368, 0);
            fn_801D3518(self + 1312, 0);
        }
    }
}
}
