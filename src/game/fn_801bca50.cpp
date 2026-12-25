// Vexx (GJXP51) - Span Area 1: fn_801bca50
// Address: 0x801BCA50 - 0x801BCB5C (size 0x10C)
// Symbol: fn_801BCA50 (fn_801BCA50)

struct List {
    void* next;
    void* prev;
    int count;
};

extern "C" {
extern const float lbl_80282CE8;
extern const float lbl_80282CEC;
extern const float lbl_80282CF0;
extern const float lbl_80282CF4;

extern int lbl_8031EB44;
extern List m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern float lbl_8031EB54;
extern List lbl_8031EB58;
extern float lbl_8031EB64;
extern float lbl_8031EB68;
extern float lbl_8031EB6C;
extern float lbl_8031EB70;
extern float lbl_8031EB74;

void fn_801BCA50(int object, int id) {
    if (id != 0xFFFF) {
        return;
    }

    if (object != 0) {
        float a = lbl_80282CE8;
        float b = lbl_80282CEC;
        float c = lbl_80282CF0;
        float d = lbl_80282CF4;

        lbl_8031EB44 = 0;
        m_pCitadelRegion__Q26Bosses9CBaseYabu.next = 0;
        m_pCitadelRegion__Q26Bosses9CBaseYabu.prev = 0;
        m_pCitadelRegion__Q26Bosses9CBaseYabu.count = 0;
        lbl_8031EB54 = a * a;
        lbl_8031EB58.next = 0;
        lbl_8031EB58.prev = 0;
        lbl_8031EB58.count = 0;
        lbl_8031EB64 = b * b;
        lbl_8031EB68 = b * b;
        lbl_8031EB6C = c * c;
        lbl_8031EB70 = d * d;
        lbl_8031EB74 = a * a;
    } else {
        List* list = &lbl_8031EB58;
        if (list->count != 0) {
            void* next = list->next;
            void* prev = list->prev;
            *(void**)((char*)next + 4) = prev;
            *(void**)prev = next;
        }
        list = &m_pCitadelRegion__Q26Bosses9CBaseYabu;
        if (list->count != 0) {
            void* next = list->next;
            void* prev = list->prev;
            *(void**)((char*)next + 4) = prev;
            *(void**)prev = next;
        }
    }
}
}
