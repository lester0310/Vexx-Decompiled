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
extern List m_pYabu__Q26Bosses12CNormalYabu1;
extern float lbl_8031EB64;
extern float MIN_FIREBALL_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
extern float MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
extern float MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;
extern float MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_;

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
        m_pYabu__Q26Bosses12CNormalYabu1.next = 0;
        m_pYabu__Q26Bosses12CNormalYabu1.prev = 0;
        m_pYabu__Q26Bosses12CNormalYabu1.count = 0;
        lbl_8031EB64 = b * b;
        MIN_FIREBALL_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ = b * b;
        MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ = c * c;
        MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ = d * d;
        MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ = a * a;
    } else {
        List* list = &m_pYabu__Q26Bosses12CNormalYabu1;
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
