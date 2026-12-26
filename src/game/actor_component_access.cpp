// CActor: type hierarchy, transform refresh and access to the parts.
#include "game/actor.hpp"

extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;

// CActor::dynamic_cast_info__6CActorCFv, slot 1 of the method table. It stays a plain function: the compiler puts the method table into the
// unit that defines the first virtual function, and retail has the table in another place.
extern "C" const CActor::dynamic_cast_info_type* dynamic_cast_info__6CActorCFv() {
    return &m_dynamic_cast_info__6CActor;
}

int CActor::dynamic_cast_type_is_in_hierarchy(const dynamic_cast_info_type* type, const dynamic_cast_info_type* current) {
    return type == current || (current && dynamic_cast_type_is_in_hierarchy(type, current->m_parent));
}

const matrix4* CActor::Refresh() const {
    if (m_oldParts) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    return &m_objectToWorld;
}

const vector3* CActor::fn_800D22F4() const {
    return &m_position;
}

const vector3* CActor::fn_800D22FC() const {
    const vector3* velocity;
    if (m_physics) velocity = &m_physics->m_velocity;
    else velocity = &m_ZeroVector;
    return velocity;
}

CActorHealth* CActor::fn_800D231C() {
    if (!m_health.Get()) AddHealthInfo();
    return m_health.Get();
}

int CActor::fn_800D2358(int settings) const {
    return (m_settings & settings) ? 1 : 0;
}

vector3 CActor::CameraTrackingPosition() {
    return m_position;
}

const vector3* CActor::fn_800D2394() const {
    return &m_scale;
}

unsigned char CActor::fn_800D239C() const {
    return m_isActive;
}

int CActor::ShouldPlaySound(int) const {
    return 1;
}

CActorAssociates* CActor::AddAssociatesIntermediate() {
    if (!m_associates.Get()) AddAssociates();
    return m_associates.Get();
}

CActorSpecialties* CActor::fn_800D23E8() {
    if (!m_specialties.Get()) AddSpecialties();
    return m_specialties.Get();
}

int CActor::JoystickIsActive() const {
    const CActorJoystickInfo* joystick = m_joystick;
    int result = 0;
    if (joystick->m_isActive && !joystick->m_isMultiple) result = !joystick->m_isInUse;
    return result;
}

int CActor::JoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isMultiple;
}

int CActor::InUseJoysticksAreActive() const {
    return m_joystick->m_isActive && m_joystick->m_isInUse;
}

int CActor::GroundInfoIsActive() const {
    return m_specialties->m_groundInfo->m_isActive;
}

int CActor::LastJoystickId() const {
    if (m_joystick) return m_joystick->m_lastId;
    return 8;
}
