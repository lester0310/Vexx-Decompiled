struct ListNode {
    ListNode* next;
    ListNode* prev;
    int active;
};

extern "C" {
extern int lbl_8031EAF8;
extern ListNode lbl_8031EAFC;
void fn_801B3204(int flag, unsigned int key);
}

void fn_801B3204(int flag, unsigned int key) {
    if (key != 0xffff) return;
    if (flag != 0) {
        lbl_8031EAFC.prev = 0;
        lbl_8031EAF8 = 0;
        lbl_8031EAFC.next = 0;
        lbl_8031EAFC.active = 0;
    } else {
        if (lbl_8031EAFC.active == 0) return;
        ListNode* next = lbl_8031EAFC.next;
        ListNode* prev = lbl_8031EAFC.prev;
        next->prev = prev;
        prev->next = next;
    }
}
