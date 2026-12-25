// MATCHING
// NOTES: UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv matches 61/61 instructions; external relocations normalized via ALIASES.

struct MiniCamIterator { void* node; };

extern "C" {
extern const float lbl_802810B0;
extern const float lbl_802810B4;

int list_size_safe(void* list);
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* fn_80254614(void* iterator);
void* Info_safe(void* iterator);
void* Camera__15CCameraBehaviorCFv(void* self);
void NSC_safe(void* camera, float a, float b, void* position,
              float* outX, float* outY);

void UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(char* self);
}

extern "C" void UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(char* self)
{
    void* list = self + 0x2F8;
    if (list_size_safe(list) <= 0)
        return;

    float x = lbl_802810B0;
    float y = lbl_802810B0;

    MiniCamIterator it = fn_802545F8(list);

    for (;;)
    {
        MiniCamIterator end = fn_80254608(self + 0x2F8);
        bool more = (it.node != end.node);
        if (!more)
            break;

        void* actor = fn_80254614(&it);
        NSC_safe(Camera__15CCameraBehaviorCFv(self), lbl_802810B4, lbl_802810B4,
                 static_cast<char*>(actor) + 0x48, &x, &y);

        float* info = static_cast<float*>(Info_safe(&it));
        info[0] = x;
        info[1] = y;

        it.node = *static_cast<void**>(it.node);
    }
}
