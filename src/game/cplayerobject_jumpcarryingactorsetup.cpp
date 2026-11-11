extern "C" {
void AddPhysics__6CActorFv(void*);
}

class CPlayerObject {
public:
    char pad[0x114];
    char* m_physics;
    char pad_118[0x460 - 0x118];
    float m_jumpSpeed;
    char pad_464[0xa6c - 0x464];
    int m_jumpFlags;

    void JumpCarryingActorSetup();
};

void CPlayerObject::JumpCarryingActorSetup() {
    char* phys = m_physics;
    m_jumpFlags = 3;
    if (phys == 0) {
        AddPhysics__6CActorFv(this);
    }
    *(float*)(m_physics + 0x20) = m_jumpSpeed;
}
