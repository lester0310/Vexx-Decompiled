struct GroundInfo {
    char pad[4];
    int active;
};

struct CActorSpecialties {
    char pad[8];
    GroundInfo* ground;

    GroundInfo* GetGround() const {
        return this != 0 ? ground : 0;
    }
};

class CPlayerObject {
public:
    char pad[0x144];
    int* m_mode;
    char pad2[0x20C - 0x148];
    CActorSpecialties* m_specialties;
};

extern "C" int InGroundWalkingMode__13CPlayerObjectCFv(const CPlayerObject* self) {
    bool no_spec = (self->m_specialties == 0);
    GroundInfo* g = 0;
    if (!no_spec) {
        g = self->m_specialties->ground;
    }
    if (g != 0) {
        GroundInfo* g2 = 0;
        if (!no_spec) {
            g2 = self->m_specialties->ground;
        }
        if (g2->active != 0) {
            return 1;
        }
    }
    int mode = (self->m_mode != 0) ? *self->m_mode : 0;
    return mode == 0x18;
}
