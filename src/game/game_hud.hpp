#ifndef GAME_GAME_HUD_HPP
#define GAME_GAME_HUD_HPP

// CGameHUD: the counters, the health meter, the power bar and the letter box bars on the screen; and CHudProxy, an actor of a level (the pause menu, for
// example) that shows them in its own way. Class and function names are from the PS2 build. Member names are descriptive.
#include "game/health_meter.hpp"
#include "game/hud.hpp"
#include "game/inventory_counters.hpp"
#include "game/letter_box_bars.hpp"
#include "game/power_bar.hpp"
#include "game/safe_ptr.hpp"
#pragma interface

class CGameHUD : public CHUD {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;

    CGameHUD(const CCamera* camera);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;  // 1: dynamic_cast_info__8CGameHUDCFv
    virtual void Update(float time);                                  // 2
    virtual ~CGameHUD();                                              // 91

    void Initialize();
    void ShowLetterBoxBars(const char* fileName);
    void HideLetterBoxBars();
    void DismissCounters(int isNow);
    void SetHudProxy(CActor* proxy);  // or 0

    CLetterBoxBars* m_letterBoxBars;    // 640
    CInventoryCounter* m_hearts;        // 644
    CInventoryCounter* m_fragments;     // 648
    CInventoryCounter* m_shards;        // 652
    CHealthMeter* m_healthMeter;        // 656
    CPowerBar* m_powerBar;              // 660
    safe_ptr<CActor> m_proxy;           // 664
};

class CHudProxy : public CActor {
public:
    // INFERRED: the template. GCC would keep a separate copy of a plain inline constructor next to the method table, and retail has none. The PS2 build has the
    // ordinary constructor. A port should use that: CHudProxy(const char* name, const char* className, const char* geometryFileName).
    template <class Name>
    CHudProxy(Name name, Name className, Name geometryFileName) : CActor(name, className, geometryFileName) {}
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual void Setup();             // 49
    virtual void TurnOn();            // 65
    virtual void TurnOff();           // 67
    virtual ~CHudProxy();             // 91

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void ReleaseHud();

    safe_ptr<CActor> m_hud;  // 616: the CGameHUD that it shows
};

#endif
