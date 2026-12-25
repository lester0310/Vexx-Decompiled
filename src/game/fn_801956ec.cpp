
#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CDB4;
extern const float lbl_8027CDB0;

float *fn_8022DBB4(float *a, float *b) __asm__("fn_0x8022DBB4");

}

void CPlayerObject::OnFireSetup(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    struct {
        float arg0;
        float arg1;
        int pad[4];
    } frame;
    object->unknown112 = 1;
    object->SetupFireBounce();

    CActorHealth* physics = object->m_health.Get();
    float first = physics != 0
        ? physics->m_hitStunLeft
        : lbl_8027CDB4;
    float second = lbl_8027CDB0;

    frame.arg0 = first;
    frame.arg1 = second;
    float *result = fn_8022DBB4(&frame.arg0, &frame.arg1);
    float value = *result;

    void *linked = object->fn_800D231C();
    *(float *)((char *)linked + 0x18) = value;

    object->m_fireCount = 1;
    reinterpret_cast<int&>(object->m_pole) = 0;
    object->unknown2708 = second;
}
