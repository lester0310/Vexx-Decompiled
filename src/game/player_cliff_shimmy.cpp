extern "C" float x_ModAngle2__Ff(float);
extern "C" void fn_80117474(float*, int, float, float, float);

// 0x80168B1C: Player cliff shimmy lateral movement and alignment
extern "C" void fn_80168B1C(void* player, float deltaX, float deltaTime)
{
    char* p = static_cast<char*>(player);
    float currentAngle = *reinterpret_cast<float*>(p + 0x4B0);
    float targetAngle = currentAngle + deltaX * deltaTime;

    fn_80117474(&targetAngle, 1, 0.05f, 0.016666668f, deltaTime);
    targetAngle = x_ModAngle2__Ff(targetAngle);

    *reinterpret_cast<float*>(p + 0x4B0) = targetAngle;
    *reinterpret_cast<float*>(p + 0x8BC) = targetAngle * 57.295776f;
}
