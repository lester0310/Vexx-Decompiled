// MATCHED: 72/72 instructions (288 bytes)
// NOTES: the null-test pointer copy needs a distinct pseudo born after the
// loaded pointer and the first temporary, then an invalidation before the
// second guarded load and a late touch: `q = 0; q = p; ... q = node2;
// load via p; q = node1;`. Declaring `p11` before `p`/`node1` or dropping the
// invalidation/touch coalesces the copy and drops the retail `mr r11,r9`.

#include "game/player.hpp"

extern "C" {
void fn_800D6328(void* player, int action);
void fn_800D62F0(void* player, int action);

}

void CPlayerObject::UpdateHeadTracking(float) {
    fn_800D6328(this, 4);
    fn_800D6328(this, 3);

    int type = 0;
    CActorMode* p144 = m_mode.Get();
    if (p144 != 0) {
        type = p144->m_current;
    }
    if (type == 0x1A) {
        fn_800D6328(this, 2);
    } else {
        fn_800D62F0(this, 2);
    }

    CActorMode* p = m_mode.Get();
    void* node1 = 0;
    void* p11 = 0;
    p11 = p;
    bool isNull = (p == 0);
    if (!isNull) {
        node1 = *(void**)((char*)p11 + 0xC);
    }
    if (node1 != 0) {
        void* node2 = 0;
        p11 = node2;
        if (!isNull) {
            node2 = *(void**)((char*)p + 0xC);
        }
        p11 = node1;
        int flag1 = 1;
        if ((*(int*)((char*)node2 + 0xC) & 8) == 0) {
            flag1 = 0;
        }
        if (flag1) {
            if (m_interests.m_isActive != 0) {
                int flag2 = 1;
                if ((m_settings & 0x02000000) == 0) {
                    flag2 = 0;
                }
                if (flag2) {
                    fn_800D6328(this, 9);
                    fn_800D6328(this, 0xA);
                    return;
                }
            }
        }
    }
    fn_800D62F0(this, 9);
    fn_800D62F0(this, 0xA);
}
