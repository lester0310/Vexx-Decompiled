extern "C" float x_ModAngle2__Ff(float);

// 0x80178218: Water turning orientation adjustment
extern "C" void fn_80178218(void* player)
{
    char* p = static_cast<char*>(player);
    float angle = *reinterpret_cast<float*>(p + 0x4B0);
    angle = x_ModAngle2__Ff(angle);
    *reinterpret_cast<float*>(p + 0x4B0) = angle;
}
