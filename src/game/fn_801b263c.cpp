struct Mode { int id; };
extern "C" {
extern const float lbl_80281C64;
extern const float lbl_80281C68;
float ComputeAngleBetween__13CAngleBetweenCFv(void*);
void DoBellyBounce__Q26Bosses5CSumoFv(void*);
void HandleCollisionWithPlayer__Q26Bosses5CSumoFR6CActorRC10CCollision(char* self) {

    Mode* m = *(Mode**)(self + 0x144);
    int isNull = (m == 0);
    int a = 0;
    if (!isNull) a = m->id;
    Mode* m2 = (Mode*)a;
    if (a == 26) return;
    int b = 0;
    m2 = m;
    if (!isNull) b = m2->id;
    if (b == 27) return;
    b = 0;
    if (!isNull) b = m2->id;
    if (b == 28) return;
    int c = 0;
    m2 = (Mode*)c;
    if (!isNull) c = m->id;
    m2 = (Mode*)b;

    if (c == 24) {
        char* sub = self + 0x5E4;
        float val = *(float*)(sub + 0xC);
        val = (val < lbl_80281C64) ? ComputeAngleBetween__13CAngleBetweenCFv(sub) : val;
        if (val < lbl_80281C68)
            *(int*)(self + 0x634) = 1;
    } else {
        DoBellyBounce__Q26Bosses5CSumoFv(self);
    }
}
}
