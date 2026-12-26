#ifndef GAME_RENDER_COUNTER_HPP
#define GAME_RENDER_COUNTER_HPP
// CRenderCounter: counts what is drawn in a frame. Class and method names are from the PS2 build; member names are descriptive.
class CRenderCounter {
public:
    CRenderCounter();
    void operator+=(int count);

    int unknown0[2];
    int m_count;  // 8: of the frame that is drawn now
    int unknown12[2];
};

#endif
