extern "C" float x_ModAngle2__Ff(float);

// 0x8018173C: Continuous 360-degree claw spin attack
extern "C" void fn_8018173C(void* player, float rotationSpeed, float elapsed)
{
    char* p = static_cast<char*>(player);
    float angle = *reinterpret_cast<float*>(p + 0x4B0);
    angle += rotationSpeed * elapsed;
    angle = x_ModAngle2__Ff(angle);
    *reinterpret_cast<float*>(p + 0x4B0) = angle;

    *reinterpret_cast<float*>(p + 0x8B4) += elapsed;
}
