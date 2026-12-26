// Vexx (GJXP51): the movie manager of the GameCube and GC_MPEG, its layer above the THP player
// Range: 0x80204DF8 - 0x802059C8. Owns .rodata 0x80289378-0x80289698.
// A source file of its own in the original: its constants begin with the strings of the shared headers. The file name is INFERRED.
#include "game/enemies_world_combat_tail_types.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
// enemies_world_combat_tail_types.hpp says what each of these is
int s_MPEGInitialized __attribute__((aligned(8))) = 0;
int s_MovieLoaded = 0;
int s_MovieX = 0;
int s_MovieY = 0;
uint s_MovieBufferSize = 0;
char* s_pMovieBuffer = 0;
int s_DrawResult = 0;
int s_StartMovieSound = 0;
int s_FrameRetrace = 0;
int lbl_802A7FC4 = 0;
int s_MovieVolume = 127;
int s_SetVolumePending = 0;
int s_MovieWidth = 0;
int s_MovieHeight = 0;

// The layer above the THP player. The texts of the game name it; the names of its two records are INFERRED.
struct GC_MPEG {
    static THPVideoInfo s_VideoInfo;
    static THPAudioInfo s_AudioInfo;
};
THPVideoInfo GC_MPEG::s_VideoInfo;
THPAudioInfo GC_MPEG::s_AudioInfo;

// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern "C" {
extern const char lbl_80289378[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802893A4[] = "OS HALTED in DebugHalt()\n";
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
        MPEG_SetAudioTrack__Fi(track);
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
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPS2StreamingVideoManager::PlatformPause() {
    paused = 1;
    return loaded;
}

// 0x8020538C (16 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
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
// Name INFERRED (not recovered): describes what the code does.
void MPEG_Init() {
    if (s_MPEGInitialized == 0) {
        AIInit(0);
        THPPlayerInit(1);
        s_MPEGInitialized = 1;
        s_MovieLoaded = 0;
        s_MovieX = 0;
        s_MovieY = 0;
        s_MovieBufferSize = 0;
        s_pMovieBuffer = 0;
        s_DrawResult = 0;
        s_StartMovieSound = 0;
        s_FrameRetrace = 0;
        lbl_802A7FC4 = 0;
        s_MovieVolume = 127;
        s_SetVolumePending = 0;
        s_MovieWidth = 0;
        s_MovieHeight = 0;
        VIDEO_GC_EnableTextureCopyFiltering(0);
    }
}

extern "C" {
extern const char lbl_80289508[] = "GC_MPEG::Remove()...";
extern const char lbl_80289520[] = "done\n";
}

// 0x802054EC (460 bytes)
// Name INFERRED (not recovered): describes what the code does.
int MPEG_Load(const char* name) {
    if (s_MPEGInitialized == 1) {
        if (s_MovieLoaded == 1)
            MPEG_Unload();
        if (s_MovieLoaded == 0) {
            x_printf("GC_MPEG::Load('%s')\n", name);
            if (!THPPlayerOpen(name)) {
                x_printf("GC_MPEG::Load('%s'): File not found\n", name);
                return 0;
            }
            THPPlayerGetVideoInfo(&GC_MPEG::s_VideoInfo);
            THPPlayerGetAudioInfo(&GC_MPEG::s_AudioInfo);
            s_MovieBufferSize = THPPlayerMemorySize();
            s_pMovieBuffer = new char[s_MovieBufferSize];
            if (!s_pMovieBuffer) {
                x_printf("GC_MPEG::Load('%s'): Workspace allocation of (%ik) failed\n", name, s_MovieBufferSize >> 10);
                THPPlayerStop();
                THPPlayerClose();
                return 0;
            }
            THPPlayerSetBuffer((u8*)s_pMovieBuffer);
            if (!THPPlayerPreload(0)) {
                x_printf("GC_MPEG::Load('%s'): Preload failed\n", name);
                THPPlayerStop();
                THPPlayerClose();
                delete[] s_pMovieBuffer;
                s_pMovieBuffer = 0;
                return 0;
            }
            s_StartMovieSound = 1;
            s_SetVolumePending = 0;
            s_MovieLoaded = 1;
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
// Name INFERRED (not recovered): describes what the code does.
int MPEG_Frame() {
    if (s_MPEGInitialized == 1) {
        s_FrameRetrace = VIGetRetraceCount();
        GXRenderModeObj* mode = VIDEO_GetRenderMode();
        if (s_MovieWidth != 0)
            s_DrawResult = THPPlayerDraw(mode, s_MovieX, s_MovieY, s_MovieWidth, s_MovieHeight);
        else
            s_DrawResult = THPPlayerDraw(mode, s_MovieX, s_MovieY, GC_MPEG::s_VideoInfo.width, GC_MPEG::s_VideoInfo.height);
        if (s_SetVolumePending == 1) {
            MPEG_SetVolume(s_MovieVolume);
            s_SetVolumePending = 0;
        }
        if (s_StartMovieSound == 1) {
            THPPlayerStartSound();
            s_StartMovieSound = 0;
            s_SetVolumePending = 1;
        }
        while ((int)VIGetRetraceCount() < s_FrameRetrace + 1)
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
// Name INFERRED (not recovered): describes what the code does.
void MPEG_Remove() {
    if (s_MPEGInitialized == 1) {
        MPEG_Unload();
        x_printf(&lbl_80289508[0]);
        THPPlayerQuit();
        x_printf(&lbl_80289520[0]);
        VIDEO_GC_EnableTextureCopyFiltering(1);
        s_MPEGInitialized = 0;
    }
}

// 0x80205870 (144 bytes)
// Name INFERRED (not recovered): describes what the code does.
void MPEG_Unload() {
    if (s_MPEGInitialized == 1 && s_MovieLoaded == 1) {
        x_printf(&lbl_80289638[0]);
        THPPlayerStopSound();
        THPPlayerStop();
        THPPlayerClose();
        delete[] s_pMovieBuffer;
        s_pMovieBuffer = 0;
        x_printf(&lbl_80289520[0]);
        s_MovieLoaded = 0;
    }
}

// 0x80205900 (12 bytes)
// Name INFERRED (not recovered): describes what the code does.
extern "C" void MPEG_SetAudioTrack__Fi(int track) { lbl_802A7FC4 = track; }

// 0x8020590C (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
void MPEG_GetSize(int* width, int* height) {
    if (s_MPEGInitialized == 1) {
        *width = GC_MPEG::s_VideoInfo.width;
        *height = GC_MPEG::s_VideoInfo.height;
        return;
    }
    *width = 0;
    *height = 0;
}

// 0x80205948 (36 bytes)
// Name INFERRED (not recovered): describes what the code does.
void MPEG_SetPosition(int x, int y) {
    if (s_MPEGInitialized != 1)
        return;
    s_MovieX = x;
    s_MovieY = y;
}

// 0x8020596C (72 bytes)
// Name INFERRED (not recovered): describes what the code does.
void MPEG_SetVolume(int volume) {
    if (s_MPEGInitialized == 1) {
        THPPlayerSetVolume(volume, 0);
        s_MovieVolume = volume;
    }
}

// 0x802059B4 (20 bytes)
void MPEG_SetOrigin(int x, int y) {
    s_MovieWidth = x;
    s_MovieHeight = y;
}
