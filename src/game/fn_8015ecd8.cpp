// Vexx (GJXP51) - Span Area 1: fn_8015ecd8
// Address: 0x8015ECD8 - 0x8015EDB0 (size 0xD8)
// Symbol: fn_8015ECD8 (fn_8015ECD8)

extern "C" {
extern const float lbl_80275890;
extern const float lbl_80275894;

void* fn_8024FB5C(void* first, void* last, void* d_first);

struct Entry {
    int m_val;
    float m_timer;
};

void fn_8015ECD8(char* self, float dt) {
    char stack_pad[16];
    (void)stack_pad;

    Entry* cur = (Entry*)(self + 0xB0);
    int offset = *(int*)(self + 0xC8) * 8 + 0xB0;
    Entry* end = (Entry*)(self + offset);

    if (cur != end) {
        float fdiv = dt / lbl_80275890;
        float limit = lbl_80275894;
        do {
            cur->m_timer += fdiv;
            if (cur->m_timer >= limit) {
                int count2 = *(int*)(self + 0xC8);
                Entry* end2 = (Entry*)(self + (count2 * 8 + 0xB0));
                *(int*)(self + 0x84) += cur->m_val;
                fn_8024FB5C(cur + 1, end2, cur);
                *(int*)(self + 0xC8) = *(int*)(self + 0xC8) - 1;
                cur--;
            }
            cur++;
            offset = *(int*)(self + 0xC8) * 8 + 0xB0;
            end = (Entry*)(self + offset);
        } while (cur != end);
    }
}
}
