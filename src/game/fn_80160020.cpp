extern "C" {
extern void* __vt__31CVexxSpecialCaseLinkConditional;
extern const float lbl_80275E04;
void* __ct__16CLinkConditionalFv(void*);

void* __ct__31CVexxSpecialCaseLinkConditionalFv(void* self) {
    __ct__16CLinkConditionalFv(self);
    ((void**)self)[6] = &__vt__31CVexxSpecialCaseLinkConditional;
    ((int*)self)[8] = 0;
    ((int*)self)[7] = 0;
    ((float*)self)[9] = lbl_80275E04;
    ((float*)self)[10] = lbl_80275E04;
    return self;
}
}
