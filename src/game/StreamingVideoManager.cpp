// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802629C0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802629EC[] = "OS HALTED in DebugHalt()\n";
}

// CStreamingVideoManager, retail text 0x800842C8..0x8008459C.
// INFERRED: the file name, from the class.
struct VideoVTableSlot {
    short delta;
    short pad;
    void* fn;
};

struct CStreamingVideoManagerData {
    int unk00;                      // 0x00
    int presentMode;                // 0x04
    void (*endCallback)(void*);     // 0x08
    void* callbackData;             // 0x0C
    int isPlaying;                  // 0x10
    int isPaused;                   // 0x14
    float volume;                   // 0x18
    char filename[264];             // 0x1C..0x123
    int unk124;                     // 0x124
    int unk128;                     // 0x128
    VideoVTableSlot* vtable;        // 0x12C -> sizeof == 0x130 (304)
};

extern "C" {
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CStreamingVideoManagerData* g_pStreamingVideoManager __attribute__((aligned(8))) = 0;  // the only one; 0 while no movie plays
extern void* _g_Game;
extern VideoVTableSlot __vt__22CStreamingVideoManager[];

void __builtin_delete(void*);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);

int Stop__22CStreamingVideoManagerFv(CStreamingVideoManagerData* self);
}

static inline int VideoCallBoolSlot(CStreamingVideoManagerData* self, int idx) {
    typedef int (*SlotFn)(void*);
    VideoVTableSlot* slot = &self->vtable[idx];
    return ((SlotFn)slot->fn)(reinterpret_cast<char*>(self) + slot->delta);
}

static inline void VideoCallVoidSlot(CStreamingVideoManagerData* self, int idx) {
    typedef void (*SlotFn)(void*);
    VideoVTableSlot* slot = &self->vtable[idx];
    ((SlotFn)slot->fn)(reinterpret_cast<char*>(self) + slot->delta);
}

static inline int VideoStopInline(CStreamingVideoManagerData* self) {
    if (self->isPlaying != 0) {
        if (VideoCallBoolSlot(self, 8) != 0) {
            self->isPlaying = 0;
            self->isPaused = 0;
            if (self->endCallback != 0)
                self->endCallback(self->callbackData);
        }
    }
    return self->isPlaying == 0;
}

extern "C" {

CStreamingVideoManagerData* __ct__22CStreamingVideoManagerFv(CStreamingVideoManagerData* self) {
    self->vtable = __vt__22CStreamingVideoManager;
    self->volume = 1.0f;
    self->unk00 = 0;
    self->presentMode = 0;
    self->endCallback = 0;
    self->callbackData = 0;
    self->isPlaying = 0;
    self->filename[0] = 0;
    self->unk124 = 0;
    self->unk128 = 0;
    self->isPaused = 0;
    return self;
}

void __dt__22CStreamingVideoManagerFv(CStreamingVideoManagerData* self, int flags) {
    self->vtable = __vt__22CStreamingVideoManager;
    if (flags & 1)
        __builtin_delete(self);
}

int Play__22CStreamingVideoManagerFPCcf(CStreamingVideoManagerData* self, const char* filename, float volume) {
    Stop__22CStreamingVideoManagerFv(self);
    GetDataFileName__5CGameCFPCcPc(_g_Game, filename, self->filename);
    self->volume = volume;
    int ok = VideoCallBoolSlot(self, 7);
    self->isPaused = 0;
    self->isPlaying = ok;
    return ok;
}

int Stop__22CStreamingVideoManagerFv(CStreamingVideoManagerData* self) {
    return VideoStopInline(self);
}

int fn_80084444(CStreamingVideoManagerData* self) {
    int ret = 0;
    if (self->isPlaying != 0 && self->isPaused == 0) {
        ret = VideoCallBoolSlot(self, 9);
        if (ret == 0)
            ret = !VideoStopInline(self);
    }
    return ret;
}

void fn_80084508(CStreamingVideoManagerData* self) {
    self->isPaused = 1;
    VideoCallVoidSlot(self, 10);
}

void fn_80084544(CStreamingVideoManagerData* self) {
    self->isPaused = 0;
    VideoCallVoidSlot(self, 11);
}

void SetPlaybackMode__22CStreamingVideoManagerFQ222CStreamingVideoManager13PlaybackModes(CStreamingVideoManagerData* self, int val) {
    self->unk00 = val;
}

void CStreamingVideoManager_SetPresentMode(CStreamingVideoManagerData* self, int mode) { self->presentMode = mode; }
void BeginRender__22CStreamingVideoManagerFv() {}
void EndRender__22CStreamingVideoManagerFv() {}
void PreGameRender__22CStreamingVideoManagerFv() {}

}

