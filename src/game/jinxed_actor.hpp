#ifndef GAME_JINXED_ACTOR_HPP
#define GAME_JINXED_ACTOR_HPP

// CActor and safe_ptr<CActor> as seen by the CJinxedGame, CJinxedLevel and world actor units.
// slotNN is an unnamed entry of the virtual table.

class CActor;
class CLevel;

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
    void Set(float X, float Y, float Z) {
        x = X;
        y = Y;
        z = Z;
    }
};

class CActor {
public:
    double unknown0[9];
    vector3 position;  // 72
    char unknown84[4];
    CLevel* level;  // 88
    char unknown92[516];
    // 608: virtual table
    CActor(const char* name, const char* type, const char* values);
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10();
    virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20();
    virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
    virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30();
    virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40();
    virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45();
    virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49(); virtual void slot50();
    virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54();
    virtual void Reset();  // 55
    virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59(); virtual void slot60();
    virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64(); virtual void slot65();
    virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69(); virtual void slot70();
    virtual void slot71(); virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
    virtual void slot76(); virtual void slot77(); virtual void slot78(); virtual void slot79(); virtual void slot80();
    virtual void slot81(); virtual void slot82(); virtual void slot83(); virtual void slot84(); virtual void slot85();
    virtual void slot86(); virtual void slot87(); virtual void slot88(); virtual void slot89(); virtual void slot90();
    virtual ~CActor();  // 91
    virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95(); virtual void slot96();
    virtual void slot97(); virtual void slot98(); virtual void slot99(); virtual void slot100(); virtual void slot101();
    virtual void slot102(); virtual void slot103();
    virtual void SetPlayer(CActor* player, int);  // 104
};

// A link to an actor that is cleared when the actor is destroyed.
template <class T> class safe_ptr {
public:
    safe_ptr* previous;
    safe_ptr* next;
    T* target;

    safe_ptr();
    ~safe_ptr();
    safe_ptr& link(T* actor);
    T* get() const;
    T* operator->() const;
    T& operator*() const;
    operator T*() const;
    bool IsNull() const { return target == 0; }
    bool operator!=(const T* other) const {
        bool different = true;
        if (target == other) different = false;
        return different;
    }
    bool Exists() const {
        bool exists = true;
        if (!target) exists = false;
        return exists;
    }
};

extern "C" {
int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
int AddActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor* parent);
void RemoveActor__6CLevelFP6CActor(CLevel*, CActor*);
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char* type, const char* name);
int PlayerCount__6CLevelCFv(const CLevel*);
CActor* Player__6CLevelCFi(const CLevel*, int);
CActor* Camera__6CLevelCFi(const CLevel*, int);
CActor* Microphone__6CLevelCFi(const CLevel*, int);
}

#endif
