// CStreamingVideoManager: plays a film. Retail text 0x800842C8..0x8008459C.
// INFERRED: the file name, from the class.
#pragma implementation "streaming_video_manager.hpp"
#include "game/streaming_video_manager.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A4B40[2] __attribute__((aligned(8))) = {0, 0};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802629C0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802629EC[] = "OS HALTED in DebugHalt()\n";
}

class CGame {
public:
    void GetDataFileName(const char* name, char* result) const;
};
extern CGame* _g_Game;

extern "C" {
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CStreamingVideoManager* g_pStreamingVideoManager __attribute__((aligned(8))) = 0;  // the only one; 0 while no movie plays
}

// 0x800842C8
CStreamingVideoManager::CStreamingVideoManager() {
    m_volume = 1.0f;
    m_playbackMode = kFullScreen;
    m_presentMode = kPresentDefault;
    m_endFunction = 0;
    m_endObject = 0;
    m_isPlaying = 0;
    m_fileName[0] = 0;
    m_track = 0;
    m_state = 0;
    m_isPaused = 0;
}

// 0x80084310
CStreamingVideoManager::~CStreamingVideoManager() {}

// 0x80084344
int CStreamingVideoManager::Play(const char* fileName, float volume) {
    Stop();
    _g_Game->GetDataFileName(fileName, m_fileName);
    m_volume = volume;
    int isPlaying = PlatformPlay();
    m_isPaused = 0;
    m_isPlaying = isPlaying;
    return isPlaying;
}

// 0x800843C0
int CStreamingVideoManager::Stop() { return StopNow(); }

// 0x80084444: returns 0 when the film is over
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CStreamingVideoManager::Update() {
    int goesOn = 0;
    if (m_isPlaying != 0 && m_isPaused == 0) {
        goesOn = PlatformUpdate();
        if (goesOn == 0) goesOn = !StopNow();
    }
    return goesOn;
}

// 0x80084508
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CStreamingVideoManager::Pause() {
    m_isPaused = 1;
    PlatformPause();
}

// 0x80084544
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CStreamingVideoManager::Resume() {
    m_isPaused = 0;
    PlatformResume();
}

// 0x80084580
void CStreamingVideoManager::SetPlaybackMode(PlaybackModes mode) { m_playbackMode = mode; }
// 0x80084588
void CStreamingVideoManager::SetPresentMode(PresentModes mode) { m_presentMode = mode; }
// 0x80084590
void CStreamingVideoManager::BeginRender() {}
// 0x80084594
void CStreamingVideoManager::EndRender() {}
// 0x80084598
void CStreamingVideoManager::PreGameRender() {}
