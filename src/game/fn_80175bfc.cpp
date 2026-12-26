// Vexx (GJXP51) - fn_80175bfc
// Address: 0x80175BFC - 0x80176224 (size 0x628)
// Symbol: HandleDamage__13CPlayerObjectFR11CDamageInfoi (PS2: CPlayerObject::HandleDamage(CDamageInfo&, int))

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A4D0; // 0.0f
extern const double lbl_8027A4D8;
extern const float lbl_8027A4E0; // 0.99999f
extern const float lbl_8027A4E4; // 1e+06f
extern const char lbl_8027A4C0[]; // "podl"
extern int m_bPlayerIsInvincible__13CPlayerObject;
extern void* _g_JinxedGame;
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__9CCreature;

char* x_strstr__FPCcT0(const char*, const char*);
int HistoryItemValue__5CGameFUi(void*, int);
int FollowBehavior__13CJinxedCameraCFv(void*);
void BounceThisAndPlayer__9CCreatureFR6CActor(void*, void*);
void SetHealthInHistory__13CPlayerObjecti(void*, int);
}

struct CDamageInfo {
    float amount;
    int type;
    CActor* source;
};

static inline CActor* AsCreature(CActor* actor) {
    CActor* target;
    if (actor != 0) {
        const CActor::dynamic_cast_info_type* info = actor->dynamic_cast_info();
        const CActor::dynamic_cast_info_type* type = &m_dynamic_cast_info__9CCreature;
        int ok = (type == info) ||
            (info != 0 && CActor::dynamic_cast_type_is_in_hierarchy(type, info->m_parent) != 0);
        if (ok == 0) target = 0; else target = actor;
    } else {
        target = 0;
    }
    return target;
}

static inline void SetAnimState(CPlayerObject* self, int st) {
    self->SetMode(st);
}

static inline int GetMoveState(CPlayerObject* self) {
    CActorMode* p = self->m_mode.Get();
    return (p != 0) ? p->m_current : 0;
}

static inline int IsDead(CPlayerObject* self) {
    CActorHealth* h = self->m_health.Get();
    return (h == 0) || (h->m_health <= lbl_8027A4D0);
}

static inline float GetHealth(CPlayerObject* self) {
    CActorHealth* h = self->m_health.Get();
    return (h != 0) ? h->m_health : lbl_8027A4D0;
}

void CPlayerObject::HandleDamage(CDamageInfo& info, int arg2) {
    float amount = info.amount;
    if (amount > lbl_8027A4D0) {
        if (amount != (float)(int)amount) {
            amount = (float)(int)(amount + lbl_8027A4E0);
        }
    }

    int anim;
    int knock;
    float tmp;

    switch (info.type) {
    case 0:
        anim = 0;
        if (IsOnWaterSurface() != 0) {
            anim = 119;
        }
        knock = 0;
        break;
    case 1:
        anim = 121;
        knock = 1;
        break;
    case 2:
        anim = 121;
        amount = lbl_8027A4E4;
        knock = 1;
        break;
    case 3:
        anim = 120;
        knock = 0;
        break;
    case 4:
        anim = 119;
        knock = 0;
        break;
    case 5:
        anim = 122;
        knock = 1;
        break;
    case 6:
        anim = 123;
        knock = 0;
        break;
    case 8:
        anim = 124;
        knock = 1;
        break;
    case 9:
        anim = 124;
        knock = 1;
        break;
    case 10:
        anim = 130;
        knock = 0;
        if (x_strstr__FPCcT0(m_level->m_name, lbl_8027A4C0) != 0) {
            knock = 1;
        }
        break;
    case 7:
        anim = 0;
        knock = 0;
        break;
    default:
        anim = 0;
        knock = 0;
        break;
    }

    if (knock != 0) {
        RemovePublicSetting(static_cast<CActor::PublicSettingType>(8192));
        float zero = lbl_8027A4D0;
        fn_800D231C()->m_hitStunLeft = zero;
        unknown2100 = zero;
    }

    int ignore = 0;
    if (knock == 0) {
        unsigned int flags = m_settings;
        if (((flags ^ 8192) & 8192) == 0 ||
            unknown2100 > lbl_8027A4D0 ||
            (flags & 0x40000) == 0 ||
            m_isActive == 0 ||
            m_bPlayerIsInvincible__13CPlayerObject != 0 ||
            HistoryItemValue__5CGameFUi(_g_JinxedGame, unknown1464) != 0 ||
            m_powerup == 2 ||
            GetMoveState(this) == 27)
        {
            ignore = 1;
        } else {
            // Shared function-scope `tmp` (assigned again below) keeps the
            // retail if/else arm shape: `fmr` in the else arm, zero reloaded at the join.
            CActorHealth* h = m_health.Get();
            float sh;
            if (h != 0) {
                tmp = h->m_hitStunLeft;
                sh = tmp;
            } else {
                sh = lbl_8027A4D0;
            }
            if (sh > lbl_8027A4D0) {
                ignore = 1;
            }
        }
    }

    if ((*(int*)(reinterpret_cast<char*>(m_level) + 76) & 1) != 0) {
        ignore = 1;
    }

    if (IsDead(this)) {
        ignore = 1;
    }

    if (amount < lbl_8027A4D0) {
        CActor::HandleDamage(info, arg2);
    } else if (ignore == 0) {
        int handled = 0;
        tmp = lbl_8027A4D0;
        fn_800D231C()->m_hitStunLeft = tmp;
        if ((FollowBehavior__13CJinxedCameraCFv(m_level) & 16) != 0) {
            MiniGame::CMiniGameReferee* referee = *(MiniGame::CMiniGameReferee**)(reinterpret_cast<char*>(m_level) + 940);
            referee->NotifyOfPlayerDamage(this, amount, info.type, info.source);
            amount = lbl_8027A4D0;
            handled = 1;
        }

        int b = (m_carried != 0);
        if (b || GetMoveState(this) == 7) {
            DropCarriedActor();
            SetAnimState(this, 1);
        }

        if (handled == 0) {
            m_flashInterval = handled;
            m_flashOn = handled;
            m_flashOff = handled;
            SetSuggestedDeathMode(static_cast<eMascotAIMode>(anim));
            info.amount = amount;
            CActor::HandleDamage(info, arg2);
            SetSuggestedDeathMode(static_cast<eMascotAIMode>(0));

            if (!IsDead(this)) {
                switch (info.type) {
                case 6:
                case 7:
                    if (info.source != this) {
                        SetAnimState(this, 0);
                        SetAnimState(this, 111);
                    }
                    break;
                case 10:
                    SetAnimState(this, 0);
                    SetAnimState(this, 130);
                    break;
                }
            }

            if (!IsDead(this) && info.type == 0) {
                CActor* src = info.source;
                if (src != 0) {
                    CActor* p = AsCreature(src);
                    if (p != 0) {
                        BounceThisAndPlayer__9CCreatureFR6CActor(p, this);
                    }
                }
            }
        }
    }

    if (!IsDead(this)) {
        SetHealthInHistory__13CPlayerObjecti(this, (int)GetHealth(this));
    }
}
