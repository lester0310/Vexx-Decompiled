#ifndef GAME_STREAMING_VIDEO_MANAGER_HPP
#define GAME_STREAMING_VIDEO_MANAGER_HPP
// CStreamingVideoManager: plays a film. Each platform has a class of its own that derives from it. Class and function names are from the PS2
// build, unless a comment says otherwise. Member names are descriptive. StreamingVideoManager.cpp writes the method table.
#pragma interface

class CStreamingVideoManager {
public:
    enum PlaybackModes { kFullScreen, kOnMaterial };  // INFERRED: the names. A film on a screen in the level uses 1.
    enum PresentModes { kPresentDefault };            // INFERRED: the name

    CStreamingVideoManager();
    int Play(const char* fileName, float volume);
    int Stop();
    int Update();
    void Pause();   // INFERRED: the name
    void Resume();  // INFERRED: the name

    PlaybackModes m_playbackMode;  // 0
    PresentModes m_presentMode;    // 4
    void (*m_endFunction)(void* object);  // 8: is called when the film ends
    void* m_endObject;             // 12
    int m_isPlaying;               // 16
    int m_isPaused;                // 20
    float m_volume;                // 24
    char m_fileName[264];          // 28
    int m_track;                   // 292
    int m_state;                   // 296: CVideoActor draws the film only when it is 1
    // 300: the virtual functions, in the order of the method table (0x802AA408)

    virtual ~CStreamingVideoManager();                 // 1
    virtual void SetPlaybackMode(PlaybackModes mode);  // 2
    virtual void SetPresentMode(PresentModes mode);    // 3
    virtual void BeginRender();                        // 4
    virtual void EndRender();                          // 5
    virtual void PreGameRender();                      // 6
    virtual int PlatformPlay() = 0;                    // 7
    virtual int PlatformStop() = 0;                    // 8
    virtual int PlatformUpdate() = 0;                  // 9
    virtual void PlatformPause() = 0;                  // 10
    virtual void PlatformResume() = 0;                 // 11

private:
    int StopNow();  // INFERRED: the name
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "streaming_video_manager_inlines"
inline int CStreamingVideoManager::StopNow() {
    if (m_isPlaying != 0) {
        if (PlatformStop() != 0) {
            m_isPlaying = 0;
            m_isPaused = 0;
            if (m_endFunction != 0) m_endFunction(m_endObject);
        }
    }
    return m_isPlaying == 0;
}
#pragma interface

extern "C" CStreamingVideoManager* g_pStreamingVideoManager;

#endif
