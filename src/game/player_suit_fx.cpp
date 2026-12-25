struct Vec3 {
    float x, y, z;
};
extern const Vec3 lbl_8031E434;

extern "C" {
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);

void ClimbLeapAnticipateSetup__13CPlayerObjectFR6CActor(void* player) {
    switch (*(unsigned int*)((char*)player + 0x35AC)) {
    case 0x40000:
    case 0x50000:
    case 0x60000:
        PlayAnyModeAnimationFrom__6CActorFi(player, 0xA3);
        break;
    case 0x10000:
    case 0x90000:
        PlayAnyModeAnimationFrom__6CActorFi(player, 0xA6);
        break;
    case 0x20000:
    case 0xA0000:
        PlayAnyModeAnimationFrom__6CActorFi(player, 0xA9);
        break;
    case 0x80000:
        PlayAnyModeAnimationFrom__6CActorFi(player, 0xA3);
        break;
    }
    *(Vec3*)((char*)player + 0x37E0) = lbl_8031E434;
}
}
