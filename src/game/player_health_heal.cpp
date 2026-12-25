struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C28C;
extern const float lbl_802A7AD8;

int CheckForDropFromWall__13CPlayerObjectFv(void*);
int DoClimbingLeap__12CPlayerClimbFv(void*);
void SetClimbingMode__12CPlayerClimbFv(void*);
void GetPositionBetweenClimbers__13CPlayerObjectFv(Vec3*, void*);
int MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(void*, const Vec3*, float);
void OrientPlayerOnCliff(void*);

void ClimbIdleAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (CheckForDropFromWall__13CPlayerObjectFv(self)) return;

    Vec3 input;
    Vec3* p = &input;
    float zero = 0.0f;
    input.x = zero;
    p->y = zero;
    p->z = zero;
    char* part = self + 3944;
    if (DoClimbingLeap__12CPlayerClimbFv(part) == 1) return;
    char* mode = *(char**)(self + 324);
    float time, tmp;
    if (mode) {
        tmp = *(float*)(mode + 16);
        time = tmp;
    } else {
        time = zero;
    }
    tmp = lbl_8027C28C;
    if (time < tmp) return;

    Vec3 dir;
    if (*(int*)(self + 2660) == 2) {
        dir = input;
        float z = 0.0f;
        int state;
        if (dir.x == z) {
            if (*(int*)(self + 2552)) {
                state = 0;
                *(int*)(self + 2660) = state;
                goto done;
            } else if (dir.y > z) {
                goto positive;
            } else {
                state = *(int*)(self + 2548);
                *(int*)(self + 2660) = state;
                goto done;
            }
        } else if (dir.y == z) {
            state = 0;
            if (!(dir.x < z)) state = 1;
            *(int*)(self + 2660) = state;
            goto done;
        } else if (dir.y < z) {
            state = *(int*)(self + 2548);
            *(int*)(self + 2660) = state;
            goto done;
        } else {
        positive:
            state = *(int*)(self + 2544);
        }
        *(int*)(self + 2660) = state;
    done:
        ;
    }

    SetClimbingMode__12CPlayerClimbFv(part);
    Vec3 position;
    GetPositionBetweenClimbers__13CPlayerObjectFv(&position, self);
    Vec3 copy;
    ((int*)&copy)[0] = ((int*)&position)[0];
    ((int*)&copy)[1] = ((int*)&position)[1];
    ((int*)&copy)[2] = ((int*)&position)[2];
    MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(self, &copy, lbl_802A7AD8);
    OrientPlayerOnCliff(self);
}
}
