// 0x80184624: Evaluate carried object mass and encumbrance factor
extern "C" float fn_80184624(void* carriedActor)
{
    if (carriedActor == 0)
        return 1.0f;
    char* a = static_cast<char*>(carriedActor);
    float mass = *reinterpret_cast<float*>(a + 0x204);
    return mass > 0.0f ? mass : 1.0f;
}
