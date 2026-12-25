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
extern void* lbl_802B4220;
extern void* m_EmptyData__Q25x_std6string;

void* __rf__17safe_ptrCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void DeleteWallClimbers__13CPlayerObjectFv(void*);
void fn_8020F08C(void*, int);
void __dt__17CVexxFireBallModeFv(void*, int);
void fn_802243C0(void*, int);
void fn_80250924(void*, int);
void Delete__Q25x_std6stringFv(void*);
void __dt__14CRecentVictimsFv(void*, int);
void __dt__20CRecentPlayerAttacksFv(void*, int);
void fn_8025180C(void*, int);
void __dt__6CActorFv(void*, int);

void __dt__13CPlayerObjectFv(void* thisPtr, int flag) {
    char* self = (char*)thisPtr;
    *(void**)(self + 0x260) = &lbl_802B4220;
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
    fn_8020F08C(self + 0xEF8, 2);
    __dt__17CVexxFireBallModeFv(self + 0xDA0, 2);
    ((safe_ptr<CActor>*)(self + 0xD90))->~safe_ptr();
    ((safe_ptr<CActor>*)r30)->~safe_ptr();
    ((safe_ptr<CActor>*)(self + 0xAE4))->~safe_ptr();
    ((x_std::list<safe_ptr<CActor> >*)(self + 0xAC4))->~list();
    fn_802243C0(self + 0xA80, 2);
    fn_80250924(self + 0xA4C, 2);
    ((safe_ptr<CActor>*)(self + 0x864))->~safe_ptr();

    void* str = self + 0x820;
    if (*(void**)str != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(str);
    }

    __dt__14CRecentVictimsFv(self + 0x7E8, 2);
    __dt__20CRecentPlayerAttacksFv(self + 0x7C8, 2);
    ((safe_ptr<CActor>*)(self + 0x578))->~safe_ptr();
    fn_8025180C(self + 0x544, 2);
    __dt__6CActorFv(self, flag);
}
}
