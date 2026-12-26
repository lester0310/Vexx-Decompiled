// Vexx (GJXP51) - CPS2ShadowManager on the GameCube: the bitmap and the camera for shadows
// INFERRED: the file name, like GC_MaterialManager.
// Range: 0x80200C80 - 0x80201EE8.
#include "game/gc_material_types.hpp"

static inline void DrawRectangle(float left, float top, float right, float bottom, float depth) {
    GXPosition3f32(left, top, depth);
    GXPosition3f32(right, top, depth);
    GXPosition3f32(right, bottom, depth);
    GXPosition3f32(left, bottom, depth);
}

// Strings of the inline functions in x_debug.hpp. No code of this file reads them; retail has them at this place.
extern const char lbl_80288E30[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288E5C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288E78[] = "Filename not saved in release builds.";

// 0x80200C80 (216 bytes)
CPS2ShadowManager::CPS2ShadowManager() {
    width = 240;
    height = 240;
    bitmap = 0;
    worldToLight.Identity();
    direction.Set(0.0f, 0.0f, 1.0f);
    PSMTXIdentity(lightToTexture);
    PSMTXIdentity(worldToTexture);
    CreateBitmap();
    unknown1072 = -6.0f;
}

extern "C" {
// 0x80200D58 (680 bytes): clears the bitmap of the shadow with a black and a grey rectangle
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void ClearShadowBitmap__17CPS2ShadowManagerFv(CPS2ShadowManager* self) {
    int left, top, right, bottom;
    self->light.GetViewport(left, top, right, bottom);
    ENG_Set2DClipArea__Fiiii(left + 4, top + 4, right - 4, bottom - 4);
    GXSetZMode(1, 7, 1);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 255);
    GXSetCullMode(0);
    Mtx34 identity;
    float ortho[4][4];
    float saved[4][4];
    ENG_GetProjection__FR7matrix4(saved);
    C_MTXOrtho(ortho, 0.0f, 4.0f, 0.0f, 4.0f, 0.0f, 1.0f);
    GXSetProjection(ortho, 1);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 0);
    GXLoadNrmMtxImm(identity, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXColor black = { 0, 0, 0, 255 };
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(0, 255, 255, 4);
    GXSetTevColor(1, black);
    GXSetTevColorIn(0, 15, 15, 15, 2);
    GXSetTevAlphaIn(0, 7, 7, 7, 1);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    const float depth = -0.9999995f;
    GXBegin(128, 0, 4);
    DrawRectangle(0.0f, 0.0f, 4.0f, 4.0f, depth);
    GXSetProjection(saved, 0);
    GXColor grey = { 150, 150, 150, 255 };
    GXSetTevColor(1, grey);
    GXSetCullMode(1);
    GXDrawDone();
}

// 0x80201000 (492 bytes): the texture matrix of a mesh that receives the shadow
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetShadowTextureMatrix__17CPS2ShadowManagerFPC7matrix4(CPS2ShadowManager* self, const Matrix* world) {
    Matrix m;
    Mtx34 toLight;
    m = self->worldToLight * *world;
    toLight[0][0] = m.m[0][0];
    toLight[1][0] = m.m[0][1];
    toLight[2][0] = m.m[0][2];
    toLight[0][1] = m.m[1][0];
    toLight[1][1] = m.m[1][1];
    toLight[2][1] = m.m[1][2];
    toLight[0][2] = m.m[2][0];
    toLight[1][2] = m.m[2][1];
    toLight[2][2] = m.m[2][2];
    toLight[0][3] = m.m[3][0];
    toLight[1][3] = m.m[3][1];
    toLight[2][3] = m.m[3][2];
    PSMTXConcat(self->lightToTexture, toLight, self->worldToTexture);
}

// 0x802011EC (524 bytes): Begin
void InitRenderToTexture__17CPS2ShadowManagerFv(CPS2ShadowManager* self) {
    ENG_ClearRenderTarget__Fii(1, 1);
    if (!self->disabled) {
        self->active = 1;
        ClearShadowBitmap__17CPS2ShadowManagerFv(self);
        float fov;
        self->light.GetYFOV(fov);
        fov *= 57.295776f;
        C_MTXLightPerspective(self->lightToTexture, fov, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f);
        self->light.GetW2VMatrix(self->worldToLight);
        vector3 from, to;
        self->light.ConvertPoint(view::world, from, view::unknown1, vector3(0.0f, 0.0f, 0.0f));
        self->light.ConvertPoint(view::world, to, view::unknown1, vector3(0.0f, 0.0f, 10.0f));
        self->direction = to - from;
        self->direction.Normalize();
    }
}

// 0x802013F8 (796 bytes): the light that makes the shadow
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetupShadowLight__17CPS2ShadowManagerFv(CPS2ShadowManager* self) {
    vector3 lightPosition, lightDirection;
    Matrix toView;
    toView.Identity();
    GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(g_Materials, &toView, &toView);
    float reach;
    vector3 position = self->position - self->target;
    if (self->unknown4) {
        reach = 6.0f;
        self->direction.Set(0.0f, -1.0f, 0.0f);
        ENG_GetActiveView()->GetPosition(position);
    } else {
        position.Normalize();
        position += self->target;
        reach = 1.0f;
    }
    PSMTXMultVec(&toView, &position, &lightPosition);
    PSMTXMultVecSR(&toView, &self->direction, &lightDirection);
    GXLightObj light;
    GXColor black = { 0, 0, 0, 0 };
    GXColor white = { 255, 255, 255, 255 };
    GXInitLightColor(&light, white);
    GXInitLightPos(&light, lightPosition.x, lightPosition.y, lightPosition.z);
    GXInitLightDir(&light, lightDirection.x, lightDirection.y, lightDirection.z);
    GXInitLightSpot(&light, 89.5f, 1);
    GXInitLightDistAttn(&light, reach, 0.025f, 3);
    GXLoadLightObjImm(&light, 128);
    GXSetChanAmbColor(5, black);
    GXSetChanMatColor(5, white);
    GXSetChanCtrl(1, 0, 0, 0, 0, 0, 2);
    GXSetChanCtrl(3, 1, 0, 0, 128, 2, 1);
}
}

// 0x80201714 (1284 bytes): points the view of the light at the middle of what the camera sees
// Name INFERRED (not recovered): method from the method table; the PS2 build has it only in the base class.
void CPS2ShadowManager::SetTarget(int, ShadowTarget* camera) {
    if (camera->changed) {
        camera->Follow(camera->GetActor());
        camera->changed = 0;
    }
    const view& from = camera->from;
    vector3 focus;
    vector3 offset;
    vector3 edges[5];
    vector3 eye;
    float fov, nearZ, farZ;
    int left, top, right, bottom;
    from.GetPosition(eye);
    from.GetXFOV(fov);
    from.GetZLimits(nearZ, farZ);
    from.GetViewEdges(view::world, edges[1], edges[2], edges[3], edges[4]);
    from.GetViewport(left, top, right, bottom);
    fov *= 0.5f;
    edges[0].Set(0.0f, 0.0f, 0.0f);
    for (uint i = 1; i < 5; ++i)
        edges[0] += edges[i];
    edges[0].Normalize();
    focus = eye + edges[0] * radius / 2.0f;
    position = focus;
    position.y += 70.0f;
    offset = position - focus;
    float distance = x_sqrt(offset.LengthSquared());
    float angle;
    if (radius * (1.0f / 2.0f) + 0.1f >= distance)
        angle = 3.1f;
    else
        angle = 2.0f * x_asin(radius / (2.0f * distance));
    if (angle < 0.01745329238f) {
        angle = 0.01745329238f;
        float farther = radius / 0.01746f;
        position = focus + offset * (farther / distance);
        distance = farther;
    }
    float nearest = distance - radius;
    if (nearest < 0.1f)
        nearest = 0.1f;
    float farthest = radius + distance + 400.0f;
    target = focus;
    light.SetPosition(view::world, position);
    light.HorizLookAt(view::world, focus);
    light.SetXFOV(angle);
    light.SetZLimits(nearest, farthest);
    light.SetPixelSize(1.0f);
    light.SetViewport(left, top, left + width, top + height);
    light.GetW2VMatrix(worldToLight);
}

// 0x80201C18 (72 bytes)
CPS2ShadowManager::~CPS2ShadowManager() { DestroyBitmap(); }

// 0x80201C60 (196 bytes)
// Name INFERRED (not recovered): method from the method table; the PS2 build has it only in the base class.
void CPS2ShadowManager::End() {
    if (disabled == 0) {
        int left, top, right, bottom;
        Finish();
        active = 0;
        GXPixModeSync();
        GXInvalidateTexAll();
        GXDrawDone();
        ENG_GetViewport__FRiRiRiRi(&left, &top, &right, &bottom);
        GXSetTexCopySrc(left, top, right, bottom);
        GXSetTexCopyDst(width, height, 32, 0);
        GXCopyTex(bitmap->Pixels(), 1);
        GXPixModeSync();
    }
}

// 0x80201D24 (184 bytes)
void CPS2ShadowManager::CreateBitmap() {
    bitmap = new ShadowBitmap;
    int size = GXGetTexBufferSize(width, height, 0, 0, 0);
    bitmap->SetupBitmap(46, width, height, width, height, 1, size, new char[size], 0, 0, 0, 0, 0);
    bitmap->Flags() |= 64;
    VRAM_Register__FR8x_bitmap(bitmap);
}

// 0x80201DDC (84 bytes)
void CPS2ShadowManager::DestroyBitmap() {
    if (bitmap) {
        VRAM_UnRegister__FR8x_bitmap(bitmap);
        bitmap->KillBitmap();
        delete bitmap;
    }
}

// 0x80201E30 (4 bytes)
void CPS2ShadowManager::unused9() {}

// 0x80201E34 (32 bytes)
void CPS2ShadowManager::unused10() { ENG_EndRenderMode__Fv(); }

// A string of the inline functions in a resource header; nothing here reads it.
extern "C" const char lbl_80288F28[] = "Blocking on an async load for CRC=%x.\n";

// 0.5. The last constant of the file is external: our constants section would be padded to 8 bytes and push the next file.
// 0x80201E54 (148 bytes)
int CPS2ShadowManager::WasVisible(void*, const ShadowActor* actor) {
    vector3 position = actor->position;
    float half = Bounds__6CActorCFv(actor)->height * 0.5f;
    float y = position.y - *(float*)&unknown552[28];
    if (y - half < unknown1068 && y + half > unknown1072)
        return 1;
    return 0;
}
