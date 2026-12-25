// Vexx (GJXP51) - Span Area 1: ShouldBeCarriedBy__13CPlayerObjectCFRC6CActorRC10CCollision
// Address: 0x80199524 - 0x801995AC (size 0x88)
// Symbol: ShouldBeCarriedBy__13CPlayerObjectCFRC6CActorRC10CCollision

extern "C" {
extern const float lbl_8027CFB0;
int ShouldBeCarriedBy__6CActorCFRC6CActorRC10CCollision(void* a, void* b, void* c);

int ShouldBeCarriedBy__13CPlayerObjectCFRC6CActorRC10CCollision(char* self, void* p2, char* obj)
{
    int ret = 0;
    if (ShouldBeCarriedBy__6CActorCFRC6CActorRC10CCollision(self, p2, obj) != 0)
    {
        if (*(int*)(obj + 0x60) == 0)
        {
            char* a4 = *(char**)(self + 0xA4);
            char* c = *(char**)(a4 + 0xC);
            char* node = *(char**)c;
            float f13 = *(float*)(self + 0x4C);
            float f10 = *(float*)(obj + 0x1C);
            float prod = *(float*)(node + 0x2C) * lbl_8027CFB0;
            float f12 = *(float*)(node + 0x8);
            if (f10 < (f13 + f12) - prod)
            {
                ret = 1;
            }
        }
    }
    return ret;
}
}
