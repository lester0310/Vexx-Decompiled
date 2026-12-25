// Vexx (GJXP51): materials, lights and shadows on the GameCube
// Range: 0x801FEF00 - 0x80201EE8. An empty body is a stub: that function is not written yet.
#include "game/enemies_world_combat_tail_types.hpp"

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned short u16;
    short s16;
    float f32;
    unsigned char u8;
};
extern volatile PPCWGPipe GXWGFifo;

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}
static inline void GXTexCoord2f32(float u, float v) {
    GXWGFifo.f32 = u;
    GXWGFifo.f32 = v;
}

static inline void GXPosition3f32(float x, float y, float z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void DrawRectangle(float left, float top, float right, float bottom, float depth) {
    GXPosition3f32(left, top, depth);
    GXPosition3f32(right, top, depth);
    GXPosition3f32(right, bottom, depth);
    GXPosition3f32(left, bottom, depth);
}

// ================================================================ CPS2MaterialManager

// Makes the largest part 1 when a part is above 1. The result is the scale.
static inline float LimitColor(vector4& c) {
    float scale = 1.0f;
    if (c.x > scale || c.y > scale || c.z > scale) {
        scale = c.x;
        if (c.y > scale)
            scale = c.y;
        if (c.z > scale)
            scale = c.z;
        scale = 1.0f / scale;
        c.x *= scale;
        c.y *= scale;
        c.z *= scale;
    }
    return scale;
}

extern "C" {
// The three messages of CPS2Material::Load stand before the constants of all functions.
extern const float lbl_80288CE0 = 0.05f;  // render_stage.cpp reads it; both are probably one original file
extern const char lbl_80288CE4[] = "GCMaterialManager: Diswater found\n";
extern const char lbl_80288D08[] = "GCMaterialManager: Diswater accepted\n";
extern const char lbl_80288D30[] = "GCMaterialManager: Diswater texture accepted\n";

// 0x801FEF00 (1356 bytes): BuildLights
void fn_801FEF00(CPS2MaterialManager* self, LightSet* lights, const Matrix* world, int type) {
    vector4 positions[4];
    vector4 colors[4];
    LightLevel* level = self->Level();
    float x = world->m[3][0];
    float y = world->m[3][1];
    float z = world->m[3][2];
    vector4 unknown[4];
    int scene = level->lights;
    Matrix toView;
    vector3 center(x, y, z);
    toView.Identity();
    fn_801FF7B8(self, &toView, &toView);
    lights->count = 0;
    lights->mask = 0;
    if (scene) {
        switch (type) {
        case 1: {
            lights->count = GetLightsNearPoint__13CLightManagerFUiRC7Vector3P7Vector4P7Vector4P7Vector4(scene, 2, center, positions, colors, unknown);
            for (int i = 0; i < lights->count; ++i)
                colors[i] *= lbl_8030AA38.lightScale2;
            break;
        }
        case 2: {
            lights->count = GetLightsNearPoint__13CLightManagerFUiRC7Vector3P7Vector4P7Vector4P7Vector4(scene, 3, center, positions, colors, unknown);
            for (int i = 0; i < lights->count; ++i)
                colors[i] *= lbl_8030AA38.lightScale3;
            break;
        }
        case 4:
        case 0x100001: {
            if (g_Materials->Level()->player)
                g_Materials->Level()->player->GetPosition(center);
            lights->count = GetLightsNearPoint__13CLightManagerFUiRC7Vector3P7Vector4P7Vector4P7Vector4(scene, 1, center, positions, colors, unknown);
            for (int i = 0; i < lights->count; ++i)
                colors[i] *= lbl_8030AA38.lightScale1;
            break;
        }
        }
    }
    if (lights->count > 4)
        lights->count = 4;
    for (int i = 0; i < lights->count; ++i) {
        int masks[4] = { 1, 2, 4, 8 };
        vector3 position;
        PSMTXMultVec(&toView, (const vector3*)&positions[i], &position);
        float constant, linear, quadratic;
        if (positions[i].w > 0.0f) {
            constant = 1.0f;
            linear = 0.95f / (positions[i].w * 0.05f);
            quadratic = 0.0f;
        } else {
            constant = 1.0f;
            linear = 0.0f;
            quadratic = 0.0f;
        }
        float scale = LimitColor(colors[i]) * 0.57f;
        constant *= scale;
        linear *= scale;
        quadratic *= scale;
        GXColor c;
        c.r = (u8)(int)(colors[i].x * 255.0f);
        c.g = (u8)(int)(colors[i].y * 255.0f);
        c.b = (u8)(int)(colors[i].z * 255.0f);
        c.a = 255;
        GXInitLightColor(&lights->lights[i], c);
        GXInitLightPos(&lights->lights[i], position.x, position.y, position.z);
        GXInitLightDir(&lights->lights[i], 0.0f, -1.0f, 0.0f);
        GXInitLightAttnA(&lights->lights[i], 1.0f, 0.0f, 0.0f);
        GXInitLightAttnK(&lights->lights[i], constant, linear, quadratic);
        lights->mask |= masks[i];
    }
}

// 0x801FF44C (876 bytes): ActivateLights
void fn_801FF44C(CPS2MaterialManager* self, int, LightSet* lights, int, int type) {
    int masks[4] = { 1, 2, 4, 8 };
    if (lights && self->currentLights != lights) {
        self->currentLights = lights;
        for (int i = 0; i < lights->count; ++i)
            GXLoadLightObjImm(&lights->lights[i], masks[i]);
        int alphaSource = type == 2 ? 0 : 1;
        int colorSource = type == 2 ? 0 : 1;
        GXColor white = { 255, 255, 255, 255 };
        vector4 ambient;
        const vector3& level = self->Lights()->ambient;
        ambient.x = level.x;
        ambient.y = level.y;
        ambient.z = level.z;
        ambient.w = 1.0f;
        LimitColor(ambient);
        GXColor c;
        if (type == 4) {
            if (lbl_802A7E64) {
                float scale = lbl_8030AA38.unknown96;
                float offset = lbl_8030AA38.unknown92;
                ambient *= scale;
                ambient.x += offset;
                ambient.y += offset;
                ambient.z += offset;
                ambient *= scale;
                c.r = (u8)(int)(ambient.x * 255.0f);
                c.g = (u8)(int)(ambient.y * 255.0f);
                c.b = (u8)(int)(ambient.z * 255.0f);
                c.a = 255;
            } else {
                c.r = (u8)(int)(ambient.x * 128.0f);
                c.g = (u8)(int)(ambient.y * 128.0f);
                c.b = (u8)(int)(ambient.z * 128.0f);
                c.a = 255;
            }
        } else {
            if (lbl_802A7E64) {
                float scale = lbl_8030AA38.unknown104;
                float offset = lbl_8030AA38.unknown100;
                ambient *= scale;
                ambient.x += offset;
                ambient.y += offset;
                ambient.z += offset;
                ambient *= scale;
                c.r = (u8)(int)(ambient.x * 255.0f);
                c.g = (u8)(int)(ambient.y * 255.0f);
                c.b = (u8)(int)(ambient.z * 255.0f);
                c.a = 255;
            } else {
                c.r = (u8)(int)(ambient.x * 64.0f);
                c.g = (u8)(int)(ambient.y * 64.0f);
                c.b = (u8)(int)(ambient.z * 64.0f);
                c.a = 255;
            }
        }
        GXSetChanAmbColor(4, c);
        GXSetChanMatColor(4, white);
        int diffuse, mask;
        if (lights->count > 0) {
            mask = lights->mask;
            diffuse = 2;
        } else {
            diffuse = 0;
            mask = 0;
        }
        GXSetChanCtrl(0, 1, 0, colorSource, mask, diffuse, 1);
        GXSetChanCtrl(2, 0, 0, alphaSource, 0, 0, 2);
    }
}

// 0x801FF7B8 (564 bytes)
void fn_801FF7B8(CPS2MaterialManager*, const Matrix* world, Matrix* result) {
    Matrix worldToView;
    ENG_GetActiveView()->GetW2VMatrix(worldToView);
    Matrix m;
    m = worldToView * *world;
    result->m[0][0] = -m.m[0][0];
    result->m[1][0] = m.m[0][1];
    result->m[2][0] = -m.m[0][2];
    result->m[0][1] = -m.m[1][0];
    result->m[1][1] = m.m[1][1];
    result->m[2][1] = -m.m[1][2];
    result->m[0][2] = -m.m[2][0];
    result->m[1][2] = m.m[2][1];
    result->m[2][2] = -m.m[2][2];
    result->m[0][3] = -m.m[3][0];
    result->m[1][3] = m.m[3][1];
    result->m[2][3] = -m.m[3][2];
    result->m[3][0] = 0.0f;
    result->m[3][1] = 0.0f;
    result->m[3][2] = 0.0f;
    result->m[3][3] = 1.0f;
}

// 0x801FF9EC (516 bytes): DeferredRender
void DeferredRender__19CPS2MaterialManagerFv(CPS2MaterialManager* self, int opaque, int transparent) {
    ++lbl_802A7E60;
    if (!self->opaqueMaterials && !self->transparentMaterials)
        return;
    CPS2ShadowManager* shadows = self->Shadows();
    if (shadows && Rendering__13DebugSettings.useShadows) {
        if (shadows->HasTarget()) {
            fn_802013F8(shadows);
            self->shadowed = 1;
        } else {
            self->shadowed = 0;
        }
    } else {
        self->shadowed = 0;
    }
    self->currentLights = 0;
    self->vertexFormat = 0;
    self->deferred = 0;
    for (int pass = 1; pass >= 0; --pass) {
        if (opaque) {
            for (CBaseMaterial* m = self->opaqueMaterials; m; m = m->nextOpaque) {
                if (m->opaqueClients) {
                    fn_801FFBF0(self, m->id, 0, pass);
                    if (!pass)
                        m->opaqueClients = 0;
                }
            }
        }
        self->deferred = 1;
        int draw = Rendering__13DebugSettings.drawTransparent ? (uint)x_GetTime() & 1 : 1;
        if (transparent) {
            for (CBaseMaterial* m = self->transparentMaterials; m; m = m->nextTransparent) {
                if (m->transparentClients) {
                    if (draw)
                        fn_801FFBF0(self, m->id, 1, pass);
                    if (!pass)
                        m->transparentClients = 0;
                }
            }
        }
        self->deferred = 0;
    }
    self->currentLights = 0;
    self->shadowed = 0;
}

// 0x801FFBF0 (1984 bytes): draws the meshes that wait for one material
void fn_801FFBF0(CPS2MaterialManager* self, int material, int transparent, int pass) {
    CPS2ShadowManager* shadows = self->Shadows();
    CBaseMaterial* m = self->GetMaterial(material);
    CDeferredClient* clients = transparent ? m->transparentClients : m->opaqueClients;
    if (!clients)
        return;
    if (!self->IsUsable(material))
        return;
    float lastTime = -999.0f;
    const CAnimTimer* lastTimer = 0;
    int lastThrough = -1;
    int lastForce = -1;
    int lastShadowed = -1;
    int savedShadowed = self->shadowed;
    int first = 1;
    const Matrix* lastWorld = 0;
    int keepDepth = 0;
    int drawingShadow = 0;
    int previousShadowed = -1;
    if ((self->IsOverlay(material) || self->GetBlendMode(material) == 2) && transparent)
        keepDepth = 1;
    if (shadows && shadows->IsDrawing())
        drawingShadow = 1;
    for (const WaitingMesh* client = (const WaitingMesh*)(transparent ? m->transparentClients : m->opaqueClients); client;
         client = client->next) {
        const int* mesh = client->mesh;
        if (client->pass == pass && !(client->alpha < 1.0f / 255.0f)) {
            if (client->callback)
                client->callback(client->callbackArguments[0], client->callbackArguments[1]);
            if (savedShadowed && (client->flags & WaitingMesh::SHADOWED))
                self->shadowed = 1;
            else
                self->shadowed = 0;
            if (!first && lastShadowed == self->shadowed) {
                if (client->timer != lastTimer || lastTime != client->time) {
                    lastTimer = client->timer;
                    lastTime = client->time;
                    self->UpdateMaterial(material, 0, lastTime, lastTimer);
                }
                self->ApplyAlpha(material, client->alpha);
            } else {
                previousShadowed = lastShadowed;
                lastShadowed = self->shadowed;
                ((CMaterialManager*)self)->ActivateMaterial(material, 0, lastTime = client->time, lastTimer = client->timer);
                self->ApplyAlpha(material, client->alpha);
            }
            if (mesh) {
                int through = (client->flags & WaitingMesh::SHOW_THROUGH) != 0;
                int force = (client->flags & WaitingMesh::FORCE_DEPTH) != 0;
                if ((lastThrough != through || lastForce != force) && !drawingShadow) {
                    if (through)
                        GXSetZMode(1, 3, !keepDepth);
                    else
                        GXSetZMode(force ? 1 : 0, force ? 7 : 3, force ? 1 : 0);
                    lastForce = force;
                    lastThrough = through;
                }
                const Matrix* world = (const Matrix*)&self->matrices[client->matrix];
                if (self->shadowed && shadows && *mesh != 2 &&
                    (lastWorld != world || (previousShadowed != lastShadowed && lastShadowed))) {
                    fn_80201000(shadows, world);
                    GXLoadTexMtxImm(shadows->worldToTexture, lbl_802A7F58, 0);
                }
                if (lastWorld != world) {
                    Mtx34 inverse;
                    switch (*mesh) {
                    case 2:
                        PSMTXInverse(world, inverse);
                        GXLoadNrmMtxImm(inverse, lbl_80288E08);
                        GXLoadPosMtxImm(world, lbl_80288E08);
                        break;
                    case 1:
                    case 4:
                        PSMTXInverse(world + 1, inverse);
                        GXLoadNrmMtxImm(inverse, lbl_80288E08);
                        GXLoadPosMtxImm(world + 1, lbl_80288E08);
                        break;
                    case 0x100001: {
                        Matrix toView;
                        fn_801FF7B8(self, world, &toView);
                        PSMTXInverse(&toView, inverse);
                        GXLoadNrmMtxImm(inverse, lbl_80288E08);
                        GXLoadPosMtxImm(&toView, lbl_80288E08);
                        break;
                    }
                    }
                    GXSetCurrentMtx(lbl_80288E08);
                    lastWorld = world;
                }
                if (!drawingShadow) {
                    self->Lights()->SetMeshType(*client->mesh, client->lightType);
                    if (*client->mesh != 4 && (!self->Lights()->unknown48 || (int)self->Level() == self->Lights()->unknown48))
                        self->Lights()->SetLights(client->lightArguments[0], client->lightArguments[1]);
                    fn_801FF44C(self, client->lightCount, client->lights, client->unknown80, *mesh);
                }
                if (client->fog && !_g_pFogManager->IsEnabled() && !self->Shadows()->IsDrawing())
                    _g_pFogManager->Enable();
                if (!client->fog && _g_pFogManager->IsEnabled() && !self->Shadows()->IsDrawing())
                    _g_pFogManager->Disable();
                switch (*mesh) {
                case 2:
                    ((const DynamicMeshClient*)mesh)->Render(client->chunk);
                    break;
                case 1:
                case 4:
                    fn_801F9B74(mesh);
                    break;
                case 0x100001:
                    GXSetChanCtrl(0, 1, 0, 0, 0, 0, 1);
                    fn_801FB750(mesh);
                    break;
                }
            }
            first = 0;
        }
    }
    self->shadowed = savedShadowed;
}

// A string and a constant of inline functions in shared headers; nothing here reads them.
extern const char lbl_80288DC4[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80288DEC = 1.0f;
}

// 0x802003B0 (80 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CPS2Texture::~CPS2Texture() {}

// 0x80200400 (80 bytes)
CPS2RenderStage::~CPS2RenderStage() {}

// 0x80200450 (4 bytes)
void CPS2RenderStage::unused4() {}

// 0x80200454 (76 bytes)
CBaseRenderStage* CPS2Material::CreateRenderStage() { return new CPS2RenderStage; }

// 0x802004A0 (284 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2Material::Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type) {
    CBaseMaterial::Load(iff, index, textureCount, textures, type);
    if (_g_pMaterialManager) {
        uint64 distortion = _g_pMaterialManager->staticDistortion;
        if ((uint)distortion != (uint)_g_pMaterialManager->GetStaticDistortionWaterSUID())
            return;
        x_printf(&lbl_80288CE4[0]);
        if (stageCount == 1) {
            CPS2RenderStage* stage = (CPS2RenderStage*)stages[0];
            if (stage->stageCount > 2) {
                x_printf(&lbl_80288D08[0]);
                CPS2Texture* texture = (CPS2Texture*)g_Materials->GetTexture(stage->GetStage(1)->texture);
                if (texture) {
                    x_printf(&lbl_80288D30[0]);
                    texture->distortion = 1;
                }
                stage->distortion = 1;
            }
        }
    }
}

// 0x802005BC (80 bytes)
CPS2Material::~CPS2Material() {}

// 0x8020060C (144 bytes)
void CPS2Material::Activate(int, float time, const CAnimTimer* timer) {
    if (flags & 1)
        GXSetCullMode(0);
    else
        GXSetCullMode(1);
    SetAlphaTest(128);
    ((CPS2RenderStage*)stages[0])->Activate(time, timer, blendMode, alpha);
}

// 0x8020069C (144 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2Material::SetAlphaTest(u8 alpha) { ApplyAlphaTest(alpha); }

// 0x8020072C (128 bytes)
CPS2MaterialManager::CPS2MaterialManager() {
    matrix4 empty;
    matrices.resize(2048, empty);
    Lights() = new CGameLightManager;
    Shadows() = new CPS2ShadowManager;
    shadowed = 0;
    deferred = 0;
    currentLights = 0;
    vertexFormat = 0;
}

// 0x802007AC (160 bytes)
CPS2MaterialManager::~CPS2MaterialManager() {
    delete Lights();
    Lights() = 0;
    delete Shadows();
    Shadows() = 0;
}

// 0x8020084C (84 bytes)
CBaseTexture* CPS2MaterialManager::CreateNewTexture(CMeshResource* resource) { return new CPS2Texture(resource); }

// 0x802008A0 (184 bytes)
int CPS2MaterialManager::CreateNewMaterial() {
    int i = 0;
    FlushMaterialsMarkedAsKilled(0);
    for (; i < materialCount; ++i) {
        if (!materials[i])
            break;
    }
    if (i == materialCount)
        materialCount = i + 1;
    materials[i] = new CPS2Material(i);
    return i;
}

// 0x80200958 (220 bytes): NewMaterialFromBitmap
extern "C" int NewMaterialFromBitmap__19CPS2MaterialManagerFP8x_bitmapP8x_bitmap22MaterialFromBitmapType(CPS2MaterialManager* self, x_bitmap* bitmap) {
    int texture = self->FindTextureSlot();
    if (texture != -1) {
        self->textures[texture] = new CPS2Texture(bitmap);
        self->ReferenceTexture(texture);
        int material = self->CreateNewMaterial();
        if (material == -1) {
            self->DeleteTexture(texture);
            return self->defaultMaterial;
        }
        self->materials[material]->SetDefault();
        self->materials[material]->SetTextureIndex(0, 0, texture);
        return material;
    }
    return self->defaultMaterial;
}

// 0x80200A34 (104 bytes): Light
extern "C" int Light__19CPS2MaterialManagerFPC7matrix49mesh_typeP7vector4P7vector4(CPS2MaterialManager* self, const Matrix* world, int type) {
    int visible = 1;
    if (self->Shadows())
        visible = self->Shadows()->IsDrawing() == 0;
    if (visible)
        self->SetupLights(world, type);
    return 0;
}

// 0x80200A9C (124 bytes)
void CPS2MaterialManager::ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer) {
    int visible = 1;
    if (Shadows())
        visible = Shadows()->IsDrawing() == 0;
    if (visible)
        CMaterialManager::ActivateMaterial(material, stage, time, timer);
}

// 0x80200B18 (96 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2MaterialManager::SetupLights(const Matrix* world, int type) {
    LightSet lights;
    currentLights = 0;
    fn_801FEF00(this, &lights, world, type);
    fn_801FF44C(this, lights.count, &lights, 0, type);
    currentLights = 0;
}

// 0x80200B78 (252 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2MaterialManager::SetMaterialAlpha(int material, float value) {
    if (material < 0 || material > materialCount)
        return;
    alphaChanged = 1;
    alpha = value;
    u8 test = (u8)(int)(g_Materials->alpha * 160.0f);
    fn_80013FC4(13, value);
    fn_800142B8(0);
    CPS2Material* m = (CPS2Material*)materials[material];
    if (m)
        m->ApplyAlphaTest(test);
}

// 0x80200C74 (12 bytes)
uint64 CPS2MaterialManager::GetStaticDistortionWaterSUID() { return 0xFFFFFFFAu; }

// ================================================================ CPS2ShadowManager

// The numbers of the position matrices, GX_PNMTX0 to GX_PNMTX9. Only the first one is used, as lbl_80288E08.
extern "C" const uint kPositionMatrices[10] __asm__("lbl_80288E08") = { 0, 3, 6, 9, 12, 15, 18, 21, 24, 27 };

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
void fn_80200D58(CPS2ShadowManager* self) {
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
void fn_80201000(CPS2ShadowManager* self, const Matrix* world) {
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
        fn_80200D58(self);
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
void fn_802013F8(CPS2ShadowManager* self) {
    vector3 lightPosition, lightDirection;
    Matrix toView;
    toView.Identity();
    fn_801FF7B8(g_Materials, &toView, &toView);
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
extern "C" const float lbl_80288F50;
// 0x80201E54 (148 bytes)
int CPS2ShadowManager::WasVisible(void*, const ShadowActor* actor) {
    vector3 position = actor->position;
    float half = Bounds__6CActorCFv(actor)->height * lbl_80288F50;
    float y = position.y - *(float*)&unknown552[28];
    if (y - half < unknown1068 && y + half > unknown1072)
        return 1;
    return 0;
}
