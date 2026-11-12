// NONMATCHING: 240/244 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: - `fn_801ad038` — 60/61 insns (240/244 B). Body matches retail instruction-for-instruction except one missing 

struct MiniCamIterator { void* node; };

extern "C" {
extern const float lbl_802810B0;
extern const float lbl_802810B4;

int list_size_safe(void* list);
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* fn_80254614(void* iterator);
void* Info_safe(void* iterator);
void* fn_80116DA4(void* self);
void NSC_safe(void* camera, float a, float b, void* position,
              float* outX, float* outY);

void fn_801AD038(char* self);
}

extern "C" void fn_801AD038(char* self)
{
    void* list = self + 0x2F8;
    if (list_size_safe(list) <= 0)
        return;

    void* endList = list;
    float x = lbl_802810B0;
    float y = lbl_802810B0;

    MiniCamIterator it = fn_802545F8(list);

    for (;;)
    {
        MiniCamIterator end = fn_80254608(endList);
        bool more = (it.node != end.node);
        if (!more)
            break;

        void* actor = fn_80254614(&it);
        NSC_safe(fn_80116DA4(self), lbl_802810B4, lbl_802810B4,
                 static_cast<char*>(actor) + 0x48, &x, &y);

        float* info = static_cast<float*>(Info_safe(&it));
        info[0] = x;
        info[1] = y;

        it.node = *static_cast<void**>(it.node);
    }
}
