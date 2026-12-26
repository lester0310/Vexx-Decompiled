// Vexx (GJXP51) - CGenerator: makes creatures now and then
// INFERRED: the file name, from the class.
// Range: 0x801E4518 - 0x801E4DC8.
#include "game/creature_helper_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286940[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028696C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286988[] = "Filename not saved in release builds.";
}

extern "C" {
void WorldPosition__6CActorCFRC7vector3(vector3* result, const CActor*, const vector3& position);
void Reduce__19CActorList_6CActor_Fv(void*);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void SetGenerator__9CCreatureFP10CGenerator(CCreature*, CGenerator*);
int Has__19CActorList_6CActor_FPC6CActor(void* list, CActor*);
void Erase__19CActorList_6CActor_FPC6CActor(void* list, CActor*);
void Add__19CActorList_6CActor_FP6CActor(void* list, CActor*);
extern const char* m_EmptyData__Q25x_std6string;
// The method table that the compiler makes in this file. The maker has the constructor written out: a constructor in the class leaves a copy of
// itself here, which the original linker removed.
extern const void* const kTable[] __asm__("_vt.10CGenerator");

extern const CProperty m_MemberProperties__10CGenerator[];
extern float value_80286B2C __asm__("lbl_80286B2C");
extern const float lbl_80286ACC;
extern const char emptyText802869B0[] __asm__("lbl_802869B0");
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;  // CCreature
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, const void*);
}

static inline float RandomPlace(const float& range, const float& scale) {
    float limit = range;
    return limit < lbl_80286ACC ? lbl_80286ACC
         : limit == lbl_80286ACC ? x_frand__Fff(-scale, scale) * 0.5f
         : x_frand__Fff(-limit, limit) * 0.5f;
}

extern "C" {
extern const char lbl_802869B0[] = "";
extern const CProperty m_MemberProperties__10CGenerator[] = {
    {"g_A1", 15, 616, 0},
    {"g_P1", 13, 620, 0},
    {"g_N1", 4, 624, 0},
    {"g_M1", 4, 628, 0},
    {"g_T", 13, 656, 0},
    {"g_TV", 13, 660, 0},
    {"g_X", 13, 664, 0},
    {"g_Y", 13, 668, 0},
    {"g_Z", 13, 672, 0},
    {"g_D", 13, 680, 0},
    {"g_SD", 13, 684, 0},
    {"g_F", 4, 688, 0},
    {0, 0, 0, 0},
};
extern const float lbl_80286ACC = 0.0f;
}

// 0x801E4518
vector3 CGenerator::RelativeSpawnPoint() const {
    vector3 place;
    place.x = RandomPlace(m_range.x, m_scale.x);
    place.y = RandomPlace(m_range.y, m_scale.y);
    place.z = RandomPlace(m_range.z, m_scale.z);
    return place;
}

// 0x801E461C
int CGenerator::ActorIsInView__FRC6CActorRC4view(void* view) const {
    vector3 first, second, low, high;
    // Two opposite corners. Each result goes straight to its place, so the variable of one corner is used again for the next result.
    float* corner = &second.x;
    corner[0] = -0.5f;
    corner[1] = -0.5f;
    corner[2] = -0.5f;
    WorldPosition__6CActorCFRC7vector3(&first, this, second);
    float* otherCorner = &low.x;
    otherCorner[0] = 0.5f;
    otherCorner[1] = 0.5f;
    otherCorner[2] = 0.5f;
    WorldPosition__6CActorCFRC7vector3(&second, this, low);
    low.Set(minFloat(first.x, second.x), minFloat(first.y, second.y), minFloat(first.z, second.z));
    high.Set(maxFloat(first.x, second.x), maxFloat(first.y, second.y), maxFloat(first.z, second.z));
    return BBoxInView__4viewFRC7vector3RC7vector3(*static_cast<CameraView*>(view), low, high);
}

// No code of the game reads these
extern "C" {
extern const char lbl_80286ADC[] = "Generator spawns actor";
}

// 0x801E4740
int CGenerator::Generate() {
    int result = 0;
    if (m_isOn) {
        CViewingActor* camera = static_cast<CViewingActor*>(Camera__6CLevelCFi(m_level, 0));
        void* actors = m_set.m_actors;
        CSpawnedSet* set = &m_set;
        Reduce__19CActorList_6CActor_Fv(actors);
        float zero = 0.0f;
        int ok = 1;
        if (set->m_probability != zero)
            ok = (x_frand__Fff(zero, 100.0f) <= set->m_probability);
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
        if (camera != 0 && m_minimumCameraDistance > 0.0f) {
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
            ok = ActorIsInView__FRC6CActorRC4view(&camera->View()) == 0;
        if (!ok)
            goto done;
        if (camera && (m_flags & 2))
            ok = ActorIsInView__FRC6CActorRC4view(&camera->View());
        if (!ok)
            goto done;
        result = 1;
        vector3 place = RelativeSpawnPoint();
        vector3 direction = UnscaledWorldDirection(place);
        CActor* spawned = SpawnActor(emptyText802869B0, set->m_className, 0, &direction);
        if (spawned != 0) {
            if (set->m_maximumAlive > 0) {
                Add__19CActorList_6CActor_FP6CActor(set->m_actors, spawned);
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
            SetGenerator__9CCreatureFP10CGenerator(creature, this);
        }
    }
done:
    return result;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286AFC[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x801E4A8C
void CGenerator::Initialize() {
    float zero = 0.0f;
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
int CGenerator::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties__10CGenerator); }

// 0x801E4B2C: the constructor of CGenerator::CSpawnedSet
extern "C" CGenerator::CSpawnedSet* __ct__Q210CGenerator11CSpawnedSetFv(CGenerator::CSpawnedSet* self) {
    Assign(self->m_className, m_EmptyData__Q25x_std6string);
    self->m_probability = value_80286B2C;
    self->m_maximumAlive = 0;
    self->m_maximumMade = 0;
    char allocator[4];
    __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(self->m_actors, allocator);
    self->m_madeCount = 0;
    return self;
}

extern "C" {
extern const float lbl_80286B28 = 0.0f;
extern const float lbl_80286B2C = 0.0f;
}

// 0x801E4B8C
void CGenerator::Update(float time) {
    CActor::Update(time);
    if (m_isOn != 0) {
        float left = m_timeLeft - time;
        m_timeLeft = left;
        if (left <= 0.0f)
            StartCountdown(Generate());
    }
}

// 0x801E4C04
void CGenerator::Setup() {
    CActor::Setup();
    if (m_time == 0.0f)
        m_time = 10.0f;
    StartCountdown(0);
}

// 0x801E4C5C
void CGenerator::StartCountdown(int hasGenerated) {
    if (hasGenerated != 0) {
        m_timeLeft = m_time;
        float variation = m_timeVariation;
        if (variation != 0.0f)
            m_timeLeft = m_timeLeft + x_frand__Fff(-variation, variation);
    } else {
        m_timeLeft = 0.2f;
    }
    float shortest = 0.01f;
    m_timeLeft = maxFloat(m_timeLeft, shortest);
}

// Port: use `return new CGenerator(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) { Initialize(); }
CActor* CGenerator::Make(const char* name, const char* className, const char* geometryFileName) {
    CGenerator* generator = static_cast<CGenerator*>(operator new(696));
    __ct__6CActorFPCcPCcPCc_800BA2D4(generator, name, className, geometryFileName);
    SetMethodTable(generator, kTable);
    CGenerator::CSpawnedSet* set = &generator->m_set;
    int n = 0;
    do {
        __ct__Q210CGenerator11CSpawnedSetFv(set);
        set++;
    } while (n-- != 0);
    generator->Initialize();
    return generator;
}

// 0x801E4D70
void CGenerator::ReplaceRecords(CActor* from, CActor* to) {
    void* actors = m_set.m_actors;
    if (Has__19CActorList_6CActor_FPC6CActor(actors, from) != 0) {
        Erase__19CActorList_6CActor_FPC6CActor(actors, from);
        Add__19CActorList_6CActor_FP6CActor(actors, to);
    }
}
