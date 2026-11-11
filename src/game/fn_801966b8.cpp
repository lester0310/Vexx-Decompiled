extern "C" {
extern const float lbl_802A7A9C;

struct Vec3 { float x, y, z; };

void fn_8017416C(float*, void*);
void fn_801746A0(void*, Vec3, float);

void fn_801966B8(void* actor)
{
    float position[3];
    fn_8017416C(position, actor);
    fn_801746A0(actor, *reinterpret_cast<Vec3*>(position), lbl_802A7A9C);
}
}
