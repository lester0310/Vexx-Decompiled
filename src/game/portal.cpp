// Portal.cpp, 0x800E25E4 - 0x800E80A4.
#include "game/portal_types.hpp"

struct CGame;
struct CMaterialManagerBase { char pad0[12620]; };
struct CMaterialManager : CMaterialManagerBase {
    VIRTUALS8(A)
    virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void DeferredRender(int, int);                      // 13
};

extern "C" {
extern CGame* _g_Game;
extern CMaterialManager* _g_pMaterialManager;
extern const char* m_EmptyData__Q25x_std6string;
extern const char lbl_802AC690[], lbl_802AC650[];               // the virtual functions of CPortal and CPortalManagerHelper
extern const char lbl_802A6310[];                               // the type information of CPortal
extern int lbl_802A630C;
extern unsigned char lbl_802A6308;                              // the number of portals that the view went through

void* __nw__FUi(unsigned int);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void __dl__19CGameClassAllocatorPv(void*);
void __builtin_delete(void*);
int x_printf__FPCce(const char*, ...);
float x_ModAngle2__Ff(float);
void* x_memset__FPvii(void*, int, int);

void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char*, const char*, const char*);
void Update__6CActorFf(CActor*, float);
void SetRendered__6CActorFi(CActor*, int);
void fn_800CC3E0(CActor*);                                      // CActor::TurnOff
int fn_800C9194(CActor*, CTextFileParser*);                     // CActor::ParseProperty
CActor* Player__6CLevelCFi(const CLevel*, int);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
void ChangeToDataFileName__5CGameCFRQ25x_std6string(CGame*, String&);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
void CMaterialManager_DeferredPreRender(CMaterialManager*);

// x_std::vector<safe_ptr<CActor> >
void fn_80244524(Vector<ActorPtr>*, const char& allocator);     // constructor
void actorVectorDestroy(Vector<ActorPtr>*, int);                // destructor
void fn_802442F8(Vector<ActorPtr>*);                            // pop_back
ActorPtr* actorVectorErase(Vector<ActorPtr>*, ActorPtr*);       // erase
ActorPtr* fn_8023F010(ActorPtr*, ActorPtr*, CActor* const&);    // find
CActor* __rf__17safe_ptrCFv(const ActorPtr*);

// CActorInfoList<CActor, CPortal::CNearbyActorInfo>
void fn_8024454C(void*, const char& allocator);                 // constructor
void fn_80244584(void*);                                        // clear
void fn_80243C80(void*);                                        // INFERRED: a removal
void infoListReduce(void*);                                     // Reduce

// x_std::vector<CPortal*>
Vector<CPortal*>* fn_80244638(void*, const char& allocator);    // constructor
void fn_80243D6C(Vector<CPortal*>*, int);                       // destructor
void fn_80244704(Vector<CPortal*>*, CPortal**);                 // erase
CPortal** portalFind(CPortal**, CPortal**, CPortal* const&);    // find
void portalPushBack(Vector<CPortal*>*, CPortal* const&);        // push_back

CPortalManagerHelper* fn_801F7660(void*, CPortalManager*, CLevel*);     // constructor of the GameCube helper

void fn_800E29F4(CPortal*, float);
void fn_800E3290(CPortal*);
void fn_800E56F4(CPortal*);
void UpdateNearbyActors__7CPortalFf(CPortal*, float);
void fn_800E771C(CPortal*);
void fn_800E7D18(CPortalManager*);
CAutomaticPortalState* fn_800E8090(CAutomaticPortalState*);
void setupManager(CPortalManager*);
void ClearCrossPortalActors__14CPortalManagerFv(CPortalManager*);
int Add__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper*, CPortal*);
int fn_800E7F50(CPortalManagerHelper*, CPortal*);
}

inline void CActor::GetAngles(radian3& out) const {
    if (usesQuaternion)
        BuildAngles__15CSchizoRotationFRC10quaternion(&out, rotation);
    else
        out = angles;
}

template <class T> inline void setVirtuals(T* object, const char* table) { *reinterpret_cast<const char**>(static_cast<char*>(static_cast<void*>(object)) + sizeof(CActorBase)) = table; }

inline CPortal* construct(CPortal* self, const char* type, const char* name, const char* values, CPortalManager* manager) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, type, name, values);
    setVirtuals(self, lbl_802AC690);
    self->Mirror = 0;
    self->Snapshot = 0;
    self->float628 = 90.0f;
    char allocator;
    fn_80244524(&self->targets, allocator);
    self->word656 = 0;
    self->manager = manager;
    self->word648 = 0;
    self->word652 = 0;
    self->targetLevel.data = m_EmptyData__Q25x_std6string;
    self->targetName.data = m_EmptyData__Q25x_std6string;
    fn_800E8090(&self->automaticState);
    char allocator2;
    fn_8024454C(self->nearbyActors, allocator2);
    fn_800E3290(self);
    return self;
}

extern "C" {
//@TAIL
extern const CProperty lbl_80269100[] = {
    {"Status", 8, 0x268, 0},
    {"Mirror", 8, 0x26C, 0},
    {"Snapshot", 8, 0x270, 0},
    {"XFOV", 13, 0x294, 0},
    {"YFOV", 13, 0x298, 0},
    {"XResolution", 4, 0x2A0, 0},
    {"YResolution", 4, 0x2A4, 0},
    {"po_t", 13, 0x2A8, 0},
    {"po_n", 15, 0x2B4, 0},
    {"po_l", 15, 0x2B8, 0},
    {"po_f", 4, 0x2BC, 0},
    {0, 0, 0, 0},
};

struct SortObject { float key; int order; CPortal* portal; };

const char* fn_800E718C() { return lbl_802A6310; }

CPortal* fn_800E7198(CPortal* self, const char* type, const char* name, const char* values, CPortalManager* manager) {
    return construct(self, type, name, values, manager);
}

void Update__7CPortalFf(CPortal* self, float seconds) {
    infoListReduce(self->nearbyActors);
    UpdateNearbyActors__7CPortalFf(self, seconds);
    Update__6CActorFf(self, seconds);
    if (self->automaticDistance != 0.0f)
        fn_800E29F4(self, seconds);
    SetRendered__6CActorFi(self, 0);
}

void fn_800E72B8(int value) { lbl_802A630C = value; }

void fn_800E72C4(CPortal* self) {
    if (Player__6CLevelCFi(self->level, 0))
        fn_800CC3E0(self);
}

void fn_800E7308(CPortal* self, CActor* actor) {
    if (actor == self) {
        clearTargets(&self->targets);
        fn_80244584(self->nearbyActors);
    } else if (actor) {
        self->SetTarget(actor);
        fn_800E56F4(self);
        fn_800E771C(self);
    }
}

void fn_800E73A4(CPortal*) {}
void fn_800E73A8(CPortal*) {}
void fn_800E73AC(CPortal*, matrix4*, unsigned char) {}
void fn_800E73B0(CPortal*, unsigned char) {}
void fn_800E73B4(CPortal*, unsigned char) {}

void fn_800E73B8(CPortal* self, matrix4* matrix, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->PreProcess(matrix, pass);
}

void fn_800E7464(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->PostProcess(pass);
}

void fn_800E7514(CPortal* self, CCamera*, unsigned char pass) {
    const vector3& scale = self->scale;
    if (scale.x < 0.1f || scale.y < 0.1f || scale.z < 0.1f)
        return;
    if (pass <= 1 && (self->targets.size() || self->Mirror) && self->isOn)
        self->V103(pass);
}

int fn_800E75C4(CPortal* self) {
    if (self->targets.size() && ((self->targets.front().Exists() && self->Target() != self) || self->Snapshot || self->Mirror) && self->isOn)
        return 1;
    return 0;
}

int fn_800E7664(const CPortal* self) { return self->Snapshot; }
void fn_800E766C(CPortal*) {}
void fn_800E7670(CPortal*) {}

int CPortal_ParseProperty(CPortal* self, CTextFileParser* parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80269100)) {
        found = 1;
        if (parser->Is("po_l"))
            ChangeToDataFileName__5CGameCFRQ25x_std6string(_g_Game, self->targetLevel);
    } else if (fn_800C9194(self, parser)) {
        found = 1;
    }
    return found;
}

void fn_800E771C(CPortal* self) {
    CActor* target = self->Target();
    radian3 there;
    target->GetAngles(there);
    float angle = there.y + 3.1415927f;
    radian3 here;
    self->GetAngles(here);
    self->rotationThroughPortal = angle - here.y;
    self->rotationThroughPortal = x_ModAngle2__Ff(self->rotationThroughPortal);
}

void fn_800E77EC(CPortal* self) { fn_80243C80(self->nearbyActors); }

void ReceiveActor__7CPortalFP6CActorRC7CPortal(CPortal*, CActor*, const CPortal&) {}

int InterLevelPortal__7CPortalCFv(const CPortal* self) {
    int different = 0;
    if (self->Target() && self->level != self->Target()->level)
        different = 1;
    return different;
}

CPortalManager* fn_800E7874(CPortalManager* self, CLevel* level) {
    char allocator;
    fn_80244524(&self->crossActors, allocator);
    setupManager(self);
    self->level = level;
    x_printf__FPCce("PORTAL: Creating GameCube Portal Manager\n");
    self->helper = fn_801F7660(__nw__19CGameClassAllocatorUi(144), self, level);
    return self;
}

void fn_800E78E4(CPortalManager* self, int flags) {
    delete self->helper;
    ClearCrossPortalActors__14CPortalManagerFv(self);
    actorVectorDestroy(&self->crossActors, 2);
    if (flags & 1)
        __builtin_delete(self);
}

void setupManager(CPortalManager*) {}

int Add__14CPortalManagerFP7CPortal(CPortalManager* self, CPortal* portal) {
    if (self->helper)
        return Add__20CPortalManagerHelperFP7CPortal(self->helper, portal);
    return 0;
}

int fn_800E7994(CPortalManager* self, CCamera& camera) {
    ActorPtr* actor = self->crossActors.begin();
    while (actor != self->crossActors.end()) {
        if (!actor->target) {
            actor = actorVectorErase(&self->crossActors, actor);
        } else {
            SetRendered__6CActorFi(__rf__17safe_ptrCFv(actor++), 0);
        }
    }
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->PreRender(camera);
        if (rendered == 1)
            fn_800E7D18(self);
    }
    return rendered;
}

void fn_800E7A5C(CPortalManager*) {}

int fn_800E7A60(CPortalManager* self) {
    int result = 0;
    if (self->helper)
        result = self->helper->PreRenderEnd();
    return result;
}

int fn_800E7AA4(CPortalManager* self, CCamera& camera) {
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->Render(camera);
        if (rendered == 1)
            fn_800E7D18(self);
    }
    return rendered;
}

void fn_800E7B0C(CPortalManager*, CCamera&) {}

int fn_800E7B10(CPortalManager* self, CCamera& camera) {
    int rendered = 0;
    if (self->helper) {
        rendered = self->helper->PostPostRender(camera);
        if (rendered == 1)
            fn_800E7D18(self);
    }
    return rendered;
}

unsigned char fn_800E7B78() { return lbl_802A6308; }
void fn_800E7B84() { lbl_802A6308++; }
void fn_800E7B98() { lbl_802A6308--; }

CPortal* fn_800E7BAC(CPortalManager* self, const char* type, const char* name, const char* values) {
    return self->helper ? self->helper->CreatePortalActor(type, name, values) : 0;
}

void fn_800E7BF4(CPortalManager* self, CActor* actor) {
    if (actor && fn_8023F010(self->crossActors.begin(), self->crossActors.end(), actor) == self->crossActors.end())
        addTarget(&self->crossActors, ActorPtr(actor));
}

void RemoveCrossPortalActor__14CPortalManagerFP6CActor(CPortalManager* self, CActor* actor) {
    ActorPtr* i = self->crossActors.begin();
    while (i != self->crossActors.end()) {
        if (i->target == actor) {
            actorVectorErase(&self->crossActors, i);
            return;
        }
        i++;
    }
}

void ClearCrossPortalActors__14CPortalManagerFv(CPortalManager* self) {
    while (!self->crossActors.empty())
        fn_802442F8(&self->crossActors);
}

void fn_800E7D18(CPortalManager* self) {
    CMaterialManager_DeferredPreRender(_g_pMaterialManager);
    for (ActorPtr* i = self->crossActors.begin(); i != self->crossActors.end(); i++) {
        CActor* actor = *i;
        if (actor) {
            SetRendered__6CActorFi(actor, 1);
            actor->Render();
        }
    }
    _g_pMaterialManager->DeferredRender(1, 1);
}

CPortalManagerHelper* fn_800E7DD0(CPortalManagerHelper* self, CPortalManager* manager, CLevel* level) {
    *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 16) = lbl_802AC650;
    char allocator;
    self->portals = fn_80244638(__nw__FUi(16), allocator);
    self->level = level;
    self->manager = manager;
    return self;
}

void fn_800E7E2C(CPortalManagerHelper* self, int flags) {
    *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 16) = lbl_802AC650;
    while (self->portals->size())
        fn_800E7F50(self, (*self->portals)[self->portals->size() - 1]);
    if (self->portals)
        fn_80243D6C(self->portals, 3);
    self->portals = 0;
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

int Add__20CPortalManagerHelperFP7CPortal(CPortalManagerHelper* self, CPortal* portal) {
    if (portalFind(self->portals->begin(), self->portals->end(), portal) != self->portals->end())
        return 0;
    portalPushBack(self->portals, portal);
    return 1;
}

int fn_800E7F50(CPortalManagerHelper* self, CPortal* portal) {
    CPortal** found = portalFind(self->portals->begin(), self->portals->end(), portal);
    if (found == self->portals->end())
        return 0;
    fn_80244704(self->portals, found);
    return 1;
}

int fn_800E7FB4(CPortalManagerHelper*) { return 0; }
int fn_800E7FBC(CPortalManagerHelper*) { return 0; }
int fn_800E7FC4(CPortalManagerHelper*) { return 0; }

CPortal* fn_800E7FCC(CPortalManagerHelper* self, const char* type, const char* name, const char* values) {
    return construct(static_cast<CPortal*>(__nw__FUi(872)), type, name, values, self->manager);
}

CAutomaticPortalState* fn_800E8090(CAutomaticPortalState* self) {
    self->word0 = 0;
    self->word4 = 0;
    return self;
}
}
