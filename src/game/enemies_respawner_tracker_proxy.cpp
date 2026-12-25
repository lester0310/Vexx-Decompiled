// Vexx (GJXP51) - Actors around the creatures: respawner, generator, monitors of the player, tracker, wind ship, dialog background
// Range: 0x801E4414 - 0x801E6E30 (73 functions)
#include "game/creature_respawner.hpp"

class CSound;
class CActorTree;
struct CCurrentView;
struct CDebugI;
struct CGame;

extern "C" {
void __ct__6CActorFv_800BA1C4(CActor*);
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char* name, const char* className, const char* geometryFileName);
void __dt__6CActorFv(CActor*, int flags);
void WorldPosition__6CActorCFRC7vector3(vector3* result, const CActor*, const vector3& position);
void Reduce__19CActorList_6CActor_Fv(void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser&, void*, const CProperty*);
unsigned int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void fn_801CF8A4(CCreature*, CGenerator*);
int fn_802557C0(void* list, CCreature*);
void fn_80255644(void* list, CCreature*);
void fn_80255538(void* list, CActor*);
CActor* Player__11CJinxedGameCFv(CGame*);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
void FirstActorByName__10CActorTreeCFPCc(CActor** found, CActorTree*, const char* name, ...);
CLevel* TopmostLevel__5CGameCFUiii(CGame*, unsigned int, int, int);
CSound* fn_80081104(CSounds*, int kind);
void* Joystick__6CActorFv(CActor*);
float fn_800863AC(void*, int);
void GetHotPoint__6CActorCFiR7matrix4(CActor*, int, matrix4&);
void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);
void HandlePlayedSound__6CActorFRC10CSoundInfoiii(CActor*, const CSoundInfo*, int);
void SetMode__6CActorFii(CActor*);
void CDebugI_PrintToScreen_802269B0(CDebugI*, const char*, float, float, ...);
void Print__7CDebugIFiPCce(CDebugI*, int, const char*, ...);
int fn_8013B95C(void*, void*);
extern CGame* _g_JinxedGame;
extern CGame* _g_Game;
extern const char* m_EmptyData__Q25x_std6string;

// The method tables
extern const void* const lbl_802CE608[];  // CCreatureRespawner
extern const void* const __vt__10CGenerator[];  // CGenerator
extern const void* const __vt__18CPlayerLineMonitor[];  // CPlayerLineMonitor
extern const void* const __vt__23CPlayerProximityMonitor[];  // CPlayerProximityMonitor
extern const void* const lbl_802CF898[];  // CSoundFollower
extern const void* const __vt__8CTracker[];  // CTracker
extern const void* const lbl_802CF268[];  // CPlayerProxy
extern const void* const lbl_802CFBB0[];  // CWavingProjectile
extern const void* const __vt__9CWindShip[];  // CWindShip
extern const void* const lbl_802D01E0[];  // CDialogBackground
extern const void* const __vt__6CWings[];  // CWings

extern const CProperty m_MemberProperties__10CGenerator[];
extern const CProperty MemberProperties__23CPlayerProximityMonitor[];
extern const CProperty lbl_80286FBC[];
extern const CProperty m_MemberProperties__8CTracker[];
extern const CProperty lbl_80286FDC[];
extern const CProperty lbl_8028709C[];

extern const float lbl_80286938;
extern const float lbl_80286B34;
extern const float lbl_8028693C;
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
extern const CActor::dynamic_cast_info_type lbl_802A7E20;  // CDialogBackground
extern const float lbl_80287024;
extern const char lbl_80286BE0[];
extern const char lbl_80286BB8[];
extern const char lbl_80286CE8[];
extern const char lbl_80286D28[];
extern const char lbl_80286D84[];
extern const char lbl_80286DDC[];
extern const char lbl_80286E38[];
extern const char lbl_80286E70[];
extern const float lbl_80286EAC;
extern const char lbl_80286FEC[];
extern const char lbl_80287224[];
extern const char lbl_80274374[];
extern CDebugI lbl_80309C00;
extern CDebugI lbl_80309C0C;
extern int lbl_8031ECE0;
extern int lbl_8031ECE8;
extern int lbl_8031ECF0;
extern const float lbl_80286BC8;
extern const float lbl_80286BCC;
extern const float lbl_80286BD0;
extern const float lbl_80286BD4;
extern const float lbl_80286BD8;
extern const float lbl_80286BDC;
extern const float lbl_80286C4C;
extern const float lbl_80286C50;
extern float lbl_80286C5C;
extern float lbl_80286C60;
extern const float lbl_80286C64;
extern const float lbl_80286CDC;
extern const float lbl_80286CE0;
extern const float lbl_80286CE4;
extern const float lbl_802870F0;
extern const float lbl_80286F44;
extern const float lbl_80286EA8;
extern const float lbl_80287190;
void __Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, const void*);
}

static const CActor::PublicSettingType kAlwaysUpdates = static_cast<CActor::PublicSettingType>(0x80000);  // INFERRED: the name

// CActor's list of the actors of a level: 172
static inline CActorTree* ActorTreeOf(const CLevel* level) { return *reinterpret_cast<CActorTree* const*>(&level->unknown40[132]); }

template <const CActor::dynamic_cast_info_type* Type>
static inline int IsKindOf(const CActor* actor) {
    const CActor::dynamic_cast_info_type* type = actor->fn_800D221C();
    int matches = 0;
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent) != 0))
        matches = 1;
    return matches;
}

// 0x801E4414: CCreatureRespawner::CCreatureRespawner
extern "C" CCreatureRespawner* __18CCreatureRespawnerPvf(CCreatureRespawner* self, CActor* subject, float delay) {
    __ct__6CActorFv_800BA1C4(self);
    SetMethodTable(self, lbl_802CE608);
    self->m_subject = subject;
    if (delay <= lbl_80286938) {
        self->m_delay = lbl_8028693C;
    } else {
        self->m_delay = delay;
    }
    self->AddPublicSetting(kAlwaysUpdates);
    self->SetPosition(PositionOf(subject));
    return self;
}

// 0x801E44A4: the destructor
extern "C" void fn_801E44A4(CCreatureRespawner* self, int flags) {
    SetMethodTable(self, lbl_802CE608);
    delete self->m_subject;
    self->m_subject = 0;
    __dt__6CActorFv(self, flags);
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

// Writes through a plain reference: the compiler keeps the order of the stores.
template <class T>
static inline void Assign(T& field, const T& value) { field = value; }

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

// The shared end of the ParseProperty functions here
template <class T>
static inline int ParseOwnOrActorProperty(T* self, CTextFileParser& parser, const CProperty* properties) {
    int parsed = 0;
    if (parser.GetProperty(self, properties) != 0)
        parsed = 1;
    else if (self->CActor::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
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

extern "C" {
void __t8safe_ptr1Z6CActor(ActorRef*);
void destroy_actor_ptr(ActorRef*, int);
}

static inline float dot(const vector3& a, const vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template <const float& threshold, const float& scale>
static inline int NormalizeWith(vector3& v) {
    // Retry at a larger scale when the original vector is too short.
    float square = dot(v, v);
    if (square >= threshold) {
        square = x_1oversqrt__Ff(square);
        v.x *= square;
        v.y *= square;
        v.z *= square;
        return 1;
    } else {
        float sx = v.x * scale;
        float sy = v.y * scale;
        float sz = v.z * scale;
        square = sx * sx + sy * sy + sz * sz;
        if (square >= threshold) {
            square = x_1oversqrt__Ff(square);
            float rx = sx * square;
            float ry = sy * square;
            float rz = sz * square;
            v.x = rx;
            v.y = ry;
            v.z = rz;
            return 1;
        }
    }
    return 0;
}

// Projects the player onto the line and stops at both ends.
void CPlayerLineMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_fraction = lbl_80286BC8;
    const vector3& position = player->m_position;

    vector3 a = position;
    a -= m_start;
    vector3 b = position;
    b -= m_end;
    vector3 axis = m_end;
    axis -= m_start;
    float projection = dot(axis, a);
    if (projection < lbl_80286BC8) {
        m_fraction = lbl_80286BC8;
        CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
        return;
    } else {
        float nx = -axis.x;
        float ny = -axis.y;
        float nz = -axis.z;
        float bx = b.x;
        float by = b.y;
        float bz = b.z;
        axis.x = nx;
        axis.y = ny;
        axis.z = nz;
        projection = nx * bx + ny * by + nz * bz;
        if (projection < lbl_80286BC8) {
            m_fraction = lbl_80286BD4;
            CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
            return;
        } else {
            float distance = x_sqrt__Ff(dot(a, a));
            NormalizeWith<lbl_80286BD8, lbl_80286BDC>(a);
            axis = m_end;
            axis -= m_start;
            float length = x_sqrt__Ff(dot(axis, axis));
            NormalizeWith<lbl_80286BD8, lbl_80286BDC>(axis);
            m_fraction = dot(a, axis) * distance / length;
        }
    }
    CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
}

extern "C" {
// 0x801E51F4
void fn_801E51F4(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE0 = 0;
}

// 0x801E521C: the destructor of CPlayerLineMonitor
void fn_801E521C(CPlayerLineMonitor* self, int flags) {
    SetMethodTable(self, __vt__18CPlayerLineMonitor);
    __dt__6CActorFv(self, flags);
}

CPlayerLineMonitor* fn_801E5294(CPlayerLineMonitor*, const char* name, const char* className, const char* geometryFileName);

// 0x801E524C: Make
CPlayerLineMonitor* Make__18CPlayerLineMonitorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    return fn_801E5294(static_cast<CPlayerLineMonitor*>(operator new(648)), name, className, geometryFileName);
}

// 0x801E5294: the constructor
CPlayerLineMonitor* fn_801E5294(CPlayerLineMonitor* self, const char* name, const char* className, const char* geometryFileName) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__18CPlayerLineMonitor);
    self->fn_801E52D8();
    return self;
}
}

// 0x801E52D8
void CPlayerLineMonitor::fn_801E52D8() {
    m_listener = 0;
    m_fraction = lbl_80286C4C;
    vector3& start = m_start;
    vector3& end = m_end;
    start.z = lbl_80286C4C;
    start.y = lbl_80286C4C;
    start.x = lbl_80286C4C;
    end.x = lbl_80286C4C;
    end.y = lbl_80286C4C;
    end.z = lbl_80286C50;
    SetCollides(0);
}

void CPlayerLineMonitor::TurnOn() {
    vector3& position = m_position;
    m_start = position;
    vector3 direction;
    const float* zero = &lbl_80286C5C;
    const float* forward = &lbl_80286C60;
    direction.x = *zero;
    direction.y = *zero;
    direction.z = *forward;
    vector3 world = WorldDirection(direction);
    vector3& end = m_end;
    Assign(end, world);
    end += position;
    CActor::TurnOn();
    AddPublicSetting(kAlwaysUpdates);
}

void CPlayerLineMonitor::TurnOff() {
    m_listener = 0;
    m_fraction = lbl_80286C64;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

void CPlayerLineMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79)
        m_listener = other;
}

void CPlayerLineMonitor::Update(float) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_fraction, 0);
        } else {
            vector3 position = m_position;
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286BE0, position.x, position.y, position.z);
        }
    }
}

extern "C" void fn_801E5524() {
    fn_801E51F4(1, 65535);
}

// Can ignore the height or turn the result around.
void CPlayerProximityMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_nearness = lbl_80286CDC;
    if (player) {
        vector3 way = m_position;
        way -= player->m_position;
        if (m_ignoresHeight)
            way.y = lbl_80286CDC;
        float square = dot(way, way);
        float radius = m_scale.x * lbl_80286CE0;
        if (square <= radius * radius) {
            float distance = x_sqrt__Ff(square);
            float inner = m_minimumRadius;
            distance = (distance - inner) / (m_scale.x * lbl_80286CE0 - inner);
            inner = lbl_80286CE4 - distance;
            m_nearness = inner;
            m_nearness = m_nearness > lbl_80286CE4 ? lbl_80286CE4 : m_nearness;
        }
        if (m_isInverted)
            m_nearness = lbl_80286CE4 - m_nearness;
    }
}

void CPlayerProximityMonitor::TurnOn() {
    CActor::TurnOn();
    vector3& scale = m_scale;
    if (scale.x != scale.y || scale.x != scale.z) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286D28, position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286D84, m_scale.x * lbl_80286EA8);
    }
    if (m_minimumRadius > m_scale.x * lbl_80286EA8) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286DDC, position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286E38, m_scale.x * lbl_80286EA8);
        m_minimumRadius = lbl_80286EAC;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286E70);
    }
    AddPublicSetting(kAlwaysUpdates);
}

extern "C" {
// 0x801E5810
void fn_801E5810(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE8 = 0;
}

CPlayerProximityMonitor* __ct__23CPlayerProximityMonitorFPCcPCcPCc(CPlayerProximityMonitor*, const char* name, const char* className, const char* geometryFileName);

// 0x801E5838: Make
CPlayerProximityMonitor* Make__23CPlayerProximityMonitorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    return __ct__23CPlayerProximityMonitorFPCcPCcPCc(static_cast<CPlayerProximityMonitor*>(operator new(640)), name, className, geometryFileName);
}

CPlayerProximityMonitor* __ct__23CPlayerProximityMonitorFPCcPCcPCc(CPlayerProximityMonitor* self, const char* name, const char* className, const char* geometryFileName) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__23CPlayerProximityMonitor);
    self->Init();
    return self;
}

void __dt__23CPlayerProximityMonitorFv(CPlayerProximityMonitor* self, int flags) {
    SetMethodTable(self, __vt__23CPlayerProximityMonitor);
    __dt__6CActorFv(self, flags);
}
}

void CPlayerProximityMonitor::Init() {
    m_ignoresHeight = 0;
    m_isInverted = 0;
    m_minimumRadius = lbl_80286F44;
    m_nearness = lbl_80286F44;
    SetRendered(0);
    SetCollides(0);
    m_listener = 0;
    TurnOff();
}

void CPlayerProximityMonitor::Update(float time) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_nearness, 0);
        } else {
            vector3 position = m_position;
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80286CE8, position.x, position.y, position.z);
        }
        CActor::Update(time);
    }
}

void CPlayerProximityMonitor::TurnOff() {
    m_listener = 0;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

void CPlayerProximityMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79)
        m_listener = other;
}

float CPlayerProximityMonitor::Strength() const {
    return m_nearness;
}

int CPlayerProximityMonitor::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, MemberProperties__23CPlayerProximityMonitor); }

extern "C" {
// 0x801E5AF4
void fn_801E5AF4() {
    fn_801E5810(1, 65535);
}

// 0x801E5B20: the destructor of CSoundFollower
void fn_801E5B20(CSoundFollower* self, int flags) {
    SetMethodTable(self, lbl_802CF898);
    destroy_actor_ptr(&self->m_source, 2);
    __dt__6CActorFv(self, flags);
}

// 0x801E5B70: Make
CSoundFollower* fn_801E5B70(const char* name, const char* className, const char* geometryFileName) {
    CSoundFollower* self = static_cast<CSoundFollower*>(operator new(632));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, lbl_802CF898);
    __t8safe_ptr1Z6CActor(&self->m_source);
    self->fn_801E5BDC();
    return self;
}
}

// 0x801E5BDC
void CSoundFollower::fn_801E5BDC() {
    m_isPlaying = 0;
}

// 0x801E5BE8: slot 78 of the method table, SetMode. Gives its arguments on.
extern "C" void fn_801E5BE8(CActor* self) {
    SetMode__6CActorFii(self);
}

int CSoundFollower::fn_801E5C08(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_80286FBC); }

extern "C" const float lbl_80287020;

// INFERRED: the names
class CSound {
public:
    char unknown0[20];
    void* m_stream;  // 20
};
static inline void* StreamOf(CSounds* sounds, int kind) {
    CSound* sound = sounds ? fn_80081104(sounds, kind) : 0;
    return sound ? sound->m_stream : 0;
}
static inline bool IsEmpty(const ActorRef& ref) { return reinterpret_cast<void* const*>(&ref)[2] == 0; }

// 0x801E5C70: the time stands still while the sound plays.
void CSoundFollower::fn_801E5C70(float time) {
    ActorRef* source = &m_source;
    CSounds* sounds;
    if (IsEmpty(*source))
        sounds = 0;
    else
        sounds = (*source)->m_sounds.Get();
    CSound* sound = sounds ? fn_80081104(sounds, 5) : 0;
    int advances = 0;
    if (m_isPlaying) {
        void* stream = sound ? sound->m_stream : 0;
        unsigned int state[4];
        if (stream && !fn_8013B95C(stream, state)) {
            m_isPlaying = 0;
            advances = 1;
        }
        if (!advances)
            CActor::Update(lbl_80287020);
    } else {
        advances = 1;
    }
    if (advances)
        CActor::Update(time);
}

extern "C" {
void __dt__8CTrackerFv(CTracker* self, int flags) {
    SetMethodTable(self, __vt__8CTracker);
    __dt__6CActorFv(self, flags);
}

// 0x801E5D84: Make
CTracker* __8CTracker(const char* name, const char* className, const char* geometryFileName) {
    CTracker* self = static_cast<CTracker*>(operator new(624));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__8CTracker);
    self->Initialize();
    return self;
}
}

// 0x801E5DE8
void CTracker::Initialize() {
    m_isPlaying = 0;
}

// 0x801E5DF4: slot 78, as above
extern "C" void fn_801E5DF4(CActor* self) {
    SetMode__6CActorFii(self);
}

int CTracker::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, m_MemberProperties__8CTracker); }

void CTracker::Update(float time) {
    int advances = 0;
    if (m_isPlaying) {
        void* stream = StreamOf(m_sounds.Get(), 5);
        unsigned int state[4];
        if (stream && !fn_8013B95C(stream, state)) {
            m_isPlaying = 0;
            advances = 1;
        }
        if (!advances)
            CActor::Update(lbl_80287024);
    } else {
        advances = 1;
    }
    if (advances)
        CActor::Update(time);
}

void CTracker::fn_801E5F44(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    if (kind == 5)
        m_isPlaying = 1;
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
}

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
void __dt__10CAutoAdminFv(CPlayerProxy* self, int flags) {
    SetMethodTable(self, lbl_802CF268);
    __dt__6CActorFv(self, flags);
}

// 0x801E5FA4: Make
CPlayerProxy* __12CPlayerProxy(const char* name, const char* className, const char* geometryFileName) {
    CPlayerProxy* self = static_cast<CPlayerProxy*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, lbl_802CF268);
    self->Initialize();
    return self;
}
}

// 0x801E6008
void CPlayerProxy::Initialize() {}

// 0x801E600C
int CPlayerProxy::fn_801E600C(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_80286FDC); }

// 0x801E6074: the follower of the sounds waits for this one.
void CPlayerProxy::fn_801E6074(const CSoundInfo& sound, int kind, int count, int isEnabled) {
    CActor::HandlePlayedSound(sound, kind, count, isEnabled);
    if (kind == 5) {
        CLevel* level = TopmostLevel__5CGameCFUiii(_g_Game, 2, 0, 0);
        CSoundFollower* follower;
        if (level) {
            CActor* found;
            FirstActorByName__10CActorTreeCFPCc(&found, ActorTreeOf(level), lbl_80286FEC);
            follower = static_cast<CSoundFollower*>(found);
        } else {
            follower = 0;
        }
        if (follower) {
            follower->m_source.Link(this);
            follower->m_isPlaying = 1;
        }
    }
}

extern "C" {
extern const float lbl_802870AC, lbl_802870B0, lbl_802870B4, lbl_802870B8;
extern const float lbl_802870BC, lbl_802870C0, lbl_802870C4;
float x_ModAngle__Ff(float);
}

// 0x801E610C
void CWavingProjectile::fn_801E610C(float time) {
    CActor* target = m_associates.Get() ? m_associates->m_fingered.Get() : 0;
    m_angle = x_ModAngle__Ff(m_angle + time * lbl_802870AC);
    vector3 direction, adjusted;

    // Turns the speed to the target before the wave.
    if (target) {
        const vector3& velocity = *fn_800D22FC();
        float speed = x_sqrt__Ff(dot(velocity, velocity));
        const vector3& destination = target->m_position;
        const vector3& position = m_position;
        vector3& heading = direction;
        float dx = destination.x - position.x;
        float dy = destination.y - position.y;
        float dz = destination.z - position.z;
        direction.x = dx;
        direction.y = dy;
        direction.z = dz;
        direction.y += lbl_802870B0;
        float square = dot(heading, heading);
        int valid = square >= lbl_802870B4;
        if (valid) {
            float scale = x_1oversqrt__Ff(square);
            heading.x *= scale;
            heading.y *= scale;
            heading.z *= scale;
        }
        if (!m_physics)
            AddPhysics();
        float vx = heading.x * speed;
        float vy = heading.y * speed;
        float vz = heading.z * speed;
        adjusted.x = vx;
        adjusted.y = vy;
        adjusted.z = vz;
        m_physics->m_velocity = adjusted;
    }
    direction = Velocity(this);
    direction.y = lbl_802870B8;
    if (NormalizeWith<lbl_802870BC, lbl_802870C0>(direction)) {
        vector3 up, side, offset, vertical, lateral;
        vector3& verticalAxis = up;
        verticalAxis.x = lbl_802870B8;
        verticalAxis.y = lbl_802870C4;
        verticalAxis.z = lbl_802870B8;
        vector3& forward = direction;
        float sideX = forward.y * up.z - forward.z * up.y;
        float sideY = forward.z * up.x - forward.x * up.z;
        float sideZ = forward.x * up.y - forward.y * up.x;
        side.x = sideX;
        side.y = sideY;
        side.z = sideZ;
        float sine, cosine;
        x_sincos__FfRfRf(m_angle, sine, cosine);
        float height = (cosine + cosine) * time;
        float width = sine * time;
        vertical.x = up.x * height;
        vertical.y = up.y * height;
        vertical.z = up.z * height;
        lateral.x = side.x * width;
        lateral.y = side.y * width;
        lateral.z = side.z * width;
        offset.x = vertical.x + lateral.x;
        offset.y = vertical.y + lateral.y;
        offset.z = vertical.z + lateral.z;
        vector3& movement = m_movement;
        movement.x += offset.x;
        movement.y += offset.y;
        movement.z += offset.z;
    }
    CActor::Update(time);
}

extern "C" {
// 0x801E64CC: the destructor
void fn_801E64CC(CWavingProjectile* self, int flags) {
    SetMethodTable(self, lbl_802CFBB0);
    __dt__6CActorFv(self, flags);
}

// 0x801E64FC: Make
CWavingProjectile* Make__8CTrackerFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CWavingProjectile* self = static_cast<CWavingProjectile*>(operator new(624));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, lbl_802CFBB0);
    self->fn_801E6560();
    return self;
}
}

// 0x801E6560
void CWavingProjectile::fn_801E6560() {
    m_angle = lbl_802870F0;
}

// 0x801E6570
int CWavingProjectile::fn_801E6570(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, lbl_8028709C); }

// 0x801E65D8
extern "C" void fn_801E65D8(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECF0 = 0;
}

struct CJoystick {
    int unknown0;
    void* m_state;  // 4
};

// The time goes faster while the button is held.
void CWindShip::Update(float time) {
    int active = 0;
    if (m_joystick && JoystickIsActive())
        active = 1;
    if (active) {
        CJoystick* joystick = static_cast<CJoystick*>(Joystick__6CActorFv(this));
        float scale = fn_800863AC(joystick->m_state, 128);
        time *= scale + scale + lbl_80287190;
    }
    CActor::Update(time);
}

extern "C" {
CWindShip* Make__9CWindShipFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CWindShip* self = static_cast<CWindShip*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__9CWindShip);
    return self;
}

// 0x801E66EC
void fn_801E66EC() {
    fn_801E65D8(1, 65535);
}

extern float lbl_80287204, lbl_80287208;
extern float lbl_8028720C, lbl_80287210;
extern float lbl_80287214, lbl_80287218, lbl_8028721C, lbl_80287220;
extern const float lbl_80287238, lbl_8028723C, lbl_80287240, lbl_80287244, lbl_80287248;
int fn_801555B4(CGame*);
void VRAM_SetWrapMode__Fii(int, int);
void DrawTexture__13CScreenSpriteFf(CScreenSprite*, float);
CScreenSprite* __ct__13CScreenSpriteFi(void*, int kind);

// The constructor. The third name is a texture here.
CDialogBackground* __ct__17CDialogBackgroundFPCcPCcPCc(CDialogBackground* self, const char* name, const char* className, const char* texture) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, 0);
    SetMethodTable(self, lbl_802D01E0);
    Assign<CScreenSprite*>(self->m_sprite, 0);
    float initialX = lbl_80287204;
    float initialY = lbl_80287208;
    Assign(self->m_startX, initialX);
    Assign(self->m_startY, initialY);
    float endY = lbl_8028720C;
    Assign(self->m_endX, initialX);
    Assign(self->m_endY, endY);
    Assign(self->m_riseTime, lbl_80287210);
    Assign(self->m_fallTime, lbl_80287214);
    Assign(self->m_holdTime, lbl_80287218);
    self->m_blend = self->m_elapsed = lbl_8028721C;
    self->m_phase = CDialogBackground::kRising;
    self->m_isRequested = 0;
    self->fn_800D6450(114);
    self->unknown115 = 2;
    self->AddPublicSetting(kAlwaysUpdates);
    CScreenSprite* sprite = __ct__13CScreenSpriteFi(operator new(80), 1);
    delete self->m_sprite;
    self->m_sprite = sprite;
    if (texture) {
        sprite->SetTexture(0, texture);
        self->m_sprite->SetSize(initialY, lbl_80287220);
        self->m_sprite->unknown20 = 4;
        self->m_sprite->unknown16 = 0;
        self->m_sprite->SetPosition(self->m_endX, self->m_endY);
    }
    return self;
}
}

static inline CDialogBackground* AsDialogBackground(CActor* actor) {
    if (actor) {
        if (IsKindOf<&lbl_802A7E20>(actor))
            return static_cast<CDialogBackground*>(actor);
    }
    return 0;
}

// Finds the background of the level, or makes it.
extern "C" CDialogBackground* DialogBackground__17CDialogBackgroundFR6CLevel(CLevel& level) {
    CActor* found;
    const char* name = lbl_80287224;
    FirstActorByName__10CActorTreeCFPCc(&found, ActorTreeOf(&level), name);
    CActor* actor = found;
    if (!actor) {
        actor = __ct__17CDialogBackgroundFPCcPCcPCc(static_cast<CDialogBackground*>(operator new(664)), name, 0, lbl_80274374);
        level.SpawnActor(actor, 0);
    }
    return AsDialogBackground(actor);
}

// 0x801E69A0
void CDialogBackground::fn_801E69A0(float time) {
    CActor::Update(time);
    m_elapsed += time;
    // Idle, rising, holding, then falling. A request can reverse the fall.
    switch (m_phase) {
    case kIdle:
        if (m_isRequested) {
            m_phase = kRising;
            m_elapsed = m_blend = lbl_80287238;
        }
        break;
    case kRising:
        if (m_elapsed >= m_riseTime) {
            m_phase = kHolding;
            m_blend = lbl_8028723C;
            m_elapsed = lbl_80287238;
        } else {
            m_blend = m_elapsed / m_riseTime;
        }
        break;
    case kHolding:
        if (m_isRequested) {
            m_elapsed = lbl_80287238;
        } else if (m_elapsed >= m_holdTime) {
            m_phase = kFalling;
            m_blend = lbl_8028723C;
            m_elapsed = lbl_80287238;
        }
        break;
    case kFalling:
        if (m_isRequested) {
            m_phase = kRising;
            m_elapsed = m_blend * m_riseTime;
        } else if (m_elapsed >= m_fallTime) {
            m_phase = kIdle;
            m_elapsed = m_blend = lbl_80287238;
        } else {
            m_blend = lbl_8028723C - m_elapsed / m_fallTime;
        }
        break;
    }
    m_isRequested = 0;
}

// 0x801E6B1C
void CDialogBackground::fn_801E6B1C() {
    if (!fn_801555B4(_g_JinxedGame)) {
        CActor::Render();
        float x0 = m_startX, x1 = m_endX;
        float x = x0 + (lbl_80287244 - x_cos__Ff(m_blend * lbl_80287240)) * lbl_80287248 * (x1 - x0);
        float y0 = m_startY, y1 = m_endY;
        float y = y0 + (lbl_80287244 - x_cos__Ff(m_blend * lbl_80287240)) * lbl_80287248 * (y1 - y0);
        m_sprite->SetPosition(x, y);
        VRAM_SetWrapMode__Fii(0, 0);
        DrawTexture__13CScreenSpriteFf(m_sprite, lbl_80287244);
    }
}

// 0x801E6C38: slot 1 of the method table. A plain function: the file that defines the first virtual function gets the method table.
extern "C" const CActor::dynamic_cast_info_type* fn_801E6C38() {
    return &lbl_802A7E20;
}

void CWings::Render() {
    CActor* owner = DrivingMachinePart();
    if (owner) {
        CMachineConnection* connection = owner->FindMachineConnection(this);
        if (connection && connection->m_bone >= 0 && connection->m_hotPoint >= 0) {
            matrix4 place;
            GetHotPoint__6CActorCFiR7matrix4(owner, connection->m_hotPoint, place);
            SetObjectToWorld__6CActorFRC7matrix4(this, place);
        }
    }
    CActor::Render();
}

extern "C" {
CWings* Make__6CWingsFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CWings* self = static_cast<CWings*>(operator new(616));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__6CWings);
    return self;
}

// 0x801E6D20: the destructor of CDialogBackground
void fn_801E6D20(CDialogBackground* self, int flags) {
    SetMethodTable(self, lbl_802D01E0);
    delete self->m_sprite;
    __dt__6CActorFv(self, flags);
}

// 0x801E6D8C: finds the background of the level.
CDialogBackground* fn_801E6D8C(CLevel& level) {
    CActor* actor;
    FirstActorByName__10CActorTreeCFPCc(&actor, ActorTreeOf(&level), lbl_80287224);
    return AsDialogBackground(actor);
}
}
