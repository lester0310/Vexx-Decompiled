#include "game/follow_camera.hpp"

static float step_component(float current, float target, float limit)
{
    float difference = target - current;
    if (difference < -limit) return current - limit;
    if (difference > limit) return current + limit;
    return target;
}

extern "C" void fn_80208828(vector3* current, const vector3* target, float rate, float delta)
{
    const float limit = rate * delta;
    current->X = step_component(current->X, target->X, limit);
    current->Y = step_component(current->Y, target->Y, limit);
    current->Z = step_component(current->Z, target->Z, limit);
}
