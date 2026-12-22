// Vexx (GJXP51), 0x80164168-0x8016527C.
// Player attack collision: stationary and swept spheres, recent attack history.
// Recovered from retail instructions; remains NonMatching pending strict verification.

struct AttackVector { float x, y, z; };
struct AttackBox { AttackVector low, high; };
struct AttackCandidates {
    char** begin;
    char** end;
    char** capacity;
    char* storage[300];
    AttackCandidates() : begin(storage), end(storage), capacity(storage + 300) {}
};
struct AttackCollision {
    char beforePosition[24];
    AttackVector position;
    char beforeIndex[64];
    int index;
};
struct AttackEvent { int attack, zero0, zero1, one; };
struct AttackColour {
    char r, g, b, a;
    void White() { a = -1; r = -1; b = -1; g = -1; }
};
struct AttackPredicateEntry {
    short delta, unused;
    int (*call)(char*, char*);
};
struct AttackTypeEntry {
    short delta, unused;
    char* (*call)(char*);
};
struct AttackEventEntry {
    short delta, unused;
    void (*call)(char*, int, char*, AttackEvent*);
};

extern "C" {
extern const float lbl_80276F7C, lbl_80276F80, lbl_80276F84;
extern char lbl_802A7D00;
extern int lbl_8030A908[];  // options object, 10 fields
void fn_8004FE84(char*, AttackCandidates*, AttackBox*, int);
int fn_800D3DC0(char*, AttackVector*, const AttackVector*, float, int);
int fn_800D3C0C(char*, AttackCollision*, const AttackVector*, const AttackVector*, float, int);
void WorldPosition__6CActorCFRC7vector3(AttackVector*, char*, const AttackVector*);
void LocalPosition__6CActorCFRC7vector3(AttackVector*, char*, const AttackVector*);
int HasRecentVictim__20CRecentPlayerAttacksP6CActor(char*, char*);
char* fn_80167398(char*, int);
char* fn_801673D4(char*);
void fn_8016527C(char*, char*, AttackVector*, int, char*);
void fn_80165FB0(char*, char*, AttackVector*);
void fn_801671CC(char*, char*, char*, int, const AttackVector*, const AttackVector*);
unsigned char NonCollidingFaceFlags__15CollisionOctreev();
void SetNonCollidingFaceFlags__15CollisionOctreeUc(unsigned char);
int FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
    char*, AttackCollision*, const AttackVector*, const AttackVector*, float);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(char*, char*);
void Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(AttackBox*, const AttackVector*, float, const AttackVector*);
}

static inline int AttackFlags(char* actor, int offset, unsigned int mask) {
    int result = 1;
    if (!(*(unsigned int*)(actor + offset) & mask)) result = 0;
    return result;
}
static inline int AttackDebug() {
    int enabled = 0;
    if (lbl_8030A908[2] && lbl_8030A908[0]) enabled = 1;
    return enabled;
}
static inline int AttackPointer(void* pointer) {
    int result = 1;
    if (!pointer) result = 0;
    return result;
}
static inline int AttackCollidable(char* actor) {
    int result = 0;
    if (AttackFlags(actor, 0x40, 0x80) && actor[0x2e] != 0 &&
        AttackPointer(*(void**)(actor + 0xa4))) result = 1;
    return result;
}
static inline int AttackPredicate(char* actor, char* other) {
    AttackPredicateEntry* entry = (AttackPredicateEntry*)(*(char**)(actor + 0x260) + 0xf0);
    return entry->call(actor + entry->delta, other);
}
static inline int AttackAllowed(char* actor, char* player) {
    int result = 0;
    if (AttackCollidable(actor) && AttackCollidable(player) &&
        !AttackFlags(player, 0x34, *(unsigned int*)(actor + 0x224)) &&
        AttackFlags(player, 0x34, *(unsigned int*)(actor + 0x21c) | *(unsigned int*)(actor + 0x220)) &&
        !AttackFlags(actor, 0x34, *(unsigned int*)(player + 0x224)) &&
        (!AttackFlags(actor, 0x44, 2) || AttackPredicate(actor, player)) &&
        (!AttackFlags(player, 0x44, 2) || AttackPredicate(player, actor))) result = 1;
    return result;
}
static inline char* AttackExcludedType(char* actor) {
    char* result = 0;
    if (actor) {
        AttackTypeEntry* entry = (AttackTypeEntry*)(*(char**)(actor + 0x260) + 8);
        char* type = entry->call(actor + entry->delta);
        int matches = 0;
        if (type == &lbl_802A7D00 || (type &&
            dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                &lbl_802A7D00, *(char**)type))) matches = 1;
        if (matches) result = actor;
    }
    return result;
}
static inline void AttackBounds(AttackBox* box, const AttackVector* p, float radius) {
    box->low.x = p->x - radius;
    box->low.y = p->y - radius;
    box->low.z = p->z - radius;
    box->high.x = p->x + radius;
    box->high.y = p->y + radius;
    box->high.z = p->z + radius;
}
static inline void AttackDifference(AttackVector* result, const AttackVector& a, const AttackVector& b) {
    result->x = a.x - b.x; result->y = a.y - b.y; result->z = a.z - b.z;
}
static inline float AttackDistanceSquared(const AttackVector& a) {
    return a.z * a.z + (a.x * a.x + a.y * a.y);
}

extern "C" void fn_80164168(char* attack, const AttackVector* position, char* player, int attackIndex) {
    char* level = *(char**)(player + 0x58);
    float radius;
    if (*(float*)(attack + 4) != lbl_80276F7C) radius = *(float*)(attack + 4);
    else radius = lbl_80276F80;
    AttackBox bounds;
    AttackCandidates candidates;
    char* recent = attackIndex >= 0 ? fn_80167398(player + 0x7c8, attackIndex) : 0;
    if (*(int*)(attack + 0x28)) {
        AttackVector point, delta, sweep;
        AttackCollision collision;
        union Response { AttackVector world; AttackEvent event; } response;
        AttackVector forward;
        const AttackVector* localPoint = (AttackVector*)(attack + 0x2c);
        WorldPosition__6CActorCFRC7vector3(&point, player, localPoint);
        AttackBounds(&bounds, &point, radius);
        AttackColour colour;
        if (AttackDebug()) colour.White();
        fn_8004FE84(level, &candidates, &bounds, 0x401);
        for (char** it = candidates.begin; it != candidates.end; ++it) {
            char* actor = *it;
            if (!AttackCollidable(actor) || actor == player || !AttackAllowed(actor, player) ||
                AttackFlags(actor, 0x34, 2)) continue;
            AttackDifference(&delta, *(AttackVector*)(actor + 0x48), point);
            float distance = *(float*)(actor + 0x54) + radius;
            if (!(AttackDistanceSquared(delta) < distance * distance)) continue;
            int index = fn_800D3DC0(actor, &delta, &point, radius, 0x40);
            if (index < 0 || HasRecentVictim__20CRecentPlayerAttacksP6CActor(player + 0x7c8, actor)) continue;
            AttackColour hitColour;
            if (AttackDebug()) hitColour.White();
            fn_8016527C(attack, actor, &delta, index, player);
        }
        if (*(float*)(attack + 8) > lbl_80276F7C) {
            char* latest = fn_801673D4(player + 0x7c8);
            if (*(char**)(level + 0x198)) *candidates.end++ = *(char**)(level + 0x198);
            delta = *(AttackVector*)(latest ? latest + 0x18 : player + 0x48);
            AttackDifference(&sweep, point, delta);
            AttackColour startColour, endColour;
            if (AttackDebug()) { startColour.White(); endColour.White(); }
            int found = 0;
            for (char** it = candidates.begin; it != candidates.end && !found; ++it) {
                char* actor = *it;
                if (AttackExcludedType(actor) || actor == player) continue;
                if (!AttackFlags(actor, 0x34, 1) && !AttackFlags(actor, 0x34, 2) && !AttackFlags(actor, 0x34, 0x100)) continue;
                char* movement = *(char**)(actor + 0x200);
                if ((movement ? *(float*)(movement + 4) : lbl_80276F7C) != lbl_80276F7C) continue;
                unsigned char oldFlags = NonCollidingFaceFlags__15CollisionOctreev();
                SetNonCollidingFaceFlags__15CollisionOctreeUc(oldFlags | 0x20);
                found = FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
                    actor, &collision, &delta, &sweep, *(float*)(attack + 8));
                SetNonCollidingFaceFlags__15CollisionOctreeUc(oldFlags);
                if (found) {
                    AttackColour blockColour;
                    if (AttackDebug()) blockColour.White();
                    forward.x = lbl_80276F7C; forward.y = lbl_80276F7C; forward.z = lbl_80276F84;
                    WorldPosition__6CActorCFRC7vector3(&response.world, player, &forward);
                    fn_80165FB0(attack, player, &response.world);
                    response.event.attack = *(int*)(attack + 0x20); response.event.zero0 = 0; response.event.zero1 = 0; response.event.one = 1;
                    AttackCollision* previous = *(AttackCollision**)(level + 0x1b4);
                    *(AttackCollision**)(level + 0x1b4) = &collision;
                    AttackEventEntry* entry = (AttackEventEntry*)(*(char**)(player + 0x260) + 0x68);
                    entry->call(player + entry->delta, 0x2f, actor, &response.event);
                    *(AttackCollision**)(level + 0x1b4) = previous;
                }
            }
        }
        if (*(float*)(attack + 0x38) > lbl_80276F7C)
            fn_801671CC(player + 0x7c8, player, attack, -1, localPoint, &point);
    } else if (!recent) {
        AttackVector point;
        AttackColour colour;
        if (AttackDebug()) colour.White();
        AttackBounds(&bounds, position, radius);
        fn_8004FE84(level, &candidates, &bounds, 0x401);
        for (char** it = candidates.begin; it != candidates.end; ++it) {
            char* actor = *it;
            if (!AttackCollidable(actor) || actor == player || !AttackAllowed(actor, player) ||
                AttackFlags(actor, 0x34, 2)) continue;
            AttackDifference(&point, *(AttackVector*)(actor + 0x48), *position);
            float distance = *(float*)(actor + 0x54) + radius;
            if (!(AttackDistanceSquared(point) < distance * distance)) continue;
            int index = fn_800D3DC0(actor, &point, position, radius, 0x40);
            if (index < 0) continue;
            AttackColour hitColour;
            if (AttackDebug()) hitColour.White();
            fn_8016527C(attack, actor, &point, index, player);
        }
        if (attackIndex >= 0) {
            LocalPosition__6CActorCFRC7vector3(&point, player, position);
            fn_801671CC(player + 0x7c8, player, attack, attackIndex, &point, position);
        }
    } else {
        AttackVector point, delta;
        AttackCollision collision;
        AttackVector local, forward;
        point = *(AttackVector*)(recent + 0x18);
        AttackDifference(&delta, *position, point);
        AttackColour colour;
        if (AttackDebug()) colour.White();
        Enclose__Q212Intersection4CBoxFRC7vector3fRC7vector3(&bounds, &point, radius, &delta);
        fn_8004FE84(level, &candidates, &bounds, 0x401);
        AttackColour queryColour;
        if (AttackDebug()) queryColour.White();
        for (char** it = candidates.begin; it != candidates.end; ++it) {
            char* actor = *it;
            if (AttackFlags(actor, 0x34, 2) || actor == player || !AttackAllowed(actor, player)) continue;
            if (fn_800D3C0C(actor, &collision, &point, &delta, radius, 0x40)) {
                AttackColour hitColour;
                if (AttackDebug()) hitColour.White();
                fn_8016527C(attack, actor, &collision.position, collision.index, player);
            }
        }
        if (*(float*)(attack + 8) > lbl_80276F7C) {
            AttackColour blockColour;
            if (AttackDebug()) blockColour.White();
            if (*(char**)(level + 0x198)) *candidates.end++ = *(char**)(level + 0x198);
            int found = 0;
            for (char** it = candidates.begin; it != candidates.end && !found; ++it) {
                char* actor = *it;
                if (AttackExcludedType(actor) || actor == player) continue;
                if (FindClosestBlockingCollisionFromSphere__6CActorCFR10CCollisionRC7vector3RC7vector3f(
                    actor, &collision, &point, &delta, *(float*)(attack + 8))) {
                    forward.x = lbl_80276F7C; forward.y = lbl_80276F7C; forward.z = lbl_80276F84;
                    found = 1;
                    WorldPosition__6CActorCFRC7vector3(&local, player, &forward);
                    fn_80165FB0(attack, player, &local);
                }
            }
        }
        *(AttackVector*)(recent + 0x18) = *position;
        LocalPosition__6CActorCFRC7vector3(&local, player, position);
        *(AttackVector*)(recent + 0x0c) = local;
    }
}
