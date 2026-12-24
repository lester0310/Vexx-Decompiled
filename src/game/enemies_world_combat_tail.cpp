// Vexx (GJXP51): the GameCube side of materials, shadows, dynamic meshes, fog and movies
// Range: 0x801FEF00 - 0x80207978 (35448 bytes, 120 functions). An empty body is a stub: that function is not written yet.
#include "game/enemies_world_combat_tail_types.hpp"

// ================================================================ CPS2MaterialManager

extern "C" {
void fn_801FEF00() {
    // not written yet
}

void fn_801FF44C() {
    // not written yet
}

void fn_801FF7B8() {
    // not written yet
}

void fn_801FF9EC() {
    // not written yet
}

void fn_801FFBF0() {
    // not written yet
}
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
        x_printf("GCMaterialManager: Diswater found\n");
        if (stageCount == 1) {
            CPS2RenderStage* stage = (CPS2RenderStage*)stages[0];
            if (stage->stageCount > 2) {
                x_printf("GCMaterialManager: Diswater accepted\n");
                CPS2Texture* texture = (CPS2Texture*)g_Materials->GetTexture(stage->GetStage(1)->texture);
                if (texture) {
                    x_printf("GCMaterialManager: Diswater texture accepted\n");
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
        if (material != -1) {
            self->materials[material]->SetDefault();
            self->materials[material]->SetTextureIndex(0, 0, texture);
            return material;
        }
        self->DeleteTexture(texture);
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
    BuildLights(&lights, world, type);
    ActivateLights(lights.count, &lights, 0, type);
    currentLights = 0;
}

// 0x80200B78 (252 bytes)
void CPS2MaterialManager::SetMaterialAlpha(int material, float value) { ApplyAlpha(material, value); }

// 0x80200C74 (12 bytes)
uint64 CPS2MaterialManager::GetStaticDistortionWaterSUID() { return 0xFFFFFFFAu; }

// ================================================================ CPS2ShadowManager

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
void fn_80200D58() {
    // not written yet
}

void fn_80201000() {
    // not written yet
}

void fn_802011EC() {
    // not written yet
}

void fn_802013F8() {
    // not written yet
}

void fn_80201714() {
    // not written yet
}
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

extern "C" {
void sym_CDynamicMeshResource_Load() {
    // not written yet
}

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

void fn_80202AD8() {
    // not written yet
}

void fn_80202C7C() {
    // not written yet
}

void fn_80203208(CDynamicMesh*) {
    // not written yet: sets the quantization registers GQR6 and GQR7 (assembly in the original)
}

void fn_80203244(CDynamicMesh*, int) {
    // not written yet: skinning with paired singles (assembly in the original)
}

void fn_802034D8(CDynamicMesh*, int) {
    // not written yet: skinning with paired singles (assembly in the original)
}

void fn_802038C4(CDynamicMesh*, int) {
    // not written yet: skinning with paired singles (assembly in the original)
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
extern "C" void ReportSeriousError__5CGameFPCce(void*, const char*, ...);

template <class T> inline T* ReadArray(Iff& iff, int count) {
    T* list = new T[count];
    iff.read((int*)list, count * sizeof(T));
    return list;
}
int readU16(Iff*, u16*, int) __asm__("fn_800B3FE4");
int readS32(Iff*, void*, int) __asm__("readS32__3IffFPii");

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
    readU16(&iff, &count, 1);
    points = (MorphPoint*)new char[count * sizeof(MorphPoint)];
    readS32(&iff, points, count * sizeof(MorphPoint));
    readU16(&iff, &setCount, 1);
    sets = new MorphPoints[setCount];
    readS32(&iff, sets, setCount * sizeof(MorphPoints));
    for (u16 i = 0; i < setCount; ++i)
        sets[i].points = (int)&points[sets[i].points];
    targets = new MorphPoints[targetCount];
    readS32(&iff, targets, targetCount * sizeof(MorphPoints));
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

extern "C" void fn_8020492C() {
    // not written yet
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

// 0x80204FF4 (420 bytes)
int CPS2StreamingVideoManager::PlatformPlay() {
    if (!loaded) {
        char temporary[256];
        char* name = filename;
        x_strcpy(temporary, name);
        filename[0] = '/';
        x_strcpy(&filename[1], temporary);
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
        int i = x_strlen(name);
        while (i--) {
            if (name[i] == '\\')
                name[i] = '/';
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
        x_printf("GC_MPEG::Remove()...");
        THPPlayerQuit();
        x_printf("done\n");
        VIDEO_GC_EnableTextureCopyFiltering(1);
        lbl_802A7FA0 = 0;
    }
}

// 0x80205870 (144 bytes)
void MPEG_Unload() {
    if (lbl_802A7FA0 == 1 && lbl_802A7FA4 == 1) {
        x_printf("GC_MPEG::Unload()...");
        THPPlayerStopSound();
        THPPlayerStop();
        THPPlayerClose();
        delete[] lbl_802A7FB4;
        lbl_802A7FB4 = 0;
        x_printf("done\n");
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
    _STDIO_Seek(lbl_802A80E4, 0, 0);
    if (lbl_802A6738(lbl_802A80E4, lbl_8031EF20, 64) / 64 < 0) {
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
    _STDIO_Seek(lbl_802A80E4, offset, 0);
    if (lbl_802A6738(lbl_802A80E4, lbl_8031EF20, 32) / 32 < 0) {
        _STDIO_Close(lbl_802A80E4);
        lbl_802A80E4 = 0;
        return 0;
    }
    g_Player.components = *(THPFrameComponents*)lbl_8031EF20;
    g_Player.audioExists = 0;
    offset += sizeof(THPFrameComponents);
    for (uint i = 0; i < g_Player.components.count; ++i) {
        switch (g_Player.components.type[i]) {
        case 0:
            _STDIO_Seek(lbl_802A80E4, offset, 0);
            if (lbl_802A6738(lbl_802A80E4, lbl_8031EF20, 32) / 32 < 0) {
                _STDIO_Close(lbl_802A80E4);
                lbl_802A80E4 = 0;
                return 0;
            }
            g_Player.video = *(THPVideoInfo*)lbl_8031EF20;
            offset += sizeof(THPVideoInfo);
            break;
        case 1:
            _STDIO_Seek(lbl_802A80E4, offset, 0);
            if (lbl_802A6738(lbl_802A80E4, lbl_8031EF20, 32) / 32 < 0) {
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
    g_Player.preFetchState = 0;
    g_Player.audioState = 0;
    g_Player.isLoop = 0;
    g_Player.open = 1;
    g_Player.volume = 127.0f;
    g_Player.targetVolume = 127.0f;
    g_Player.rampCount = 0;
    g_Player.currentOffset = g_Player.header.movieDataOffset;
    g_Player.readSize = g_Player.header.firstFrameSize;
    g_Player.readIndex = 0;
    g_Player.readFrames = 0;
    g_Player.dvdError = 0;
    g_Player.textureFrame = -1;
    g_Player.decodeIndex = 0;
    g_Player.audioDecodeIndex = 0;
    g_Player.audioOutputIndex = 0;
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
            _STDIO_Seek(lbl_802A80E4, g_Player.currentOffset, 0);
            int size = g_Player.readSize;
            if (lbl_802A6738(lbl_802A80E4, g_Player.readBuffers[g_Player.readIndex].data, size) / size < 0) {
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
        g_Player.currentOffset = g_Player.header.movieDataOffset;
        g_Player.readSize = g_Player.header.firstFrameSize;
        g_Player.volume = g_Player.targetVolume;
        g_Player.rampCount = 0;
        g_Player.readIndex = 0;
        g_Player.readFrames = 0;
        g_Player.dvdError = 0;
        g_Player.textureFrame = -1;
        g_Player.decodeIndex = 0;
        g_Player.audioDecodeIndex = 0;
        g_Player.audioOutputIndex = 0;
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
        if (g_Player.audioExists) {
            if (track < 0 || track >= (int)g_Player.audio.tracks)
                return 4;
            if (g_Player.audioBuffers[g_Player.audioDecodeIndex].validSamples == 0) {
                for (uint i = 0; i < g_Player.components.count; ++i) {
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
            for (uint i = 0; i < g_Player.components.count; ++i) {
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
    if (g_Player.readFrames >= (int)g_Player.header.numFrames)
        return 5;
    return 2;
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
    static const GXColorS10 white = { 255, 255, 255, 255 };
    GXSetTevColorS10(1, white);
    static const GXColor opaque = { 255, 255, 255, 255 };
    GXSetTevKColor(0, opaque);
    GXSetTevKColor(1, opaque);
    GXSetTevKColor(2, opaque);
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
    static const GXColorS10 offset = { -90, 0, -114, 135 };
    GXSetTevColorS10(1, offset);
    static const GXColor tint0 = { 0, 0, 226, 88 };
    GXSetTevKColor(0, tint0);
    static const GXColor tint1 = { 179, 0, 0, 182 };
    GXSetTevKColor(1, tint1);
    static const GXColor tint2 = { 255, 0, 255, 128 };
    GXSetTevKColor(2, tint2);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetCullMode(0);
}

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned short u16;
    short s16;
    float f32;
};
extern volatile PPCWGPipe GXWGFifo;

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
