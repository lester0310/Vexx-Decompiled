struct Vec3Words {
    int x, y, z;
};

struct Color4b {
    signed char r, g, b, a;
};

extern "C" {
extern char* _g_JinxedGame;
extern char m_dynamic_cast_info__13CPlayerObject;
extern const char lbl_80280F50[];
extern const float lbl_80280F5C;
extern const float lbl_80280F60;

void Interpolate__20CCosineInterpolationFf(void* sub, float dt);
void* Player__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const void* target, const void* base);
void AddPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPc(void* self, const Vec3Words* pos, int a, int b, const char* name, float t);
void SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(void* self, int idx, float w);
void AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(void* self, const Vec3Words* pos, int a, int b, const char* name, float t);
void SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(void* self, int idx, float w);

static inline char* DynamicCastPlayer(char* actor) {
    if (actor == 0)
        return 0;
    typedef const void* (*InfoFn)(void*);
    char* vt = *(char**)(actor + 0x260);
    const void* info = ((InfoFn)*(void**)(vt + 0x0C))(actor + *(short*)(vt + 0x08));
    int ok = 0;
    const void* target = &m_dynamic_cast_info__13CPlayerObject;
    if (target == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             &m_dynamic_cast_info__13CPlayerObject, *(const void* const*)info) != 0)) {
        ok = 1;
    }
    if (!ok)
        return 0;
    return actor;
}

void AdvanceFirstPerson__13CJinxedCameraFf(char* self, float dt) {
    Interpolate__20CCosineInterpolationFf(self + 0x7C0, dt);
    if (*(float*)(self + 0x7C0) == lbl_80280F5C)
        return;
    if ((*(int*)(self + 0x584) | *(int*)(self + 0x588)) != 0)
        return;

    char* rawPlayer = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    if (rawPlayer == 0)
        return;

    char* player = DynamicCastPlayer(rawPlayer);
    const Vec3Words* posA = (const Vec3Words*)(player + 0xD60);
    const Vec3Words* posB = (const Vec3Words*)(player + 0xD6C);

    Vec3Words tmp;
    volatile Color4b col;
    if (*(int*)(_g_JinxedGame + 0x130) != 0) {
        volatile Color4b* c = &col;
        c->a = -1;
        col.r = -1;
        c->g = -1;
        c->b = 0;
        {
            int x = posA->x;
            int y = posA->y;
            int z = posA->z;
            tmp.x = x;
            tmp.y = y;
            tmp.z = z;
        }
        c->a = -1;
        col.r = -128;
        c->b = 0;
        c->g = -128;
        {
            int x = posB->x;
            int y = posB->y;
            int z = posB->z;
            tmp.x = x;
            tmp.y = y;
            tmp.z = z;
        }
    }

    {
        int x = posA->x;
        int y = posA->y;
        int z = posA->z;
        tmp.x = x;
        tmp.y = y;
        tmp.z = z;
    }
    AddPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPc(self, &tmp, 4, 0, lbl_80280F50, *(float*)(self + 0x7C0));

    float w = lbl_80280F60 - *(float*)(self + 0x7C0);
    SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 1, w);
    SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 2, w);
    SetPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 3, w);

    {
        int x = posB->x;
        int y = posB->y;
        int z = posB->z;
        tmp.x = x;
        tmp.y = y;
        tmp.z = z;
    }
    AddLookAtPosition__14CBlendedCameraFRC7vector3fQ214CBlendedCamera17ePositionPriorityiPCc(self, &tmp, 4, 0, lbl_80280F50, *(float*)(self + 0x7C0));

    SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 1, w);
    SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 2, w);
    SetLookAtPriorityAttenuation__14CBlendedCameraFQ214CBlendedCamera17ePositionPriorityf(self, 3, w);
}
}
