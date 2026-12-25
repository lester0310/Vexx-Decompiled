struct vector3 {
    float x, y, z;
};

extern "C" {
void* __nw__FUi(unsigned int);
void* fn_8019AC68(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void fn_801936B4(void*, void*);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);

void* MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(char* self, const vector3* vec) {
    void* mem = __nw__FUi(0x2f0);
    char* actor = (char*)fn_8019AC68(mem);
    *(void**)(actor + 0x268) = self;
    link__t8safe_ptr1Z6CActorP6CActor(actor + 0x2a4, 0);
    *(vector3*)(actor + 0x294) = *vec;
    fn_801936B4(self, actor);
    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 0x58), actor, 0);
    SetPosition__6CActorFRC7vector3(actor, (const vector3*)(self + 0x48));
    return actor;
}
}
