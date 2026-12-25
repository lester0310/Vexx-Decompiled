// Vexx (GJXP51)
extern "C" {
struct Entry {
    int id;
    int pad[4];
};

extern Entry lbl_8031D470[194];

Entry* GetModeData__13CPlayerObjectCF13eMascotAIMode(void* this_ptr, int id) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].id == id) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}
}
