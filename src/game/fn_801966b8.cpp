extern "C" {
extern const float lbl_802A7A9C;

struct Vec3 { float x, y, z; };

void fn_8017416C(float*, void*);
void MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(void*, Vec3, float);

void fn_801966B8(void* actor)
{
    float position[3];
    fn_8017416C(position, actor);
    MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(actor, *reinterpret_cast<Vec3*>(position), lbl_802A7A9C);
}
}
