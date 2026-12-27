// Vexx (GJXP51) - CPS2MaterialManager on the GameCube: textures, render stages, materials and lights
// INFERRED: the file name, from the texts of the file ("GCMaterialManager") and the names of the other GC_ files.
// Range: 0x801FEF00 - 0x80200C80. Owns the four method tables 0x802D1FC0-0x802D2108, which the compiler makes.
#include "game/gc_material_types.hpp"

// ================================================================ CPS2MaterialManager

extern const void* const kTextureTable[] __asm__("_vt.11CPS2Texture");
extern const void* const kMaterialTable[] __asm__("_vt.12CPS2Material");
extern "C" {
void __ct__12CBaseTextureFP13CMeshResource(CPS2Texture* self, CMeshResource* resource);
void __ct__12CBaseTextureFP8x_bitmap(CPS2Texture* self, x_bitmap* bitmap);
void __ct__13CBaseMaterialFi(CPS2Material* self, int id);
}

// The bodies of the constructors. The pointer to the method table follows the last field of the base class.
// Port: make these three constructors of CPS2Texture and CPS2Material, and use `new`. Here those would leave copies, which the original linker removed.
inline void Construct(CPS2Texture* texture, CMeshResource* resource) {
    __ct__12CBaseTextureFP13CMeshResource(texture, resource);
    *(const void**)(&texture->meshResource + 1) = kTextureTable;
    texture->distortion = 0;
}
inline void Construct(CPS2Texture* texture, x_bitmap* bitmap) {
    __ct__12CBaseTextureFP8x_bitmap(texture, bitmap);
    *(const void**)(&texture->meshResource + 1) = kTextureTable;
    texture->distortion = 0;
}
inline void Construct(CPS2Material* material, int id) {
    __ct__13CBaseMaterialFi(material, id);
    *(const void**)(&material->transparentClients + 1) = kMaterialTable;
    material->alpha = 1.0f;
}

// Free functions, because the compiler would write out inline members (gc_material_manager.hpp).
inline CPS2LightManager*& Lights(CPS2MaterialManager* self) { return *(CPS2LightManager**)&self->unknown0; }
inline LightLevel*& Level(CPS2MaterialManager* self) { return *(LightLevel**)&self->unknown8; }
inline CPS2ShadowManager*& Shadows(CPS2MaterialManager* self) { return *(CPS2ShadowManager**)&self->unknown4; }
inline CBaseTexture* TextureAt(const CPS2MaterialManager* self, int i) { return i >= 0 && i < self->textureCount ? self->textures[i] : 0; }
inline CBaseMaterial* MaterialAt(const CPS2MaterialManager* self, int i) { return i >= 0 ? self->materials[i] : self->materials[self->defaultMaterial]; }
inline int IsUsable(const CPS2MaterialManager* self, int i) {
    int usable = 0;
    if (i < 0 || (self->materials[i] && self->materials[i]->HasFlag(2048)))
        usable = 1;
    return usable;
}
inline int IsOverlay(const CPS2MaterialManager* self, int i) {
    int overlay = 0;
    if (i >= 0 && self->materials[i] && self->materials[i]->HasFlag(64))
        overlay = 1;
    return overlay;
}
inline int BlendModeAt(const CPS2MaterialManager* self, int i) { return i >= 0 && self->materials[i] ? self->materials[i]->blendMode : 0; }
inline CBaseTextureStage* StageAt(const CPS2RenderStage* self, int i) {
    if (i < self->stageCount && self->stages)
        return &self->stages[i];
    return 0;
}
inline void ApplyAlphaTest(const CPS2Material* self, u8 alpha) {
    if (self->blendMode == 1) {
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, alpha, 0, 3, 255);
        VRAM_SetLODBias__Ff(-2.5f);
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(6, 0, 0, 3, 255);
        VRAM_SetLODBias__Ff(0.0f);
    }
}
inline void ApplyAlpha(CPS2MaterialManager* self, int material, float value) {
    if (material >= 0 && material <= self->materialCount) {
        float scale = 160.0f;
        self->alphaChanged = 1;
        self->alpha = value;
        u8 test = (u8)(int)(g_Materials->alpha * scale);
        ENG_SetConstantColor__Fif(13, value);
        ENG_SendConstantColors__Fi(0);
        CPS2Material* m = (CPS2Material*)self->materials[material];
        if (m)
            ApplyAlphaTest(m, test);
    }
}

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
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(CPS2MaterialManager* self, LightSet* lights, const Matrix* world, int type) {
    vector4 positions[4];
    vector4 colors[4];
    LightLevel* level = Level(self);
    float x = world->m[3][0];
    float y = world->m[3][1];
    float z = world->m[3][2];
    vector4 unknown[4];
    int scene = level->lights;
    Matrix toView;
    vector3 center(x, y, z);
    toView.Identity();
    GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(self, &toView, &toView);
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
            if (Level(g_Materials)->player)
                Level(g_Materials)->player->GetPosition(center);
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
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void ActivateLights__19CPS2MaterialManagerFiPvii(CPS2MaterialManager* self, int, LightSet* lights, int, int type) {
    int masks[4] = { 1, 2, 4, 8 };
    if (lights && self->currentLights != lights) {
        self->currentLights = lights;
        for (int i = 0; i < lights->count; ++i)
            GXLoadLightObjImm(&lights->lights[i], masks[i]);
        int alphaSource = type == 2 ? 0 : 1;
        int colorSource = type == 2 ? 0 : 1;
        GXColor white = { 255, 255, 255, 255 };
        vector4 ambient;
        const vector3& level = Lights(self)->ambient;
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
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(CPS2MaterialManager*, const Matrix* world, Matrix* result) {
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
}  // extern "C"
void CPS2MaterialManager::DeferredRender(int opaque, int transparent) {
    ++s_DeferredRenderCalls;
    if (!opaqueMaterials && !transparentMaterials)
        return;
    CPS2ShadowManager* shadows = Shadows(this);
    if (shadows && Rendering__13DebugSettings.useShadows) {
        if (shadows->HasTarget()) {
            SetupShadowLight__17CPS2ShadowManagerFv(shadows);
            shadowed = 1;
        } else {
            shadowed = 0;
        }
    } else {
        shadowed = 0;
    }
    currentLights = 0;
    vertexFormat = 0;
    deferred = 0;
    for (int pass = 1; pass >= 0; --pass) {
        if (opaque) {
            for (CBaseMaterial* m = opaqueMaterials; m; m = m->nextOpaque) {
                if (m->opaqueClients) {
                    RenderDeferredMaterial__19CPS2MaterialManagerFiii(this, m->id, 0, pass);
                    if (!pass)
                        m->opaqueClients = 0;
                }
            }
        }
        deferred = 1;
        int draw = Rendering__13DebugSettings.drawTransparent ? (uint)x_GetTime() & 1 : 1;
        if (transparent) {
            for (CBaseMaterial* m = transparentMaterials; m; m = m->nextTransparent) {
                if (m->transparentClients) {
                    if (draw)
                        RenderDeferredMaterial__19CPS2MaterialManagerFiii(this, m->id, 1, pass);
                    if (!pass)
                        m->transparentClients = 0;
                }
            }
        }
        deferred = 0;
    }
    currentLights = 0;
    shadowed = 0;
}
extern "C" {

// 0x801FFBF0 (1984 bytes): draws the meshes that wait for one material
// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
void RenderDeferredMaterial__19CPS2MaterialManagerFiii(CPS2MaterialManager* self, int material, int transparent, int pass) {
    CPS2ShadowManager* shadows = Shadows(self);
    CBaseMaterial* m = MaterialAt(self, material);
    CDeferredClient* clients = transparent ? m->transparentClients : m->opaqueClients;
    if (!clients)
        return;
    if (!IsUsable(self, material))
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
    if ((IsOverlay(self, material) || BlendModeAt(self, material) == 2) && transparent)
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
                ApplyAlpha(self, material, client->alpha);
            } else {
                previousShadowed = lastShadowed;
                lastShadowed = self->shadowed;
                ((CMaterialManager*)self)->ActivateMaterial(material, 0, lastTime = client->time, lastTimer = client->timer);
                ApplyAlpha(self, material, client->alpha);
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
                    SetShadowTextureMatrix__17CPS2ShadowManagerFPC7matrix4(shadows, world);
                    GXLoadTexMtxImm(shadows->worldToTexture, s_TexMatrixNumbers[9], 0);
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
                        GetLightViewMatrix__19CPS2MaterialManagerFPC7matrix4P7matrix4(self, world, &toView);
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
                    Lights(self)->SetMeshType(*client->mesh, client->lightType);
                    if (*client->mesh != 4 && (!Lights(self)->unknown48 || (int)Level(self) == Lights(self)->unknown48))
                        Lights(self)->SetLights(client->lightArguments[0], client->lightArguments[1]);
                    ActivateLights__19CPS2MaterialManagerFiPvii(self, client->lightCount, client->lights, client->unknown80, *mesh);
                }
                if (client->fog && !_g_pFogManager->IsEnabled() && !Shadows(self)->IsDrawing())
                    _g_pFogManager->Activate();
                if (!client->fog && _g_pFogManager->IsEnabled() && !Shadows(self)->IsDrawing())
                    _g_pFogManager->Deactivate();
                switch (*mesh) {
                case 2:
                    ((const DynamicMeshClient*)mesh)->Render(client->chunk);
                    break;
                case 1:
                case 4:
                    RenderDeferredBucket__FPv(mesh);
                    break;
                case 0x100001:
                    GXSetChanCtrl(0, 1, 0, 0, 0, 0, 1);
                    RenderWaterSurface__FPv(mesh);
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
// Name INFERRED (not recovered): describes what the code does.
// Name INFERRED (not recovered): describes what the code does.
void CPS2RenderStage::DoNothing() {}

// 0x80200454 (76 bytes)
CBaseRenderStage* CPS2Material::CreateRenderStage() {
    CPS2RenderStage* stage = new CPS2RenderStage;
    stage->distortion = 0;
    return stage;
}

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
                CPS2Texture* texture = (CPS2Texture*)TextureAt(g_Materials, StageAt(stage, 1)->texture);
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
void CPS2Material::SetAlphaTest(u8 alpha) { ApplyAlphaTest(this, alpha); }

// 0x8020072C (128 bytes)
CPS2MaterialManager::CPS2MaterialManager() {
    matrix4 empty;
    matrices.resize(2048, empty);
    Lights(this) = new CGameLightManager;
    Shadows(this) = new CPS2ShadowManager;
    shadowed = 0;
    deferred = 0;
    currentLights = 0;
    vertexFormat = 0;
}

// 0x802007AC (160 bytes)
CPS2MaterialManager::~CPS2MaterialManager() {
    delete Lights(this);
    Lights(this) = 0;
    delete Shadows(this);
    Shadows(this) = 0;
}

// 0x8020084C (84 bytes)
CBaseTexture* CPS2MaterialManager::CreateNewTexture(CMeshResource* resource) {
    CPS2Texture* texture = static_cast<CPS2Texture*>(CGameClassAllocator::operator new(sizeof(CPS2Texture)));
    Construct(texture, resource);
    return texture;
}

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
    CPS2Material* const material = static_cast<CPS2Material*>(CGameClassAllocator::operator new(sizeof(CPS2Material)));
    materials[i] = (Construct(material, i), material);  // in one expression, as with `new`
    return i;
}

// 0x80200958 (220 bytes): NewMaterialFromBitmap
int CPS2MaterialManager::NewMaterialFromBitmap(x_bitmap* bitmap, x_bitmap*, MaterialFromBitmapType) {
    int texture = FindTextureSlot();
    if (texture != -1) {
        CPS2Texture* const object = static_cast<CPS2Texture*>(CGameClassAllocator::operator new(sizeof(CPS2Texture)));
        textures[texture] = (Construct(object, bitmap), object);
        ReferenceTexture(texture);
        int material = CreateNewMaterial();
        if (material == -1) {
            DeleteTexture(texture);
            return defaultMaterial;
        }
        materials[material]->SetDefault();
        materials[material]->SetTextureIndex(0, 0, texture);
        return material;
    }
    return defaultMaterial;
}

// 0x80200A34 (104 bytes): Light
int CPS2MaterialManager::Light(const matrix4* world, mesh_type type, vector4*, vector4*) {
    int visible = 1;
    if (Shadows(this))
        visible = Shadows(this)->IsDrawing() == 0;
    if (visible)
        SetupLights(reinterpret_cast<const Matrix*>(world), type);
    return 0;
}

// 0x80200A9C (124 bytes)
void CPS2MaterialManager::ActivateMaterial(int material, int stage, float time, const CAnimTimer* timer) {
    int visible = 1;
    if (Shadows(this))
        visible = Shadows(this)->IsDrawing() == 0;
    if (visible)
        CMaterialManager::ActivateMaterial(material, stage, time, timer);
}

// 0x80200B18 (96 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CPS2MaterialManager::SetupLights(const Matrix* world, int type) {
    LightSet lights;
    currentLights = 0;
    BuildLights__19CPS2MaterialManagerFPvPC7matrix4i(this, &lights, world, type);
    ActivateLights__19CPS2MaterialManagerFiPvii(this, lights.count, &lights, 0, type);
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
    ENG_SetConstantColor__Fif(13, value);
    ENG_SendConstantColors__Fi(0);
    CPS2Material* m = (CPS2Material*)materials[material];
    if (m)
        ApplyAlphaTest(m, test);
}

// 0x80200C74 (12 bytes)
uint64 CPS2MaterialManager::GetStaticDistortionWaterSUID() { return 0xFFFFFFFAu; }

// The numbers of the position matrices, GX_PNMTX0 to GX_PNMTX9. Only the first one is used, as lbl_80288E08.
extern "C" const uint kPositionMatrices[10] __asm__("lbl_80288E08") = { 0, 3, 6, 9, 12, 15, 18, 21, 24, 27 };
