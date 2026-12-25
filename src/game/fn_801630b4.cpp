extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern void* __vt__30CLinkEventToDisplayJinxMessage;
extern const float lbl_80276A50;

void __ct__10CLinkEventFv(void*);
void __ct__7CTextIdFv(void*);

struct TargetClass {
    char pad0[0x28];
    void* vtable;      // 0x28
    void* str_data;    // 0x2c
    char pad1[0x8];    // 0x30..0x38
    char sub_38[0x8];  // 0x38 passed to __ct__7CTextIdFv
    int field_40;      // 0x40
    int field_44;      // 0x44
    int field_48;      // 0x48
    int field_4c;      // 0x4c
    int field_50;      // 0x50
    float field_54;    // 0x54
};

TargetClass* __ct__30CLinkEventToDisplayJinxMessageFv(TargetClass* self) {
    __ct__10CLinkEventFv(self);
    self->vtable = &__vt__30CLinkEventToDisplayJinxMessage;
    self->str_data = m_EmptyData__Q25x_std6string;
    __ct__7CTextIdFv(&self->sub_38);
    self->field_44 = 1;
    self->field_54 = lbl_80276A50;
    self->field_48 = 0;
    self->field_4c = 0;
    self->field_50 = 0;
    self->field_40 = 0;
    return self;
}
}
