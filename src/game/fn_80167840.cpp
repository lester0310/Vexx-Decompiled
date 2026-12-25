class CActor;

template <class T>
class safe_ptr {
public:
    ~safe_ptr();
};

namespace x_std {
template <class T>
class allocator {};

template <class T, class Alloc = allocator<T> >
class list {
public:
    ~list();
};
}

extern "C" {
extern void* __vt__13CPlayerObject;
extern void* m_EmptyData__Q25x_std6string;

void* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void DeleteWallClimbers__13CPlayerObjectFv(void*);
void __dt__16CInterestManagerFv(void*, int);
void __dt__17CVexxFireBallModeFv(void*, int);
void __dt__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(void*, int);
void __dt__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(void*, int);
void Delete__Q25x_std6stringFv(void*);
void __dt__14CRecentVictimsFv(void*, int);
void __dt__20CRecentPlayerAttacksFv(void*, int);
void __dt__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(void*, int);
void __dt__6CActorFv(void*, int);

void __dt__13CPlayerObjectFv(void* thisPtr, int flag) {
    char* self = (char*)thisPtr;
    *(void**)(self + 0x260) = &__vt__13CPlayerObject;
    void* r30 = self + 0xB44;

    int hasActor = 1;
    if (*(void**)((char*)r30 + 8) == 0) {
        hasActor = 0;
    }
    if (hasActor != 0) {
        void* actor = __rf__17safe_ptrCFv(r30);
        char* vtable = *(char**)((char*)actor + 0x260);
        short offset = *(short*)(vtable + 0x1B8);
        typedef void (*Func)(void*);
        Func func = *(Func*)(vtable + 0x1BC);
        func((char*)actor + offset);
        link__t8safe_ptr1Z6CActorP6CActor(r30, 0);
    }

    DeleteWallClimbers__13CPlayerObjectFv(self);
    __dt__16CInterestManagerFv(self + 0xEF8, 2);
    __dt__17CVexxFireBallModeFv(self + 0xDA0, 2);
    ((safe_ptr<CActor>*)(self + 0xD90))->~safe_ptr();
    ((safe_ptr<CActor>*)r30)->~safe_ptr();
    ((safe_ptr<CActor>*)(self + 0xAE4))->~safe_ptr();
    ((x_std::list<safe_ptr<CActor> >*)(self + 0xAC4))->~list();
    __dt__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(self + 0xA80, 2);
    __dt__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(self + 0xA4C, 2);
    ((safe_ptr<CActor>*)(self + 0x864))->~safe_ptr();

    void* str = self + 0x820;
    if (*(void**)str != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(str);
    }

    __dt__14CRecentVictimsFv(self + 0x7E8, 2);
    __dt__20CRecentPlayerAttacksFv(self + 0x7C8, 2);
    ((safe_ptr<CActor>*)(self + 0x578))->~safe_ptr();
    __dt__Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__Fv(self + 0x544, 2);
    __dt__6CActorFv(self, flag);
}
}
