extern const char lbl_80275E50[];
extern const char lbl_80275E58[];
extern const char lbl_80275E64[];
extern const char lbl_80275E6C[];
extern const char lbl_80275E74[];
extern const char lbl_80275E7C[];
extern const char lbl_80275E84[];
extern const char lbl_80275E8C[];
extern const char lbl_80275E94[];
extern const char lbl_80275E9C[];
extern const char lbl_80275EA4[];
extern const char lbl_80275EB0[];
extern const char lbl_80275EBC[];
extern const char lbl_80275EC8[];
extern const char lbl_80275ED0[];
extern const char lbl_80275ED8[];
extern const char lbl_80275EE0[];

extern "C" {
int x_stricmp__FPCcT0(const char*, const char*);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* fn_80162F68(void*);
void* fn_8016301C(void*);
void* fn_801630B4(void*);
void* fn_8016312C(void*);
void* fn_8016322C(void*);
void* fn_80163358(void*);
void* fn_80163410(void*);
void* fn_801634C0(void*);
void* fn_80163644(void*);
void* fn_80163794(void*);
void* fn_801638E4(void*);
void* fn_801639EC(void*);
void* fn_80163A98(void*);
void* fn_80163B5C(void*);
void* fn_80163C2C(void*);
void* fn_80163CEC(void*);
void* fn_80163D90(void*);
}

class CGameEvent {
public:
    static CGameEvent* CreateLinkEvent(const char* name);
};

CGameEvent* CGameEvent::CreateLinkEvent(const char* name)
{
    CGameEvent* event = 0;
    int id;
    if (x_stricmp__FPCcT0(name, lbl_80275E50) == 0) {
        event = (CGameEvent*)fn_80162F68(__nw__19CGameClassAllocatorUi(0x68));
        id = 0x58;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E58) == 0) {
        event = (CGameEvent*)fn_8016301C(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x59;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E64) == 0) {
        event = (CGameEvent*)fn_801630B4(__nw__19CGameClassAllocatorUi(0x58));
        id = 0x5A;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E6C) == 0) {
        event = (CGameEvent*)fn_8016312C(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x5B;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E74) == 0) {
        event = (CGameEvent*)fn_801639EC(__nw__19CGameClassAllocatorUi(0x34));
        id = 0x63;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E7C) == 0) {
        event = (CGameEvent*)fn_8016322C(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x5D;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E84) == 0) {
        event = (CGameEvent*)fn_80163358(__nw__19CGameClassAllocatorUi(0x40));
        id = 0x5C;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E8C) == 0) {
        event = (CGameEvent*)fn_80163410(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x5E;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E94) == 0) {
        event = (CGameEvent*)fn_80163644(__nw__19CGameClassAllocatorUi(0x34));
        id = 0x5F;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E9C) == 0) {
        event = (CGameEvent*)fn_80163794(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x60;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EA4) == 0) {
        event = (CGameEvent*)fn_801634C0(__nw__19CGameClassAllocatorUi(0x70));
        id = 0x61;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EB0) == 0) {
        event = (CGameEvent*)fn_801638E4(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x62;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EBC) == 0) {
        event = (CGameEvent*)fn_80163A98(__nw__19CGameClassAllocatorUi(0x2C));
        id = 0x64;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EC8) == 0) {
        event = (CGameEvent*)fn_80163B5C(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x65;
    } else if (x_stricmp__FPCcT0(name, lbl_80275ED0) == 0) {
        event = (CGameEvent*)fn_80163C2C(__nw__19CGameClassAllocatorUi(0x2C));
        id = 0x66;
    } else if (x_stricmp__FPCcT0(name, lbl_80275ED8) == 0) {
        event = (CGameEvent*)fn_80163CEC(__nw__19CGameClassAllocatorUi(0x40));
        id = 0x67;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EE0) == 0) {
        event = (CGameEvent*)fn_80163D90(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x68;
    } else {
        goto end;
    }

    *(char*)((char*)event + 0x22) = (char)id;
end:
    return event;
}
