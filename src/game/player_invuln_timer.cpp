// 0x8018798C: player climb/invulnerability helper
struct CVec3 { float x, y, z; };
struct CPosition { int flags; float value; char rest[16]; };

extern "C" {
extern const CVec3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
extern const float lbl_8027C290;
extern const float lbl_8027C294;

void CommonClimbSetup__13CPlayerObjectFv(void* self);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void* state, int id);
void* Mesh__6CActorFv(void* self);
CPosition CWallClimber_Position_safe(void* object);

void ClimbSetup__13CPlayerObjectFR6CActor(void* self);
}

extern "C" void ClimbSetup__13CPlayerObjectFR6CActor(void* self)
{
    char* p = static_cast<char*>(self);

    *reinterpret_cast<CVec3*>(p + 0x37E0) = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
    CommonClimbSetup__13CPlayerObjectFv(self);

    char* state = p + 0xF68;
    *reinterpret_cast<int*>(state + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(state, 42);

    void** slot = reinterpret_cast<void**>(p + 0x9B4);
    float av = CWallClimber_Position_safe(slot[0]).value;
    float bv = CWallClimber_Position_safe(slot[1]).value;

    if (av > bv)
    {
        char* q = static_cast<char*>(Mesh__6CActorFv(self));
        char* vtable = *reinterpret_cast<char**>(q + 0x58);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0xC0);
        typedef void (*Callback)(void*, float);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0xC4);
        callback(q + thisOffset, lbl_8027C290);
    }
    else
    {
        char* q = static_cast<char*>(Mesh__6CActorFv(self));
        char* vtable = *reinterpret_cast<char**>(q + 0x58);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0xC0);
        typedef void (*Callback)(void*, float);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0xC4);
        callback(q + thisOffset, lbl_8027C294);
    }
}
