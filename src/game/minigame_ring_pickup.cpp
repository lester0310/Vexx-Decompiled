class CActor;
class CCollision;
class CCollisionResponse;

extern "C" void HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(
    CActor* self, CActor& other, CCollision& col, CCollisionResponse& resp);

class CActor {
public:
    bool IsPlayer() const {
        return (m_actor_flags & 2) != 0;
    }
    char pad_00[0x34];
    unsigned int m_actor_flags; // 0x34
    char pad_38[0x224 - 0x38];
    unsigned int m_actor_flags2; // 0x224
};

namespace MiniGame {

class CSubtractRingPickup : public CActor {
public:
    void HandleCollisionToActor(CActor& other, CCollision& col, CCollisionResponse& resp);
};

void CSubtractRingPickup::HandleCollisionToActor(CActor& other, CCollision& col, CCollisionResponse& resp)
{
    HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse(
        this, other, col, resp);
    bool isPlayer = true;
    if (!(other.m_actor_flags & 2)) {
        isPlayer = false;
    }
    if (isPlayer) {
        m_actor_flags2 &= ~8;
    }
}

}
