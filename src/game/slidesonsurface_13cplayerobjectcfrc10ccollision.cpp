#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF98;
extern char* _g_JinxedGame;

}

int CPlayerObject::SlidesOnSurface(const CCollision& col) const {
    int r8 = 0;
    int ret = 0;
    int r10 = 0;
    int r0 = 0;

    CActorHealth* p512 = m_health.Get();
    if (p512 == 0 || p512->m_health <= lbl_8027CF98) {
        r0 = 1;
    }
    if (r0 == 0) {
        const char* p0 = *(const char* const*)(&col.m_face);
        if (p0 != 0 && (*(const unsigned char*)(p0 + 25) & 16) != 0) {
            r8 = 1;
        }

        const char* p80 = *(const char* const*)(&col.m_material);
        if (p80 != 0) {
            int r9 = 1;
            if ((*(const unsigned int*)(p80 + 12) & 8) == 0) {
                r9 = 0;
            }
            if (r9 != 0) {
                r10 = 1;
            }
        }

        if (*(const int*)(_g_JinxedGame + 336) != 0) {
            if (r10 != 0 || r8 != 0) {
                ret = 1;
            }
        }
    }
    return ret;
}
