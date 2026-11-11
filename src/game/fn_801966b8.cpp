extern "C" {
extern const float lbl_802A7A9C;

void fn_8017416C(float*, void*);
void fn_801746A0(void*, const float*, float);

void fn_801966B8(void* actor)
{
    float position[3];
    fn_8017416C(position, actor);
    fn_801746A0(actor, position, lbl_802A7A9C);
}
}
