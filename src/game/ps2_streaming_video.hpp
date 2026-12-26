#ifndef GAME_PS2_STREAMING_VIDEO_HPP
#define GAME_PS2_STREAMING_VIDEO_HPP
// CPS2StreamingVideoManager: plays the videos on the GameCube
// In a header of its own, without #pragma interface: so the compiler makes the method table in the file of the class.
// Included by enemies_world_combat_tail_types.hpp, which has the base classes.

class CPS2StreamingVideoManager : public CStreamingVideoManager {
public:
    int loaded;                             // 304
    int paused;                             // 308
    int ended;                              // 312

    CPS2StreamingVideoManager();
    virtual ~CPS2StreamingVideoManager();
    virtual void SetPresentMode(int mode);
    virtual void PreRender();
    virtual void PostRender();
    virtual void PreGameRender();
    virtual int PlatformPlay();
    virtual int PlatformStop();
    virtual int PlatformUpdate();
    virtual int PlatformPause();
    virtual int PlatformResume();
};
#endif
