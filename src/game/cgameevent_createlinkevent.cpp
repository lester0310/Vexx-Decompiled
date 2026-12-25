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
void* __ct__33CLinkEventToApplyJinxAttackDamageFv(void*);
void* __ct__28CLinkEventToApplyJinxImpulseFv(void*);
void* __ct__30CLinkEventToDisplayJinxMessageFv(void*);
void* __ct__33CLinkEventToLockoutJinxAirControlFv(void*);
void* __ct__26CJinxNotificationLinkEventFv(void*);
void* __ct__21CSpecialCaseLinkEventFv(void*);
void* __ct__19CVexxTimerLinkEventFv(void*);
void* __ct__23CVexxCountdownLinkEventFv(void*);
void* __ct__24CVexxConstraintLinkEventFv(void*);
void* __ct__22CVexxFeaturesLinkEventFv(void*);
void* __ct__21CRespawnGameLinkEventFv(void*);
void* __ct__13CHudLinkEventFv(void*);
void* __ct__23CLinkEventXBOXDashboardFv(void*);
void* __ct__28CSpawnOnLevelReloadLinkEventFv(void*);
void* __ct__28CLinkEventToCheckSavedHeartsFv(void*);
void* __ct__17CCommandLinkEventFv(void*);
void* __ct__15CVexxLevelEventFv(void*);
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
        event = (CGameEvent*)__ct__33CLinkEventToApplyJinxAttackDamageFv(__nw__19CGameClassAllocatorUi(0x68));
        id = 0x58;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E58) == 0) {
        event = (CGameEvent*)__ct__28CLinkEventToApplyJinxImpulseFv(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x59;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E64) == 0) {
        event = (CGameEvent*)__ct__30CLinkEventToDisplayJinxMessageFv(__nw__19CGameClassAllocatorUi(0x58));
        id = 0x5A;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E6C) == 0) {
        event = (CGameEvent*)__ct__33CLinkEventToLockoutJinxAirControlFv(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x5B;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E74) == 0) {
        event = (CGameEvent*)__ct__13CHudLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
        id = 0x63;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E7C) == 0) {
        event = (CGameEvent*)__ct__26CJinxNotificationLinkEventFv(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x5D;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E84) == 0) {
        event = (CGameEvent*)__ct__21CSpecialCaseLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
        id = 0x5C;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E8C) == 0) {
        event = (CGameEvent*)__ct__19CVexxTimerLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x5E;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E94) == 0) {
        event = (CGameEvent*)__ct__24CVexxConstraintLinkEventFv(__nw__19CGameClassAllocatorUi(0x34));
        id = 0x5F;
    } else if (x_stricmp__FPCcT0(name, lbl_80275E9C) == 0) {
        event = (CGameEvent*)__ct__22CVexxFeaturesLinkEventFv(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x60;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EA4) == 0) {
        event = (CGameEvent*)__ct__23CVexxCountdownLinkEventFv(__nw__19CGameClassAllocatorUi(0x70));
        id = 0x61;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EB0) == 0) {
        event = (CGameEvent*)__ct__21CRespawnGameLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x62;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EBC) == 0) {
        event = (CGameEvent*)__ct__23CLinkEventXBOXDashboardFv(__nw__19CGameClassAllocatorUi(0x2C));
        id = 0x64;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EC8) == 0) {
        event = (CGameEvent*)__ct__28CSpawnOnLevelReloadLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
        id = 0x65;
    } else if (x_stricmp__FPCcT0(name, lbl_80275ED0) == 0) {
        event = (CGameEvent*)__ct__28CLinkEventToCheckSavedHeartsFv(__nw__19CGameClassAllocatorUi(0x2C));
        id = 0x66;
    } else if (x_stricmp__FPCcT0(name, lbl_80275ED8) == 0) {
        event = (CGameEvent*)__ct__17CCommandLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
        id = 0x67;
    } else if (x_stricmp__FPCcT0(name, lbl_80275EE0) == 0) {
        event = (CGameEvent*)__ct__15CVexxLevelEventFv(__nw__19CGameClassAllocatorUi(0x30));
        id = 0x68;
    } else {
        goto end;
    }

    *(char*)((char*)event + 0x22) = (char)id;
end:
    return event;
}
