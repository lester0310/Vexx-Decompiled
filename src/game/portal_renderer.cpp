// Vexx (GJXP51) - CPS2Portal and CPS2PortalManagerHelper: the portals on this platform. Only one can be active at a time
// Range: 0x801F6E0C - 0x801F787C (2672 bytes, 14 functions). Built with -mps-float.
// Owns .rodata 0x80288514-0x80288670 and the two method tables 0x802D1830-0x802D1BD0, which the compiler makes.
#include "game/paired_matrix.hpp"
#include "game/portal_types.hpp"
#include "game/method_table.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80288514[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288540[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028855C[] = "Filename not saved in release builds.";

class CPS2PortalManagerHelper : public CPortalManagerHelper {
public:
    CPS2PortalManagerHelper(CPortalManager* manager, CLevel* level);
    virtual ~CPS2PortalManagerHelper();                                 // 1
    virtual int PreRender(CCamera& camera);                             // 2: finds the portal and draws the level behind it
    virtual int PreRenderEnd(CCamera& camera);                          // 3
    virtual int Render(CCamera& camera);                                // 4
    virtual int PostPostRender(CCamera& camera);                        // 5
    virtual CPortal* CreatePortalActor(const char* type, const char* name, const char* values);  // 6

    int unknown20[9];
    int unknown56;
    int unknown60[9];
    int unknown96;
    int unknown100[9];
    int unknown136;
    CPortal* m_active;                                                  // 140
};
class CPS2Portal : public CPortal {
public:
    CPS2Portal();  // see CreatePortalActor
    virtual ~CPS2Portal();                                              // 91
    virtual void PreProcess(matrix4* matrix, unsigned char pass);
    virtual void V100(CCamera& camera, unsigned char pass);
    virtual void PostProcess(unsigned char pass);                       // 102
    virtual void V103(unsigned char pass);
    virtual void RigForCrossPortalActors();                             // 105
    virtual void UnRigForCrossPortalActors();                           // 106

    char unknown872[16];
    int unknown888, unknown892;
    CPS2PortalManagerHelper* m_helper;                                  // 896
    int unknown900;
};

// A portal to draw: its depth as the key, and its place in the list of portals
struct SortObject {
    int m_key;
    int m_portal;
};
struct CSortObjects {  // an x_std::vector
    CSortObjects(const Allocator& allocator) __asm__("__ct__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FRCQ25x_std23allocator_10SortObject_");
    ~CSortObjects();
    unsigned int size() const { return m_last - m_first; }
    SortObject& operator[](int i) const { return m_first[i]; }

    int m_allocator;
    SortObject *m_first, *m_last, *m_end;
};

class CMaterialManager {
public:
    void DeferredPreRender();

    char unknown0[12496];
    int m_defaultMaterial;  // 12496
    char unknown12500[120];
    VIRTUALS8(A)
    virtual void V9();
    virtual void ActivateMaterial(int material, int stage, int timer, float time);  // 10
    virtual void V11();
    virtual void V12();
    virtual void DeferredRender(int, int);                                          // 13
};
class CFogManager {
public:
    char unknown0[68];
    virtual void V1();
    virtual void V2();
    virtual void Deactivate();  // 3. INFERRED
};
// Copies of the picture that effects read
struct FrameStore {
    int unknown0[9];
    int m_isColorValid;  // 36
};

extern "C" {
extern const void* const kPortalTable[] __asm__("_vt.10CPS2Portal");
void __ct__7CPortalFPCcPCcPCcP14CPortalManager(CPortal*, const char* type, const char* name, const char* values, CPortalManager* manager);
extern CFogManager* _g_pFogManager;
extern CMaterialManager* _g_pMaterialManager;
extern FrameStore* s_pFrameStore;
void FrameStore_Create__Fv();  // makes it
void DRAW_ClearScreen__Fiiiffiiiiii(int, int, int, float, float, int, int, int, int, int, int);
void GXSetColorUpdate(unsigned char);
void x_printf__FPCce(const char*, ...);
void reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(CSortObjects*, int count);
void push_back__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FRC10SortObject(CSortObjects*, const SortObject&);
void clear__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__Fv(CSortObjects*);
unsigned char GetWorldDepth__14CPortalManagerFv(CPortalManager*);
void IncrementWorldDepth__14CPortalManagerFv(CPortalManager*);
void DecrementWorldDepth__14CPortalManagerFv(CPortalManager*);
void RenderCrossPortalActors__14CPortalManagerFv(CPortalManager*);
void RadixSort__20CPortalManagerHelperFRQ25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__(CPortalManagerHelper*, CSortObjects&);  // sorts them
void PrePreRender__7CPortalFR7CCameraUc(CPortal*, CCamera&, unsigned char pass);
void PreRender__7CPortalFR7CCameraUc(CPortal*, CCamera&, unsigned char pass);
int ShouldRenderFrom__7CPortalCFRC7CCamera(const CPortal*, const CCamera&);
void PreRenderEnd__7CPortalFR7CCameraUc(CPortal*, CCamera&, unsigned char pass);
void PostRender__7CPortalFR7CCameraUc(CPortal*, CCamera&, unsigned char pass);
void PostPostRender__7CPortalFR7CCameraUc(CPortal*, CCamera&, unsigned char pass);
int WillRender__7CPortalFv(CPortal*);
int IsSnapshot__7CPortalCFv(const CPortal*);
}

inline FrameStore* GetFrameStore() {
    if (!s_pFrameStore)
        FrameStore_Create__Fv();
    return s_pFrameStore;
}

// 0x801F6E0C
void CPS2Portal::PostProcess(unsigned char) {
    if (_g_pFogManager) _g_pFogManager->Deactivate();
    DRAW_ClearScreen__Fiiiffiiiiii(0, 1, 0, 1.0f, 1.0f, 0, 0, 0, 0, 0, 1);
    GXSetColorUpdate(0);
    if (_g_pMaterialManager) _g_pMaterialManager->DeferredRender(1, 1);
    if (_g_pMaterialManager) _g_pMaterialManager->DeferredPreRender();
    SetRendered(1);
    CActor::Render();
    if (_g_pMaterialManager) _g_pMaterialManager->DeferredRender(1, 1);
    SetRendered(0);
    _g_pMaterialManager->ActivateMaterial(_g_pMaterialManager->m_defaultMaterial, 0, 0, 0.0f);
    GXSetColorUpdate(1);
}

// 0x801F6F68
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPS2PortalManagerHelper::PreRender(CCamera& camera) {
    m_active = 0;
    if (GetFrameStore()->m_isColorValid == 1) return 1;
    if (GetWorldDepth__14CPortalManagerFv(manager) || portals->size() == 0) return 1;
    CSortObjects objects = Allocator();
    reserve__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FUi(&objects, portals->last - portals->first);
    int i;
    for (i = 0; i < portals->size(); i++) {
        matrix4 matrix;
        vector3 position;
        matrix = MultiplyAffine(ObjectToWorldOf(&camera), ObjectToWorldOf((*portals)[i]));
        position = matrix * (*portals)[i]->m_position;
        SortObject object;
        object.m_portal = i;
        object.m_key = static_cast<int>(position.z * 10000.0f + 10000000.0f);
        push_back__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__FRC10SortObject(&objects, object);
    }
    RadixSort__20CPortalManagerHelperFRQ25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__(this, objects);
    int numOpen = 0;
    IncrementWorldDepth__14CPortalManagerFv(manager);
    for (i = objects.size(); i != 0; i--) {
        CPortal* portal = (*portals)[objects[i - 1].m_portal];
        if (WillRender__7CPortalFv(portal)) {
            if (numOpen > 0) {
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("*** WARNING *** PORTAL ***\n");
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("More than one portal WillRender(). Only one may be active at a time on this platform.\n");
                x_printf__FPCce("Active portals are:\n");
                for (int j = objects.size(); j > 0; j--) {
                    CPortal* other = (*portals)[objects[j - 1].m_portal];
                    if (WillRender__7CPortalFv(other)) x_printf__FPCce(" '%s'\n", other->m_name.c_str());
                }
                x_printf__FPCce("**************************\n");
            }
            if (!IsSnapshot__7CPortalCFv(portal)) numOpen++;
            if (ShouldRenderFrom__7CPortalCFRC7CCamera(portal, camera) == 1) {
                if (!IsSnapshot__7CPortalCFv(portal)) {
                    PrePreRender__7CPortalFR7CCameraUc(portal, camera, GetWorldDepth__14CPortalManagerFv(manager));
                    PreRender__7CPortalFR7CCameraUc(portal, camera, GetWorldDepth__14CPortalManagerFv(manager));
                }
                portal->Render(camera, GetWorldDepth__14CPortalManagerFv(manager));
                if (!IsSnapshot__7CPortalCFv(portal)) {
                    portal->RigForCrossPortalActors();
                    RenderCrossPortalActors__14CPortalManagerFv(manager);
                    portal->UnRigForCrossPortalActors();
                    PostRender__7CPortalFR7CCameraUc(portal, camera, GetWorldDepth__14CPortalManagerFv(manager));
                    m_active = portal;
                }
            }
        }
    }
    DecrementWorldDepth__14CPortalManagerFv(manager);
    clear__Q25x_std54vector_10SortObject_Q25x_std23allocator_10SortObject__Fv(&objects);
    return 0;
}

// 0x801F7448
CPS2Portal::~CPS2Portal() {}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_80288644[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F75D4
void CPS2Portal::PreProcess(matrix4*, unsigned char) {
    if (_g_pFogManager) _g_pFogManager->Deactivate();
    DRAW_ClearScreen__Fiiiffiiiiii(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 0, 0, 1);
}

// 0x801F7650 - 0x801F765C
void CPS2Portal::RigForCrossPortalActors() {}
void CPS2Portal::UnRigForCrossPortalActors() {}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2Portal::V100(CCamera&, unsigned char) {}
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2Portal::V103(unsigned char) {}

// 0x801F7660
CPS2PortalManagerHelper::CPS2PortalManagerHelper(CPortalManager* manager, CLevel* level)
    : CPortalManagerHelper(manager, level), unknown56(0), unknown96(0), unknown136(0) {}

// 0x801F76AC
CPS2PortalManagerHelper::~CPS2PortalManagerHelper() {}

// 0x801F76FC
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPS2PortalManagerHelper::PreRenderEnd(CCamera& camera) {
    if (GetWorldDepth__14CPortalManagerFv(manager) == 0) {
        if (m_active != 0)
            PreRenderEnd__7CPortalFR7CCameraUc(m_active, camera, GetWorldDepth__14CPortalManagerFv(manager));
    }
    return 0;
}

// 0x801F7760
int CPS2PortalManagerHelper::Render(CCamera&) { return 0; }

// 0x801F7768
// Name INFERRED (not recovered): describes what the code does.
int CPS2PortalManagerHelper::PostPostRender(CCamera& camera) {
    if (GetWorldDepth__14CPortalManagerFv(manager) == 0) {
        if (m_active != 0) {
            PostPostRender__7CPortalFR7CCameraUc(m_active, camera, GetWorldDepth__14CPortalManagerFv(manager));
            m_active->RigForCrossPortalActors();
            RenderCrossPortalActors__14CPortalManagerFv(manager);
            m_active->UnRigForCrossPortalActors();
        }
    }
    return 0;
}

// 0x801F780C
// Port: use `return new CPS2Portal(type, name, values, manager, this);` with the constructor : CPortal(type, name, values, manager), unknown888(0),
// m_helper(helper). Here it would leave a copy of itself, which the original linker removed.
CPortal* CPS2PortalManagerHelper::CreatePortalActor(const char* type, const char* name, const char* values) {
    CPS2Portal* portal = static_cast<CPS2Portal*>(operator new(sizeof(CPS2Portal)));
    __ct__7CPortalFPCcPCcPCcP14CPortalManager(portal, type, name, values, manager);
    portal->unknown888 = 0;
    SetMethodTable(portal, kPortalTable);
    portal->m_helper = this;
    return portal;
}
