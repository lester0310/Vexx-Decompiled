struct ListNode {
    ListNode* next;
    ListNode* prev;
    int active;
};

extern "C" {
extern int lbl_8031EAF8;
extern ListNode m_pSumo__Q26Bosses6CSumo1;
void fn_801B3204(int flag, unsigned int key);
}

void fn_801B3204(int flag, unsigned int key) {
    if (key != 0xffff) return;
    if (flag != 0) {
        m_pSumo__Q26Bosses6CSumo1.prev = 0;
        lbl_8031EAF8 = 0;
        m_pSumo__Q26Bosses6CSumo1.next = 0;
        m_pSumo__Q26Bosses6CSumo1.active = 0;
    } else {
        if (m_pSumo__Q26Bosses6CSumo1.active == 0) return;
        ListNode* next = m_pSumo__Q26Bosses6CSumo1.next;
        ListNode* prev = m_pSumo__Q26Bosses6CSumo1.prev;
        next->prev = prev;
        prev->next = next;
    }
}
