// Vexx (GJXP51) - CSpecialCaseLinkEvent::DeterminePauseMenuHintText
// Address: 0x801611E4 - 0x8016169C (size 0x4B8)
// Symbol: CSpecialCaseLinkEvent::DeterminePauseMenuHintText
//
// Built with -mps-float. Owns .rodata 0x802763E8-0x802763F0, the int-to-float bias. The other constants
// stay external: the section is padded to 8 bytes, and the next unit starts at 0x802763F4.
// The menu holds three counters: world, zone and heart. Member names are descriptive.

struct CActor;
struct CActorTree;
struct CJinxedGame;
struct CLevel;
struct CTextGroups;

struct TypeInfo {
    const TypeInfo* m_base; // 0
};

struct CActorIterator {
    CActor* m_actor;
};

struct safe_ptr {
    CActor* m_actor;
};

struct CTextId {
    int m_0;
};

struct CTextGroup {
    short m_id; // 0
};

// Text shown for one heart.
struct CHeartHint {
    unsigned char m_isAddendum; // 0
    unsigned short m_number;    // 2
};

extern "C" {
extern const TypeInfo m_dynamic_cast_info__7CWidget; // text widget
extern CJinxedGame* _g_JinxedGame;
extern const CHeartHint lbl_80276A64[];
extern const char lbl_80273DDC[]; // "$\Data\Text\Addendum.txm"
extern const char lbl_80273DF8[]; // "$\Data\Text\HeartHints.txm"
extern const char lbl_80276280[]; // "Could not find actor named '%s'"
extern const char lbl_802762DC[]; // "Heart%i"
extern const char lbl_802762E4[]; // "Event to figure out pause menu hint text: target is not a widget."
extern const char lbl_80276328[]; // "Event to figure out pause menu hint text: Source should have 3 counters (world#,zone#,heart#)."
extern const char lbl_80276388[]; // "Heart1"
extern const char lbl_80276390[]; // "Heart10"
extern const char lbl_80276398[]; // "Could not find Heart1 or Heart10 to space hearts correctly."
extern const char lbl_802763D4[]; // "Black%i"
extern const float lbl_802763DC;  // 1.0
extern const float lbl_802763E0;  // 0.0
extern const float lbl_802763E4;  // 9.0, gaps between ten hearts
extern const float lbl_802763F0;  // 0.5

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const TypeInfo*, const TypeInfo*);
void LogWarning__5CGameFPCce(CJinxedGame*, const char*, ...);
int HeartsInWorld(int world);
int AbsoluteHeartNumber(int world, int heart);
int HeartWasPickedUp(CJinxedGame*, int world, int heart);
int x_sprintf__FPcPCce(char*, const char*, ...);
CActorIterator FirstActorByName__10CActorTreeCFPCc(const CActorTree*, const char*, ...);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
const CTextGroup* Find__11CTextGroupsCFPCc(const CTextGroups*, const char*);       // Find
void SetNumber__7CTextIdFUs(CTextId*, unsigned short);                           // SetNumber
void SetGroupId__7CTextIdFs(CTextId*, short);                                    // SetGroupId
void NotifyHeartActors__FR6CLevelPCcPCciif(CLevel*, const char*, const char*, int, int, float); // NotifyHeartActors
void SetFingeredActor__6CLevelFiP6CActor(CLevel*, int, CActor*);                              // SetFingeredActor
}

struct CJinxedGame {
    char pad0[196];
    CTextGroups* m_textGroups; // 196
};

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

struct CLinkedWidget {
    char pad0[36];
    safe_ptr m_actor; // 36

    CActor* Actor() const { return __opP6CActor__Ct8safe_ptr1Z6CActor(&m_actor); }
};

struct CActor {
    char pad0[88];
    CLevel* m_level;         // 88
    char pad5C[168 - 92];
    float m_startX;          // 168
    char padAC[520 - 172];
    CLinkedWidget* m_linked; // 520
    CMenuOwner* m_owner;     // 524
    char pad210[608 - 528];

    virtual const TypeInfo* GetType() const; // +8

    CActor* LinkedActor() const { return m_linked ? m_linked->Actor() : 0; }
};

struct CTextWidget : CActor {
    char pad264[684 - 612];
    CTextId m_text; // 684

    void SetNumber(int number) { SetNumber__7CTextIdFUs(&m_text, number); }
};

template <const TypeInfo* Type>
static inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const TypeInfo* type = actor->GetType();
    const TypeInfo* wanted = Type;
    if (wanted == type || (type != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, type->m_base))) {
        result = true;
    }
    return result;
}

template <class T, const TypeInfo* Type>
static inline T* ActorCast(CActor* actor) {
    return actor && IsKindOf<Type>(actor) ? (T*)actor : 0;
}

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

    CName(const char* format, int number) { x_sprintf__FPcPCce(m_text, format, number); }
    const char* Text() const { return m_text; }
};

static inline void PointAt(CLevel* level, int number) {
    if (number > 0) {
        CName name(lbl_802762DC, number);
        CActorIterator it = FirstActorByName__10CActorTreeCFPCc(level->m_actors, name.Text());
        CActor* actor = it.m_actor;
        if (actor == 0) {
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276280, name.Text());
        } else {
            SetFingeredActor__6CLevelFiP6CActor(level, 1, actor);
        }
    }
}

// The menu of an owner, or null without one.
struct CMenuRef {
    CMenu* m_menu;

    CMenuRef(CMenuOwner* owner) : m_menu(owner ? owner->m_menu : 0) {}
};

// Shows the hint of the heart chosen in the pause menu, spreads the hearts of its world between the first
// and the last one, and points the finger at the chosen heart.
extern "C" void DeterminePauseMenuHintText(void*, CActor* player, CActor* target) {
    CJinxedGame* game = _g_JinxedGame;
    CTextWidget* widget = ActorCast<CTextWidget, &m_dynamic_cast_info__7CWidget>(target);
    CMenuRef ref(player->m_owner);
    CMenu* menu = ref.m_menu;
    if (widget == 0) {
        LogWarning__5CGameFPCce(game, lbl_802762E4);
        return;
    }
    if (menu == 0 || menu->m_items.size() <= 2) {
        LogWarning__5CGameFPCce(game, lbl_80276328);
        return;
    }
    int& world = menu->m_items[0].m_value;
    int& heart = menu->m_items[2].m_value;
    Normalize(world, heart);
    int index = AbsoluteHeartNumber(world + 1, heart + 1);
    unsigned short number = lbl_80276A64[index].m_number;
    const CTextGroup* group = Find__11CTextGroupsCFPCc(game->m_textGroups, lbl_80276A64[index].m_isAddendum ? lbl_80273DDC : lbl_80273DF8);
    if (group) {
        SetNumber__7CTextIdFUs(&widget->m_text, number);
        SetGroupId__7CTextIdFs(&widget->m_text, group->m_id);
    }
    CTextWidget* title = ActorCast<CTextWidget, &m_dynamic_cast_info__7CWidget>(widget->LinkedActor());
    if (title) {
        title->SetNumber(world + 25);
    }
    CLevel* level = target->m_level;
    int worldNumber = world + 1;
    int hearts = HeartsInWorld(worldNumber);
    CActorIterator firstIt = FirstActorByName__10CActorTreeCFPCc(level->m_actors, lbl_80276388);
    CActor* first = firstIt.m_actor;
    CActorIterator lastIt = FirstActorByName__10CActorTreeCFPCc(level->m_actors, lbl_80276390);
    CActor* last = lastIt.m_actor;
    float step = lbl_802763DC;
    float x = lbl_802763E0;
    if (first && last) {
        if (hearts > 1) {
            float width = last->m_startX - first->m_startX;
            step = width / lbl_802763E4;
            x = first->m_startX + (width - step * (hearts - 1)) * lbl_802763F0;
        }
    } else {
        LogWarning__5CGameFPCce(game, lbl_80276398);
    }
    for (int i = 1; i <= 10; i++) {
        char name[24];
        x_sprintf__FPcPCce(name, lbl_802762DC, i);
        char black[24];
        x_sprintf__FPcPCce(black, lbl_802763D4, i);
        bool exists = i <= HeartsInWorld(worldNumber);
        bool collected = exists && HeartWasPickedUp(game, worldNumber, i);
        NotifyHeartActors__FR6CLevelPCcPCciif(level, name, black, exists, collected, x);
        x += step;
    }
    PointAt(level, heart + 1);
}
