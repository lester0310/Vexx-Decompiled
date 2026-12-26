// Vexx (GJXP51) - The angle between an enemy and the player, and the targets of the enemies
// Range: 0x801D3288 - 0x801D35AC (804 bytes, 6 functions). INFERRED: the file name, from the class CGeneralAi.
// Built with -mps-float. Owns .rodata 0x80284A84-0x80284B28, so the constants must stay literals.
#include "game/creature_species.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80284A84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80284AB0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80284ACC[] = "Filename not saved in release builds.";
extern const char lbl_80284AF4[] = "";

extern "C" void constructPointer(ActorRef*) __asm__("__t8safe_ptr1Z6CActor");

// 0x801D3288 (392 bytes)
float CAngleBetween::ComputeAngleBetween() const {
    vector3 way = Player(m_actor.operator->())->m_position;
    way -= PositionOf(m_actor.operator->());
    vector3 forward = m_actor->ForwardInWorld();
    NormalizeFlat(way);
    NormalizeFlat(forward);
    return const_cast<CAngleBetween*>(this)->m_angle = x_acos__Ff(Dot(way, forward));
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80284B00[] = "Blocking on an async load for CRC=%x.\n";

// 0x801D3410 (76 bytes)
CGeneralAi::CTarget::CTarget() {
    constructPointer(&m_actor);
    m_kind = 0;
    m_actor.Link(0);
}

static inline int IsSet(const ActorRef& actor) {
    int isSet = 1;
    if (actor.m_target == 0)
        isSet = 0;
    return isSet;
}

// 0x801D345C (100 bytes)
const vector3& CGeneralAi::CTarget::Position() const {
    if (m_kind == 2)
        return m_point;
    if (m_kind == 1 && IsSet(m_actor))
        return m_actor->m_position;
    return m_point;
}

// 0x801D34C0 (88 bytes): the actor or the point that the target stands for, or 0
extern "C" int sym_CGeneralAi_CTarget_operator(const CGeneralAi::CTarget* target) {
    int found;
    if (target->m_kind != 0) {
        if (target->m_kind == 1) {
            found = reinterpret_cast<int>(target->m_actor());
        } else {
            found = 0;
            if (target->m_kind == 2)
                found = reinterpret_cast<int>(&target->m_point);
        }
    } else {
        found = 0;
    }
    return found;
}

// 0x801D3518 (56 bytes)
void CGeneralAi::CTarget::fn_801D3518(CActor* actor) {
    int kind = 1;
    if (!actor)
        kind = 0;
    m_kind = kind;
    m_actor.Link(actor);
}

// 0x801D3550 (92 bytes)
void CGeneralAi::CTarget::Set(const vector3& point) {
    m_kind = 2;
    m_actor.Link(0);
    m_point = point;
}
