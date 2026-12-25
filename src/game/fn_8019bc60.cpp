// Vexx (GJXP51) - Span Area 1: fn_8019bc60
// Address: 0x8019BC60 - 0x8019BCE4 (size 0x84)
// Symbol: MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor (MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor)



extern "C" {
void *__nw__FUi(unsigned int size);
void *fn_8019AC68(void *object);
void link__t8safe_ptr1Z6CActorP6CActor(void *self, void *actor);
void fn_801936B4(void *parent, void *actor);
void SpawnActor__6CLevelFP6CActorP6CActor(void *level, void *actor, void *parent);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void *actor,
                                                               unsigned int setting);
void SetPosition__6CActorFRC7vector3(void *actor, const void *position);

void *MakeAI__13CVexxCinemaAIFP13CPlayerObjectP6CActor(void *parent, void *target) {
    void *actor = fn_8019AC68(__nw__FUi(0x2F0));
    *(void **)((char *)actor + 0x268) = parent;
    link__t8safe_ptr1Z6CActorP6CActor((char *)actor + 0x2A4, target);
    fn_801936B4(parent, actor);
    SpawnActor__6CLevelFP6CActorP6CActor(*(void **)((char *)parent + 0x58),
                                         actor, 0);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(parent, 0x40000);
    SetPosition__6CActorFRC7vector3(actor, (char *)parent + 0x48);
    return actor;
}
}
