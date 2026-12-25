// Vexx (GJXP51): the sorted triangles of the alpha manager and the movie player of the GameCube
// Range: 0x8020492C - 0x80207978. At least two source files of the original: the strings of the shared headers stand at 0x80289300 and 0x80289378.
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
