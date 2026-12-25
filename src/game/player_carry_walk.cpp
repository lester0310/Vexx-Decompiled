

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C1B4; // 0.01f
extern const float lbl_8027C1B8; // 0.0f
extern const float lbl_8027C1BC; // 0.5f

void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const vector3* pt);

static inline int InWater(const CPlayerObject* self, const vector3* pt) {
    int res = 0;
    if (self->PointIsWithinSameFluidRegionAsPlayer(*pt) != 0) res = 1;
    else if (FluidRegionContaining__6CLevelCFRC7vector3(self->m_level, pt) != 0) res = 1;
    return res;
}

}

struct WaterProbe {
    vector3 p1;  // 8(r1)
    int pad0;
    vector3 p2;  // 24(r1)
    int pad1;
    vector3 mid; // 40(r1)
    int pad2[2];
};

int CPlayerObject::ApproximateNearbyWaterSurface(float& outHeight, const float& range) const {
    WaterProbe loc;

    loc.p1 = m_position;
    loc.p2 = loc.p1;

    int found = 0;
    int dir;
    int endIn;
    if (InWater(this, &loc.p1) != 0) {
        loc.p2.y += range;
        dir = 1;
        endIn = InWater(this, &loc.p2);
    } else {
        loc.p2.y -= range;
        dir = 0;
        endIn = InWater(this, &loc.p2);
    }
    int bracketed = 0;
    if ((dir != 0 && endIn == 0) || (dir == 0 && endIn != 0))
        bracketed = 1;

    loc.mid = m_position;
    if (bracketed != 0) {
        float half = lbl_8027C1BC;
        int done = 0;
        do {
            float diff = loc.p1.y - loc.p2.y;
            float absDiff = (diff < lbl_8027C1B8) ? -diff : diff;
            if (absDiff < lbl_8027C1B4) {
                done = 1;
            } else {
                loc.mid.y = diff * half + loc.p2.y;
                if (dir != 0) {
                    if (InWater(this, &loc.mid) != 0) {
                        loc.p1 = loc.mid;
                    } else {
                        loc.p2 = loc.mid;
                    }
                } else {
                    if (InWater(this, &loc.mid) != 0) {
                        loc.p2 = loc.mid;
                    } else {
                        loc.p1 = loc.mid;
                    }
                }
            }
        } while (done == 0);

        outHeight = loc.p1.y;
        found = 1;
    }

    return found;
}
