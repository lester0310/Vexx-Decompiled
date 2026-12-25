// Vexx (GJXP51) - setglobalfingertoselectedheartactor
// Address: 0x80161888 - 0x80161C30 (size 0x3A8)
// Symbol: SetGlobalFingerToSelectedHeartActor
//
// Member names are descriptive. The menu holds three counters; the first is the world, the third
// the heart.

struct CActor;
struct CLevel;
struct CActorTree;
struct CJinxedGame;

struct CActorIterator {
    CActor* m_actor;
};

extern "C" {
struct CHeartRecord* HeartHistory__11CJinxedGameCFv(CJinxedGame*); // progress of the hearts
int HeartsInWorld(int world);
int AbsoluteHeartNumber(int world, int heart);
int x_sprintf__FPcPCce(char*, const char*, ...);
CActorIterator FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char*, ...);
void LogWarning__5CGameFPCce(CJinxedGame*, const char*, ...);
void SetFingeredActor__6CLevelFiP6CActor(CLevel*, int, CActor*); // moves the global finger

extern CJinxedGame* _g_JinxedGame;
extern const char lbl_80276470[]; // "Event to figure out next/previous heart in inventory menu: ..."
extern const char lbl_802762DC[]; // "Heart%i"
extern const char lbl_80276280[]; // "Could not find actor named '%s'"
extern const char lbl_802764E4[]; // "HeartChosen"
}

struct CLevel {
    char pad0[172];
    CActorTree* m_actors; // 172
};

// x_std::vector
template <class T>
struct vector {
    int m_0;
    T* m_start;  // 4
    T* m_finish; // 8

    int size() const { return m_finish - m_start; }
    T& operator[](int i) { return m_start[i]; }
};

struct CHeart {
    int m_isCollected; // 0
    int m_4;
};

struct CHeartRecord {
    vector<CHeart> m_hearts; // 0
};

struct CMenuItem {
    int m_0;
    int m_value; // 4
};

struct CMenu {
    int m_0;
    vector<CMenuItem> m_items; // 4
};

struct CMenuOwner {
    char pad0[68];
    CMenu* m_menu; // 68
};

struct CActor {
    char pad0[88];
    CLevel* m_level;     // 88
    char pad5C[524 - 92];
    CMenuOwner* m_owner; // 524
    char pad210[608 - 528];

    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void HandleHey(int, int, const char*); // vtable + 104
};

// Wraps the world into 0-8, then the heart into the hearts of that world.
static inline void Normalize(int& world, int& heart) {
    while (world < 0) {
        world += 9;
    }
    while (world > 8) {
        world -= 9;
    }
    int hearts = HeartsInWorld(world + 1);
    while (heart < 0) {
        heart += hearts;
    }
    while (heart >= hearts) {
        heart -= hearts;
    }
}

struct CName {
    char m_text[24];

    CName(int number) { x_sprintf__FPcPCce(m_text, lbl_802762DC, number); }
    const char* Text() const { return m_text; }
};

static inline bool PointAt(CLevel* level, int number) {
    bool found = false;
    if (number > 0) {
        CName name(number);
        CActorIterator it = FirstActorByName__10CActorTreeCFPCc(level->m_actors, name.Text());
        CActor* actor = it.m_actor;
        if (actor == 0) {
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276280, name.Text());
        } else {
            found = true;
            SetFingeredActor__6CLevelFiP6CActor(level, 1, actor);
        }
    }
    return found;
}

// The menu of an owner, or null without one.
struct CMenuRef {
    CMenu* m_menu;

    CMenuRef(CMenuOwner* owner) : m_menu(owner ? owner->m_menu : 0) {}
};

// Steps to the next or previous heart, or to the first one not collected yet, and points the global
// finger at its actor. mode: 0 next, 1 previous, 2 first uncollected.
extern "C" void SetGlobalFingerToSelectedHeartActor(void*, CActor* player, int mode) {
    CJinxedGame* game = _g_JinxedGame;
    CMenuRef ref(player->m_owner);
    CMenu* menu = ref.m_menu;
    CHeartRecord* record = HeartHistory__11CJinxedGameCFv(game);
    if (menu == 0 || menu->m_items.size() <= 2) {
        LogWarning__5CGameFPCce(game, lbl_80276470);
        return;
    }
    if (record == 0) {
        return;
    }
    int& world = menu->m_items[0].m_value;
    int& heart = menu->m_items[2].m_value;
    int worldNumber = world + 1;
    Normalize(world, heart);
    switch (mode) {
    case 0:
        heart++;
        Normalize(world, heart);
        break;
    case 1:
        heart--;
        Normalize(world, heart);
        break;
    case 2: {
        int hearts = HeartsInWorld(worldNumber);
        bool found = false;
        for (int i = 1; !found && i <= hearts; i++) {
            int index = AbsoluteHeartNumber(worldNumber, i) - 1;
            if (record->m_hearts[index].m_isCollected == 0) {
                heart = i - 1;
                found = true;
            }
        }
        break;
    }
    default:
        heart = 0;
        break;
    }
    if (PointAt(player->m_level, heart + 1)) {
        player->HandleHey(6, 0, lbl_802764E4);
    }
}
