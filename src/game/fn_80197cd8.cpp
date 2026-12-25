#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CEF8;
extern const float lbl_8027CEFC;

}

typedef void (*VFn)(void*, int);
struct Entry {
    short delta;
    short pad;
    VFn fn;
};

void CPlayerObject::HandleNudge(unsigned int flags, float f) {
    char stack_pad[6];
    (void)stack_pad;
    CActor::HandleNudge(flags, f);

    char* vtable;
    int mode;
    if (flags & 1) {
        vtable = *(char**)(reinterpret_cast<char*>(this) + 0x260);
        mode = 100;
    } else if (flags & 2) {
        vtable = *(char**)(reinterpret_cast<char*>(this) + 0x260);
        mode = 101;
    } else {
        return;
    }
    // SetMode, with one call for both modes
    Entry* entry = (Entry*)(vtable + 0x260);
    entry->fn(reinterpret_cast<char*>(this) + entry->delta, mode);

    m_airControlLockoutTime = f;
    const float* pA = &lbl_8027CEF8;
    float val = *pA;
    if (f == val) val = lbl_8027CEFC;
    m_airControl = val;
    CLevel* r9 = m_level;
    m_touchFrame = r9->m_frame;
}
