extern const char lbl_80275AC8[];
extern const char lbl_80275AD0[];
extern const char lbl_80275AD8[];
extern const char lbl_80275AE0[];
extern const char lbl_80275AE8[];

extern "C" {
int x_stricmp__FPCcT0(const char*, const char*);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __ct__15CHitByVexxCauseFv(void*);
void* __ct__19CHitByCreatureCauseFv(void*);
void* __ct__23CVexxCountdownLinkCauseFv(void*);
void* __ct__29CVexxMessageStateChangedCauseFv(void*);
void* __ct__19CVexxKilledCreatureFv(void*);
}

class CGameCause {
public:
    static CGameCause* CreateCause(const char* name);
};

CGameCause* CGameCause::CreateCause(const char* name) {
    CGameCause* cause = 0;
    if (x_stricmp__FPCcT0(name, lbl_80275AC8) == 0) {
        cause = (CGameCause*)__ct__15CHitByVexxCauseFv(__nw__19CGameClassAllocatorUi(0x20));
        *(short*)((char*)cause + 0xC) = 0x2F;
    } else if (x_stricmp__FPCcT0(name, lbl_80275AD0) == 0) {
        cause = (CGameCause*)__ct__19CHitByCreatureCauseFv(__nw__19CGameClassAllocatorUi(0x20));
        *(short*)((char*)cause + 0xC) = 0x30;
    } else if (x_stricmp__FPCcT0(name, lbl_80275AD8) == 0) {
        cause = (CGameCause*)__ct__23CVexxCountdownLinkCauseFv(__nw__19CGameClassAllocatorUi(0x18));
        *(short*)((char*)cause + 0xC) = 0x31;
    } else if (x_stricmp__FPCcT0(name, lbl_80275AE0) == 0) {
        cause = (CGameCause*)__ct__29CVexxMessageStateChangedCauseFv(__nw__19CGameClassAllocatorUi(0x18));
        *(short*)((char*)cause + 0xC) = 0x32;
    } else if (x_stricmp__FPCcT0(name, lbl_80275AE8) == 0) {
        cause = (CGameCause*)__ct__19CVexxKilledCreatureFv(__nw__19CGameClassAllocatorUi(0x14));
        *(short*)((char*)cause + 0xC) = 0x33;
    }
    return cause;
}
