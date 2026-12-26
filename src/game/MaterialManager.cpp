// Vexx (GJXP51) - textures, render stages, materials and their manager
// INFERRED: the file name, from the class.
// Range: 0x800711DC - 0x800756FC
#pragma implementation "material_manager.hpp"
#pragma implementation "base_material.hpp"
#pragma implementation "base_texture.hpp"
#include "game/materials_textures_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80260A90[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260ABC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260AD8[] = "Filename not saved in release builds.";

// Numbers of two shaders. LoadParticle.cpp reads the first, which is PARTICLE_SHADER_SUID in the PS2 build. Nothing reads the second.
extern const uint64 PARTICLE_SHADER_SUID[2] = {0xDEADF00DULL, 0xDEADBEEFULL};

extern "C" const float lbl_80260C60[];

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CMaterialManager* _g_pMaterialManager __attribute__((aligned(8))) = 0;
extern "C" {
int g_bDontDoThatStupidRegisterDammit = 0;  // set while bitmaps must not be sent to video memory
}

inline int FileExists(const char* path) { return _STDIO_FileExists(path); }

inline float Wrap(float time, const float& period) {
    if (period > 0.0f)
        return x_fmod(time, period) / period;
    return x_fmod(time, -period) / period + 1.0f;
}

struct GameLevel {
    char unknown0[396];
    float time;                             // 396
};
class CGame {
public:
    GameLevel* level;
    char unknown4[256];
    // 260: table of virtual functions
#define UNUSED(n) virtual void unused##n();
    UNUSED(1) UNUSED(2) UNUSED(3) UNUSED(4) UNUSED(5) UNUSED(6) UNUSED(7) UNUSED(8) UNUSED(9)
    UNUSED(10) UNUSED(11) UNUSED(12) UNUSED(13) UNUSED(14) UNUSED(15) UNUSED(16) UNUSED(17)
    UNUSED(18) UNUSED(19) UNUSED(20) UNUSED(21) UNUSED(22) UNUSED(23) UNUSED(24) UNUSED(25)
#undef UNUSED
    virtual void GetRenderSettings(RenderSettings&);        // 26
    void GetDataFileName(const char* name, char* path) const __asm__("GetDataFileName__5CGameCFPCcPc");
};
class CMeshResource {
public:
    void LoadedATexture() __asm__("LoadedATexture__13CMeshResourceFv");
};

// Parts of file and material names, and extensions. The names are from the PS2 build.
const char DISWATER[] = "_diswater";
const char UV[] = "_uv_";
const char UVA[] = "_uva_";
const char ATL[] = "atl";
const char TTF[] = "ttf";

// The inline functions after this point belong to this file: normal functions in the order of their definitions.
#pragma implementation
#pragma interface

// 0x80074588 (108 bytes)
inline CBaseTexture::CBaseTexture(CMeshResource* resource)
    : timer(0), bitmapCount(0), format(0), unowned(0), references(0), bitmaps(0), meshResource(resource) {}

// The original has no separate copy of this constructor.
#pragma interface "render_target_texture"
inline CRenderTargetTexture::CRenderTargetTexture() {
    bitmapCount = 1;
    references = 1;
    handles.reserve(0);
    bitmaps->SetupRenderTargetBitmap(VRAM_GetRenderTargetBitmapFormat(), 512, 256);
    VRAM_RegisterRenderTarget(*bitmaps, 0);
}
#pragma interface

// The functions of the source file.

// 0x800711DC (648 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CUVModifier::Update() {
    switch (type) {
    case 0:
        break;
    case 1:
        if (function && _g_Game->level) {
            float time = _g_Game->level->time;
            if (frequency.x != 0.0f)
                value.x = Wrap(time, frequency.x);
            if (frequency.y != 0.0f)
                value.y = Wrap(time, frequency.y);
            switch (function) {
            case 1:
                value.x = value.x * amplitude - offset;
                value.y = value.y * amplitude - offset;
                break;
            case 2:
                value.x = (1.0f - value.x) * amplitude - offset;
                value.y = (1.0f - value.y) * amplitude - offset;
                break;
            case 3:
                if (value.x > 0.5f)
                    value.x = 1.0f - value.x;
                value.x = (value.x + value.x) * amplitude - offset;
                if (value.y > 0.5f)
                    value.y = 1.0f - value.y;
                value.y = (value.y + value.y) * amplitude - offset;
                break;
            case 4:
                value.x = (x_sin(value.x * 6.2831855f) + 1.0f) * 0.5f * amplitude - offset;
                value.y = (x_sin(value.y * 6.2831855f) + 1.0f) * 0.5f * amplitude - offset;
                break;
            default:
                value.x = value.y = 0.0f;
                break;
            }
            break;
        }
    case 2:
        value.x = value.y = 0.0f;
        break;
    }
}

// 0x800745F4 (132 bytes)
inline CBaseTexture::CBaseTexture(x_bitmap* bitmap)
    : name("<unowned>"), timer(0), bitmapCount(1), format(0), unowned(1), references(0), bitmaps(bitmap), meshResource(0) {}

// 0x80071464 (368 bytes)
CBaseTexture::~CBaseTexture() {
    if (--references <= 0 && !unowned) {
        for (int i = 0; i < bitmapCount; ++i) {
            if (handles.empty() && bitmaps) {
                VRAM_UnRegister__FR8x_bitmap(&bitmaps[i]);
                bitmaps[i].KillBitmap();
            }
        }
        delete[] bitmaps;
    }
    delete timer;
    timer = 0;
}

// 0x800715D4 (492 bytes)
int CBaseTexture::GetFrameInfo(float time, const CAnimTimer* animation, int& blend, int& next, float& fraction) const {
    int flags = 0;
    int frame = 0;
    if (bitmapCount) {
        int nextFrame = 0;
        fraction = 1.0f;
        float position = 0.0f;
        float nextPosition = position;
        if (bitmapCount > 1) {
            if (!animation)
                animation = timer;
            if (animation) {
                flags = animation->flags;
                position = animation->GetFrame(time);
                if (blend)
                    nextPosition = animation->GetNextFrame(time);
                fraction = bitmapCount * nextPosition;
                fraction -= x_ceil(fraction);
            }
            int last = bitmapCount - 1;
            frame = (int)(bitmapCount * position);
            nextFrame = (int)(bitmapCount * nextPosition);
            if (frame > last)
                frame = last;
            if (nextFrame > last)
                nextFrame = last;
        } else {
            blend = 0;
        }
        if (blend) {
            int first;
            if (flags & 4) {
                if ((flags & 1) && position > nextPosition) {
                    next = nextFrame;
                    first = frame;
                } else if (nextPosition > position) {
                    next = frame;
                    first = nextFrame;
                } else {
                    next = nextFrame;
                    first = frame;
                }
            } else if (flags & 1) {
                next = frame;
                first = nextFrame;
            } else {
                next = nextFrame;
                first = frame;
            }
            frame = first;
        }
    }
    return frame;
}

// 0x800717C0 (352 bytes)
int CBaseTexture::Load(const char** paths, int count) {
    int loaded = 1;
    bitmapCount = count;
    handles.reserve(handles.size() + bitmapCount);
    references = 0;
    for (int i = 0; i < count; ++i) {
        char file[264];
        x_strcpy(file, paths[i]);
        x_strcat(file, "x");
        if (FileExists(file)) {
            handles.push_back(_gTextureResourceManager->LoadResource(file));
            BitmapRequest* request = new BitmapRequest(this, handles.size() - 1);
            _gTextureResourceManager->SetResourceCallback(handles.back(), LoadedCallback, request);
        } else
            loaded = 0;
    }
    return loaded;
}

// 0x80071920 (848 bytes)
int CBaseTexture::Load(const char* path, int mode) {
    int loaded = 1;
    char file[264];
    char fullPath[264];
    x_strcpy(file, path);
    x_strcat(file, "x");
    float rate = 30.0f;
    int timerFlags = 2;
    if (mode == 1) {
        if (_gTextureResourceManager->FindResource(file) || FileExists(file)) {
            bitmapCount = 1;
            references = 0;
            name = path;
            handles.push_back(_gTextureResourceManager->LoadResource(file));
            BitmapRequest* request = new BitmapRequest(this, 0);
            _gTextureResourceManager->SetResourceCallback(handles.back(), LoadedCallback, request);
        } else
            loaded = 0;
    } else {
        int count = 0;
        Iff iff(0);
        char** paths = 0;
        iff.open(file, 1);
        if (iff.seekForm("FILE", 0)) {
            if (iff.seekForm("MTRL", 0)) {
                if (iff.seekChunk("ATXT", 0)) {
                    int length;
                    iff.read(&rate, 1);
                    iff.read(&timerFlags, 1);
                    iff.read(&count, 1);
                    iff.read(&length, 1);
                    name.resize(length);
                    iff.read(name.begin(), length);
                    SMEM_StackPushMarker();
                    paths = (char**)SMEM_StackAlloc(count * 4);
                    for (int i = 0; i < count; ++i) {
                        iff.read(&length, 1);
                        iff.read(file, length);
                        file[length] = 0;
                        _g_Game->GetDataFileName(file, fullPath);
                        length = x_strlen(fullPath);
                        paths[i] = (char*)SMEM_StackAlloc(length + 1);
                        x_memcpy(paths[i], fullPath, length + 1);
                    }
                }
                iff.exitChunk();
            }
            iff.exitForm();
        }
        iff.exitForm();
        iff.close();
        if (paths && count > 0) {
            loaded = Load(const_cast<const char**>(paths), count);
            SMEM_StackPopToMarker();
        }
        CreateTimer(rate, timerFlags);
    }
    return loaded;
}

// 0x80071C70 (244 bytes)
void CBaseTexture::LoadedCallback(void* data) {
    BitmapRequest* request = (BitmapRequest*)data;
    if (!request->texture->handles[request->index].IsLoaded()) {
        CBaseTexture* standard = _g_pMaterialManager->GetBaseTextureFromMaterial(_g_pMaterialManager->defaultMaterial, 0, 0);
        request->texture->handles[request->index] = standard->handles[0];
    }
    if (request->texture->meshResource && request->index == request->texture->bitmapCount - 1) {
        request->texture->meshResource->LoadedATexture();
        request->texture->meshResource = 0;
    }
    delete request;
}

// 0x80071D64 (616 bytes)
void CBaseTexture::Activate(int stage, float time, const CAnimTimer* animation, int blend) {
    if (bitmapCount > 1) {
        int next;
        float fraction;
        int frame = GetFrameInfo(time, animation, blend, next, fraction);
        if (frame >= 0) {
            VRAM_ActivateStage__FRC8x_bitmapi(ReadyBitmap(frame), stage);
            if (blend) {
                if (next >= 0 && next < bitmapCount)
                    VRAM_ActivateStage__FRC8x_bitmapi(ReadyBitmap(next), stage + 1);
                else
                    VRAM_ActivateStage__FRC8x_bitmapi(ReadyBitmap(0), stage + 1);
            }
        }
    } else if (bitmapCount == 1) {
        VRAM_ActivateStage__FRC8x_bitmapi(ReadyBitmap(0), stage);
    }
}

// 0x80071FCC (116 bytes)
CBaseTextureStage::CBaseTextureStage() : texture(-1), bias(1.0f), scale(1.0f, 1.0f) {
    InitializeFlags();
}

// 0x80072040 (336 bytes)
bool CBaseTextureStage::operator==(const CBaseTextureStage& other) const {
    return texture == other.texture && bias == other.bias && scale == other.scale && uv == other.uv && flags == other.flags;
}

// 0x80072190 (700 bytes)
void CBaseTextureStage::Load(Iff& iff, int index_, int textureCount, const int* textures) {
    if (index_ == -1)
        return;
    index = (signed char)index_;
    int found = iff.seekFirstChunk("TXST", 0);
    for (int n = 0; n < index_ && found; ++n) {
        iff.exitChunk();
        found = iff.seekNextChunk("TXST", 0);
    }
    if (found && iff.seekNextChunk("TXST", 0)) {
        int number;
        uint unused;
        iff.read(&number, 1);
        type = (signed char)number;
        iff.read(&number, 1);
        texture = number;
        iff.read(&number, 1);
        iff.read(&unused, 1);
        iff.read(&bias, 1);
        iff.read(&number, 1);
        unknownA = (unsigned char)number;
        iff.read(&number, 1);
        unknownB = (unsigned char)number;
        iff.read(&number, 1);
        unknownC = (unsigned char)number;
        iff.read(&number, 1);
        unknownD = (unsigned char)number;
        iff.read(&scale.x, 2);
        uv.Load(iff);
        if (textures && texture != -1 && texture < textureCount) {
            texture = textures[texture];
            if (texture == -1)
                texture = _g_pMaterialManager->defaultTexture;
            _g_pMaterialManager->ReferenceTexture(texture);
        }
        iff.exitChunk();
    }
}

// 0x8007244C (556 bytes)
void CBaseRenderStage::Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type) {
    int indices[4];
    int i;
    int found = iff.seekFirstChunk("RNST", 0);
    for (i = 0; i < index && found; ++i) {
        iff.exitChunk();
        found = iff.seekNextChunk("RNST", 0);
    }
    if (found && iff.seekNextChunk("RNST", 0)) {
        int number;
        float unused;
        uint64 id;
        iff.read(&number, 1);
        stageCount = number;
        iff.read(indices, stageCount);
        iff.read(&number, 1);
        iff.read(&unused, 1);
        iff.read(&id, 1);
        shader = _g_pMaterialManager->LoadShader(id, type);
        shadowedShader = _g_pMaterialManager->LoadCasterShader(id, type);
        casterShader = _g_pMaterialManager->LoadShadowedShader(id, type);
        iff.exitChunk();
    }
    stages = new CBaseTextureStage[stageCount];
    for (i = 0; i < stageCount; ++i)
        stages[i].Load(iff, indices[i], textureCount, textures);
}

// 0x80072678 (452 bytes)
void CBaseMaterial::Load(Iff& iff, int index, int textureCount, const int* textures, mesh_type type_) {
    int indices[4];
    int i;
    int found = iff.seekFirstChunk("MTRL", 0);
    for (i = 0; i < index && found; ++i) {
        iff.exitChunk();
        found = iff.seekNextChunk("MTRL", 0);
    }
    if (found && iff.seekNextChunk("MTRL", 0)) {
        int number;
        iff.read(&flags, 1);
        iff.read(&alpha, 1);
        iff.read(&number, 1);
        blendMode = number;
        iff.read(&number, 1);
        stageCount = number;
        iff.read((uint*)indices, stageCount);
        iff.exitChunk();
    }
    flags |= 2048;
    type = type_;
    for (i = 0; i < stageCount; ++i) {
        stages[i] = CreateRenderStage();
        stages[i]->Load(iff, indices[i], textureCount, textures, type_);
    }
    ComputeSortKey();
}

// 0x8007283C (216 bytes)
void CBaseMaterial::SetDefault() {
    if (!stages[0])
        stages[0] = CreateRenderStage();
    stageCount = 1;
    stages[0]->stageCount = 1;
    CBaseRenderStage* stage = stages[0];
    if (!stage->stages)
        stage->stages = new CBaseTextureStage[1];
    else
        stage->stages[0].Initialize();
}

// Nothing reads this one: it belongs to a function that the original linker removed.
extern const char lbl_80260B80[] = "$/Data/Textures/DefaultMaterialManagerTexture.bmp";

// 0x80072914 (348 bytes)
CMaterialManager::CMaterialManager()
    : textureCount(0), materialCount(0), firstKilled(-1), activeStageCount(-1), defaultMaterial(-1), defaultTexture(-1),
      unknown12504(45.0f), opaqueMaterials(0), transparentMaterials(0), minimumOrder(0x7FFFFFFF), matrixCount(0), clientCount(0),
      client(0), clientMaterial(0), staticDistortion(0), unknown12600(-1), unknown12604(-1) {
    x_memset(textures, 0, sizeof(textures));
    x_memset(materials, 0, sizeof(materials));
    clients.resize(2048, CDeferredClient());
    unknown12584 = -1;
    unknown12588 = -1;
    unknown12592 = -1;
    unknown12596 = -1;
}

// The name that SetupDefaultMaterial uses. Retail has it at this place.
extern const char lbl_80260BB8[] = "$/Data/Textures/DefaultMaterialManagerTexture.bmp";

// 0x80072A70 (280 bytes)
void CMaterialManager::FlushMaterialsMarkedAsKilled(int age) {
    int limit = GetFrameCounter() + age;
    if (firstKilled != -1) {
        int i = firstKilled;
        firstKilled = -1;
        for (; i < materialCount; ++i) {
            if (materials[i] && materials[i]->killTime != -1) {
                if (materials[i]->killTime < limit)
                    KillMaterial(i);
                else if (firstKilled == -1)
                    firstKilled = i;
            }
        }
    }
}

// 0x80072B88 (976 bytes)
void CMaterialManager::Load(Iff& iff, int** list, int* count, const x_std::strings* names, CMeshResource* resource, mesh_type type) {
    int textures[1280];
    int materialCount = 0;
    int found = iff.seekFirstChunk("MTRL", 0);
    int textureCount = 0;
    while (found) {
        ++materialCount;
        iff.exitChunk();
        found = iff.seekNextChunk("MTRL", 0);
    }
    int i;
    if (materialCount) {
        *list = new int[materialCount];
        *count = materialCount;
        for (i = 0; i < materialCount; ++i) {
            int material = CreateNewMaterial();
            if (material == -1)
                material = defaultMaterial;
            (*list)[i] = material;
        }
        if (!names || names->empty()) {
            found = iff.seekFirstChunk("TXTR", 0);
            while (found) {
                ++textureCount;
                iff.exitChunk();
                found = iff.seekNextChunk("TXTR", 0);
            }
            found = iff.seekFirstChunk("TXTR", 0);
            int n = 0;
            while (found) {
                char file[264];
                char path[264];
                int length = iff.chunkLength();
                iff.read(file, length);
                file[length] = 0;
                _g_Game->GetDataFileName(file, path);
                textures[n++] = LoadTexture(path, resource, 1);
                iff.exitChunk();
                found = iff.seekNextChunk("TXTR", 0);
            }
        } else {
            textureCount = names->size();
            for (i = 0; i < textureCount; ++i)
                textures[i] = LoadTexture((*names)[i]->c_str(), resource, 1);
        }
        if (iff.seekFirstChunk("LIVO", 0)) {
            char text[264];
            uint length;
            iff.read(&length, 1);
            iff.read(text, length);
            text[length] = 0;
            iff.exitChunk();
        }
        for (i = 0; i < materialCount; ++i) {
            int index = (*list)[i];
            if (index != defaultMaterial) {
                CBaseMaterial* material = materials[index];
                material->Load(iff, i, textureCount, textures, type);
                if (material->HasFlag(32)) {
                    int target = AllocRenderTargetTexture();
                    material->stages[0]->SetTextureIndex(0, target);
                }
            }
        }
    } else {
        *list = 0;
        *count = 0;
    }
}

// 0x80072F58 (1916 bytes)
void CMaterialManager::Load(Iff& iff, CMaterialList* list, const x_std::strings* names, CMeshResource* resource, mesh_type type,
                            CAnimTimers* timers) {
    char file[264];
    char path[264];
    int textureNumbers[1280];
    int count = 0;
    int textureTotal = 0;
    char** materialNames;
    SMEM_StackPushMarker();
    if (iff.seekFirstChunk("MNMS", 0)) {
        iff.read(&count, 1);
        materialNames = (char**)SMEM_StackAlloc(count * 4);
        for (int i = 0; i < count; ++i) {
            int length;
            iff.read(&length, 1);
            char* name = (char*)SMEM_StackAlloc(length + 1);
            iff.read(name, length);
            name[length] = 0;
            materialNames[i] = name;
        }
    } else {
        int found = iff.seekFirstChunk("MTRL", 0);
        while (found) {
            iff.exitChunk();
            ++count;
            found = iff.seekNextChunk("MTRL", 0);
        }
        materialNames = (char**)SMEM_StackAlloc(count * 4);
        x_memset(materialNames, 0, count * 4);
    }
    int i;
    if (count) {
        list->Reserve(count + list->entries.size());
        for (i = 0; i < count; ++i) {
            int material = CreateNewMaterial();
            if (material == -1)
                material = defaultMaterial;
            list->AddMaterial(materialNames[i], material);
        }
        if (!names || names->empty()) {
            int found = iff.seekFirstChunk("TXTR", 0);
            while (found) {
                ++textureTotal;
                iff.exitChunk();
                found = iff.seekNextChunk("TXTR", 0);
            }
            found = iff.seekFirstChunk("TXTR", 0);
            int n = 0;
            while (found) {
                int length = iff.chunkLength();
                iff.read(file, length);
                file[length] = 0;
                _g_Game->GetDataFileName(file, path);
                textureNumbers[n++] = LoadTexture(path, resource, 1);
                iff.exitChunk();
                found = iff.seekNextChunk("TXTR", 0);
            }
        } else {
            textureTotal = names->size();
            for (i = 0; i < textureTotal; ++i)
                textureNumbers[i] = LoadTexture((*names)[i]->c_str(), resource, 1);
        }
        if (iff.seekFirstChunk("LIVO", 0)) {
            uint length;
            iff.read(&length, 1);
            iff.read(file, length);
            file[length] = 0;
            iff.exitChunk();
        }
        for (i = 0; i < count; ++i) {
            int index = list->GetMaterial(i);
            if (index != defaultMaterial) {
                CBaseMaterial* material = materials[index];
                if (x_strstr(materialNames[i], DISWATER))
                    staticDistortion = GetStaticDistortionWaterSUID();
                material->Load(iff, i, textureTotal, textureNumbers, type);
                if (x_strstr(materialNames[i], DISWATER)) {
                    material->stages[0]->stages[1].wrapU = 1;
                    material->stages[0]->stages[1].wrapV = 1;
                }
                staticDistortion = 0;
                // Use an equal material that is already loaded.
                int same;
                for (same = 0; same < materialCount; ++same) {
                    if (same != index && materials[same] && *materials[same] == *material)
                        break;
                }
                if (same != materialCount) {
                    list->SetMaterial(i, same);
                    materials[same]->AddReference();
                    KillMaterial(index);
                }
            }
        }
        if (list && timers) {
            int total = list->entries.size();
            timers->reserve(total + timers->size());
            for (i = 0; i < total; ++i) {
                CAnimTimer* timer = 0;
                CBaseMaterial* material = materials[list->GetMaterial(i)];
                if (material && (material->flags & 256)) {
                    list->SetFlag(i, 1);
                    for (int j = 0; !timer && j < material->stageCount; ++j) {
                        CBaseRenderStage* stage = material->stages[j];
                        for (int k = 0; !timer && k < stage->stageCount; ++k) {
                            CBaseTexture* texture = textures[stage->stages[k].texture];
                            if (texture && texture->bitmapCount > 1)
                                timer = new CAnimTimer(*texture->timer);
                        }
                    }
                }
                timers->push_back(timer);
            }
        }
    }
    SMEM_StackPopToMarker();
}

// 0x800736D4 (1140 bytes)
int CMaterialManager::LoadImageFile(const char* path, int blendMode, int* width, int* height) {
    int texture = LoadTexture(path, 0, 1);
    if (texture == -1)
        return defaultMaterial;
    ReferenceTexture(texture);
    int material = CreateNewMaterial();
    if (material == -1) {
        DeleteTexture(texture);
        return defaultMaterial;
    }
    materials[material]->SetDefault();
    materials[material]->stages[0]->SetTextureIndex(0, texture);
    materials[material]->stages[0]->shader = blendMode;
    if (x_strstr(path, UV) && x_strlen(path) <= 250) {
        char file[256];
        char rest[256];
        x_strcpy(file, path);
        char* last = file;
        char* next = file;
        do {
            last = next;
            next = x_strstr(last + 1, UV);
        } while (next);
        x_strcpy(rest, last + 4);
        x_strcpy(last, UVA);
        x_strcat(last, rest);
        x_strcpy(rest, file);
        x_strcat(rest, "x");
        if (FileExists(rest)) {
            materials[material]->stages[0]->SetStageCount(2);
            int second = LoadTexture(file, 0, 1);
            ReferenceTexture(second);
            materials[material]->stages[0]->SetTextureIndex(1, second);
        }
    }
    if (width || height) {
        x_bitmap* bitmap = textures[materials[material]->stages[0]->stages[0].texture]->ReadyBitmap(0);
        if (width)
            *width = bitmap ? bitmap->Width() : 0;
        if (height)
            *height = bitmap ? bitmap->Height() : 0;
    }
    return material;
}

// 0x80073B48 (304 bytes)
void CMaterialManager::DeferredBegin(const CDeferredRenderBase* renderer, int material) {
    if (material < 0)
        material = defaultMaterial;
    if (clientCount >= clients.size()) {
        CDeferredClient empty;
        clients.resize(clients.size() * 2, empty);
    }
    client = &clients[clientCount++];
    client->Begin(renderer);
    clientMaterial = material;
}

// 0x80073C78 (536 bytes)
void CMaterialManager::DeferredEnd() {
    CBaseMaterial* material = materials[clientMaterial];
    if (client->alpha >= 0.003921569f && material->HasFlag(2048)) {
        CDeferredClient** list;
        if (!material->HasBlendMode(2) && !material->HasBlendMode(1) && client->alpha >= 1.0f && !(client->flags & 2)) {
            CDeferredClient** first = &material->opaqueClients;
            if (!*first) {
                CBaseMaterial** place = &opaqueMaterials;
                int key = material->sortKey;
                while (*place && (*place)->sortKey < key)
                    place = &(*place)->nextOpaque;
                material->nextOpaque = *place;
                *place = material;
            }
            list = first;
        } else {
            CDeferredClient** first = &material->transparentClients;
            if (!*first) {
                CBaseMaterial** place = &transparentMaterials;
                int key = material->sortKey;
                while (*place && (*place)->sortKey < key)
                    place = &(*place)->nextTransparent;
                material->nextTransparent = *place;
                *place = material;
            }
            if (material->blendMode == 1 && client->alpha >= 1.0f)
                client->unknown16 = 1;
            list = first;
            minimumOrder = x_min(minimumOrder, client->order);
        }
        CDeferredClient* next = *list;
        while (next && next->order < client->order) {
            list = &next->next;
            next = *list;
        }
        client->next = *list;
        *list = client;
    } else
        clientCount = x_max(0, clientCount - 1);
    client = 0;
    clientMaterial = -1;
}

// Constants of functions that the original linker removed; nothing reads them. The string is a debug message of a shared header.
extern const double lbl_80260C18 = 4503601774854144.0;  // 0x4330000080000000: conversion of an int
extern const char lbl_80260C20[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_80260C48[] = "rb";
extern const float lbl_80260C4C[5] = { 1.0f, 0.0f, 1.0f, 0.0f, 1.0f };
// CBaseMaterial::Initialize reads the first of these. They have a name, because nothing reads the second and the compiler would leave it out.
extern const float s_opaqueAlpha[2] __asm__("lbl_80260C60") = { 1.0f, 0.0f };

// 0x80073E90 (292 bytes)
x_bitmap* CMaterialManager::GetTextureFromMaterial(int material, int stage, int i) const {
    x_bitmap* bitmap = 0;
    if (material >= 0) {
        int texture = materials[material]->stages[stage]->GetTextureIndex(i);
        if (texture >= 0 && texture < textureCount && textures[texture])
            bitmap = textures[texture]->ReadyBitmap(0);
    }
    return bitmap;
}

// 0x80073FB4 (304 bytes)
int CMaterialManager::LoadTexture(const char* path, CMeshResource* resource, int mode) {
    int slot = FindTextureSlot(path);
    if (slot >= 0) {
        if (!textures[slot]) {
            int kind = mode;
            textures[slot] = CreateNewTexture(resource);
            int length = x_strlen(path);
            if (length > 4) {
                const char* extension = &path[length - 3];
                if (x_strcmp(extension, ATL) == 0)
                    kind = 2;
                if (x_strcmp(extension, TTF) == 0)
                    kind = 2;
            }
            if (!textures[slot]->Load(path, kind)) {
                delete textures[slot];
                textures[slot] = 0;
                slot = -1;
            }
        }
    } else
        slot = -1;
    return slot;
}

// 0x800740E4 (224 bytes)
int CMaterialManager::AllocRenderTargetTexture() {
    int slot = FindTextureSlot();
    textures[slot] = new CRenderTargetTexture;
    return slot;
}

// 0x800741C4 (184 bytes)
void CMaterialManager::DeleteShader(int shader) { if (shader >= 0) KillShader(shader, shaders); }

// 0x8007427C (184 bytes)
void CMaterialManager::DeleteShadowedShader(int shader) { if (shader >= 0) KillShader(shader, casterShaders); }

// 0x80074334 (184 bytes)
void CMaterialManager::DeleteCasterShader(int shader) { if (shader >= 0) KillShader(shader, shadowedShaders); }

// 0x800743EC (412 bytes)
int CMaterialManager::AllTexturesLoaded(CMaterialList* list) {
    uint count = list->entries.size();
    for (uint i = 0; i < count; ++i) {
        CBaseMaterial* material = materials[list->GetMaterial(i)];
        if (material && material->stageCount > 0) {
            for (int j = 0; j < material->stageCount; ++j) {
                CBaseRenderStage* stage = material->stages[j];
                for (int k = 0; k < stage->stageCount; ++k) {
                    CBaseTexture* texture = textures[stage->stages[k].texture];
                    if (texture && !texture->IsLoaded())
                        return 0;
                }
            }
        }
    }
    return 1;
}

// The inline functions that the source file only calls.

// 0x80074678 (184 bytes)
inline x_bitmap* CBaseTexture::Bitmap(int index) { return ReadyBitmap(index); }

// 0x80074730 (112 bytes)
inline void CBaseTexture::CreateTimer(float rate, int flags) {
    timer = new CAnimTimer;
    timer->SetFrameCount(bitmapCount);
    timer->SetRate(rate);
    timer->flags = flags;
}

// 0x800747A0 (100 bytes)
inline CRenderTargetTexture::~CRenderTargetTexture() {
    if (bitmaps)
        VRAM_UnRegisterRenderTarget(*bitmaps);
}

// 0x80074804 (52 bytes)
inline CBaseRenderStage::CBaseRenderStage() {
    shader = -1;
    casterShader = -1;
    shadowedShader = -1;
    stageCount = 0;
    stages = 0;
}

// 0x80074838 (192 bytes)
inline CBaseRenderStage::~CBaseRenderStage() {
    for (int i = 0; i < stageCount; ++i)
        _g_pMaterialManager->DeleteTexture(stages[i].texture);
    delete[] stages;
    _g_pMaterialManager->DeleteShader(shader);
    _g_pMaterialManager->DeleteShadowedShader(casterShader);
    _g_pMaterialManager->DeleteCasterShader(shadowedShader);
}

// 0x800748F8 (168 bytes)
inline bool CBaseRenderStage::operator==(const CBaseRenderStage& other) const {
    if (shader != other.shader || *(int*)&casterShader != *(int*)&other.casterShader || stageCount != other.stageCount)
        return false;
    for (int i = 0; i < stageCount; ++i) {
        if (!(stages[i] == other.stages[i]))
            return false;
    }
    return true;
}

// 0x800749A0 (128 bytes)
extern "C" void fill_PP16CBaseRenderStage_P16CBaseRenderStage___5x_stdFPP16CBaseRenderStagePP16CBaseRenderStageRCP16CBaseRenderStage(CBaseRenderStage** first, CBaseRenderStage** last, CBaseRenderStage* const& value);   // x_std::fill
inline CBaseMaterial::CBaseMaterial(int id_) {
    sortKey = 0;
    killTime = -1;
    id = id_;
    references = 1;
    nextOpaque = 0;
    opaqueClients = 0;
    nextTransparent = 0;
    transparentClients = 0;
    fill_PP16CBaseRenderStage_P16CBaseRenderStage___5x_stdFPP16CBaseRenderStagePP16CBaseRenderStageRCP16CBaseRenderStage(stages, stages + 4, 0);
    Initialize();
}

// 0x80074A20 (152 bytes)
inline CBaseMaterial::~CBaseMaterial() {
    DeleteAll(stages, stages + stageCount);
}

// 0x80074AB8 (60 bytes)
// The original sets stageCount twice: the PS2 version of this function has both stores, in this order.
inline void CBaseMaterial::Initialize() {
    type = 1;
    stageCount = 0;
    flags = 2048;
    alpha = lbl_80260C60[0];  // 1.0f
    blendMode = 0;
    stageCount = 0;
    nextOpaque = 0;
    opaqueClients = 0;
    nextTransparent = 0;
    transparentClients = 0;
}

// 0x80074AF4 (200 bytes)
inline bool CBaseMaterial::operator==(const CBaseMaterial& other) const {
    if (*(const int*)&type != *(const int*)&other.type || flags != other.flags || alpha != other.alpha || stageCount != other.stageCount)
        return false;
    for (int i = 0; i < stageCount; ++i) {
        if (!(*stages[i] == *other.stages[i]))
            return false;
    }
    return true;
}

// 0x80074BBC (216 bytes)
inline void CBaseMaterial::SetTextureIndex(int stage, int i, int texture) { stages[stage]->SetTextureIndex(i, texture); }

// 0x80074C94 (12 bytes)
inline void CBaseMaterial::ComputeSortKey() { sortKey = 0; }

// The manager's inline functions.

// 0x80074CA0 (212 bytes)
inline CMaterialManager::~CMaterialManager() {
    DeleteAll(materials, materials + materialCount);
}

// 0x80074D74 (84 bytes)
inline void CMaterialManager::FinishInitialization() {
    _g_Game->GetRenderSettings(settings);
    SetupDefaultMaterial();
}

// 0x80074DC8 (168 bytes)
inline void CMaterialManager::SetupDefaultMaterial() {
    char path[264];
    _g_Game->GetDataFileName(&lbl_80260BB8[0], path);
    defaultMaterial = -1;
    defaultMaterial = LoadImageFile(path, 0, 0);
    CBaseMaterial* material = materials[defaultMaterial];
    defaultTexture = material->Stage(0)->GetTextureIndex(0);
}

// 0x80074E70 (36 bytes)
inline void CMaterialManager::Update() { FlushMaterialsMarkedAsKilled(0); }

// 0x80074E94 (44 bytes)
inline int CMaterialManager::LoadImageFile(const char* path, int* width, int* height) { return LoadImageFile(path, -1, width, height); }

// 0x80074EC0 (272 bytes)
inline void CMaterialManager::ActivateMaterial(int index, int stage, float time, const CAnimTimer* timer) {
    if (index >= 0 && index < materialCount) {
        CBaseMaterial* material = materials[index];
        CBaseRenderStage* renderStage = material->stages[stage];
        int oldCount = activeStageCount;
        CBaseTextureStage* textureStages = renderStage->stages;
        int count = renderStage->stageCount;
        if (oldCount > 3)
            oldCount = 3;
        int blend = material->HasFlag(128);
        int i;
        for (i = 0; i < count; ++i)
            ActivateTexture(textureStages[i].texture, i, time, timer, blend);
        for (; i < oldCount; ++i)
            VRAM_DeactivateStage__Fi(i);
        activeStageCount = count;
        material->Activate(stage, time, timer);
    }
}

// 0x80074FD0 (252 bytes)
inline void CMaterialManager::UpdateMaterial(int index, int stage, float time, const CAnimTimer* timer) {
    if (index >= 0 && index < materialCount) {
        CBaseMaterial* material = materials[index];
        CBaseTextureStage* textureStages = material->stages[stage]->stages;
        int blend = material->HasFlag(128);
        for (int i = 0; i < activeStageCount; ++i) {
            int texture = textureStages[i].texture;
            if (texture >= 0 && textures[texture] && textures[texture]->bitmapCount > 1)
                textures[texture]->Activate(i, time, timer, blend);
        }
    }
}

// 0x800750CC (48 bytes)
inline void CMaterialManager::DeferredPreRender() {
    client = 0;
    clientCount = 0;
    clientMaterial = -1;
    matrixCount = 0;
    opaqueMaterials = 0;
    transparentMaterials = 0;
    minimumOrder = 0x7FFFFFFF;
}

// 0x800750FC (108 bytes)
inline int CMaterialManager::DeferredAllocMatrices(int count) {
    int first = matrixCount;
    if (first + count > matrices.size()) {
        matrix4 matrix;
        matrices.resize(matrices.size() * 2, matrix);
    }
    matrixCount += count;
    return first;
}

// 0x80075168 (4 bytes)
inline void CMaterialManager::DeferredRender(int, int) {}

// 0x8007516C (156 bytes)
inline CBaseTexture* CMaterialManager::GetBaseTextureFromMaterial(int material, int stage, int i) const {
    CBaseTexture* texture = 0;
    if (material >= 0 && materials[material] && stage >= 0 && stage < materials[material]->stageCount) {
        int index = materials[material]->stages[stage]->GetTextureIndex(i);
        if (index >= 0 && index < textureCount)
            texture = textures[index];
    }
    return texture;
}

// 0x80075208 (120 bytes)
inline CBaseTextureStage* CMaterialManager::GetBaseTextureStageFromMaterial(int material, int stage, int i) const {
    CBaseTextureStage* result = 0;
    if (material >= 0 && materials[material] && stage >= 0 && stage < materials[material]->stageCount)
        result = materials[material]->stages[stage]->TextureStage(i);
    return result;
}

// 0x80075280 (72 bytes)
inline CBaseRenderStage* CMaterialManager::GetBaseRenderStageFromMaterial(int material, int stage) const {
    CBaseRenderStage* result = 0;
    if (material >= 0 && materials[material] && stage >= 0 && stage < materials[material]->stageCount)
        result = materials[material]->stages[stage];
    return result;
}

// 0x800752C8 (116 bytes)
inline CBaseTexture* CMaterialManager::CreateNewTexture(CMeshResource* resource) { return new CBaseTexture(resource); }

// 0x8007533C (164 bytes)
inline int CMaterialManager::FindTextureSlot(const char* path) {
    int slot = -1;
    for (int i = 0; i < textureCount; ++i) {
        if (textures[i]) {
            if (textures[i]->name.compare(path) == 0)
                return i;
        } else if (slot == -1)
            slot = i;
    }
    if (slot == -1)
        slot = textureCount++;
    return slot;
}

// 0x800753E0 (72 bytes)
inline int CMaterialManager::FindTextureSlot() {
    for (int i = 0; i < textureCount; ++i) {
        if (!textures[i])
            return i;
    }
    int slot = textureCount;
    ++textureCount;
    return slot;
}

// 0x80075428 (248 bytes)
inline void CMaterialManager::ActivateTexture(int index, int stage, float time, const CAnimTimer* timer, int blend) {
    if (index >= 0) {
        if (textures[index])
            textures[index]->Activate(stage, time, timer, blend);
    } else
        GetBaseTextureFromMaterial(defaultMaterial, 0, 0)->Activate(stage, time, timer, blend);
}

// 0x80075520 (148 bytes)
inline void CMaterialManager::DeleteMaterial(int material) {
    if (material != -1 && material != defaultMaterial && materials[material]) {
        if (--materials[material]->references <= 0) {
            if (firstKilled == -1 || firstKilled > material)
                firstKilled = material;
            materials[material]->killTime = GetFrameCounter() + 1;
        }
    }
}

// 0x800755B4 (228 bytes)
inline void CMaterialManager::DeleteTexture(int texture) {
    if (texture >= 0 && textures[texture]) {
        if (--textures[texture]->references <= 0)
            KillTexture(texture);
    }
}

// 0x80075698 (40 bytes)
inline void CMaterialManager::ReferenceTexture(int texture) { textures[texture]->AddReference(); }

// 0x800756C0 (8 bytes)
inline int CMaterialManager::LoadShader(uint64, mesh_type) { return -1; }

// 0x800756C8 (4 bytes)
inline void CMaterialManager::OverrideShaderOnSkybox(int) {}

// 0x800756CC (8 bytes)
inline int CMaterialManager::LoadCasterShader(uint64, mesh_type) { return -1; }

// 0x800756D4 (8 bytes)
inline int CMaterialManager::LoadShadowedShader(uint64, mesh_type) { return -1; }

// 0x800756DC (8 bytes)
inline int CMaterialManager::Light(const matrix4*, mesh_type, vector4*, vector4*) { return 0; }

// 0x800756E4 (4 bytes)
inline void CMaterialManager::PreActivate() {}

// 0x800756E8 (4 bytes)
inline void CMaterialManager::PostActivate() {}

// 0x800756EC (12 bytes)
inline uint64 CMaterialManager::GetStaticDistortionWaterSUID() { return 0; }

// 0x800756F8 (4 bytes)
inline void CMaterialManager::HandleEndOfFrame() {}
