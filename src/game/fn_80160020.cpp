extern "C" {
extern void* lbl_802B3B38;
extern const float lbl_80275E04;
void* fn_80057E68(void*);

void* fn_80160020(void* self) {
    fn_80057E68(self);
    ((void**)self)[6] = &lbl_802B3B38;
    ((int*)self)[8] = 0;
    ((int*)self)[7] = 0;
    ((float*)self)[9] = lbl_80275E04;
    ((float*)self)[10] = lbl_80275E04;
    return self;
}
}
