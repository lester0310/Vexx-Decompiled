// Vexx (GJXP51): the GameCube side of materials, shadows, dynamic meshes, fog and movies
// Range: 0x801FEF00 - 0x80207978 (35448 bytes, 120 functions). An empty body is a stub: that function is not written yet.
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
            lights->count = fn_800E0CF4(scene, 2, center, positions, colors, unknown);
            for (int i = 0; i < lights->count; ++i)
                colors[i] *= lbl_8030AA38.lightScale2;
            break;
        }
        case 2: {
            lights->count = fn_800E0CF4(scene, 3, center, positions, colors, unknown);
            for (int i = 0; i < lights->count; ++i)
                colors[i] *= lbl_8030AA38.lightScale3;
            break;
        }
        case 4:
        case 0x100001: {
            if (g_Materials->Level()->player)
                g_Materials->Level()->player->GetPosition(center);
            lights->count = fn_800E0CF4(scene, 1, center, positions, colors, unknown);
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
void fn_801FF9EC(CPS2MaterialManager* self, int opaque, int transparent) {
    ++lbl_802A7E60;
    if (!self->opaqueMaterials && !self->transparentMaterials)
        return;
    CPS2ShadowManager* shadows = self->Shadows();
    if (shadows && lbl_8030A8BC.useShadows) {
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
        int draw = lbl_8030A8BC.drawTransparent ? (uint)x_GetTime() & 1 : 1;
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
    int lastForce = -1;
    int lastThrough = -1;
    float lastTime = -999.0f;
    const CAnimTimer* lastTimer = 0;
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
                lastTime = client->time;
                lastTimer = client->timer;
                previousShadowed = lastShadowed;
                lastShadowed = self->shadowed;
                ((CMaterialManager*)self)->ActivateMaterial(material, 0, lastTime, lastTimer);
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
CPS2Texture::~CPS2Texture() {}

// 0x80200400 (80 bytes)
CPS2RenderStage::~CPS2RenderStage() {}

// 0x80200450 (4 bytes)
void CPS2RenderStage::unused4() {}

// 0x80200454 (76 bytes)
CBaseRenderStage* CPS2Material::CreateRenderStage() { return new CPS2RenderStage; }

// 0x802004A0 (284 bytes)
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
extern "C" int fn_80200958(CPS2MaterialManager* self, x_bitmap* bitmap) {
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
extern "C" int fn_80200A34(CPS2MaterialManager* self, const Matrix* world, int type) {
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
void CPS2MaterialManager::SetupLights(const Matrix* world, int type) {
    LightSet lights;
    currentLights = 0;
    fn_801FEF00(this, &lights, world, type);
    fn_801FF44C(this, lights.count, &lights, 0, type);
    currentLights = 0;
}

// 0x80200B78 (252 bytes)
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
    fn_8000601C(left + 4, top + 4, right - 4, bottom - 4);
    const float depth = -0.9999995f;
    GXSetZMode(1, 7, 1);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 255);
    GXSetCullMode(0);
    Mtx34 identity;
    float ortho[4][4];
    float saved[4][4];
    fn_80006190(saved);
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
void fn_802011EC(CPS2ShadowManager* self) {
    fn_80006318(1, 1);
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
void CPS2ShadowManager::End() {
    if (disabled == 0) {
        int left, top, right, bottom;
        Finish();
        active = 0;
        GXPixModeSync();
        GXInvalidateTexAll();
        GXDrawDone();
        fn_80005FE8(&left, &top, &right, &bottom);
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
    fn_8000D15C(bitmap);
}

// 0x80201DDC (84 bytes)
void CPS2ShadowManager::DestroyBitmap() {
    if (bitmap) {
        fn_8000D198(bitmap);
        bitmap->KillBitmap();
        delete bitmap;
    }
}

// 0x80201E30 (4 bytes)
void CPS2ShadowManager::unused9() {}

// 0x80201E34 (32 bytes)
void CPS2ShadowManager::unused10() { fn_80006174(); }

// A string of the inline functions in a resource header; nothing here reads it.
extern "C" const char lbl_80288F28[] = "Blocking on an async load for CRC=%x.\n";

// 0x80201E54 (148 bytes)
int CPS2ShadowManager::WasVisible(void*, const ShadowActor* actor) {
    vector3 position = actor->position;
    float half = fn_800D680C(actor)->height * 0.5f;
    float y = position.y - *(float*)&unknown552[28];
    if (y - half < unknown1068 && y + half > unknown1072)
        return 1;
    return 0;
}

// ================================================================ CSystem
extern "C" {
extern CAlphaManager* lbl_8030A0B4;
extern CStreamingVideoManager* lbl_802A4B48;
CMaterialManager* fn_80201FD8();
CAlphaManager* fn_80202000();
CFogManager* fn_8020204C();
CStreamingVideoManager* fn_80202074();
void InstallSkinFifo(uint, uint);
void KillSkinFifo();

// 0x80201EE8 (88 bytes)
void sym_CSystem_Install() {
    CMaterialManager* materials = fn_80201FD8();
    _g_pMaterialManager = materials;
    CAlphaManager* faces = fn_80202000();
    lbl_8030A0B4 = faces;
    CFogManager* fog = fn_8020204C();
    _g_pFogManager = fog;
    CStreamingVideoManager* movies = fn_80202074();
    lbl_802A4B48 = movies;
    InstallSkinFifo(0, 0);
}

// 0x80201F40 (92 bytes)
void fn_80201F40() {
    delete _g_pFogManager;
    _g_pFogManager = 0;
    KillSkinFifo();
}

// 0x80201F9C (60 bytes)
void fn_80201F9C() {
    GC_DRAW_Clear(lbl_8030AA38.clearColor);
    ENG_SetGlobalAlpha(lbl_8030AA38.globalAlpha);
}

// 0x80201FD8 (40 bytes): CreateMaterialManager
CMaterialManager* fn_80201FD8() { return new CPS2MaterialManager; }

// 0x80202000 (76 bytes): CreateAlphaManager
CAlphaManager* fn_80202000() { return new CPS2AlphaManager; }

// 0x8020204C (40 bytes): CreateFogManager
CFogManager* fn_8020204C() { return new CPS2FogManager; }

// 0x80202074 (88 bytes): CreateStreamingVideoManager
CStreamingVideoManager* fn_80202074() {
    CStreamingVideoManager* manager = new CPS2StreamingVideoManager;
    if (manager)
        manager->SetPresentMode(0);
    return manager;
}
}

// ================================================================ CDynamicMeshResource

// A string of the inline functions in a resource header; nothing here reads it.
extern "C" const char lbl_80288FC4[] = "Blocking on an async load for CRC=%x.\n";

// 0x802020CC (380 bytes)
CDynamicMeshResource::~CDynamicMeshResource() {
    delete[] texturePoints;
    texturePoints = 0;
    delete[] skin1;
    skin1 = 0;
    delete[] skin2;
    skin2 = 0;
    delete[] skin3;
    skin3 = 0;
    delete[] vertices1;
    vertices1 = 0;
    delete[] vertices2;
    vertices2 = 0;
    delete[] vertices3;
    vertices3 = 0;
    delete[] lists;
    lists = 0;
    delete[] chunks;
    chunks = 0;
    ReleaseMaterials();
}

// 0x80202224 (1700 bytes)
void CDynamicMeshResource::Load(Iff& iff) {
    float version;
    int target;
    uint pointCount;
    uint listSize;
    u16 count;
    u16 i;
    iff.seekChunk("VERS", 0);
    iff.read(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(_g_Game,
                                        "CDynamicMeshResource::Load - unsupported version (supports %.1f, attempting %.1f)", 1.3f,
                                        version);
        return;
    }
    iff.seekChunk("DATE", 0);
    iff.exitChunk();
    iff.seekChunk("TGET", 0);
    iff.read(&target, 1);
    iff.exitChunk();
    skeleton.Load(iff);
    if (iff.seekForm("MTRL", 0)) {
        _g_pMaterialManager->Load(iff, &materials, 0, (CMeshResource*)this, (mesh_type)2, &timers);
        iff.exitForm();
    }
    iff.seekChunk("VRTS", 0);
    readU32(iff, &pointCount, 1);
    texturePoints = new TexturePoint[pointCount];
    readS32(iff, texturePoints, pointCount * sizeof(TexturePoint));
    iff.exitChunk();
    DCFlushRange(texturePoints, pointCount * sizeof(TexturePoint));
    iff.seekChunk("OPS", 0);
    readU16(iff, &vertexShift, 1);
    readU16(iff, &vertexCount, 1);
    readU16(iff, &count1, 1);
    if (count1) {
        skin1 = new SkinIndex[count1];
        readS32(iff, skin1, count1 * sizeof(SkinIndex));
        readU16(iff, &count, 1);
        vertices1 = new SkinVertex[count];
        readS32(iff, vertices1, count * sizeof(SkinVertex));
        for (i = 0; i < count1; ++i)
            skin1[i].vertices = (int)&vertices1[skin1[i].vertices];
    }
    readU16(iff, &count2, 1);
    if (count2) {
        skin2 = new SkinIndex2[count2];
        readS32(iff, skin2, count2 * sizeof(SkinIndex2));
        readU16(iff, &count, 1);
        vertices2 = new SkinVertex2[count];
        readS32(iff, vertices2, count * sizeof(SkinVertex2));
        for (i = 0; i < count2; ++i)
            skin2[i].vertices = (int)&vertices2[skin2[i].vertices];
    }
    readU16(iff, &count3, 1);
    if (count3) {
        skin3 = new SkinIndex3[count3];
        readS32(iff, skin3, count3 * sizeof(SkinIndex3));
        readU16(iff, &count, 1);
        vertices3 = new SkinVertex2[count];
        readS32(iff, vertices3, count * sizeof(SkinVertex2));
        for (i = 0; i < count3; ++i)
            skin3[i].vertices = (int)&vertices3[skin3[i].vertices];
    }
    iff.exitChunk();
    iff.seekChunk("DLST", 0);
    readU32(iff, &listSize, 1);
    lists = new char[listSize];
    readS32(iff, lists, listSize);
    DCFlushRange(lists, listSize);
    iff.exitChunk();
    iff.seekChunk("CNKS", 0);
    readU16(iff, &chunkCount, 1);
    chunks = new MeshChunk[chunkCount];
    readS32(iff, chunks, chunkCount * sizeof(MeshChunk));
    for (i = 0; i < chunkCount; ++i)
    {
        MeshChunk& chunk = chunks[i];
        chunk.list = (int)&lists[chunk.list];
    }
    iff.exitChunk();
    if (iff.seekForm("MORP", 0)) {
        morphTargets = new CMorphTargets;
        morphTargets->Load(iff);
        iff.exitForm();
    }
}

extern "C" {
// 0x802028C4 (532 bytes): CDynamicMesh::CDynamicMesh
CDynamicMesh* fn_802028C4(CDynamicMesh* self) {
    fn_80209018(self);
    self->methods = lbl_802D2178;
    fn_802094A4(self);
    int count = self->resource->skeleton.count;
    self->matrices = new Matrix[count];
    for (int i = 0; i < count; ++i)
        self->matrices[i].Identity();
    self->offset.Zero();
    CDynamicMeshResource* resource = self->resource;
    self->clients = (DynamicMeshClient*)new char[resource->chunkCount * sizeof(DynamicMeshClient)];
    if (self->resource->morphTargets) {
        self->morphWeights = new MorphWeightList(resource->count1 + resource->count2 + resource->count3);
        self->morphChannels = new MorphChannel[2];
    }
    lbl_802A7F94 = -1;
    lbl_802A7F98 = 0;
    return self;
}

// 0x80202AD8 (420 bytes): moves the bones. The offset keeps the vertices of a mesh that is far from its origin exact.
void fn_80202AD8(CDynamicMesh* self) {
    fn_80209F10(self);
    Matrix identity;
    identity.Identity();
    fn_8020B34C(self, self->matrices, &identity);
    self->flags &= ~4;
    vector3 position(self->matrices[0].m[3][0], self->matrices[0].m[3][1], self->matrices[0].m[3][2]);
    if (position.IsLonger(3.0f)) {
        self->offset = vector3(self->matrices[0].m[3][0], self->matrices[0].m[3][1], self->matrices[0].m[3][2]);
        vector3 move = -self->offset;
        Matrix* bone = self->matrices;
        int count = self->resource->skeleton.count;
        while (count--) {
            bone->Move(move);
            ++bone;
        }
        self->flags |= 4;
    }
}

// 0x80202C7C (1420 bytes): Render: hands each chunk to the sorted render pass
void fn_80202C7C(CDynamicMesh* self, const Matrix* world, float time) {
    if (!lbl_8030AA38.unknown24)
        return;
    CDynamicMeshResource* resource = self->resource;
    Matrix m = *world * self->matrices[0];
    if (self->flags & 4) {
        vector3 move = Rotate(*world, self->offset);
        m.Move(move);
    }
    if (!fn_8020B668(self, &m, 0))
        return;
    if (self->morphWeights)
        fn_8020BCF0(self, 0);
    int size = (resource->vertexCount * 12 + 62) & ~31;
    u8* vertices = (u8*)(((int)SMEM_StackAlloc(size) + 31) & ~31);
    if (!vertices)
        return;
    DCInvalidateRange(vertices, size);
    fn_80204090(self, vertices);
    int index = g_Materials->DeferredAllocMatrices(1);
    Matrix* toView = (Matrix*)&g_Materials->matrices[index];
    if (!(self->flags & 4)) {
        fn_801FF7B8(g_Materials, world, toView);
        fn_801FEF00(g_Materials, &self->lights, world, 2);
    } else {
        Matrix moved = *world;
        moved.Translate(self->offset);
        fn_801FF7B8(g_Materials, &moved, toView);
        fn_801FEF00(g_Materials, &self->lights, &moved, 2);
    }
    for (int i = 0; i < resource->chunkCount; ++i) {
        const MeshChunk& chunk = resource->chunks[i];
        int flags = 0;
        if ((g_Game->renderFlags & 0x50000) != 0x50000)
            flags = 4;
        int material = GetListedMaterial(resource->materials, chunk.material);
        const CAnimTimer* timer = self->timers.Get(chunk.material);
        self->clients[i].type = 2;
        self->clients[i].resource = resource;
        self->clients[i].vertices = vertices;
        if (self->unknown84 >= 0)
            fn_80073B48(g_Materials, &self->clients[i], self->unknown84);
        else
            fn_80073B48(g_Materials, &self->clients[i], material);
        g_Materials->SetClientLights(0, &self->lights, 0, 0);
        g_Materials->client->unknown28 = time;
        g_Materials->client->unknown32 = (int)timer;
        g_Materials->client->flags = flags;
        g_Materials->client->unknown8 = i;
        g_Materials->client->unknown12 = 1;
        g_Materials->client->unknown16 = 0;
        g_Materials->client->alpha = g_Game->alpha;
        g_Materials->client->unknown72 = index;
        g_Materials->client->unknown74 = 1;
        fn_80073C78(g_Materials);
    }
}

// A graphics quantization register: the number formats of the paired-single loads and stores
struct QuantFormat {
    uint unused0 : 2;
    uint loadScale : 6;
    uint unused8 : 5;
    uint loadType : 3;
    uint unused16 : 2;
    uint storeScale : 6;
    uint unused24 : 5;
    uint storeType : 3;
};

// 0x80203208 (60 bytes): sets the number formats of the skinned vertices. Loads are plain floats, stores are s16 (type 7) with
// `vertexShift` bits of fraction for positions (GQR6) and 14 for normals (GQR7).
// ASM EXCEPTION (docs/asm-exceptions.md): writes of special registers (918 = GQR6, 919 = GQR7) have no C++ form
void fn_80203208(CDynamicMesh* self) {
    uint shift = self->resource->vertexShift;
    QuantFormat position;
    position.loadType = 0;
    position.loadScale = 0;
    position.storeType = 7;
    position.storeScale = shift;
    asm volatile("mtspr 918,%0" : : "r"(position));
    QuantFormat normal;
    normal.loadType = 0;
    normal.loadScale = 0;
    normal.storeType = 7;
    normal.storeScale = 14;
    asm volatile("mtspr 919,%0" : : "r"(normal));
}

// The skinning of the next three functions. Each group of vertices has its own bones. If the group has morph targets, a changed copy of its
// vertices is made in the work memory first. Then the vertices are transformed and written to `out`, the redirected write-gather pipe.
// `bc 17,0` is `bdnz` with the prediction bit that retail has.
// The asm blocks do not tell the compiler that they change memory. Retail shows this: it loads `morphs->sets` once, before the inner loop.

// Copies the morph targets of one group of vertices and their weights. Returns how many there are.
static inline int GetMorphTargets(const MorphWeights& morph, int* target, float* weight) {
    for (int i = 0; i < morph.count; ++i) {
        target[i] = morph.target[i];
        weight[i] = morph.weight[i];
    }
    return morph.count;
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal is copied.
static inline void StartMorph1(const MorphPoints* target, float weight, const SkinIndex* from, SkinIndex* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,4(%1)\n"
        "lwz 17,4(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_lu 26,24(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_stu 26,24(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph1(const MorphPoints* target, float weight, SkinIndex* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,4(%1)\n"
        "addi 17,17,-16\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,16(17),0,0\n"
        "lfs 28,24(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,16(17),0,0\n"
        "stfsu 28,24(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x80203244 (660 bytes): skins the vertices that have one bone
void fn_80203244(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    SkinIndex* skin = resource->skin1;
    SkinIndex* work = (SkinIndex*)lbl_802A7F90;
    work->vertices = (int)(work + 1);
    SkinIndex* to = work;
    for (int i = 0; i < resource->count1; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bone = skin->bone;
            work->count = skin->count;
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph1(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
                AddMorph1(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each vertex, with m = matrices[bone] (`bone` is an offset in bytes):
        //     write m.rotation * normal as s16 with GQR7, then m * position as s16 with GQR6. All writes go to the same address.
        // Steps:
        //   - f0-f7: the bone matrix, one row of three floats in two registers
        //   - f24-f26: position x y, position z and normal x, normal y z
        //   - f30, f31: the rotated normal
        //   - f30, f31: the rotated and moved position
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 17,2(%0)\n"
            "lwz 20,4(%0)\n"
            "add 14,14,%1\n"
            "mtctr 17\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 30,0,24,6\n"
            "ps_madds0 31,1,24,7\n"
            "ps_madds1 30,2,24,30\n"
            "ps_madds1 31,3,24,31\n"
            "ps_madds0 30,4,25,30\n"
            "ps_madds0 31,5,25,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b"
            :
            : "b"(source), "b"(self->matrices), "b"(out)
            : "r14", "r17", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr24", "fr25", "fr26", "fr30", "fr31", "ctr", "cr0");
    }
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal and the bone weights are copied.
static inline void StartMorph2(const MorphPoints* target, float weight, const SkinIndex2* from, SkinIndex2* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,8(%1)\n"
        "lwz 17,8(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_l 26,24(16),0,0\n"
        "psq_lu 27,32(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_st 26,24(17),0,0\n"
        "psq_stu 27,32(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph2(const MorphPoints* target, float weight, SkinIndex2* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,8(%1)\n"
        "addi 17,17,-24\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,24(17),0,0\n"
        "lfs 28,32(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,24(17),0,0\n"
        "stfsu 28,32(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x802034D8 (1004 bytes): skins the vertices that have two bones
void fn_802034D8(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    int first = resource->count1;
    SkinIndex2* skin = resource->skin2;
    SkinIndex2* work = (SkinIndex2*)lbl_802A7F90;
    work->vertices = (int)(work + 1);
    SkinIndex2* to = work;
    for (int i = 0; i < resource->count2; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[first + i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex2* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bones[0] = skin->bones[0];
            work->bones[1] = skin->bones[1];
            work->count[0] = skin->count[0];
            work->count[1] = skin->count[1];
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph2(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
                AddMorph2(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. The first count[0] vertices take the normal from bone 0, the other
        // count[1] from bone 1. For each vertex, with m0, m1 = the matrices of the bones (offsets in bytes):
        //     write m.rotation * normal as s16 with GQR7, then (m0 * position) * weight0 + (m1 * position) * weight1 as s16 with GQR6.
        // Steps:
        //   - f0-f7: matrix of bone 0; f8-f15: matrix of bone 1
        //   - the vertices whose normal follows bone 0
        //   - f30, f31: the rotated normal
        //   - f28, f29: the position with bone 0, then with bone 1; f30, f31: the weighted sum
        //   - the vertices whose normal follows bone 1
        //   - f30, f31: the rotated normal
        //   - the position as above
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 15,2(%0)\n"
            "lhz 17,4(%0)\n"
            "lhz 18,6(%0)\n"
            "lwz 20,8(%0)\n"
            "add 14,14,%1\n"
            "add 15,15,%1\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "psq_l 8,0(15),0,0\n"
            "psq_l 9,8(15),1,0\n"
            "psq_l 10,16(15),0,0\n"
            "psq_l 11,24(15),1,0\n"
            "psq_l 12,32(15),0,0\n"
            "psq_l 13,40(15),1,0\n"
            "psq_l 14,48(15),0,0\n"
            "psq_l 15,56(15),1,0\n"
            "cmpwi 17,0\n"
            "beq 2f\n"
            "mtctr 17\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b\n"
            "2: cmpwi 18,0\n"
            "beq 4f\n"
            "mtctr 18\n"
            "3: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,8,25\n"
            "ps_muls1 31,9,25\n"
            "ps_madds0 30,10,26,30\n"
            "ps_madds0 31,11,26,31\n"
            "ps_madds1 30,12,26,30\n"
            "ps_madds1 31,13,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,3b\n"
            "4:"
            :
            : "b"(source), "b"(self->matrices), "b"(out)
            : "r14", "r15", "r17", "r18", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19", "fr20", "fr21", "fr22", "fr23", "fr24", "fr25", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
    }
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position = from.position + target.offset * weight; the normal and the bone weights are copied.
static inline void StartMorph3(const MorphPoints* target, float weight, const SkinIndex3* from, SkinIndex3* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 16,8(%1)\n"
        "lwz 17,8(%2)\n"
        "addi 16,16,-8\n"
        "addi 17,17,-8\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,8(16),0,0\n"
        "lfs 28,16(16)\n"
        "lfs 29,20(16)\n"
        "psq_l 26,24(16),0,0\n"
        "psq_lu 27,32(16),0,0\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%3,24\n"
        "fmadds 28,31,%3,28\n"
        "psq_st 24,8(17),0,0\n"
        "stfs 28,16(17)\n"
        "stfs 29,20(17)\n"
        "psq_st 26,24(17),0,0\n"
        "psq_stu 27,32(17),0,0\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(from), "b"(to), "f"(weight)
        : "r14", "r15", "r16", "r17", "fr24", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
}

// ASM EXCEPTION (docs/asm-exceptions.md): paired singles. For each point of the target:
//     to.position += target.offset * weight
static inline void AddMorph3(const MorphPoints* target, float weight, SkinIndex3* to) {
    asm volatile(
        "lhz 14,0(%0)\n"
        "lwz 15,4(%0)\n"
        "lwz 17,8(%1)\n"
        "addi 17,17,-24\n"
        "addi 15,15,-8\n"
        "mtctr 14\n"
        "1: psq_l 24,24(17),0,0\n"
        "lfs 28,32(17)\n"
        "psq_l 30,8(15),0,0\n"
        "lfsu 31,16(15)\n"
        "ps_madds0 24,30,%2,24\n"
        "fmadds 28,31,%2,28\n"
        "psq_st 24,24(17),0,0\n"
        "stfsu 28,32(17)\n"
        "bc 17,0,1b"
        :
        : "b"(target), "b"(to), "f"(weight)
        : "r14", "r15", "r17", "fr24", "fr28", "fr30", "fr31", "ctr", "cr0");
}

// 0x802038C4 (1324 bytes): skins the vertices that have three bones
void fn_802038C4(CDynamicMesh* self, int out) {
    CDynamicMeshResource* resource = self->resource;
    CMorphTargets* morphs = (CMorphTargets*)resource->morphTargets;
    int first = resource->count1 + resource->count2;
    SkinIndex3* skin = resource->skin3;
    SkinIndex3* work = (SkinIndex3*)lbl_802A7F90;
    work->vertices = (int)(work + 1);
    SkinIndex3* to = work;
    for (int i = 0; i < resource->count3; ++skin, ++i) {
        int target[4];
        float weight[4];
        int count = 0;
        if (self->morphWeights) {
            const MorphWeights& morph = self->morphWeights->weights[first + i];
            count = GetMorphTargets(morph, target, weight);
        }
        const SkinIndex3* source;
        if (count == 0) {
            source = skin;
        } else {
            work->bones[0] = skin->bones[0];
            work->bones[1] = skin->bones[1];
            work->bones[2] = skin->bones[2];
            work->count[0] = skin->count[0];
            work->count[1] = skin->count[1];
            work->count[2] = skin->count[2];
            const MorphPoints* points = &morphs->sets[target[0]];
            StartMorph3(points, weight[0], skin, to);
            for (int j = 1; j < count; ++j) {
                points = &morphs->sets[target[j]];
                AddMorph3(points, weight[j], to);
            }
            source = work;
        }
        // ASM EXCEPTION (docs/asm-exceptions.md): paired singles. Three groups of vertices take the normal from bone 0, 1 and 2.
        // For each vertex, with m0, m1, m2 = the matrices of the bones (offsets in bytes):
        //     write m.rotation * normal as s16 with GQR7, then the weighted sum of m0, m1 and m2 * position as s16 with GQR6.
        //     The third weight is 1 - weight0 - weight1.
        // The block uses r19 without naming it as changed. Retail shows this: the compiler took r18, not r19, for `count`. It is harmless,
        // because the function saves r14-r31.
        // Steps:
        //   - f0-f7: matrix of bone 0; f8-f15: matrix of bone 1; f16-f23: matrix of bone 2
        //   - the vertices whose normal follows bone 0
        //   - f30, f31: the rotated normal
        //   - f28, f29: the position with one bone; f30, f31: the weighted sum of bones 0 and 1
        //   - f27: the weight of bone 2 = 1 - the sum of the two weights (f23 is 1 in its second half)
        //   - the vertices whose normal follows bone 1
        //   - f30, f31: the rotated normal
        //   - the position as above
        //   - the vertices whose normal follows bone 2
        //   - f30, f31: the rotated normal
        //   - the position as above
        asm volatile(
            "lhz 14,0(%0)\n"
            "lhz 15,2(%0)\n"
            "lhz 16,4(%0)\n"
            "lhz 17,6(%0)\n"
            "lhz 18,8(%0)\n"
            "lhz 19,10(%0)\n"
            "lwz 20,12(%0)\n"
            "add 14,14,%1\n"
            "add 15,15,%1\n"
            "add 16,16,%1\n"
            "addi 20,20,-8\n"
            "psq_l 0,0(14),0,0\n"
            "psq_l 1,8(14),1,0\n"
            "psq_l 2,16(14),0,0\n"
            "psq_l 3,24(14),1,0\n"
            "psq_l 4,32(14),0,0\n"
            "psq_l 5,40(14),1,0\n"
            "psq_l 6,48(14),0,0\n"
            "psq_l 7,56(14),1,0\n"
            "psq_l 8,0(15),0,0\n"
            "psq_l 9,8(15),1,0\n"
            "psq_l 10,16(15),0,0\n"
            "psq_l 11,24(15),1,0\n"
            "psq_l 12,32(15),0,0\n"
            "psq_l 13,40(15),1,0\n"
            "psq_l 14,48(15),0,0\n"
            "psq_l 15,56(15),1,0\n"
            "psq_l 16,0(16),0,0\n"
            "psq_l 17,8(16),1,0\n"
            "psq_l 18,16(16),0,0\n"
            "psq_l 19,24(16),1,0\n"
            "psq_l 20,32(16),0,0\n"
            "psq_l 21,40(16),1,0\n"
            "psq_l 22,48(16),0,0\n"
            "psq_l 23,56(16),1,0\n"
            "cmpwi 17,0\n"
            "beq 2f\n"
            "mtctr 17\n"
            "1: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,0,25\n"
            "ps_muls1 31,1,25\n"
            "ps_madds0 30,2,26,30\n"
            "ps_madds0 31,3,26,31\n"
            "ps_madds1 30,4,26,30\n"
            "ps_madds1 31,5,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,1b\n"
            "2: cmpwi 18,0\n"
            "beq 4f\n"
            "mtctr 18\n"
            "3: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,8,25\n"
            "ps_muls1 31,9,25\n"
            "ps_madds0 30,10,26,30\n"
            "ps_madds0 31,11,26,31\n"
            "ps_madds1 30,12,26,30\n"
            "ps_madds1 31,13,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,3b\n"
            "4: cmpwi 19,0\n"
            "beq 6f\n"
            "mtctr 19\n"
            "5: psq_lu 24,8(20),0,6\n"
            "psq_lu 25,8(20),0,6\n"
            "psq_lu 26,8(20),0,6\n"
            "psq_lu 27,8(20),0,7\n"
            "ps_muls1 30,16,25\n"
            "ps_muls1 31,17,25\n"
            "ps_madds0 30,18,26,30\n"
            "ps_madds0 31,19,26,31\n"
            "ps_madds1 30,20,26,30\n"
            "ps_madds1 31,21,26,31\n"
            "psq_st 30,0(%2),0,7\n"
            "psq_st 31,0(%2),1,7\n"
            "ps_madds0 28,0,24,6\n"
            "ps_madds0 29,1,24,7\n"
            "ps_madds1 28,2,24,28\n"
            "ps_madds1 29,3,24,29\n"
            "ps_madds0 28,4,25,28\n"
            "ps_madds0 29,5,25,29\n"
            "ps_muls0 30,28,27\n"
            "ps_muls0 31,29,27\n"
            "ps_madds0 28,8,24,14\n"
            "ps_madds0 29,9,24,15\n"
            "ps_madds1 28,10,24,28\n"
            "ps_madds1 29,11,24,29\n"
            "ps_madds0 28,12,25,28\n"
            "ps_madds0 29,13,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "ps_sum1 27,27,27,27\n"
            "ps_sub 27,23,27\n"
            "ps_madds0 28,16,24,22\n"
            "ps_madds0 29,17,24,23\n"
            "ps_madds1 28,18,24,28\n"
            "ps_madds1 29,19,24,29\n"
            "ps_madds0 28,20,25,28\n"
            "ps_madds0 29,21,25,29\n"
            "ps_madds1 30,28,27,30\n"
            "ps_madds1 31,29,27,31\n"
            "psq_st 30,0(%2),0,6\n"
            "psq_st 31,0(%2),1,6\n"
            "bc 17,0,5b\n"
            "6:"
            :
            : "b"(source), "b"(self->matrices), "b"(out)
            : "r14", "r15", "r16", "r17", "r18", "r20", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19", "fr20", "fr21", "fr22", "fr23", "fr24", "fr25", "fr26", "fr27", "fr28", "fr29", "fr30", "fr31", "ctr", "cr0");
    }
}
}

// 0x80203DF0 (176 bytes)
CDynamicMeshResource::CDynamicMeshResource()
    : vertexShift(1), vertexCount(0), count1(0), count2(0), count3(0), chunkCount(0), texturePoints(0), skin1(0), skin2(0),
      skin3(0), vertices1(0), vertices2(0), vertices3(0), lists(0), chunks(0) {}

extern "C" {
// 0x80203EA0 (92 bytes): CDynamicMesh::~CDynamicMesh
void fn_80203EA0(CDynamicMesh* self, int flags) {
    self->methods = lbl_802D2178;
    delete[] (char*)self->clients;
    self->clients = 0;
    fn_802091D4(self, flags);
}

// 0x80203EFC (76 bytes)
void InstallSkinFifo(uint a, uint b) {
    ignore_arena_count__FRCUi(a);
    ignore_arena_count__FRCUi(b);
    lbl_802A7F90 = new char[8192];
}

// 0x80203F48 (64 bytes)
void KillSkinFifo() {
    delete[] lbl_802A7F90;
    lbl_802A7F90 = 0;
}
}

// 0x80203F88 (264 bytes)
void DynamicMeshClient::Render(int chunk) const {
    CDynamicMeshResource* mesh = resource;
    if (g_Materials->vertexFormat != 2) {
        g_Materials->vertexFormat = 2;
        GXClearVtxDesc();
        GXSetVtxDesc(9, 3);
        GXSetVtxDesc(10, 3);
        GXSetVtxDesc(13, 3);
        GXSetVtxAttrFmt(0, 10, 0, 3, 14);
        GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    }
    GXSetVtxAttrFmt(0, 9, 1, 3, mesh->vertexShift);
    MeshChunk* c = &mesh->chunks[chunk];
    const u8* v = vertices;
    GXSetArray(10, v, 12);
    GXSetArray(9, v + 6, 12);
    GXSetArray(13, mesh->texturePoints, 8);
    GXCallDisplayList((void*)c->list, c->size);
}

extern "C" {
// 0x80204090 (140 bytes)
void fn_80204090(CDynamicMesh* self, void* vertices) {
    int fifo = fn_800289D8(vertices);
    CDynamicMeshResource* resource = self->resource;
    fn_80203208(self);
    if (resource->count1)
        fn_80203244(self, fifo);
    if (resource->count2)
        fn_802034D8(self, fifo);
    if (resource->count3)
        fn_802038C4(self, fifo);
    fn_80028ADC();
}

// 0x8020411C (12 bytes)
int fn_8020411C(CDynamicMesh* self) { return self->resource->chunkCount; }

// 0x80204128 (20 bytes)
int fn_80204128(CDynamicMesh* self, int chunk) { return self->resource->chunks[chunk].material; }

// 0x8020413C (52 bytes)
int fn_8020413C(CDynamicMesh* self, int chunk) {
    CDynamicMeshResource* resource = self->resource;
    return resource->materials.GetMaterial(resource->chunks[chunk].material);
}
}

// ================================================================ CPS2FogManager

// Strings and constants of debug functions that the original linker removed (they print the matrices of the skinned meshes); nothing reads them.
extern "C" {
extern const float lbl_8028911C[2] = { 0.0f, 1.0f };
extern const char lbl_80289124[] = "\n\n\n----------\n";
extern const char lbl_80289134[] = "mC\n";
extern const char lbl_80289138[] = "%.3f %.3f %.3f %.3f\n";
extern const char lbl_80289150[] = "mD\n";
extern const char lbl_80289154[] = "\n----------\n\n";
extern const char lbl_80289164[] = "%f\n";
extern const char lbl_80289168[] = "\n\nA :%f\nB :%f\n";
extern const float lbl_80289178[15] = { 0.0f, 1.0f, -3.14159265f, 3.14159265f, -100.0f, 100.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f };
extern const char lbl_802891B4[] = "Blocking on an async load for CRC=%x.\n";
}

struct packed_color {
    u8 r, g, b, a;
    packed_color(u8 red, u8 green, u8 blue, u8 alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};
static inline packed_color Pack(const vector3& v) {
    return packed_color((u8)(int)(v.x * 255.99f), (u8)(int)(v.y * 255.99f), (u8)(int)(v.z * 255.99f), 255);
}

// 0x80204170 (392 bytes)
CPS2FogManager::CPS2FogManager() {
    unknown16 = 1;
    unknown20 = 0;
    unknown24 = 0;
    if (lbl_8030AA38.useFog) {
        start = lbl_8030AA38.fogStart;
        end = lbl_8030AA38.fogEnd;
        density = lbl_8030AA38.fogDensity;
        *(packed_color*)&fogColor = Pack(lbl_8030AA38.fogColor);
    }
    vectors[0].Zero();
    vectors[1].Zero();
    vectors[2].Zero();
    vectors[3].Zero();
    fn_80014604(0);
    fn_80014668(2);
    fn_800146B8(fogColor);
    fn_80014744(start);
    fn_80014794(end);
}

// 0x802042F8 (368 bytes)
void CPS2FogManager::SetColor(color c) {
    if (IsEnabled() && lbl_8030AA38.copyFog) {
        lbl_8030AA38.fogColor.Set((c.value >> 24) / 255.0f, ((c.value >> 16) & 255) / 255.0f, ((c.value >> 8) & 255) / 255.0f);
    }
    if (lbl_8030AA38.useFog)
        *(packed_color*)&fogColor = Pack(lbl_8030AA38.fogColor);
    else
        fogColor = c;
    fn_800146B8(fogColor);
}

// 0x80204468 (48 bytes)
CPS2FogManager::~CPS2FogManager() {}

// 0x80204498 (112 bytes)
void CPS2FogManager::Enable() {
    if (IsActive()) {
        fn_80014604(1);
        enabled = 1;
    } else {
        Disable();
    }
}

// 0x80204508 (56 bytes)
void CPS2FogManager::Disable() {
    fn_80014604(0);
    enabled = 0;
}

static inline float AdjustedEnd(float start, float end, float density) {
    if (density <= 0.01f)
        return 100000.0f;
    return start + ((end - start) / density - start);
}

// 0x80204540 (280 bytes)
void CPS2FogManager::SetRange(float start_, float end_, float density_) {
    if (IsEnabled() && lbl_8030AA38.copyFog) {
        lbl_8030AA38.fogStart = start_;
        lbl_8030AA38.fogEnd = end_;
        lbl_8030AA38.fogDensity = density_;
    }
    if (lbl_8030AA38.useFog) {
        start = lbl_8030AA38.fogStart;
        end = lbl_8030AA38.fogEnd;
        density = lbl_8030AA38.fogDensity;
    } else {
        start = start_;
        end = end_;
        density = density_;
    }
    scale = start != end ? 1.0f / (end - start) : 0.0f;
    fn_80014744(start);
    fn_80014794(AdjustedEnd(start, end, density));
}

// 0x80204658 (4 bytes)
void CPS2FogManager::unused4() {}

// 0x8020465C (28 bytes)
void CPS2FogManager::SetVector(int i, float x, float y, float z, float w) { vectors[i].Set(x, y, z, w); }

// 0x80204678 (4 bytes)
void CPS2FogManager::unused6() {}

// 0x8020467C (48 bytes)
void CPS2FogManager::SetVector(int i, const vector4& value) { vectors[i] = value; }

// ================================================================ CMorphTargets

template <class T> inline T* ReadArray(Iff& iff, int count) {
    T* list = new T[count];
    iff.read((int*)list, count * sizeof(T));
    return list;
}

// 0x802046AC (508 bytes)
int CMorphTargets::LoadTargetData(Iff& iff) {
    float version;
    u16 count;
    iff.read(&version, 1);
    if (version != 1.3f) {
        ReportSeriousError__5CGameFPCce(
            _g_Game, "CMorphTargets::LoadTargetData - unsupported version (supports %.1f, attempting %.1f)", 1.3f, version);
        return 0;
    }
    readU16(iff, &count, 1);
    points = (MorphPoint*)new char[count * sizeof(MorphPoint)];
    readS32(iff, points, count * sizeof(MorphPoint));
    readU16(iff, &setCount, 1);
    sets = new MorphPoints[setCount];
    readS32(iff, sets, setCount * sizeof(MorphPoints));
    for (u16 i = 0; i < setCount; ++i)
        sets[i].points = (int)&points[sets[i].points];
    targets = new MorphPoints[targetCount];
    readS32(iff, targets, targetCount * sizeof(MorphPoints));
    for (int j = 0; j < targetCount; ++j)
        targets[j].points = (int)&sets[targets[j].points];
    return 1;
}

// 0x802048A8 (132 bytes)
CMorphTargets::~CMorphTargets() {
    delete[] points;
    points = 0;
    delete[] sets;
    sets = 0;
    delete[] targets;
    targets = 0;
}

extern "C" // 0x8020492C (1228 bytes): draws the sorted triangles. Those with the same matrix and material go into one batch.
void fn_8020492C(CPS2AlphaManager* self, const Matrix* world) {
    if (!self->count)
        return;
    GXSetZMode(1, 3, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(10, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxDesc(14, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 10, 0, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXSetVtxAttrFmt(7, 13, 1, 4, 0);
    GXSetVtxAttrFmt(7, 14, 1, 4, 0);
    g_Materials->SetupLights(world, 4);
    GXSetBlendMode(1, 4, 5, 0);
    int lastMaterial = -2;
    int first = 0;
    int drawn = 0;
    while (drawn < self->count - self->savedCount[self->level]) {
        int i;
        for (i = first; i < self->count - self->savedCount[self->level]; ++i) {
            if (self->entries[self->sorted[i]->entry].matrix != -1) {
                fn_80011B20(&self->matrices[self->entries[self->sorted[i]->entry].matrix], 0);
                first = i;
                i = self->count - self->savedCount[self->level];
            }
        }
        if (lastMaterial != self->entries[self->sorted[first]->entry].material) {
            lastMaterial = self->entries[self->sorted[first]->entry].material;
            _g_pMaterialManager->ActivateMaterial(lastMaterial, 0, g_Game->time, 0);
            GXSetCullMode(0);
        }
        int batch[1024];
        batch[0] = first;
        int batchSize = 1;
        int depth = self->sorted[first]->depth;
        int material = self->entries[self->sorted[first]->entry].material;
        int matrix = self->entries[self->sorted[first]->entry].matrix;
        for (i = first + 1; i < self->count - self->savedCount[self->level]; ++i) {
            if (depth - 50000 > self->sorted[i]->depth)
                i = self->count - self->savedCount[self->level];
            else if (self->entries[self->sorted[i]->entry].matrix == matrix &&
                     self->entries[self->sorted[i]->entry].material == material)
                batch[batchSize++] = i;
        }
        GXBegin(144, 7, batchSize * 3);
        for (int i = 0; i < batchSize; ++i) {
            ++drawn;
            float alpha = self->entries[self->sorted[batch[i]]->entry].alpha;
            const AlphaTriangle* triangle = self->entries[self->sorted[batch[i]]->entry].triangle;
            self->entries[self->sorted[batch[i]]->entry].matrix = -1;
            for (int j = 0; j < 3; ++j) {
                GXPosition3f32(triangle->positions[j].x, triangle->positions[j].y, triangle->positions[j].z);
                GXPosition3f32(triangle->normals[j].x, triangle->normals[j].y, triangle->normals[j].z);
                GXColor4u8(triangle->colors[j].r, triangle->colors[j].g, triangle->colors[j].b,
                           (u8)(int)((uint)triangle->colors[j].a * alpha));
                GXTexCoord2f32(triangle->textures[j][0], triangle->textures[j][1]);
                GXTexCoord2f32(triangle->textures2[j][0], triangle->textures2[j][1]);
            }
        }
    }
    // The retail code has this loop without a body.
    for (int i = 0; i < self->count - self->savedCount[self->level]; ++i) {
    }
}

// ================================================================ CPS2StreamingVideoManager

// 0x80204DF8 (508 bytes)
void CPS2StreamingVideoManager::SetPresentMode(int mode) {
    CStreamingVideoManager::SetPresentMode(mode);
    if (loaded) {
        int width, height, movieWidth, movieHeight;
        ENG_GetResolution(width, height);
        MPEG_GetSize(&movieWidth, &movieHeight);
        switch (mode) {
        case 0:
        default:
            MPEG_SetPosition(0, 0);
            MPEG_SetOrigin(width, height);
            break;
        case 1:
            MPEG_SetPosition((width - movieWidth) / 2, (height - movieHeight) / 2);
            MPEG_SetOrigin(0, 0);
            break;
        case 2:
            MPEG_SetPosition(0, 0);
            MPEG_SetOrigin(0, 0);
            break;
        case 3:
            MPEG_SetPosition(0, height - movieHeight);
            MPEG_SetOrigin(0, 0);
            break;
        case 4:
            MPEG_SetPosition(width - movieWidth, 0);
            MPEG_SetOrigin(0, 0);
            break;
        case 5:
            MPEG_SetPosition(width - movieWidth, height - movieHeight);
            MPEG_SetOrigin(0, 0);
            break;
        case 6:
            MPEG_SetPosition(0, (height - movieHeight) / 2);
            MPEG_SetOrigin(0, 0);
            break;
        case 7:
            MPEG_SetPosition(width - movieWidth, (height - movieHeight) / 2);
            MPEG_SetOrigin(0, 0);
            break;
        case 8:
            MPEG_SetPosition((width - movieWidth) / 2, 0);
            MPEG_SetOrigin(0, 0);
            break;
        case 9:
            MPEG_SetPosition((width - movieWidth) / 2, height - movieHeight);
            MPEG_SetOrigin(0, 0);
            break;
        }
    }
}

static inline void FixExtension(char* name) {
        char* extension = x_strrchr(name, '.');
        if (!extension)
            x_strcat(name, ".thp");
        if (x_strcmp(extension, ".thp") != 0) {
            if (x_strcmp(extension, ".wmv") == 0) {
                extension[1] = 't';
                extension[2] = 'h';
                extension[3] = 'p';
            } else {
                x_strcpy(extension + 1, "thp");
            }
        }
}
// 0x80204FF4 (420 bytes)
int CPS2StreamingVideoManager::PlatformPlay() {
    if (!loaded) {
        char temporary[256];
        x_strcpy(temporary, filename);
        filename[0] = '/';
        x_strcpy(&filename[1], temporary);
        FixExtension(filename);
        char* name = filename;
        int i = x_strlen(filename);
        while (i--) {
            if (filename[i] == '\\')
                filename[i] = '/';
        }
        x_printf("CGCStreamingVideoManager::Platform() %s\n", name);
        MPEG_Init();
        fn_80205900(track);
        if (!MPEG_Load(name)) {
            MPEG_Unload();
            MPEG_Remove();
            return 0;
        }
        MPEG_SetVolume((int)(volume * 127.0f));
        loaded = 1;
        paused = 0;
        SetPresentMode(0);
    }
    return 1;
}

// 0x80205198 (80 bytes)
CPS2StreamingVideoManager::CPS2StreamingVideoManager() {
    loaded = 0;
    paused = 0;
    ended = 0;
    unknown296 = 0;
}

// 0x802051E8 (48 bytes)
CPS2StreamingVideoManager::~CPS2StreamingVideoManager() {}

// 0x80205218 (44 bytes)
void CPS2StreamingVideoManager::PreRender() {
    if (unknown0 != 1)
        CStreamingVideoManager::PreRender();
}

// 0x80205244 (44 bytes)
void CPS2StreamingVideoManager::PostRender() {
    if (unknown0 != 1)
        CStreamingVideoManager::PostRender();
}

// 0x80205270 (84 bytes)
int CPS2StreamingVideoManager::PlatformStop() {
    if (loaded) {
        MPEG_Unload();
        MPEG_SetVolume(127);
        MPEG_Remove();
        loaded = 0;
        paused = 0;
    }
    return 1;
}

// 0x802052C4 (184 bytes)
int CPS2StreamingVideoManager::PlatformUpdate() {
    if (loaded && !paused && unknown0 != 1) {
        if (!MPEG_Frame()) {
            x_printf("GCStreamingVideoManager::PlatformUpdate(): GC_MPEG::Frame() returned FALSE\n");
            MPEG_Unload();
            MPEG_SetVolume(127);
            MPEG_Remove();
            x_printf("GCStreamingVideoManager::PlatformUpdate(): Unloaded\n");
            loaded = 0;
            ended = 1;
            paused = 0;
        }
    }
    if (ended) {
        ended = 0;
        return 0;
    }
    return 1;
}

// 0x8020537C (16 bytes)
int CPS2StreamingVideoManager::PlatformPause() {
    paused = 1;
    return loaded;
}

// 0x8020538C (16 bytes)
int CPS2StreamingVideoManager::PlatformResume() {
    paused = 0;
    return loaded;
}

// 0x8020539C (144 bytes)
void CPS2StreamingVideoManager::PreGameRender() {
    if (loaded && !paused && unknown0 == 1) {
        if (!MPEG_Frame()) {
            x_printf("GCStreamingVideoManager::PreGameRender(): GC_MPEG::Frame() returned FALSE\n");
            MPEG_Unload();
            MPEG_SetVolume(127);
            MPEG_Remove();
            x_printf("GCStreamingVideoManager::PreGameRender(): Unloaded\n");
            loaded = 0;
            ended = 1;
        }
    }
}

// ================================================================ GC_MPEG

// 0x8020542C (192 bytes)
void MPEG_Init() {
    if (lbl_802A7FA0 == 0) {
        AIInit(0);
        THPPlayerInit(1);
        lbl_802A7FA0 = 1;
        lbl_802A7FA4 = 0;
        lbl_802A7FA8 = 0;
        lbl_802A7FAC = 0;
        lbl_802A7FB0 = 0;
        lbl_802A7FB4 = 0;
        lbl_802A7FB8 = 0;
        lbl_802A7FBC = 0;
        lbl_802A7FC0 = 0;
        lbl_802A7FC4 = 0;
        lbl_802A7FC8 = 127;
        lbl_802A7FCC = 0;
        lbl_802A7FD0 = 0;
        lbl_802A7FD4 = 0;
        VIDEO_GC_EnableTextureCopyFiltering(0);
    }
}

extern "C" {
extern const char lbl_80289508[] = "GC_MPEG::Remove()...";
extern const char lbl_80289520[] = "done\n";
}

// 0x802054EC (460 bytes)
int MPEG_Load(const char* name) {
    if (lbl_802A7FA0 == 1) {
        if (lbl_802A7FA4 == 1)
            MPEG_Unload();
        if (lbl_802A7FA4 == 0) {
            x_printf("GC_MPEG::Load('%s')\n", name);
            if (!THPPlayerOpen(name)) {
                x_printf("GC_MPEG::Load('%s'): File not found\n", name);
                return 0;
            }
            THPPlayerGetVideoInfo(&lbl_8031FE0C);
            THPPlayerGetAudioInfo(&lbl_8031FE18);
            lbl_802A7FB0 = THPPlayerMemorySize();
            lbl_802A7FB4 = new char[lbl_802A7FB0];
            if (!lbl_802A7FB4) {
                x_printf("GC_MPEG::Load('%s'): Workspace allocation of (%ik) failed\n", name, lbl_802A7FB0 >> 10);
                THPPlayerStop();
                THPPlayerClose();
                return 0;
            }
            THPPlayerSetBuffer((u8*)lbl_802A7FB4);
            if (!THPPlayerPreload(0)) {
                x_printf("GC_MPEG::Load('%s'): Preload failed\n", name);
                THPPlayerStop();
                THPPlayerClose();
                delete[] lbl_802A7FB4;
                lbl_802A7FB4 = 0;
                return 0;
            }
            lbl_802A7FBC = 1;
            lbl_802A7FCC = 0;
            lbl_802A7FA4 = 1;
            int frames = THPPlayerGetFrameCount();
            float rate = THPPlayerGetFrameRate();
            x_printf("GC_MPEG::Load(%s)  %i frames  %f fps\n", name, frames, rate);
            int result = THPPlayerDecode(lbl_802A7FC4);
            if (result == 5) {
                x_printf("GC_MPEG::Load(%s): Movie ended\n", name);
                return 0;
            }
            if (result != 0)
                x_printf("GC_MPEG::Load(%s): Decode failed\n", name);
        }
        return 1;
    }
    return 0;
}

extern "C" const char lbl_80289638[] = "GC_MPEG::Unload()...";

// 0x802056B8 (332 bytes)
int MPEG_Frame() {
    if (lbl_802A7FA0 == 1) {
        lbl_802A7FC0 = VIGetRetraceCount();
        GXRenderModeObj* mode = VIDEO_GetRenderMode();
        if (lbl_802A7FD0 != 0)
            lbl_802A7FB8 = THPPlayerDraw(mode, lbl_802A7FA8, lbl_802A7FAC, lbl_802A7FD0, lbl_802A7FD4);
        else
            lbl_802A7FB8 = THPPlayerDraw(mode, lbl_802A7FA8, lbl_802A7FAC, lbl_8031FE0C.width, lbl_8031FE0C.height);
        if (lbl_802A7FCC == 1) {
            MPEG_SetVolume(lbl_802A7FC8);
            lbl_802A7FCC = 0;
        }
        if (lbl_802A7FBC == 1) {
            THPPlayerStartSound();
            lbl_802A7FBC = 0;
            lbl_802A7FCC = 1;
        }
        while ((int)VIGetRetraceCount() < lbl_802A7FC0 + 1)
            VIWaitForRetrace();
        int result = THPPlayerDecode(lbl_802A7FC4);
        if (result == 5) {
            x_printf("GC_MPEG::Frame(): Movie ended\n");
            return 0;
        }
        if (result != 0)
            x_printf("GC_MPEG::Frame(): Decode failed\n");
        return 1;
    }
    return 0;
}

// 0x80205804 (108 bytes)
void MPEG_Remove() {
    if (lbl_802A7FA0 == 1) {
        MPEG_Unload();
        x_printf(&lbl_80289508[0]);
        THPPlayerQuit();
        x_printf(&lbl_80289520[0]);
        VIDEO_GC_EnableTextureCopyFiltering(1);
        lbl_802A7FA0 = 0;
    }
}

// 0x80205870 (144 bytes)
void MPEG_Unload() {
    if (lbl_802A7FA0 == 1 && lbl_802A7FA4 == 1) {
        x_printf(&lbl_80289638[0]);
        THPPlayerStopSound();
        THPPlayerStop();
        THPPlayerClose();
        delete[] lbl_802A7FB4;
        lbl_802A7FB4 = 0;
        x_printf(&lbl_80289520[0]);
        lbl_802A7FA4 = 0;
    }
}

// 0x80205900 (12 bytes)
extern "C" void fn_80205900(int track) { lbl_802A7FC4 = track; }

// 0x8020590C (60 bytes)
void MPEG_GetSize(int* width, int* height) {
    if (lbl_802A7FA0 == 1) {
        *width = lbl_8031FE0C.width;
        *height = lbl_8031FE0C.height;
        return;
    }
    *width = 0;
    *height = 0;
}

// 0x80205948 (36 bytes)
void MPEG_SetPosition(int x, int y) {
    if (lbl_802A7FA0 != 1)
        return;
    lbl_802A7FA8 = x;
    lbl_802A7FAC = y;
}

// 0x8020596C (72 bytes)
void MPEG_SetVolume(int volume) {
    if (lbl_802A7FA0 == 1) {
        THPPlayerSetVolume(volume, 0);
        lbl_802A7FC8 = volume;
    }
}

// 0x802059B4 (20 bytes)
void MPEG_SetOrigin(int x, int y) {
    lbl_802A7FD0 = x;
    lbl_802A7FD4 = y;
}

// ================================================================ THPPlayer

// 0x802059C8 (308 bytes)
int THPPlayerInit(int audioSystem) {
    memset_(&g_Player, 0, sizeof(THPPlayer));
    LCEnable();
    if (!THPInit())
        return 0;
    int level = OSDisableInterrupts();
    lbl_802A80E0 = audioSystem;
    lbl_8031F460 = 0;
    lbl_8031F464 = 0;
    lbl_8031F468 = 0;
    lbl_802A80DC = AIRegisterDMACallback(THPPlayerSoundCallback);
    if (lbl_802A80DC == 0 && lbl_802A80E0 != 0) {
        AIRegisterDMACallback(0);
        OSRestoreInterrupts(level);
        return 0;
    }
    OSRestoreInterrupts(level);
    if (lbl_802A80E0 == 0) {
        memset_(lbl_8031EF60, 0, sizeof(lbl_8031EF60));
        DCFlushRange(lbl_8031EF60, sizeof(lbl_8031EF60));
        AIInitDMA(lbl_8031EF60[lbl_8031F460], 640);
        AIStartDMA();
    }
    lbl_802A80D8 = 1;
    return 1;
}

static inline int SeekFile(int file, int offset, int origin) { return _STDIO_Seek(file, offset, origin); }
static inline int ReadFile(void* to, int size, int count, int file) {
    return lbl_802A6738(file, to, size * count) / size;
}

// 0x80205AFC (1096 bytes)
int THPPlayerOpen(const char* name) {
    if (!lbl_802A80D8)
        return 0;
    if (g_Player.open)
        return 0;
    memset_(&g_Player.video, 0, sizeof(THPVideoInfo));
    memset_(&g_Player.audio, 0, sizeof(THPAudioInfo));
    lbl_802A80E4 = _STDIO_Open(name, "rb");
    if (!lbl_802A80E4)
        return 0;
    SeekFile(lbl_802A80E4, 0, 0);
    if (ReadFile(lbl_8031EF20, 64, 1, lbl_802A80E4) < 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.header = *(THPHeader*)lbl_8031EF20;
    if (strcmp_(g_Player.header.magic, "THP") != 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    if (g_Player.header.version != 0x11000) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    int offset = g_Player.header.componentInfoOffset;
    SeekFile(lbl_802A80E4, offset, 0);
    if (ReadFile(lbl_8031EF20, 32, 1, lbl_802A80E4) < 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.components = *(THPFrameComponents*)lbl_8031EF20;
    g_Player.audioExists = 0;
    offset += sizeof(THPFrameComponents);
    for (int i = 0; i < (int)g_Player.components.count; ++i) {
        switch (g_Player.components.type[i]) {
        case 0:
            SeekFile(lbl_802A80E4, offset, 0);
            if (ReadFile(lbl_8031EF20, 32, 1, lbl_802A80E4) < 0) {
                _STDIO_Close(lbl_802A80E4);
                lbl_802A80E4 = 0;
                return 0;
            }
            g_Player.video = *(THPVideoInfo*)lbl_8031EF20;
            offset += sizeof(THPVideoInfo);
            break;
        case 1:
            SeekFile(lbl_802A80E4, offset, 0);
            if (ReadFile(lbl_8031EF20, 32, 1, lbl_802A80E4) < 0) {
                _STDIO_Close(lbl_802A80E4);
                lbl_802A80E4 = 0;
                return 0;
            }
            g_Player.audio = *(THPAudioInfo*)lbl_8031EF20;
            g_Player.audioExists = 1;
            offset += sizeof(THPAudioInfo);
            break;
        default:
            return 0;
        }
    }
    if (!DVDOpen(name, &g_Player.file)) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.currentOffset = g_Player.header.movieDataOffset;
    g_Player.readSize = g_Player.header.firstFrameSize;
    g_Player.readIndex = 0;
    g_Player.readFrames = 0;
    g_Player.dvdError = 0;
    g_Player.decodeIndex = 0;
    g_Player.audioDecodeIndex = 0;
    g_Player.audioOutputIndex = 0;
    g_Player.preFetchState = 0;
    g_Player.audioState = 0;
    g_Player.isLoop = 0;
    g_Player.textureFrame = -1;
    g_Player.open = 1;
    g_Player.targetVolume = g_Player.volume = 127.0f;
    g_Player.rampCount = 0;
    return 1;
}

// 0x80205F44 (172 bytes)
int THPPlayerClose() {
    if (g_Player.open && g_Player.preFetchState == 0) {
        if (g_Player.audioExists) {
            if (g_Player.audioState == 1)
                return 0;
        } else {
            g_Player.audioState = 0;
        }
        if (g_Player.isReading == 0) {
            g_Player.open = 0;
            DVDClose(&g_Player.file);
            _STDIO_Close(lbl_802A80E4);
            lbl_802A80E4 = 0;
            return 1;
        }
    }
    return 0;
}

static inline uint Align32(uint size) { return (size + 31) & ~31; }

// 0x80205FF0 (136 bytes)
int THPPlayerMemorySize() {
    if (g_Player.open) {
        uint size = Align32(g_Player.header.bufferSize) * 10;
        size += Align32(g_Player.video.width * g_Player.video.height);
        size += Align32(g_Player.video.width * g_Player.video.height / 4);
        size += Align32(g_Player.video.width * g_Player.video.height / 4);
        if (g_Player.audioExists)
            size += Align32(g_Player.header.audioMaxSamples * 4) * 3;
        return size + 4096;
    }
    return 0;
}

// 0x80206078 (336 bytes)
int THPPlayerSetBuffer(u8* memory) {
    if (g_Player.open && g_Player.preFetchState == 0) {
        if (g_Player.audioState == 1)
            return 0;
        uint size = g_Player.video.width * g_Player.video.height;
        uint sizeY = Align32(size);
        uint sizeUV = Align32(size / 4);
        u8* p = memory;
        g_Player.textureY = p;
        DCInvalidateRange(p, sizeY);
        p += sizeY;
        g_Player.textureU = p;
        DCInvalidateRange(p, sizeUV);
        p += sizeUV;
        g_Player.textureV = p;
        DCInvalidateRange(p, sizeUV);
        p += sizeUV;
        for (uint i = 0; i < 10; ++i) {
            g_Player.readBuffers[i].data = p;
            p += Align32(g_Player.header.bufferSize);
            g_Player.readBuffers[i].isValid = 0;
        }
        if (g_Player.audioExists) {
            for (uint i = 0; i < 3; ++i) {
                g_Player.audioBuffers[i].buffer = (short*)p;
                g_Player.audioBuffers[i].position = (short*)p;
                g_Player.audioBuffers[i].validSamples = 0;
                p += Align32(g_Player.header.audioMaxSamples * 4);
            }
        }
        g_Player.workBuffer = p;
    }
    return 1;
}

// 0x802061C8 (184 bytes)
void THPPlayerReadNext() {
    if (g_Player.dvdError == 0 && g_Player.preFetchState == 1) {
        if (g_Player.readFrames > (int)g_Player.header.numFrames - 1) {
            if (g_Player.isLoop != 1)
                return;
            g_Player.readFrames = 0;
            g_Player.currentOffset = g_Player.header.movieDataOffset;
            g_Player.readSize = g_Player.header.firstFrameSize;
        }
        g_Player.isReading = 1;
        if (DVDReadAsyncPrio(&g_Player.file, g_Player.readBuffers[g_Player.readIndex].data, g_Player.readSize,
                             g_Player.currentOffset, THPPlayerReadDone, 2) != 1) {
            g_Player.isReading = 0;
            g_Player.dvdError = 1;
        }
    }
}

// 0x80206280 (212 bytes)
void THPPlayerReadDone(int result, DVDFileInfo*) {
    if (result == -1) {
        g_Player.dvdError = 1;
        return;
    }
    if (result == -3)
        return;
    g_Player.isReading = 0;
    g_Player.readBuffers[g_Player.readIndex].frameNumber = g_Player.readFrames;
    ++g_Player.readFrames;
    g_Player.readBuffers[g_Player.readIndex].isValid = 1;
    g_Player.currentOffset += g_Player.readSize;
    g_Player.readSize = *(int*)g_Player.readBuffers[g_Player.readIndex].data;
    g_Player.readIndex = g_Player.readIndex + 1 >= 10 ? 0 : g_Player.readIndex + 1;
    if (!g_Player.readBuffers[g_Player.readIndex].isValid)
        THPPlayerReadNext();
}

// 0x80206354 (436 bytes)
int THPPlayerPreload(int loop) {
    if (g_Player.open && g_Player.preFetchState == 0) {
        uint count = 10;
        if (loop == 0 && g_Player.header.numFrames < 10)
            count = g_Player.header.numFrames;
        for (uint i = 0; i < count; ++i) {
            SeekFile(lbl_802A80E4, g_Player.currentOffset, 0);
            if (ReadFile(g_Player.readBuffers[g_Player.readIndex].data, g_Player.readSize, 1, lbl_802A80E4) < 0) {
                g_Player.dvdError = 1;
                return 0;
            }
            g_Player.currentOffset += g_Player.readSize;
            g_Player.readSize = *(int*)g_Player.readBuffers[g_Player.readIndex].data;
            g_Player.readBuffers[g_Player.readIndex].isValid = 1;
            g_Player.readBuffers[g_Player.readIndex].frameNumber = g_Player.readFrames;
            g_Player.readIndex = g_Player.readIndex + 1 >= 10 ? 0 : g_Player.readIndex + 1;
            ++g_Player.readFrames;
            if (g_Player.readFrames > (int)g_Player.header.numFrames - 1 && g_Player.isLoop == 1) {
                g_Player.readFrames = 0;
                g_Player.currentOffset = g_Player.header.movieDataOffset;
                g_Player.readSize = g_Player.header.firstFrameSize;
            }
        }
        g_Player.isLoop = loop;
        g_Player.preFetchState = 1;
        return 1;
    }
    return 0;
}

// 0x80206508 (248 bytes)
int THPPlayerStop() {
    if (g_Player.open && g_Player.audioState == 0) {
        g_Player.preFetchState = 0;
        if (g_Player.isReading) {
            DVDCancel(&g_Player.file);
            g_Player.isReading = 0;
        }
        int i;
        for (i = 0; i < 10; ++i)
            g_Player.readBuffers[i].isValid = 0;
        for (i = 0; i < 3; ++i)
            g_Player.audioBuffers[i].validSamples = 0;
        g_Player.readIndex = 0;
        g_Player.textureFrame = -1;
        g_Player.readFrames = 0;
        g_Player.currentOffset = g_Player.header.movieDataOffset;
        g_Player.dvdError = 0;
        g_Player.decodeIndex = 0;
        g_Player.readSize = g_Player.header.firstFrameSize;
        g_Player.audioDecodeIndex = 0;
        g_Player.volume = g_Player.targetVolume;
        g_Player.audioOutputIndex = 0;
        g_Player.rampCount = 0;
        return 1;
    }
    return 0;
}

// 0x80206600 (616 bytes)
int THPPlayerDecode(int track) {
    lbl_802A6758();
    if (g_Player.readBuffers[g_Player.decodeIndex].isValid) {
        u8* frame = g_Player.readBuffers[g_Player.decodeIndex].data;
        uint* sizes = ((THPFrameHeader*)frame)->sizes;
        u8* data = frame + g_Player.components.count * 4 + 8;
        uint i;
        if (g_Player.audioExists) {
            if (track < 0 || track >= (int)g_Player.audio.tracks)
                return 4;
            if (g_Player.audioBuffers[g_Player.audioDecodeIndex].validSamples == 0) {
                for (i = 0; i < g_Player.components.count; ++i) {
                    switch (g_Player.components.type[i]) {
                    case 0:
                        if (!THPPlayerDecodeVideo(data))
                            return 1;
                        break;
                    case 1: {
                        uint samples = THPAudioDecode(g_Player.audioBuffers[g_Player.audioDecodeIndex].buffer, data + *sizes * track, 0);
                        int level = OSDisableInterrupts();
                        g_Player.audioBuffers[g_Player.audioDecodeIndex].validSamples = samples;
                        g_Player.audioBuffers[g_Player.audioDecodeIndex].position =
                            g_Player.audioBuffers[g_Player.audioDecodeIndex].buffer;
                        OSRestoreInterrupts(level);
                        ++g_Player.audioDecodeIndex;
                        if (g_Player.audioDecodeIndex >= 3)
                            g_Player.audioDecodeIndex = 0;
                        break;
                    }
                    }
                    data += *sizes;
                    ++sizes;
                }
            } else {
                return 3;
            }
        } else {
            for (i = 0; i < g_Player.components.count; ++i) {
                switch (g_Player.components.type[i]) {
                case 0:
                    if (!THPPlayerDecodeVideo(data))
                        return 1;
                    break;
                }
                data += *sizes;
                ++sizes;
            }
        }
        g_Player.readBuffers[g_Player.decodeIndex].isValid = 0;
        g_Player.decodeIndex = g_Player.decodeIndex + 1 >= 10 ? 0 : g_Player.decodeIndex + 1;
        int level = OSDisableInterrupts();
        if (!g_Player.readBuffers[g_Player.readIndex].isValid && !g_Player.isReading)
            THPPlayerReadNext();
        OSRestoreInterrupts(level);
        return 0;
    }
    if (g_Player.readFrames < (int)g_Player.header.numFrames)
        return 2;
    return 5;
}

// 0x80206868 (900 bytes)
void THPPlayerMix(short* to, short* from, uint samples) {
    uint count, i;
    int scale, mix;
    short* sound;
    if (from) {
        if (g_Player.open && g_Player.audioState == 1 && g_Player.audioExists) {
            for (;;) {
                if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                    if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples >= samples)
                        count = samples;
                    else
                        count = g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples;
                    sound = g_Player.audioBuffers[g_Player.audioOutputIndex].position;
                    for (i = 0; i < count; ++i) {
                        if (g_Player.rampCount) {
                            --g_Player.rampCount;
                            g_Player.volume += g_Player.deltaVolume;
                        } else {
                            g_Player.volume = g_Player.targetVolume;
                        }
                        scale = lbl_802A7FD8[(int)g_Player.volume];
                        mix = *from + (scale * *sound >> 15);
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++from;
                        ++sound;
                        mix = *from + (scale * *sound >> 15);
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++from;
                        ++sound;
                    }
                    samples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].position = sound;
                    if (!g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                        ++g_Player.audioOutputIndex;
                        if (g_Player.audioOutputIndex >= 3)
                            g_Player.audioOutputIndex = 0;
                    }
                    if (!samples)
                        break;
                } else {
                    fn_8003C258(to, from, samples << 2);
                    break;
                }
            }
        } else {
            fn_8003C258(to, from, samples << 2);
        }
    } else {
        if (g_Player.open && g_Player.audioState == 1 && g_Player.audioExists) {
            for (;;) {
                if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                    if (g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples >= samples)
                        count = samples;
                    else
                        count = g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples;
                    sound = g_Player.audioBuffers[g_Player.audioOutputIndex].position;
                    for (i = 0; i < count; ++i) {
                        if (g_Player.rampCount) {
                            --g_Player.rampCount;
                            g_Player.volume += g_Player.deltaVolume;
                        } else {
                            g_Player.volume = g_Player.targetVolume;
                        }
                        scale = lbl_802A7FD8[(int)g_Player.volume];
                        mix = scale * *sound >> 15;
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++sound;
                        mix = scale * *sound >> 15;
                        if (mix < -32768)
                            mix = -32768;
                        if (mix > 32767)
                            mix = 32767;
                        *to = mix;
                        ++to;
                        ++sound;
                    }
                    samples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples -= count;
                    g_Player.audioBuffers[g_Player.audioOutputIndex].position = sound;
                    if (!g_Player.audioBuffers[g_Player.audioOutputIndex].validSamples) {
                        ++g_Player.audioOutputIndex;
                        if (g_Player.audioOutputIndex >= 3)
                            g_Player.audioOutputIndex = 0;
                    }
                    if (!samples)
                        break;
                } else {
                    memset_(to, 0, samples << 2);
                    break;
                }
            }
        } else {
            memset_(to, 0, samples << 2);
        }
    }
}

// 0x80206BEC (428 bytes)
void THPPlayerSoundCallback() {
    int level;
    if (lbl_802A80E0 == 0) {
        lbl_8031F460 ^= 1;
        AIInitDMA(lbl_8031EF60[lbl_8031F460], 640);
        level = OSEnableInterrupts();
        THPPlayerMix(lbl_8031EF60[lbl_8031F460], 0, 160);
        DCFlushRange(lbl_8031EF60[lbl_8031F460], 640);
        OSRestoreInterrupts(level);
    } else {
        if (lbl_802A80E0 == 1) {
            if (lbl_8031F464)
                lbl_8031F468 = lbl_8031F464;
            lbl_802A80DC();
            lbl_8031F464 = (short*)(AIGetDMAStartAddr() + 0x80000000);
        } else {
            lbl_802A80DC();
            lbl_8031F468 = (short*)(AIGetDMAStartAddr() + 0x80000000);
        }
        lbl_8031F460 ^= 1;
        AIInitDMA(lbl_8031EF60[lbl_8031F460], 640);
        level = OSEnableInterrupts();
        if (lbl_8031F468)
            DCInvalidateRange(lbl_8031F468, 640);
        THPPlayerMix(lbl_8031EF60[lbl_8031F460], lbl_8031F468, 160);
        DCFlushRange(lbl_8031EF60[lbl_8031F460], 640);
        OSRestoreInterrupts(level);
    }
}

// 0x80206D98 (284 bytes)
int THPPlayerSetVolume(int volume, int time) {
    if (g_Player.open && g_Player.audioExists) {
        int samplesPerMs = 48;
        if (AIGetDSPSampleRate() == 0)
            samplesPerMs = 32;
        if (volume > 127)
            volume = 127;
        if (volume < 0)
            volume = 0;
        if (time > 60000)
            time = 60000;
        if (time < 0)
            time = 0;
        int level = OSDisableInterrupts();
        g_Player.targetVolume = volume;
        if (time) {
            g_Player.rampCount = samplesPerMs * time;
            g_Player.deltaVolume = (g_Player.targetVolume - g_Player.volume) / g_Player.rampCount;
        } else {
            g_Player.rampCount = 0;
            g_Player.volume = g_Player.targetVolume;
        }
        OSRestoreInterrupts(level);
        return 1;
    }
    return 0;
}

// 0x80206EB4 (88 bytes)
void THPPlayerQuit() {
    LCDisable();
    int level = OSDisableInterrupts();
    if (lbl_802A80DC)
        AIRegisterDMACallback(lbl_802A80DC);
    OSRestoreInterrupts(level);
    lbl_802A80D8 = 0;
}

// 0x80206F0C (16 bytes)
void THPPlayerStartSound() { g_Player.audioState = 1; }

// 0x80206F1C (16 bytes)
void THPPlayerStopSound() { g_Player.audioState = 0; }

// 0x80206F2C (104 bytes)
int THPPlayerDecodeVideo(void* data) {
    int done;
    if (THPVideoDecode(data, g_Player.textureY, g_Player.textureU, g_Player.textureV, g_Player.workBuffer)) {
        done = 0;
    } else {
        g_Player.textureFrame = g_Player.readBuffers[g_Player.decodeIndex].frameNumber;
        done = 1;
    }
    return done;
}

// 0x80206F94 (148 bytes)
int THPPlayerDraw(GXRenderModeObj* mode, int x, int y, int width, int height) {
    if (g_Player.textureFrame >= 0) {
        THPDrawBegin(mode);
        THPDrawFrame(g_Player.textureY, g_Player.textureU, g_Player.textureV, x, y, g_Player.video.width, g_Player.video.height,
                     width, height);
        THPDrawEnd();
        fn_800142B8(1);
        return g_Player.textureFrame;
    }
    return -1;
}

// 0x80207028 (68 bytes)
int THPPlayerGetVideoInfo(THPVideoInfo* info) {
    if (g_Player.open) {
        *info = g_Player.video;
        return 1;
    }
    return 0;
}

// 0x8020706C (76 bytes)
int THPPlayerGetAudioInfo(THPAudioInfo* info) {
    if (g_Player.open) {
        *info = g_Player.audio;
        return 1;
    }
    return 0;
}

// 0x802070B8 (40 bytes)
float THPPlayerGetFrameRate() {
    if (g_Player.open)
        return g_Player.header.frameRate;
    return 0.0f;
}

// 0x802070E0 (32 bytes)
int THPPlayerGetFrameCount() {
    if (!g_Player.open)
        return 0;
    return g_Player.header.numFrames;
}

extern "C" {
extern const GXColorS10 lbl_802896B8 = { 255, 255, 255, 255 };
extern const GXColorS10 lbl_802896C0 = { -90, 0, -114, 135 };  // the offsets of the YUV conversion
}

// 0x80207100 (432 bytes)
void THPDrawEnd() {
    GXSetZMode(1, 7, 0);
    GXSetBlendMode(0, 1, 0, 15);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    GXSetTevColorS10(1, lbl_802896B8);
    GXSetTevKColor(0, (GXColor){ 255, 255, 255, 255 });
    GXSetTevKColor(1, (GXColor){ 255, 255, 255, 255 });
    GXSetTevKColor(2, (GXColor){ 255, 255, 255, 255 });
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetCullMode(1);
}

// 0x802072B0 (1260 bytes)
void THPDrawBegin(const GXRenderModeObj* mode) {
    int width = mode->fbWidth;
    int height = mode->efbHeight;
    float projection[4][4];
    Mtx34 position;
    GXSetPixelFmt(0, 0);
    C_MTXOrtho(projection, 0.0f, height, 0.0f, width, 0.0f, -1.0f);
    GXSetProjection(projection, 1);
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    GXSetScissor(0, 0, width, height);
    PSMTXIdentity(position);
    GXLoadPosMtxImm(position, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(0, 1, 0, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    GXSetNumIndStages(0);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTexCoordGen2(1, 1, 4, 60, 0, 125);
    GXInvalidateTexAll();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 3, 0);
    GXSetVtxAttrFmt(7, 13, 1, 2, 0);
    GXSetNumTevStages(4);
    GXSetTevOrder(0, 1, 1, 255);
    GXSetTevColorIn(0, 15, 8, 14, 2);
    GXSetTevColorOp(0, 0, 0, 0, 0, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 1);
    GXSetTevAlphaOp(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 12);
    GXSetTevKAlphaSel(0, 28);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevOrder(1, 1, 2, 255);
    GXSetTevColorIn(1, 15, 8, 14, 0);
    GXSetTevColorOp(1, 0, 0, 1, 0, 0);
    GXSetTevAlphaIn(1, 7, 4, 6, 0);
    GXSetTevAlphaOp(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 13);
    GXSetTevKAlphaSel(1, 29);
    GXSetTevSwapMode(1, 0, 0);
    GXSetTevOrder(2, 0, 0, 255);
    GXSetTevColorIn(2, 15, 8, 12, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 4, 7, 7, 0);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(2, 0, 0);
    GXSetTevOrder(3, 255, 255, 255);
    GXSetTevColorIn(3, 1, 0, 14, 15);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 7);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevKColorSel(3, 14);
    GXSetTevColorS10(1, lbl_802896C0);
    GXSetTevKColor(0, (GXColor){ 0, 0, 226, 88 });
    GXSetTevKColor(1, (GXColor){ 179, 0, 0, 182 });
    GXSetTevKColor(2, (GXColor){ 255, 0, 255, 128 });
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetCullMode(0);
}

static inline void GXPosition(short x, short y, short z) {
    GXWGFifo.s16 = x;
    GXWGFifo.s16 = y;
    GXWGFifo.s16 = z;
}
static inline void GXTexCoord(u16 u, u16 v) {
    GXWGFifo.u16 = u;
    GXWGFifo.u16 = v;
}

// 0x8020779C (476 bytes)
void THPDrawFrame(void* y, void* u, void* v, short left, short top, short textureWidth, short textureHeight, short width,
                  short height) {
    GXTexObj textureY, textureU, textureV;
    GXInitTexObj(&textureY, y, textureWidth, textureHeight, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureY, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureY, 0);
    GXInitTexObj(&textureU, u, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureU, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureU, 1);
    GXInitTexObj(&textureV, v, textureWidth >> 1, textureHeight >> 1, 1, 0, 0, 0);
    GXInitTexObjLOD(&textureV, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&textureV, 2);
    GXBegin(128, 7, 4);
    GXPosition(left, top, 0);
    GXTexCoord(0, 0);
    GXPosition(left + width, top, 0);
    GXTexCoord(1, 0);
    GXPosition(left + width, top + height, 0);
    GXTexCoord(1, 1);
    GXPosition(left, top + height, 0);
    GXTexCoord(0, 1);
}
