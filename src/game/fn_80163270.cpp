// Vexx (GJXP51) - Span Area 1: Apply__26CJinxNotificationLinkEventCFP6CActorP6CActorP6CActor
// Address: 0x80163270 - 0x801632FC (size 0x8C)
// Symbol: Apply__26CJinxNotificationLinkEventCFP6CActorP6CActorP6CActor (Apply__26CJinxNotificationLinkEventCFP6CActorP6CActorP6CActor)

extern "C" {
void* Player__6CLevelCFi(void* level, int index);

void Apply__26CJinxNotificationLinkEventCFP6CActorP6CActorP6CActor(void* self, int a2, int a3, void* a4) {
    void* level = *(void**)((char*)a4 + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    if (player != 0) {
        int flags = *(int*)((char*)self + 0x2C);
        if ((flags & 1) != 0) {
            *(int*)((char*)player + 0xA64) = 0;
        } else if ((flags & 2) != 0) {
            *(int*)((char*)player + 0xA64) = 1;
        } else if ((flags & 4) != 0) {
            *(int*)((char*)player + 0x37F8) = 1;
        } else if ((flags & 8) != 0) {
            *(int*)((char*)player + 0x37FC) = 1;
        }
    }
}
}
