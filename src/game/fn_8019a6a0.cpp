// NONMATCHING: 56/60 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### fn_8019a6a0 — BLOCKED (56/60, 240 B = 240 B)

extern "C" {
extern const float lbl_8027D4E8;
extern const float lbl_8027D4EC;

int fn_800767E4(void*);
void fn_8019A790(void*, void*);
float x_1oversqrt__Ff(float);

struct Vector3
{
    float x, y, z;
};

int fn_8019A6A0(char* self, Vector3* position)
{
    char* level = *(char**)(self + 88);
    void* handle = *(void**)(level + 260);

    if (handle != 0)
    {
        *(int*)(self + 720) = *(int*)(self + 716);
        int id = fn_800767E4(handle);
        *(int*)(self + 716) = id;
        if (id != -1)
            fn_8019A790(self, position);
    }
    else
    {
        char* source = *(char**)(self + 616);
        float x = position->x - *(float*)(source + 72);
        float z = position->z - *(float*)(source + 80);
        Vector3* dest = (Vector3*)(self + 648);
        dest->x = x;
        dest->y = lbl_8027D4E8;
        dest->z = z;

        float len2 = dest->x * dest->x + dest->y + dest->z * dest->z;
        bool normalize = len2 >= lbl_8027D4EC;
        if (normalize)
        {
            float inv = x_1oversqrt__Ff(len2);
            dest->x *= inv;
            dest->y *= inv;
            dest->z *= inv;
        }
    }
    return 1;
}
}
