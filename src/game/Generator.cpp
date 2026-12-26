// Vexx (GJXP51) - CGenerator: makes creatures now and then
// INFERRED: the file name, from the class.
// Range: 0x801E4518 - 0x801E4DC8.
#include "game/creature_helper_types.hpp"

extern "C" {
void WorldPosition__6CActorCFRC7vector3(vector3* result, const CActor*, const vector3& position);
void Reduce__19CActorList_6CActor_Fv(void*);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void fn_801CF8A4(CCreature*, CGenerator*);
int fn_802557C0(void* list, CCreature*);
void fn_80255644(void* list, CCreature*);
void fn_80255538(void* list, CActor*);
extern const char* m_EmptyData__Q25x_std6string;
extern const void* const __vt__10CGenerator[];  // CGenerator

extern const CProperty m_MemberProperties__10CGenerator[];
extern const float lbl_80286B34;
extern float lbl_80286B2C;
extern const float lbl_80286B30;
extern const float lbl_80286B38;
extern const float lbl_80286B3C;
extern const float lbl_80286B40;
extern const float lbl_80286B44;
extern const float lbl_80286ACC;
extern const float lbl_80286AD0;
extern const float lbl_80286B24;
extern const float lbl_80286AD4;
extern const float lbl_80286AD8;
extern const float lbl_80286AF4;
extern const float lbl_80286AF8;
extern const char lbl_802869B0[];
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;  // CCreature
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, const void*);
}

static inline float RandomPlace(const float& range, const float& scale) {
    float limit = range;
    return limit < lbl_80286ACC ? lbl_80286ACC
         : limit == lbl_80286ACC ? x_frand__Fff(-scale, scale) * lbl_80286AD0
         : x_frand__Fff(-limit, limit) * lbl_80286AD0;
}

// 0x801E4518
vector3 CGenerator::fn_801E4518() const {
    vector3 place;
    place.x = RandomPlace(m_range.x, m_scale.x);
    place.y = RandomPlace(m_range.y, m_scale.y);
    place.z = RandomPlace(m_range.z, m_scale.z);
    return place;
}

// 0x801E461C
int CGenerator::fn_801E461C(void* view) const {
    vector3 first, second, low, high;
    // Two opposite corners. Each result goes straight to its place, so the variable of one corner is used again for the next result.
    float* corner = &second.x;
    corner[0] = lbl_80286AD4;
    corner[1] = lbl_80286AD4;
    corner[2] = lbl_80286AD4;
    WorldPosition__6CActorCFRC7vector3(&first, this, second);
    float* otherCorner = &low.x;
    otherCorner[0] = lbl_80286AD8;
    otherCorner[1] = lbl_80286AD8;
    otherCorner[2] = lbl_80286AD8;
    WorldPosition__6CActorCFRC7vector3(&second, this, low);
    low.Set(minFloat(first.x, second.x), minFloat(first.y, second.y), minFloat(first.z, second.z));
    high.Set(maxFloat(first.x, second.x), maxFloat(first.y, second.y), maxFloat(first.z, second.z));
    return BBoxInView__4viewFRC7vector3RC7vector3(*static_cast<CameraView*>(view), low, high);
}

// 0x801E4740
int CGenerator::Generate() {
    int result = 0;
    if (m_isOn) {
        CViewingActor* camera = static_cast<CViewingActor*>(Camera__6CLevelCFi(m_level, 0));
        void* actors = m_set.m_actors;
        CSpawnedSet* set = &m_set;
        Reduce__19CActorList_6CActor_Fv(actors);
        float zero = lbl_80286AF4;
        int ok = 1;
        if (set->m_probability != zero)
            ok = (x_frand__Fff(zero, lbl_80286AF8) <= set->m_probability);
        if (ok == 0)
            goto done;
        if (set->m_maximumMade > 0)
            ok = (set->m_madeCount < set->m_maximumMade);
        if (ok == 0)
            goto done;
        if (set->m_maximumAlive > 0)
            ok = ((unsigned int)set->m_maximumAlive > size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(actors));
        if (ok == 0)
            goto done;
        if (camera != 0 && m_minimumCameraDistance > lbl_80286AF4) {
            float radius = m_minimumCameraDistance;
            radius = radius * radius;
            const vector3* a = &m_position;
            const vector3* b = &camera->m_position;
            vector3 way;
            float x = a->x - b->x;
            float y = a->y - b->y;
            float z = a->z - b->z;
            way.x = x;
            way.y = y;
            way.z = z;
            ok = (way.x * way.x + way.y * way.y + way.z * way.z > radius);
        }
        if (!ok)
            goto done;
        if (camera && (m_flags & 1))
            ok = fn_801E461C(&camera->View()) == 0;
        if (!ok)
            goto done;
        if (camera && (m_flags & 2))
            ok = fn_801E461C(&camera->View());
        if (!ok)
            goto done;
        result = 1;
        vector3 place = fn_801E4518();
        vector3 direction = UnscaledWorldDirection(place);
        CActor* spawned = SpawnActor(lbl_802869B0, set->m_className, 0, &direction);
        if (spawned != 0) {
            if (set->m_maximumAlive > 0) {
                fn_80255538(set->m_actors, spawned);
                set->m_madeCount += 1;
            }
            if (IsKindOf<&m_dynamic_cast_info__9CCreature>(spawned))
                goto typed;
        }
        spawned = 0;
    typed:
        CCreature* creature = static_cast<CCreature*>(spawned);
        if (creature) {
            creature->SetNumberOfReincarnationsLeft(0);
            fn_801CF8A4(creature, this);
        }
    }
done:
    return result;
}

// 0x801E4A8C
void CGenerator::fn_801E4A8C() {
    float zero = lbl_80286B24;
    vector3& range = m_range;
    m_time = zero;
    m_timeVariation = zero;
    range.z = zero;
    range.y = zero;
    range.x = zero;
    m_timeLeft = zero;
    m_minimumCameraDistance = zero;
    unknown684 = zero;
    m_flags = 0;
}

// 0x801E4AC4
int CGenerator::fn_801E4AC4(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties__10CGenerator); }

// 0x801E4B2C: the constructor of CGenerator::CSpawnedSet
extern "C" CGenerator::CSpawnedSet* __ct__Q210CGenerator11CSpawnedSetFv(CGenerator::CSpawnedSet* self) {
    Assign(self->m_className, m_EmptyData__Q25x_std6string);
    self->m_probability = lbl_80286B2C;
    self->m_maximumAlive = 0;
    self->m_maximumMade = 0;
    char allocator[4];
    __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(self->m_actors, allocator);
    self->m_madeCount = 0;
    return self;
}

// 0x801E4B8C
void CGenerator::Update(float time) {
    CActor::Update(time);
    if (m_isOn != 0) {
        float left = m_timeLeft - time;
        m_timeLeft = left;
        if (left <= lbl_80286B30)
            StartCountdown(Generate());
    }
}

// 0x801E4C04
void CGenerator::Setup() {
    CActor::Setup();
    if (m_time == lbl_80286B34)
        m_time = lbl_80286B38;
    StartCountdown(0);
}

// 0x801E4C5C
void CGenerator::StartCountdown(int hasGenerated) {
    if (hasGenerated != 0) {
        m_timeLeft = m_time;
        float variation = m_timeVariation;
        if (variation != lbl_80286B3C)
            m_timeLeft = m_timeLeft + x_frand__Fff(-variation, variation);
    } else {
        m_timeLeft = lbl_80286B40;
    }
    float shortest = lbl_80286B44;
    m_timeLeft = maxFloat(m_timeLeft, shortest);
}

// 0x801E4CEC: Make
extern "C" CGenerator* Make__10CGeneratorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CGenerator* generator = static_cast<CGenerator*>(operator new(696));
    __ct__6CActorFPCcPCcPCc_800BA2D4(generator, name, className, geometryFileName);
    SetMethodTable(generator, __vt__10CGenerator);
    CGenerator::CSpawnedSet* set = &generator->m_set;
    int n = 0;
    do {
        __ct__Q210CGenerator11CSpawnedSetFv(set);
        set++;
    } while (n-- != 0);
    generator->fn_801E4A8C();
    return generator;
}

// 0x801E4D70
void CGenerator::fn_801E4D70(CCreature* from, CCreature* to) {
    void* actors = m_set.m_actors;
    if (fn_802557C0(actors, from) != 0) {
        fn_80255644(actors, from);
        fn_80255538(actors, to);
    }
}
