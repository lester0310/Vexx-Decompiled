class CActor;

template <class T>
struct safe_ptr {
    T* operator()() const;
};

struct vector3 {
    float x, y, z;
};

extern "C" {
extern safe_ptr<CActor> m_pYabu__Q26Bosses12CNormalYabu1;

void *__nw__FUi(unsigned int size);
void *fn_8019B570(void *object);
void link__t8safe_ptr1Z6CActorP6CActor(void *self, void *actor);
void fn_801936B4(void *parent, void *actor);
void SpawnActor__6CLevelFP6CActorP6CActor(void *level, void *actor,
                                         void *owner);
void SetPosition__6CActorFRC7vector3(void *actor, const void *position);

void *fn_8019BF50(void *parent, void *target) {
    void *actor = __nw__FUi(0x300);
    actor = fn_8019B570(actor);
    *(void **)((char *)actor + 0x268) = parent;
    link__t8safe_ptr1Z6CActorP6CActor((char *)actor + 0x2A4, target);
    fn_801936B4(parent, actor);
    SpawnActor__6CLevelFP6CActorP6CActor(*(void **)((char *)parent + 0x58),
                                         actor, 0);
    SetPosition__6CActorFRC7vector3(actor, (char *)parent + 0x48);

    CActor *globalActor = m_pYabu__Q26Bosses12CNormalYabu1();
    *(vector3 *)((char *)actor + 0x2F4) =
        *(vector3 *)((char *)globalActor + 0x5A4);
    return actor;
}
}
