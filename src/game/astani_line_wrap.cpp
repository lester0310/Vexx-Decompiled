extern "C" {
extern const float lbl_802750B4;
extern const float lbl_802750B8;

float* fn_0x8022DBB4(float*, const float*);
void fn_800F054C(void*, float);
void PrepareTextId__22CAstaniTranslatingTextFv(void*);

void Update__22CAstaniTranslatingTextFf(void* self, float arg)
{
    char* p = static_cast<char*>(self);
    if (*reinterpret_cast<float*>(p + 0x348) < lbl_802750B4)
    {
        float limit[4];
        limit[0] = lbl_802750B4;
        *reinterpret_cast<float*>(p + 0x348) =
            *reinterpret_cast<float*>(p + 0x348) + arg / lbl_802750B8;
        float* clamped = fn_0x8022DBB4(
            reinterpret_cast<float*>(p + 0x348), limit);
        *reinterpret_cast<float*>(p + 0x348) = *clamped;
    }
    fn_800F054C(self, arg);
    PrepareTextId__22CAstaniTranslatingTextFv(self);
}
}
