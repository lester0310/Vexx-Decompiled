extern "C" {
extern const float lbl_80276C7C;
void Apply2__9CMaterialCFR6CActorR6CActor(void* mat, void* player, void* p3);
void addnoise_safe(void* player, float noise);

void apply2_safe(void* self, void* player, void* p3)
{
    float val = *(float*)((char*)self + 0x30);
    if (val != lbl_80276C7C)
    {
        int b = 1;
        if ((*(unsigned int*)((char*)player + 0x34) & 8) == 0) b = 0;
        if (b != 0)
        {
            addnoise_safe(player, val);
        }
    }
    Apply2__9CMaterialCFR6CActorR6CActor(self, player, p3);
}
}
