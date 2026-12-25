#ifndef GAME_COUNTDOWN_DISPLAY_HPP
#define GAME_COUNTDOWN_DISPLAY_HPP
// The clock on the screen (CCountdownDisplay) and the picture that slides in beside it.
//
// INFERRED: the names of the fields and helpers come from what the code does with them. The class and function names are suggested
// by the PS2 version.
#include "game/enemies_wallclimber.hpp"

extern "C" {
float x_sin__Ff(float);
float x_cos__Ff(float);
int x_strlen__FPCc(const char*);
int x_stricmp__FPCcT0(const char*, const char*);
const char* x_strstr__FPCcT0(const char*, const char*);
const char* x_strchr__FPCcc(const char*, char);
int x_sprintf__FPcPCce(char* out, const char* format, ...);
void* __nw__FUi(unsigned int);
}

// x_std::string
extern const char* emptyString __asm__("m_EmptyData__Q25x_std6string");
struct String {
    const char* data;
    void Init() { data = emptyString; }
    void Free() {
        if (data != emptyString)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    String& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
};

struct CDialogBackground {
    char pad0[640];
    float time;                     // 640
    char pad644[16];
    int isShown;                    // 660
};

struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};
struct CTextParams {
    int flags;                      // 0
    float x, y;                     // 4
    int word12;
    Color color;                    // 16
    float scaleX, scaleY;           // 20
    int words28[5];
    void* font;                     // 48
    Color edge;                     // 52
    int hasEdge;                    // 56
    int word60;

    CTextParams() { flags = 37; }
};

struct CFontMetrics {
    char pad0[524];
    float lineHeight;               // 524
};
struct CFont {
    char pad0[16];
    CFontMetrics* metrics;          // 16
};
struct CFonts {
    int word0;
    CFont** fonts;                  // 4
};
struct CGame {
    char pad0[164];
    CFonts* fonts;                  // 164
};
extern CGame* _g_Game;

struct CSoundInfo {
    char pad0[16];
    short number;                   // 16
};

struct CScreenSpriteEntry {
    int material;                   // 0: -1 for none
    int width, height;              // 4
};
struct CScreenSpriteBase {
    int allocator;
    CScreenSpriteEntry* entries;    // 4
    CScreenSpriteEntry* last;       // 8
    CScreenSpriteEntry* capacity;   // 12
    int index;                      // 16
    int align;                      // 20
    char pad24[40];
    int inCamera;                   // 64
    int color;                      // 68
    int isOpaque;                   // 72
};
struct CScreenSprite : CScreenSpriteBase {
    virtual ~CScreenSprite();       // 1
    virtual void V2();
    virtual void V3();
    virtual int Load(int index, const char* file); // 4
    virtual void SetPosition(float x, float y); // 5
    virtual void SetScale(float x, float y); // 6
    CScreenSprite(int count) __asm__("__ct__13CScreenSpriteFi");
    void* operator new(unsigned int size) { return __nw__FUi(size); }

    const CScreenSpriteEntry& Current() const { return entries[index]; }
    bool IsLoaded() const {
        bool loaded = false;
        if (index >= 0 && Current().material != -1)
            loaded = true;
        return loaded;
    }
    void GetSize(int& width, int& height) const {
        bool loaded = IsLoaded();
        width = 1;
        height = 1;
        if (loaded) {
            width = Current().width;
            height = Current().height;
        }
    }
};

inline bool IsFound(const char* place) {
    bool is = true;
    if (!place)
        is = false;
    return is;
}

inline float Blend(float from, float to, float part) {
    float way = (1.0f - x_cos__Ff(part * 3.1415927f)) * 0.5f;
    return way * (to - from) + from;
}

// A move into the picture, a stay and a move out of it.
struct ScreenPoint {
    float x, y;
    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }
    void SetBoth(float value) { y = x = value; }
};

struct CSlide {
    ScreenPoint from;               // 0
    ScreenPoint to;                 // 8
    float timeIn;                   // 16
    float timeOut;                  // 20
    float timeToStay;               // 24
    float time;                     // 28
    int state;                      // 32: 0 hidden, 1 moves in, 2 stays, 3 moves out
    float part;                     // 36

    void Init() {
        from.Set(1.5f, 0.5f);
        to.SetBoth(0.5f);
        timeOut = timeIn = 0.9f;
        timeToStay = 1e30f;
        time = 0.0f;
        state = 0;
        part = 0.0f;
    }
    void Show() {
        switch (state) {
        case 0:
            state = 1;
            part = 0.0f;
            time = 0.0f;
            break;
        case 1:
        case 2:
            break;
        case 3:
            state = 1;
            time = part * timeIn;
            break;
        }
    }
    void Hide() {
        switch (state) {
        case 0:
            break;
        case 1:
            state = 3;
            time = part * timeOut;
            break;
        case 2:
            state = 3;
            part = 1.0f;
            time = 0.0f;
            break;
        case 3:
            break;
        }
    }
    float X() const { return Blend(from.x, to.x, part); }
    float Y() const { return Blend(from.y, to.y, part); }
};

struct CCountdownFormat {
    int digits;                     // 0
    int decimals;                   // 4
    int hasMinutes;                 // 8
    int hasZeros;                   // 12
    void Init() {
        digits = 1;
        decimals = 0;
        hasMinutes = 0;
        hasZeros = 0;
    }
};

struct ActorTable : CActorBase {
    const void* table;              // 608
    int word612;
};
struct CCountdownDisplay : ActorTable {
    int state;                      // 616: 0 appears, 1 runs, 2 disappears
    float pulse;                    // 620: time left of the larger digits
    int shown;                      // 624: the last number
    float alpha;                    // 628
    int isPaused;                   // 632
    CCountdownFormat format;        // 636
    String name;                    // 652
    float startTime;                // 656
    float time;                     // 660
    ActorRef owner;                 // 664
    float rate;                     // 676: above 0 counts down
    CScreenSprite* sprite;          // 680
    CSlide slide;                   // 684
    float digitWidth, pointWidth;   // 724
    CSoundInfo* sound;              // 732
    int isInGhostShip;              // 736

    CActor* Actor() { return reinterpret_cast<CActor*>(this); }
    bool CountsDown() const { return rate > 0.0f; }
    bool HasSprite() const {
        bool has = true;
        if (!sprite)
            has = false;
        return has;
    }
};

struct Allocator { Allocator() {} };
// x_std::vector<CCountdownDisplay*>
struct CCountdownList {
    int allocator;
    CCountdownDisplay** first;      // 4
    CCountdownDisplay** last;       // 8
    CCountdownDisplay** capacity;   // 12
    CCountdownList(const Allocator& allocator) __asm__("__ct__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FRCQ25x_std31allocator_P17CCountdownDisplay_");
    void* operator new(unsigned int size) { return __nw__FUi(size); }
    void Add(CCountdownDisplay* const& item) __asm__("push_back__Q25x_std70vector_P17CCountdownDisplay_Q25x_std31allocator_P17CCountdownDisplay__FRCP17CCountdownDisplay");
    CCountdownDisplay** Erase(CCountdownDisplay** item) __asm__("fn_80255A48");
    bool IsEmpty() const { return last <= first; }
};

extern "C" {
void __ct__6CActorFv_800BA1C4(void*);
void __dt__6CActorFv(void*, int);
void destroyRef(ActorRef*, int) __asm__("_._t8safe_ptr1Z6CActor");
extern const int __vt__17CCountdownDisplay[];
extern CCountdownList* m_AllCountdowns__17CCountdownDisplay;
void fn_802559AC(CCountdownList*, int);
CCountdownDisplay** fn_80255ADC(CCountdownDisplay** first, CCountdownDisplay** last, CCountdownDisplay* const& item);
float Width__5CFontCFPCc(CFont*, const char*);
void PrintString__5CFontCFPCcRCQ25CFont16CPrintParameters(CFont*, const char*, const CTextParams&);
void fn_800D6450(void*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char* format, ...);
int ScreenWidth__5CGameCFv(const CGame*);
int ScreenHeight__5CGameCFv(const CGame*);
void DrawTexture__13CScreenSpriteFf(CScreenSprite*, float alpha);
int LoadSound__6CActorFRC10CSoundInfoi(void*, CSoundInfo*, int);
int SetSoundDistance__7CSoundsFRC10CSoundInfoii(void* sounds, CSoundInfo*, int, int);
int PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(void* sounds, CSoundInfo*, int);

void Update__Q217CCountdownDisplay17CSlideInBehaviourFf(CSlide*, float dt);
void UpdateState__17CCountdownDisplayFf(CCountdownDisplay*, float dt);
int sym_CCountdownDisplay_BuildText(CCountdownDisplay*, char* text);
void RenderText__17CCountdownDisplayFPCc(CCountdownDisplay*, const char* text);
void RenderSprite__17CCountdownDisplayFv(CCountdownDisplay*);
void HandleCountdownExpiration__17CCountdownDisplayFv(CCountdownDisplay*);
void HandleCountupExpiration__17CCountdownDisplayFv(CCountdownDisplay*);
void AddToGlobalList__17CCountdownDisplayFP17CCountdownDisplay(CCountdownDisplay*);
}

inline void RemoveFromList(CCountdownDisplay* display) {
    if (m_AllCountdowns__17CCountdownDisplay) {
        CCountdownDisplay** found = fn_80255ADC(m_AllCountdowns__17CCountdownDisplay->first, m_AllCountdowns__17CCountdownDisplay->last, display);
        if (found != m_AllCountdowns__17CCountdownDisplay->last)
            m_AllCountdowns__17CCountdownDisplay->Erase(found);
        if (m_AllCountdowns__17CCountdownDisplay->IsEmpty()) {
            if (m_AllCountdowns__17CCountdownDisplay)
                fn_802559AC(m_AllCountdowns__17CCountdownDisplay, 3);
            m_AllCountdowns__17CCountdownDisplay = 0;
        }
    }
}

#endif
