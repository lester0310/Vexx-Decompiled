// Vexx (GJXP51) - CShadowManager: the camera and the bitmap for the shadow of an actor
// Range: 0x80216AD0 - 0x802187F4 (7460 bytes). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x8028ABF8-0x8028AD58.
#include "game/follow_cone_probe_types.hpp"
struct x_bitmap;
extern "C" void Reset__8x_bitmapFv(x_bitmap*);
struct x_bitmap {
    int unknown0[8];
    x_bitmap() { Reset__8x_bitmapFv(this); }
    ~x_bitmap();
};
struct ActorBounds {
    int unknown0[3];
    vector3 size;                           // 12
};

extern "C" {
const ActorBounds* Bounds__6CActorCFv(const CActor*);
}

class CMesh;
class CShadowManager {
public:
    int empty;
    int unknown4;
    int lightCount;                         // 8
    float unknown12;
    view light;                             // 16
    x_bitmap* bitmap;                       // 456
    int unknown460;
    matrix4 toLight;                        // 464
    vector3 lightPosition;                  // 528
    vector3 target;                         // 540
    vector3 center;                         // 552
    float low;                              // 564
    float high;                             // 568
    int unknown572;
    vector3 cameraPosition;                 // 576
    int unknown588;
    view cameraView;                        // 592
    unsigned char camera;                   // 1032
    unsigned char lastCamera;               // 1033
    CLevel* level;                          // 1036
    int isActive;                           // 1040: a shadow is drawn now
    int unknown1044;
    x_bitmap* lastTarget;                   // 1048
    int width;                              // 1052
    int height;                             // 1056
    float lowestAngle;                      // 1060
    float radius;                           // 1064
    float unknown1068;
    float unknown1072;
    vector3 fixedLight;                     // 1076
    int useFixedLight;                      // 1088
    CShadowManager();
    // 1092: table of virtual functions
    virtual ~CShadowManager();
    virtual void InitRenderToTexture();
    virtual void ResetRenderToTexture();
    virtual void SetupShadowCamera(CLightManager* lights, const CActor* actor, CCamera* camera, int fromCamera);
    virtual void SetupFrustumShadowCamera(CLightManager* lights, CCamera* camera);
    virtual int WasVisible(CMesh* mesh, CActor* actor);
    virtual void InitShadowRenderTarget();
    virtual void ReleaseShadowRenderTarget();
    virtual void SetShadowRenderTarget();
    virtual void fn_8021877C();  // the render target from before
    virtual void GarnerZBounds(CActor* actor);
    virtual void fn_802187AC();

    int IsActive() const;  // fn_80218690. INFERRED: the name
    void SetShadowLightSourcePosition(vector3 light);
};
extern const char lbl_8028ABF8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028AC24[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028AC40[40] = "Filename not saved in release builds.";

// 0x80216AD0
CShadowManager::CShadowManager() {
    width = 512;
    height = 512;
    useFixedLight = 0;
    isActive = 0;
    unknown4 = 0;
    unknown1068 = 4.0f;
    unknown1072 = -8.0f;
    lightCount = 0;
    target.Set(0.0f, 0.0f, 0.0f);
    lightPosition.Set(0.0f, 0.0f, 0.0f);
    unknown1044 = 4;
    radius = 12.0f;
    lastTarget = 0;
    bitmap = 0;
    lowestAngle = 75.0f;
    empty = 0;
}

extern "C" {
void GetPosition__C4viewR7vector3(const view*, vector3&);
void GetXFOV__C4viewRf(const view*, float&);
void GetZLimits__C4viewRfT1(const view*, float&, float&);
void GetViewEdges__4viewFQ24view6systemR7vector3R7vector3R7vector3R7vector3(const view*, int system, vector3&, vector3&, vector3&, vector3&);    // GetViewEdges
void GetViewport__C4viewRiN31(const view*, int&, int&, int&, int&);
void SetPosition__4viewQ24view6systemRC7vector3(view*, int system, const vector3&);
void HorizLookAt__4viewFQ24view6systemRC7vector3(view*, int system, const vector3&);
void SetXFOV__4viewf(view*, float);
void SetZLimits__4viewff(view*, float, float);
void SetPixelSize__4viewf(view*, float);
void SetViewport__4viewiiii(view*, int, int, int, int);
void GetW2VMatrix__4viewFR7matrix4(view*, matrix4&);
void ENG_SetActiveView__FRC4view(view*);                                                // makes a view the current one
void SetLookAtPoint__7CCameraFRC7vector3(CCamera*, const vector3&);
int CameraCount__6CLevelCFv(const CLevel*);                                         // number of cameras
CCamera* Camera__6CLevelCFi(const CLevel*, int);
int PlayerCount__6CLevelCFv(const CLevel*);
CActor* Player__6CLevelCFi(const CLevel*, int);
void ENG_GetResolution__FRiRi(int&, int&);
extern int Rendering__13DebugSettings[];
extern const char __vt__14CShadowManager[];

// 0x80216BA4: SetupFrustumShadowCamera
void SetupFrustumShadowCamera__14CShadowManagerFP13CLightManagerP7CCamera(CShadowManager* self, CLightManager* lights, CCamera* camera) {
    const view& from = camera->View();
    vector3 focus;
    vector3 direction;
    vector3 eye;
    vector3 sight;
    vector3 up;
    vector3 edges[5];
    vector3 position;
    float fov, nearZ, farZ;
    int left, top, right, bottom;
    GetPosition__C4viewR7vector3(&from, position);
    GetXFOV__C4viewRf(&from, fov);
    GetZLimits__C4viewRfT1(&from, nearZ, farZ);
    GetViewEdges__4viewFQ24view6systemR7vector3R7vector3R7vector3R7vector3(&from, 0, edges[1], edges[2], edges[3], edges[4]);
    GetViewport__C4viewRiN31(&from, left, top, right, bottom);
    edges[0].Set(0.0f, 0.0f, 0.0f);
    for (unsigned int i = 1; i < 5; ++i)
        edges[0] += edges[i];
    edges[0].y = 0.0f;
    if (!edges[0].Normalize())
        edges[0].Set(0.0f, 0.0f, 1.0f);
    focus = position + edges[0] * self->radius / 2.0f;
    self->center = position + edges[0] * 4.0f;
    eye = position;
    focus.y -= 2.0f;
    eye.y -= 2.0f;
    float distance;
    vector3 axis, color;
    if (self->useFixedLight) {
        self->lightPosition = self->fixedLight;
        direction = self->lightPosition - focus;
        distance = direction.Length();
        direction /= distance;
        self->useFixedLight = 0;
    } else {
        GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(lights, 0, focus, self->lightPosition, axis, color, self->radius / 20.0f);
        direction = self->lightPosition - focus;
        distance = direction.Length();
        direction /= distance;
        float angle = (90.0f - self->lowestAngle) * 3.14159265f / 180.0f;
        float limit = x_cos__Ff(angle);
        axis.Set(0.0f, 1.0f, 0.0f);
        float cosine = direction.Dot(axis);
        if (cosine < limit) {
            float across = distance * x_sqrt__Ff(1.0f - cosine * cosine);
            if (Absolute(angle) < 0.01f) {
                self->lightPosition.x = focus.x;
                self->lightPosition.z = focus.z;
                if (self->lightPosition.y <= focus.y)
                    self->lightPosition.y = focus.y + 200.0f;
            } else if (Absolute(self->lowestAngle) < 0.01f) {
                self->lightPosition.y = focus.y;
            } else {
                across /= x_tan__Ff(angle);
                self->lightPosition.y = focus.y + across;
            }
            direction = self->lightPosition - focus;
            distance = direction.Length();
            if (Absolute(distance) < 0.01f) {
                direction.Set(0.0f, 1.0f, 0.0f);
                distance = 1.0f;
            } else {
                direction /= distance;
            }
        }
    }
    float shortest = self->radius * 4.0f;
    if (distance < shortest) {
        self->lightPosition = focus + direction * shortest;
        distance = shortest;
    }
    sight = self->lightPosition - eye;
    float length = sight.Length();
    if (Absolute(length) > 0.01f) {
        sight /= length;
        up = sight.Cross(direction);
        if (!up.Normalize())
            up.Set(0.0f, 1.0f, 0.0f);
    } else {
        up.Set(0.0f, 1.0f, 0.0f);
    }
    float angle = x_acos__Ff(sight.Dot(direction)) * 2.0f;
    if (angle < 0.0174532924f) {
        angle = 0.0174532924f;
        float needed = self->radius / 0.01746f;
        self->lightPosition = focus + direction * needed;
        distance = needed;
    }
    float nearest = 0.1f;
    float farthest = distance + 400.0f;
    self->target = focus;
    SetPosition__4viewQ24view6systemRC7vector3(&self->light, 0, self->lightPosition);
    LookAt__4viewFRC7vector3RC7vector3RC7vector3i(&self->light, self->lightPosition, self->target, up, 0);
    SetXFOV__4viewf(&self->light, angle);
    SetZLimits__4viewff(&self->light, nearest, farthest);
    SetPixelSize__4viewf(&self->light, 1.0f);
    SetViewport__4viewiiii(&self->light, 0, 0, self->width, self->height);
    GetW2VMatrix__4viewFR7matrix4(&self->light, self->toLight);
}

// 0x802176C8: SetupShadowCamera
void SetupShadowCamera__14CShadowManagerFP13CLightManagerP6CActorP7CCamerai(CShadowManager* self, CLightManager* lights, const CActor* actor, CCamera* camera, int fromCamera) {
    vector3 target = actor->position;
    vector3 direction;
    vector3 axis, back;
    float distance;
    float size;
    float shortest;
    if (fromCamera) {
        self->lightPosition = self->cameraPosition;
        self->lightPosition.y += 20.0f;
        const ActorBounds* bounds = Bounds__6CActorCFv(actor);
        size = 0.0f;
        if (bounds) {
            size = bounds->size.x;
            if (bounds->size.y > size)
                size = bounds->size.y;
            if (bounds->size.z > size)
                size = bounds->size.z;
        }
        direction = target - self->lightPosition;
        distance = direction.Length();
        self->center = target;
    } else {
        if (self->useFixedLight) {
            self->lightPosition = self->fixedLight;
            direction = target - self->lightPosition;
            distance = direction.Length();
            shortest = self->radius * 4.0f;
            if (distance < shortest) {
                if (distance < 0.01f) {
                    self->lightPosition = target;
                    self->lightPosition.y += shortest;
                    distance = shortest;
                    direction = target - self->lightPosition;
                } else {
                    self->lightPosition = target - direction * (shortest / distance);
                    distance = shortest;
                    direction = target - self->lightPosition;
                }
            }
            self->useFixedLight = 0;
        } else {
            GetPrimaryLightNearPoint__13CLightManagerFiR7vector3fR7vector3R7vector3R7vector3(lights, 0, target, self->lightPosition, axis, back, 1.0f);
            direction = target - self->lightPosition;
            distance = direction.Length();
            shortest = self->radius * 4.0f;
            if (distance < shortest) {
                if (distance < 0.01f) {
                    self->lightPosition = target;
                    self->lightPosition.y += shortest;
                    distance = shortest;
                    direction = target - self->lightPosition;
                } else {
                    self->lightPosition = target - direction * (shortest / distance);
                    distance = shortest;
                    direction = target - self->lightPosition;
                }
            }
            float angle = (90.0f - self->lowestAngle) * 3.14159265f / 180.0f;
            float limit = x_cos__Ff(angle);
            Reverse(back, direction);
            back.Normalize();
            axis.Set(0.0f, 1.0f, 0.0f);
            float cosine = back.Dot(axis);
            if (cosine < limit) {
                float across = distance * x_sqrt__Ff(1.0f - cosine * cosine);
                if (Absolute(angle) < 0.01f) {
                    self->lightPosition.x = target.x;
                    self->lightPosition.z = target.z;
                    self->lightPosition.y = target.y + shortest;
                } else if (Absolute(self->lowestAngle) < 0.01f) {
                    self->lightPosition.y = target.y;
                } else if (across < 0.1f) {
                    self->lightPosition.x = target.x;
                    self->lightPosition.z = target.z;
                    self->lightPosition.y = target.y + shortest;
                } else {
                    across /= x_tan__Ff(angle);
                    self->lightPosition.y = target.y + across;
                }
                direction = target - self->lightPosition;
                distance = direction.Length();
            }
        }
        const ActorBounds* bounds = Bounds__6CActorCFv(actor);
        size = 0.0f;
        if (bounds) {
            size = bounds->size.x;
            if (bounds->size.y > size)
                size = bounds->size.y;
            if (bounds->size.z > size)
                size = bounds->size.z;
        }
        if (size < 0.01f)
            size = 1.0f;
        self->center = target;
    }
    float fov = x_atan__Ff(size / distance) * 2.0f;
    if (fov < 0.0174532924f) {
        fov = 0.0174532924f;
        float needed = size / 0.00873f;
        self->lightPosition = target - direction * (needed / distance);
        distance = needed;
    }
    self->target = target;
    float nearest = distance - size;
    float farthest = distance + size;
    SetPosition__4viewQ24view6systemRC7vector3(&self->light, 0, self->lightPosition);
    HorizLookAt__4viewFQ24view6systemRC7vector3(&self->light, 0, target);
    SetXFOV__4viewf(&self->light, fov);
    SetPixelSize__4viewf(&self->light, 1.0f);
    SetViewport__4viewiiii(&self->light, 0, 0, self->width, self->height);
    if (nearest < 0.1f)
        nearest = 0.1f;
    farthest += 400.0f;
    if (x_strcmp__FPCcT0(_g_Game->Name(), "Turok4") == 0)
        farthest += 4000.0f;
    SetZLimits__4viewff(&self->light, nearest, farthest);
    SetPosition__6CActorFRC7vector3(camera, self->lightPosition);
    SetLookAtPoint__7CCameraFRC7vector3(camera, target);
    GetW2VMatrix__4viewFR7matrix4(&self->light, self->toLight);
}
}

#define SLOT(n) virtual void Slot##n();
class CMaterialManager {
public:
    int unknown0[2];
    CLevel* level;                          // 8
    char unknown12[12608];
    // 12620: table of virtual functions
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12)
    virtual void Render(int, int);          // 13
};

extern "C" {
extern CMaterialManager* _g_pMaterialManager;
void CMaterialManager__DeferredPreRender(CMaterialManager*);

extern const float lbl_8028AD00[] = {0.25f, 10000.0f, 1e9f, -1e9f};

// 0x80218088: draws the shadows of the first player into the shadow texture
void fn_80218088(CShadowManager* self, int fromCamera) {
    if (Rendering__13DebugSettings[8]) {
        CCamera* camera = 0;
        view saved;
        self->low = 1e9f;
        self->high = -1e9f;
        self->unknown4 = 0;
        CLevel* level = _g_pMaterialManager->level;
        self->level = level;
        bool any = CameraCount__6CLevelCFv(level) > 0;
        if (!any)
            return;
        CCamera* last = 0;
        for (int i = CameraCount__6CLevelCFv(level) - 1; i >= 0; --i) {
            if (Camera__6CLevelCFi(level, i)->visible) {
                last = Camera__6CLevelCFi(level, i);
                self->lastCamera = i;
                if (last == level->m_renderCamera) {
                    self->camera = i;
                    camera = last;
                }
            }
        }
        if (!camera) {
            camera = last;
            self->camera = self->lastCamera;
            if (!camera)
                return;
        }
        self->cameraPosition = camera->position;
        self->cameraView = camera->View();
        CLightManager* lights = level->m_lightManager;
        self->lightCount = lights->lights.size();
        if (self->lightCount == 0) {
            self->empty = 1;
            return;
        }
        self->empty = 0;
        int width, height;
        ENG_GetResolution__FRiRi(width, height);
        SetZLimits__4viewff(&saved, 0.25f, 1e4f);
        SetViewport__4viewiiii(&saved, 0, 0, width, height);
        if (PlayerCount__6CLevelCFv(level)) {
            CActor* player = Player__6CLevelCFi(level, 0);
            self->SetupShadowCamera(lights, player, camera, fromCamera);
            self->SetShadowRenderTarget();
            camera->world = self->light;
            ENG_SetActiveView__FRC4view(&camera->View());
            self->InitRenderToTexture();
            CMaterialManager__DeferredPreRender(_g_pMaterialManager);
            player->PreRender();
            self->GarnerZBounds(player);
            _g_pMaterialManager->Render(1, 1);
            self->ResetRenderToTexture();
            self->fn_8021877C();
            ENG_SetActiveView__FRC4view(&saved);
            SetPosition__6CActorFRC7vector3(camera, self->cameraPosition);
            camera->world = self->cameraView;
            ENG_SetActiveView__FRC4view(&camera->View());
            self->fn_802187AC();
        } else {
            self->empty = 1;
        }
    }
}

void __dt__4viewFv(view*, int);

// 0x802185A8: destructor
void __dt__14CShadowManagerFv(CShadowManager* self, int flags) {
    *reinterpret_cast<const char**>(reinterpret_cast<char*>(self) + 1092) = __vt__14CShadowManager;
    __dt__4viewFv(&self->cameraView, 2);
    __dt__4viewFv(&self->light, 2);
    if (flags & 1)
        __builtin_delete(self);
}
}

// A string of the inline functions that wait for a resource, and numbers of removed functions; nothing here reads them.
extern const char lbl_8028AD20[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8028AD48[] = {100000000.0f, -100000000.0f};

extern "C" {
int VRAM_GetRenderTargetBitmapFormat__Fv();
void SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(x_bitmap*, int format, int width, int height);
void VRAM_RegisterRenderTarget__FR8x_bitmapi(x_bitmap*, int);
void VRAM_UnRegisterRenderTarget(x_bitmap*) __asm__("UNREF__FRCQ25x_std84vector_");
x_bitmap* ENG_GetRenderTarget__Fv();
void ENG_BeginRenderMode__Fv();
void ENG_SetRenderTarget__FP8x_bitmap(x_bitmap*);
}

// 0x80218608
void CShadowManager::InitRenderToTexture() { isActive = 1; }

// 0x80218614: keeps the far plane in front of the near plane
void CShadowManager::ResetRenderToTexture() {
    float nearest, farthest;
    isActive = 0;
    view* camera = &light;
    GetZLimits__C4viewRfT1(camera, nearest, farthest);
    farthest -= 390.0f;
    if (farthest < nearest) farthest = nearest + 1.0f;
    SetZLimits__4viewff(camera, nearest, farthest);
}

int CShadowManager::IsActive() const { return isActive; }

// 0x80218698
void CShadowManager::InitShadowRenderTarget() {
    bitmap = new x_bitmap;
    SetupRenderTargetBitmap__8x_bitmapFQ28x_bitmap6formatii(bitmap, VRAM_GetRenderTargetBitmapFormat__Fv(), width, height);
    VRAM_RegisterRenderTarget__FR8x_bitmapi(bitmap, 1);
}

// 0x802186F8
void CShadowManager::ReleaseShadowRenderTarget() {
    VRAM_UnRegisterRenderTarget(bitmap);
    delete bitmap;
    bitmap = 0;
}

// 0x80218744
void CShadowManager::SetShadowRenderTarget() {
    lastTarget = ENG_GetRenderTarget__Fv();
    ENG_SetRenderTarget__FP8x_bitmap(bitmap);
}

void CShadowManager::fn_8021877C() { ENG_SetRenderTarget__FP8x_bitmap(lastTarget); }

int CShadowManager::WasVisible(CMesh*, CActor*) { return 1; }

void CShadowManager::GarnerZBounds(CActor*) {}

void CShadowManager::fn_802187AC() { ENG_BeginRenderMode__Fv(); }

// 0x802187CC
void CShadowManager::SetShadowLightSourcePosition(vector3 light) {
    fixedLight = light;
    useFixedLight = 1;
}
