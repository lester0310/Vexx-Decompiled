struct vector3 {
    float x;
    float y;
    float z;
    vector3() {}
};

extern "C" {
int ActorProximityAllowsActivation__13CPlayerObjectCFRC6CActor(void*);

int CanCarryActor__13CPlayerObjectFRC6CActor(char* r3, char* r4) {
    vector3 v = *(vector3*)(r4 + 72);
    vector3* pv = &v;
    vector3* r3_pos = (vector3*)(r3 + 72);
    v.x -= r3_pos->x;
    pv->y -= r3_pos->y;
    pv->z -= r3_pos->z;
    int b1 = 1;
    if ((*(int*)(r4 + 56) & 1) == 0) b1 = 0;
    if (b1 != 0) {
        int b2 = 0;
        int b3 = 1;
        if ((*(int*)(r3 + 64) & 128) == 0) b3 = 0;
        if (b3 != 0) {
            if (r3[46] != 0) {
                int b4 = 1;
                if (*(int*)(r3 + 164) == 0) b4 = 0;
                if (b4 != 0) {
                    b2 = 1;
                }
            }
        }
        if (b2 != 0) {
            int b5 = 1;
            if ((*(int*)(r4 + 64) & 0x00100000) == 0) b5 = 0;
            if (b5 != 0) {
                if (ActorProximityAllowsActivation__13CPlayerObjectCFRC6CActor(r3) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
}
