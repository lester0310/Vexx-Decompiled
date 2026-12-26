#ifndef GAME_CREATURE_HELPER_TYPES_HPP
#define GAME_CREATURE_HELPER_TYPES_HPP
// Declarations that Generator.cpp, PlayerLineMonitor.cpp, PlayerProximityMonitor.cpp, CinemaDarby.cpp, Tracker.cpp, WindShip.cpp, DialogBackgroundA.cpp share.
// Vexx (GJXP51) - Actors around the creatures: respawner, generator, monitors of the player, tracker, wind ship, dialog background
// Range: 0x801E4414 - 0x801E6E30 (73 functions)
#include "game/creature_respawner.hpp"
class CActorTree;
struct CDebugI;
struct CGame;

extern "C" {
void __ct__6CActorFPCcPCcPCc_800BA2D4(CActor*, const char* name, const char* className, const char* geometryFileName);
void __dt__6CActorFv(CActor*, int flags);
CActor* Player__11CJinxedGameCFv(CGame*);
void FirstActorByName__10CActorTreeCFPCc(CActor** found, CActorTree*, const char* name, ...);
void Print__7CDebugIFiPCce(CDebugI*, int, const char*, ...);
extern CGame* _g_JinxedGame;
extern CDebugI lbl_80309C00;
}


static const CActor::PublicSettingType kAlwaysUpdates = static_cast<CActor::PublicSettingType>(0x80000);  // INFERRED: the name

static inline CActorTree* ActorTreeOf(const CLevel* level) { return level->m_actors; }

template <const CActor::dynamic_cast_info_type* Type>
static inline int IsKindOf(const CActor* actor) {
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    int matches = 0;
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type != 0 && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent) != 0))
        matches = 1;
    return matches;
}

// Writes through a plain reference: the compiler keeps the order of the stores.
template <class T>
static inline void Assign(T& field, const T& value) { field = value; }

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


static inline float dot(const vector3& a, const vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline int NormalizeRescaled(vector3& v) {
    // Retry at a larger scale when the original vector is too short.
    float square = dot(v, v);
    if (square >= 1e-07f) {
        square = x_1oversqrt__Ff(square);
        v.x *= square;
        v.y *= square;
        v.z *= square;
        return 1;
    } else {
        float sx = v.x * 1000000.0f;
        float sy = v.y * 1000000.0f;
        float sz = v.z * 1000000.0f;
        square = sx * sx + sy * sy + sz * sz;
        if (square >= 1e-07f) {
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


#endif
