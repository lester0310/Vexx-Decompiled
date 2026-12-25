
extern "C" {
extern const float lbl_8027CDB8;
void Hold__6CActorFf(void*, float);

void CelebrateHeartSetup__13CPlayerObjectFR6CActor(void* self) {
    char* p = *(char**)((char*)self + 0x144);
    bool b = (p != 0);
    if (b) {
        *(int*)(p + 0x24) = 1;
    }
    Hold__6CActorFf(self, lbl_8027CDB8);
}
}
