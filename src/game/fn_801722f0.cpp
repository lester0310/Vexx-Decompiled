extern "C" {
extern const float lbl_8027A348;
extern const float lbl_8027A34C;
void ReduceVelocity__13CPlayerObjectFf(void* self);
void ThrowCarriedActor__13CPlayerObjectFv(void* self);
}

struct PlayerSub {
    int mode;
    char pad[0xC];
    float value; // +0x10
};

struct Player {
    char pad[0x144];
    PlayerSub* sub;

    inline bool IsNull() const {
        return sub == 0;
    }

    inline int GetMode() const {
        return IsNull() ? 0 : sub->mode;
    }

    inline float GetSubFloat() const {
        return !IsNull() ? sub->value : lbl_8027A348;
    }
};

extern "C" void ThrowActorAdvance__13CPlayerObjectFR6CActorf(Player* self)
{
    char* p = (char*)self;
    if (*reinterpret_cast<int*>(p + 0x84C) != 0)
        ReduceVelocity__13CPlayerObjectFf(self);

    if (self->GetMode() == 13)
    {
        int flag = (*reinterpret_cast<int*>(p + 0xD30) != 0);
        if (flag != 0)
            ThrowCarriedActor__13CPlayerObjectFv(self);
    }
    else
    {
        if (self->GetSubFloat() >= lbl_8027A34C)
        {
            int flag = (*reinterpret_cast<int*>(p + 0xD30) != 0);
            if (flag != 0)
                ThrowCarriedActor__13CPlayerObjectFv(self);
        }
    }

    if (*reinterpret_cast<unsigned char*>(p + 0x6C) != 0)
    {
        char* table = *reinterpret_cast<char**>(p + 0x260);
        short offset = *reinterpret_cast<short*>(table + 0x260);
        void (*fn)(void*, int) = *reinterpret_cast<void (**)(void*, int)>(table + 0x264);
        fn(p + offset, 1);
    }
}
