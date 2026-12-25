extern "C" {
extern const float lbl_80275080; // 0.0f
extern const float lbl_80275084; // 1.0f

char* FinalText__7CWidgetCFv(void*);
int compare__Q25x_std6stringCFPCc(const void*, const char*);
void* __as__Q25x_std6stringFPCc(void*, const char*);
void SetAlpha__6CActorFf(void*, float);
void Render__7CWidgetFv(void*);

void Render__22CAstaniTranslatingTextFv(char* self) {
    char* str29 = self + 0x340;
    const char* r30 = FinalText__7CWidgetCFv(self);

    bool b = compare__Q25x_std6stringCFPCc(str29, r30) != 0;
    if (b) {
        __as__Q25x_std6stringFPCc(str29, r30);
        *(float*)(self + 0x348) = lbl_80275080;
    }

    float f0 = *(float*)(self + 0x348);
    float f1 = lbl_80275084;
    if (f0 < f1) {
        *(int*)(self + 0x2f8) = *(int*)(self + 0x344);
        SetAlpha__6CActorFf(self, f1 - f0);

        char* vtab = *(char**)(self + 0x260);
        short offset = *(short*)(vtab + 0x378);
        void (*fn)(void*) = *(void (**)(void*))(vtab + 0x37c);
        fn(self + offset);

        Render__7CWidgetFv(self);
    }

    const float* pf0 = &lbl_80275080;
    float current = *(float*)(self + 0x348);
    if (current > *pf0) {
        *(int*)(self + 0x2f8) = 0;
        SetAlpha__6CActorFf(self, current);

        char* vtab = *(char**)(self + 0x260);
        short offset = *(short*)(vtab + 0x378);
        void (*fn)(void*) = *(void (**)(void*))(vtab + 0x37c);
        fn(self + offset);

        Render__7CWidgetFv(self);
    }
}
}
