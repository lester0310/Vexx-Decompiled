struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_8027A2F8;

float PoleTopExtent__13CPlayerObjectFP6CActor(void*, void*);
float DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(void*);
void SetPosition__6CActorFRC7vector3(void*, const Vec3&);
void AddPhysics__6CActorFv(void*);
float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(void*, void*);

void PoleSitSetup__13CPlayerObjectFR6CActor(char* p) {
    Vec3 pos;
    char* target = *(char**)(p + 0xA90);
    Vec3 temp;
    const int* src = (const int*)(target + 0x48);
    int tx = src[0];
    int ty = src[1];
    int tz = src[2];
    *(int*)&temp.x = tx;
    *(int*)&temp.y = ty;
    *(int*)&temp.z = tz;
    temp.y = PoleTopExtent__13CPlayerObjectFP6CActor(p, target);
    temp.y += DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(p);
    int px = *(int*)&temp.x;
    int py = *(int*)&temp.y;
    int pz = *(int*)&temp.z;
    *(int*)&pos.x = px;
    *(int*)&pos.y = py;
    *(int*)&pos.z = pz;
    SetPosition__6CActorFRC7vector3(p, pos);

    if (*(void**)(p + 0x114) == 0)
        AddPhysics__6CActorFv(p);
    float zero = lbl_8027A2F8;
    ((Vec3*)(*(char**)(p + 0x114) + 0x1C))->Zero(zero);
    ((Vec3*)(p + 0x11C))->Zero(zero);

    *(float*)(p + 0xABC) = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(p, *(void**)(p + 0xA90));
}
}