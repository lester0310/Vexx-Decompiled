struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C1B4; // 0.01f
extern const float lbl_8027C1B8; // 0.0f
extern const float lbl_8027C1BC; // 0.5f

int PointIsWithinSameFluidRegionAsPlayer__13CPlayerObjectCFRC7vector3(void* self, const Vec3* pt);
void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const Vec3* pt);

static inline int InWater(char* self, const Vec3* pt) {
    int res = 0;
    if (PointIsWithinSameFluidRegionAsPlayer__13CPlayerObjectCFRC7vector3(self, pt) != 0) res = 1;
    else if (FluidRegionContaining__6CLevelCFRC7vector3(*(void**)(self + 0x58), pt) != 0) res = 1;
    return res;
}

int ApproximateNearbyWaterSurface__13CPlayerObjectCFRfRCf(char* self, float* outHeight, const float* range) {
    struct {
        Vec3 p1;  // 8(r1)
        int pad0;
        Vec3 p2;  // 24(r1)
        int pad1;
        Vec3 mid; // 40(r1)
        int pad2[2];
    } loc;

    loc.p1 = *(const Vec3*)(self + 0x48);
    loc.p2 = loc.p1;

    int found = 0;
    int dir;
    int endIn;
    if (InWater(self, &loc.p1) != 0) {
        loc.p2.y += *range;
        dir = 1;
        endIn = InWater(self, &loc.p2);
    } else {
        loc.p2.y -= *range;
        dir = 0;
        endIn = InWater(self, &loc.p2);
    }
    int bracketed = 0;
    if ((dir != 0 && endIn == 0) || (dir == 0 && endIn != 0))
        bracketed = 1;

    loc.mid = *(const Vec3*)(self + 0x48);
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
                    if (InWater(self, &loc.mid) != 0) {
                        loc.p1 = loc.mid;
                    } else {
                        loc.p2 = loc.mid;
                    }
                } else {
                    if (InWater(self, &loc.mid) != 0) {
                        loc.p2 = loc.mid;
                    } else {
                        loc.p1 = loc.mid;
                    }
                }
            }
        } while (done == 0);

        *outHeight = loc.p1.y;
        found = 1;
    }

    return found;
}
}
