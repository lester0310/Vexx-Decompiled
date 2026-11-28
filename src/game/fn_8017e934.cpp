// Vexx (GJXP51) - Span Area 1: fn_8017e934
// Address: 0x8017E934 - 0x8017ED88 (size 0x454)
// Symbol: fn_8017E934 (fn_8017E934)

struct vector3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8027A748; // 1e+07f
extern const float lbl_8027A74C; // 0.0f
extern const float lbl_8027A750; // 3.14159f

int FollowBehavior__13CJinxedCameraCFv(void* cam);
void begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void* out, void* list);
void SetThickness__4CFogPc(void* out, void* list); // end()
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* safePtr);
float x_atan2__Fff(float y, float x);
void BuildAngles__15CSchizoRotationFRC10quaternion(vector3* out, const void* quat);
float x_MinAngleDiff__Fff(float a, float b);
void fn_802256C0(void* iter);

void fn_8017E934(char* self) {
    void* cam = *(void**)(self + 88);
    int follow = FollowBehavior__13CJinxedCameraCFv(cam);
    int r29 = (follow >> 3) & 1; // rlwinm r29, r3, 28, 31, 31 -> bit 0x10 / 0x08? rlwinm 28, 31, 31 selects bit 3 (value & 8) or bit 4?

    char* targetStruct = self + 2840;

    if (r29 == 0) {
        char* level = *(char**)(self + 88);
        char* list = level + 900;
        void* it[1];
        void* end[1];
        begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(it, list);
        SetThickness__4CFogPc(end, list);

        *(int*)(self + 2856) = r29;
        *(float*)(self + 2864) = lbl_8027A748;

        void* curr = it[0];
        while (curr != end[0]) {
            char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor((char*)curr + 8);
            if (actor != 0) {
                char* p512 = *(char**)(actor + 512);
                int flag = 1;
                if (p512 != 0) {
                    if (*(float*)(p512 + 4) <= lbl_8027A74C) {
                        flag = 1;
                    } else {
                        flag = 0;
                    }
                }
                if (flag == 0) {
                    vector3 diff;
                    vector3 actorPos = *(vector3*)(actor + 72);
                    char* target = *(char**)(targetStruct + 4);
                    vector3 targetPos = *(vector3*)(target + 72);

                    diff.x = actorPos.x - targetPos.x;
                    diff.y = actorPos.y - targetPos.y;
                    diff.z = actorPos.z - targetPos.z;

                    float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                    if (distSq < *(float*)(targetStruct + 12)) {
                        float angle = x_atan2__Fff(diff.x, diff.z) + lbl_8027A750;
                        vector3 rot;
                        if (*(int*)(target + 244) != 0) {
                            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, target + 248);
                        } else {
                            rot = *(vector3*)(target + 264);
                        }
                        float diffAngle = x_MinAngleDiff__Fff(angle, rot.y);
                        float absAngle = (diffAngle < lbl_8027A74C) ? -diffAngle : diffAngle;
                        if (absAngle < *(float*)(targetStruct + 8)) {
                            struct Best {
                                void* actor;
                                float angle;
                                float distSq;
                                vector3 diff;
                            } best;
                            best.actor = actor;
                            best.angle = diffAngle;
                            best.distSq = distSq;
                            best.diff = diff;
                            if (distSq < *(float*)(targetStruct + 24)) {
                                *(void**)(targetStruct + 16) = best.actor;
                                *(float*)(targetStruct + 20) = best.angle;
                                *(float*)(targetStruct + 24) = best.distSq;
                                *(vector3*)(targetStruct + 28) = best.diff;
                            }
                        }
                    }
                }
            }
            curr = *(void**)curr;
        }
    } else {
        char* level = *(char**)(self + 88);
        char* tree = *(char**)(level + 172);
        char* root = 0;
        if (*(int*)(tree + 8) != 0) {
            root = *(char**)tree;
        }

        *(int*)(self + 2856) = 0;
        *(float*)(self + 2864) = lbl_8027A748;

        char* node = root;
        while (node != 0) {
            int flags = *(int*)(node + 52);
            int cond = 0;
            if ((flags & 8) != 0 && (char*)self != node) {
                cond = 1;
            }
            if (cond != 0) {
                vector3 diff;
                vector3 nodePos = *(vector3*)(node + 72);
                char* target = *(char**)(targetStruct + 4);
                vector3 targetPos = *(vector3*)(target + 72);

                diff.x = nodePos.x - targetPos.x;
                diff.y = nodePos.y - targetPos.y;
                diff.z = nodePos.z - targetPos.z;

                float distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                if (distSq < *(float*)(targetStruct + 12)) {
                    float angle = x_atan2__Fff(diff.x, diff.z) + lbl_8027A750;
                    vector3 rot;
                    if (*(int*)(target + 244) != 0) {
                        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, target + 248);
                    } else {
                        rot = *(vector3*)(target + 264);
                    }
                    float diffAngle = x_MinAngleDiff__Fff(angle, rot.y);
                    float absAngle = (diffAngle < lbl_8027A74C) ? -diffAngle : diffAngle;
                    if (absAngle < *(float*)(targetStruct + 8)) {
                        struct Best {
                            void* node;
                            float angle;
                            float distSq;
                            vector3 diff;
                        } best;
                        best.node = node;
                        best.angle = diffAngle;
                        best.distSq = distSq;
                        best.diff = diff;
                        if (distSq < *(float*)(targetStruct + 24)) {
                            *(void**)(targetStruct + 16) = best.node;
                            *(float*)(targetStruct + 20) = best.angle;
                            *(float*)(targetStruct + 24) = best.distSq;
                            *(vector3*)(targetStruct + 28) = best.diff;
                        }
                    }
                }
            }
            fn_802256C0(&node);
        }
    }

    *(float*)(self + 2880) = lbl_8027A74C;
}

}
