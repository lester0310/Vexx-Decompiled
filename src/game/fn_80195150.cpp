extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD98;

float x_sqrt__Ff(float);

void KnockedBackLandAdvance__13CPlayerObjectFR6CActorf(void* actor)
{
    char* p = static_cast<char*>(actor);
    void* physics = *reinterpret_cast<void**>(p + 0x114);
    const float* velocity = physics != 0
        ? reinterpret_cast<const float*>(static_cast<char*>(physics) + 0x1C)
        : m_ZeroVector__6CActor;
    float y = velocity[1];
    float x = velocity[0];
    float sum_xy = x * x + y * y;
    float z = velocity[2];
    float speed = x_sqrt__Ff(z * z + sum_xy);

    if (speed < lbl_8027CD98)
    {
        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 0x68);
    }
}
}
