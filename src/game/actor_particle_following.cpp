// Actor associates, specialty properties and owned emitters.
struct OwnedParticle {
    void* emitter;
    int first, second;
    OwnedParticle(void* e) : emitter(e), first(0), second(0) {}
};
struct ParticleNode {
    ParticleNode *next, *previous;
    OwnedParticle particle;
};
struct ParticleIterator {
    ParticleNode* node;
    int operator!=(const ParticleIterator& other) const {
        if (node == other.node) return 0;
        return 1;
    }
    void operator++() { node = node->next; }
};
struct ParticleProperties { char field0[16]; int values[4]; };
struct ParticleSpecialties { char field0[36]; ParticleProperties* properties; };
struct ParticleActor {
    char field0[68];
    unsigned flags;
    char field48[16];
    void* level;
    char field5C[428];
    char* associates;
    ParticleSpecialties* specialties;
    char field210[60];
    char particles[12];
    int hasParticles() const {
        if (!(flags & 0x400000)) return 0;
        return 1;
    }
    int missing() const { return specialties == 0; }
    ParticleProperties* properties() const {
        if (!missing()) return specialties->properties;
        return 0;
    }
};
extern "C" {
ParticleIterator beginRegions(const void*, ...);
ParticleIterator endRegions(const void*, ...);
ParticleActor* regionActor(const ParticleIterator&);
ParticleActor* Region__6CActorCFi(const ParticleActor* a, int index) {
    ParticleActor* result = 0;
    const void* regions = a->associates ? a->associates + 60 : 0;
    if (regions) {
        for (ParticleIterator it = beginRegions(regions); !result && it != endRegions(regions); ++it) {
            ParticleActor* actor = regionActor(it);
            if (actor) {
                if (!index) result = actor;
                else --index;
            }
        }
    }
    return result;
}
char* AddAssociatesIntermediate(ParticleActor*);
int link__t8safe_ptr1Z6CActorP6CActor(void*, ParticleActor*);
void HandleFingeredActor__6CActorFP6CActor(ParticleActor* a, ParticleActor* other) {
    link__t8safe_ptr1Z6CActorP6CActor(AddAssociatesIntermediate(a) + 36, other);
}

int ArrivalNode__6CActorCFv(const ParticleActor* a) {
    int missing = a->missing();
    ParticleProperties* p = missing ? 0 : a->specialties->properties;
    if (p) return a->properties()->values[0];
    return -1;
}

int DepartureNode__6CActorCFv(const ParticleActor* a) {
    int missing = a->missing();
    ParticleProperties* p = missing ? 0 : a->specialties->properties;
    if (p) return a->properties()->values[1];
    return -1;
}

int RecentArrivalNode__6CActorCFv(const ParticleActor* a) {
    int missing = a->missing();
    ParticleProperties* p = missing ? 0 : a->specialties->properties;
    if (p) return a->properties()->values[2];
    return -1;
}

int RecentDepartureNode__6CActorCFv(const ParticleActor* a) {
    int missing = a->missing();
    ParticleProperties* p = missing ? 0 : a->specialties->properties;
    if (p) return a->properties()->values[3];
    return -1;
}

void appendParticle(void*, const OwnedParticle&);
void RemoveFromRenderList__6CLevelFR6CActor(void*, ParticleActor*);
void AddFollowingParticle__6CActorFP5CEmit(ParticleActor* a, void* emitter) {
    OwnedParticle item(emitter);
    appendParticle(a->particles, item);
    if (!a->hasParticles()) {
        RemoveFromRenderList__6CLevelFR6CActor(a->level, a);
        a->flags |= 0x400000;
    }
}

}
struct OwnedIterator : ParticleIterator {
    ~OwnedIterator() {}
};
// The second removal path uses a separately copied erase position.
// Its copy constructor keeps the iterator slots distinct in ProDG.
struct ErasePosition : OwnedIterator {
    ErasePosition() {}
    ErasePosition(const ErasePosition& other) { node = other.node; }
};
extern "C" {
OwnedIterator beginParticles(void*, ...);
OwnedIterator endParticles(void*, ...);
OwnedIterator eraseParticle(void*, const OwnedIterator&, ...);
void RemoveFollowingParticle__6CActorFP5CEmit(ParticleActor* a, void* emitter) {
    OwnedIterator pos;
    for (OwnedIterator it = beginParticles(a->particles); it != endParticles(a->particles); ++it) {
        if (it.node->particle.emitter == emitter) {
            pos = it;
            eraseParticle(a->particles, pos);
            return;
        }
    }
}
void removeFollowing(ParticleActor* a, void* emitter) {
    ErasePosition pos;
    for (OwnedIterator it = beginParticles(a->particles); it != endParticles(a->particles); ++it) {
        if (it.node->particle.emitter == emitter) {
            pos.node = it.node;
            eraseParticle(a->particles, pos);
            return;
        }
    }
}
}
