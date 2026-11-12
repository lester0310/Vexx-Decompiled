// NONMATCHING: 260/264 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: - `fn_801ad12c` — 65/66 insns (260/264 B). Same single missing list-pointer `mr`. Class 4 register matrix.

struct MiniCamIterator { void* node; };

template <class T> static inline T vmax(T a, T b) {
    return (a < b) ? b : a;
}

extern "C" {
extern const float lbl_802810B8;

int list_size_safe(void* list);
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* Info_safe(void* iterator);

float fn_801AD12C(char* self);
}

extern "C" float fn_801AD12C(char* self)
{
    void* list = self + 0x2F8;
    float result = lbl_802810B8;

    void* endList = list;
    if (list_size_safe(list) > 0)
    {
        MiniCamIterator it = fn_802545F8(list);
        void* endList = list;

        for (;;)
        {
            MiniCamIterator end = fn_80254608(endList);
            bool more = (it.node != end.node);
            if (!more)
                break;

            float* info = static_cast<float*>(Info_safe(&it));

            float v = info[0];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            v = info[1];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            it.node = *static_cast<void**>(it.node);
        }
    }

    return result;
}
