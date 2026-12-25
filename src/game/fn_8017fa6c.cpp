// Vexx (GJXP51) - 0x8017FA6C - 0x8017FD6C (size 0x300)
//
// Turns the player's collision channels on for the current mode.
// PS2 name: CPlayerObject::SetCollisionForMode()
// Owns .rodata 0x8027A7E8-0x8027A7EC, so 1.75f must stay a literal.
// The two flags at +48/+49 are char: a bool field normalises the return value
// of HasAnyModeFlags, which retail does not do.

// One collision channel per body part.
struct CCollisionChannel {
    char pad0[48];
    char m_active;  // 48
    char m_visible; // 49
    char pad32[52 - 50];

    virtual void slot1();
    virtual void SetRadius(float radius); // +16

    void Set(char on) {
        m_active = m_visible = on;
    }
};

struct CCollisionSet {
    char pad0[12];
    CCollisionChannel** m_channels; // 12

    CCollisionChannel* Channel(int index) const { return m_channels[index]; }
};

struct CMode {
    int m_id;
};

struct CPlayerObject {
    char pad0[164];
    CCollisionSet* m_collision; // 164
    char padA8[324 - 168];
    CMode* m_mode;              // 324

    int Mode() const { return m_mode != 0 ? m_mode->m_id : 0; }
    CCollisionChannel* Channel(int index) const { return m_collision->Channel(index); }
};

extern "C" {
extern float lbl_802A7A28; // hand radius

void SetAllActive__18CCollisionGeometryFi(CCollisionSet*, int);
void fn_80168524(CPlayerObject*, int, int);
int HasAnyModeFlags__6CActorCFi(const CPlayerObject*, int);
}

extern "C" void SetCollisionForMode__13CPlayerObjectFv(CPlayerObject* self) {
    SetAllActive__18CCollisionGeometryFi(self->m_collision, 0);
    switch (self->Mode()) {
    case 63:
    case 64:
        {
            CCollisionChannel* c5 = self->Channel(5);
            CCollisionChannel* c6 = self->Channel(6);
            CCollisionChannel* c7 = self->Channel(7);
            c5->Set(1);
            c6->Set(1);
            c7->Set(1);
        }
        self->Channel(7)->SetRadius(lbl_802A7A28);
        break;
    case 65:
    case 66:
    case 67:
    case 68:
    case 216:
    case 217:
    case 218:
    case 219:
        {
            CCollisionChannel* c5 = self->Channel(5);
            CCollisionChannel* c6 = self->Channel(6);
            CCollisionChannel* c7 = self->Channel(7);
            c5->Set(1);
            c6->Set(1);
            c7->Set(1);
        }
        self->Channel(7)->SetRadius(lbl_802A7A28 * 1.75f);
        break;
    case 38:
    case 39:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
        fn_80168524(self, 1, 1);
        break;
    case 189:
        self->Channel(8)->Set(1);
        break;
    case 102:
    case 103:
        self->Channel(1)->Set(1);
        self->Channel(2)->Set(1);
        self->Channel(8)->Set(1);
        break;
    case 51:
        {
            CCollisionChannel* c0 = self->Channel(0);
            CCollisionChannel* c1 = self->Channel(1);
            CCollisionChannel* c2 = self->Channel(2);
            c0->Set(1);
            c1->Set(1);
            c2->Set(0);
        }
        break;
    case 61:
        self->Channel(1)->Set(1);
        self->Channel(2)->Set(1);
        break;
    case 24:
    case 25:
    case 112:
        {
            CCollisionChannel* c0 = self->Channel(0);
            CCollisionChannel* c1 = self->Channel(1);
            c0->Set(1);
            c1->Set(1);
        }
        break;
    default:
        {
            CCollisionChannel* c0 = self->Channel(0);
            CCollisionChannel* c1 = self->Channel(1);
            CCollisionChannel* c2 = self->Channel(2);
            c0->Set(1);
            c1->Set(1);
            c2->Set(1);
        }
        break;
    }
    CCollisionChannel* channel = self->Channel(3);
    channel->m_visible = 0;
    channel->m_active = HasAnyModeFlags__6CActorCFi(self, 0x10000000);
}
