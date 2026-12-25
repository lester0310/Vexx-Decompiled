// Vexx (GJXP51): actor_grid_and_links
// Range: 0x800CAB80 - 0x800D221C (30364 bytes, 67 functions). An empty body is a stub: that function is not written yet.
//
// class CActor: links, health, holding, modes, counters, passengers, machines, paths, joystick, grid placement and settings.
#include "game/actor_grid_and_links_types.hpp"

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern vector3 m_XAxis__6CActor, m_YAxis__6CActor, m_ZAxis__6CActor;  // the axes
extern vector3 m_Forward__6CActor, m_Backward__6CActor, m_Rightward__6CActor, m_Leftward__6CActor, m_Upward__6CActor, m_Downward__6CActor;  // forward, backward, right, left, up, down
extern vector3 lbl_8030A008;
extern struct Cosine {
    float value;
    Cosine(float v) : value(v) {}
    static void* operator new(Size, void* place) { return place; }
} lbl_8030A040, lbl_8030A044;
extern struct TotalCount {
    int first, second;
    void Clear() {
        first = 0;
        second = 0;
    }
} m_TotalCount__6CActor;
float x_cos__Ff(float);
float fn_802256B8(const Collision&);
extern const char lbl_80267608[];  // ""
extern Game* _g_Game;
void fn_8008646C(int player, int motor, float intensity);  // CInputManager::RumblePlay

ParticleIterator beginParticles(const ParticleList&, ...);
ParticleIterator endParticles(const ParticleList&, ...);
void clearParticles(ParticleList&);
void Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(CLinks* links, int cause, CLevel* level, Actor* from, Actor* actor, const void* data, void*, void*);
void fn_8023EDA0(void*);
int x_stricmp__FPCcT0(const char*, const char*);
float x_frand__Fff(float low, float high);
float x_sqrt__Ff(float);

// The functions that the update list calls.
void updateTimeEvents(Actor&, float);
void UpdateBehaviours__6CActorFR6CActorf(Actor&, float);
void UpdateHeldPhysics__6CActorFR6CActorf(Actor&, float);
void UpdateTimers__6CActorFR6CActorf(Actor&, float);
void UpdateJoystick__6CActorFR6CActorf(Actor&, float);
void UpdateGeometry__6CActorFR6CActorf(Actor&, float);
void UpdateActorMode__6CActorFR6CActorf(Actor&, float);

void AddActor__20CActorCollisionGridsFR6CActorRPCv(void* grids, Actor&, const void*& place);
void RemoveActor__20CActorCollisionGridsFR6CActorRPCv(void* grids, Actor&, const void*& place);
void AddActor__17CActorRenderGridsFR6CActorRPCv(void* grids, Actor&, const void*& place);
void RemoveActor__17CActorRenderGridsFR6CActorRPCv(void* grids, Actor&, const void*& place);
void AddActor__17CActorUpdateGridsFR6CActorfRPCv(void* grids, Actor&, float radius, const void*& place);
void RemoveActor__17CActorUpdateGridsFR6CActorRPCv(void* grids, Actor&, const void*& place);
}

inline void Actor::PlaceInCollisionGrid() {
    if (level && HasCollision())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(level->m_collisionGrids, *this, collisionPlace);
    else if (collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(level->m_collisionGrids, *this, collisionPlace);
}
inline void Actor::RefreshCollisionGrid() {
    if (level && IsCollidable())
        AddActor__20CActorCollisionGridsFR6CActorRPCv(level->m_collisionGrids, *this, collisionPlace);
    else if (collisionPlace)
        RemoveActor__20CActorCollisionGridsFR6CActorRPCv(level->m_collisionGrids, *this, collisionPlace);
}
inline void Actor::PlaceInRenderGrid() {
    if (level && IsRendered() && !parent && !administrativeParent)
        AddActor__17CActorRenderGridsFR6CActorRPCv(level->m_renderGrids, *this, renderPlace);
    else if (renderPlace)
        RemoveActor__17CActorRenderGridsFR6CActorRPCv(level->m_renderGrids, *this, renderPlace);
}
inline void Actor::DriveByMachine() {
    if (!IsPrivate(0x800000)) {
        AddUpdateFunction(-9, UpdateHeldPhysics__6CActorFR6CActorf);
        privateSettings |= 0x800000;
    }
}
inline void Actor::ShowJoystickChange() {
    JoystickChange change;
    int frame = level ? level->m_frame : 0;
    joystick->frame = frame;
    joystick->active = 1;
    change.Set(1);
    HandleEvent(19, 0, &change);
}

extern "C" {
inline int IsCloser(const Collision& a, const Collision& b) {
    float distance = fn_802256B8(a);
    bool isCloser = distance < fn_802256B8(b);
    return isCloser;
}

// 0x800CAB80 (1448 bytes): FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3
int FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3(const Actor* self, Collision& collision, int partIndex, int group,
                                                                          int withoutGroup, const Actor& other, const vector3& step) {
    int result = 0;
    const CollisionPart* part = self->collision->parts[partIndex];
    if (part->enabled && other.collision && (other.IsKind(2) ? part->Has(8) : part->Has(16)) && part->disabled < 0) {
        vector3 offset = self->WorldDirection(part->centre);
        vector3 start = self->position + offset;
        vector3 movement = step;
        switch (part->kind) {
        case 4: {
            int closest = -1;
            int count = other.collision->parts.size();
            for (int i = 0; i < count; ++i) {
                const CollisionPart* otherPart = other.collision->parts[i];
                if (otherPart->enabled && otherPart->Has(16)
                    && (otherPart->group == group || (otherPart->group == 0) == withoutGroup)) {
                    switch (otherPart->kind) {
                    case 4:
                        result = 0;
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3: {
                        const vector3& from = self->position;
                        vector3 offset = start - from;
                        vector3 centre = other.WorldPosition(otherPart->centre);
                        centre -= offset;
                        vector3 back = movement;
                        back.Reverse();
                        Collision found;
                        int isFound = self->FindSphereCollision(found, centre, back, otherPart->radius * other.scale.x);
                        if (isFound && (closest < 0 || IsCloser(found, collision))) {
                            closest = i;
                            found.SetSourceAndTargetInfo(&other, self, centre, back);
                            found.Reverse(centre);
                            collision = found;
                            collision.otherPart = i;
                            result = 1;
                        }
                        break;
                    }
                    }
                }
            }
            break;
        }
        case 1:
            result = other.FindAnySphereCollision(collision, start, movement, part->radius * self->scale.x, 16);
            break;
        case 0:
        case 2:
        case 3:
            result = 0;
            break;
        }
        if (result) {
            collision.part = partIndex;
            collision.SetSourceAndTargetInfo(self, &other, self->position, step);
        }
    }
    return result;
}

// 0x800CB128 (612 bytes): FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3
int FindClosestBlockingPartCollisionToActor__6CActorCFR10CCollisionRC6CActorRC7vector3(const Actor* self, Collision& collision,
                                                                                        const Actor& other, const vector3& movement) {
    int isFound = 0;
    if (self->Collides() && self->HasCollision() && other.Collides() && other.HasCollision()) {
        vector3 step = movement;
        int closest = -1;
        int count = self->collision->parts.size();
        for (int part = 0; part < count; ++part) {
            const CollisionPart* info = self->collision->parts[part];
            if (info->enabled && info->group) {
                Collision found;
                if (FindPartCollisionToActor__6CActorCFR10CCollisioniiiRC6CActorRC7vector3(self, found, part, 1, 0, other, step)) {
                    if (closest < 0 || IsCloser(found, collision)) {
                        closest = part;
                        collision = found;
                        collision.part = part;
                    }
                }
            }
        }
        isFound = closest >= 0;
    }
    return isFound;
}

// 0x800CB38C (424 bytes): EndFollowingParticles__6CActorFv
void EndFollowingParticles__6CActorFv(Actor* self) {
    for (ParticleIterator it = beginParticles(self->particles); it != endParticles(self->particles); ++it) {
        Particle* particle = (*it).particle;
        switch ((*it).whenReleased) {
        case 0:
            particle->Follow(0);
            particle->SetIsAlive(0);
            break;
        case 1:
            break;
        case 2:
            particle->followed.Link(0);
            particle->flags &= ~0x800;
            if (particle->Has(0x1000)) particle->flags |= 0x400;
            else particle->flags &= ~0x400;
            particle->flags |= 0x200;
            particle->velocity = m_ZeroVector__6CActor;
            break;
        case 3:
            particle->followed.Link(0);
            particle->flags &= ~0x800;
            if (particle->Has(0x1000)) particle->flags |= 0x400;
            else particle->flags &= ~0x400;
            particle->velocity = m_ZeroVector__6CActor;
            break;
        }
    }
    clearParticles(self->particles);
}

// 0x800CB534 (232 bytes): CActor::TakeLinksFrom(CActor&)
void TakeLinksFrom__6CActorFR6CActor(Actor* self, Actor& other) {
    CLinks* links = other.links.object;
    other.links.object = 0;
    self->links.Set(links);
    if (links) {
        int count = links->causes.size();
        for (int i = 0; i < count; ++i) {
            Range<Link*>& list = links->causes[i]->links;
            int linkCount = list.size();
            for (int j = 0; j < linkCount; ++j) {
                Link* link = list[j];
                if (link->target && link->target == other.id) link->target = 0;
            }
        }
    }
}

// 0x800CB61C (260 bytes): CActor::HandleCause(short, CActor*, const void*)
void HandleCause__6CActorFsP6CActorPCv(Actor* self, short cause, Actor* from, const void* data) {
    if (self->HasLinks() && self->links->Handles(cause))
        Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(self->links, cause, self->level, from, self, data, self->field1DC, &self->pendingLinks);
    CLinks* links;
    if (self->type && (links = self->type->GetLinks()) != 0 && links->Handles(cause))
        Trigger__6CLinksFsR6CLevelP6CActorP6CActorPCvPP18CPendingLinkEventsPP21CRechargingLinkCauses(links, cause, self->level, from, self, data, self->field1DC, &self->pendingLinks);
}

// 0x800CB720 (324 bytes): SetAnimationLinksList__6CActorFP19CAnimationLinksList
void SetAnimationLinksList__6CActorFP19CAnimationLinksList(Actor* self, AnimationLinksList* list) {
    if (list && list->IsFilled()) {
        self->events.Set(new CTimeEvents(list));
        self->AddUpdateFunction(-5, updateTimeEvents);
    }
}

// 0x800CB864 (316 bytes): CActor::SetHealth(float, int, int)
void SetHealth__6CActorFfii(Actor* self, float value, int isLimited, int notify) {
    if (!self->health) self->AddHealthInfo();
    Health* health = self->health;
    int wasDead = self->IsDead();
    health->current = Larger(value, 0.0f);
    if (isLimited) health->current = Smaller(health->current, self->MaximumHealth());
    if (self->active && notify && self->IsDead() && !wasDead) self->HandleDeath();
}

inline int CanBeDamaged(const Actor* self) { return !(self->settings & 0x2000); }

// 0x800CB9A0 (512 bytes): CActor::HandleDamage(CDamageInfo&, int)
void HandleDamage__6CActorFR11CDamageInfoi(Actor* self, DamageInfo& damage, int notify) {
    float amount = damage.amount;
    if (self->active && self->health) {
        if (amount < 0.0f) {
            self->health->current = Smaller(self->health->current - amount, self->health->maximum);
        } else if (CanBeDamaged(self) && self->IsDamagedBy(damage.kind)) {
            float minimum = self->health ? self->health->minimumDamage : 0.0f;
            if (!(amount < minimum)) {
                float stunLeft = self->health ? self->health->hitStunLeft : 0.0f;
                if (stunLeft == 0.0f) {
                    int wasDead = self->IsDead();
                    self->health->current = Larger(self->health->current - amount, 0.0f);
                    float stunTime = self->health ? self->health->hitStunTime : 0.0f;
                    self->EditHealth()->hitStunLeft = stunTime;
                    if (notify) {
                        int died = 0;
                        if (self->IsDead() && !wasDead) died = 1;
                        self->HandleEvent(20, damage.from, &damage);
                        if (died) self->HandleDeath();
                    }
                }
            }
        }
    }
}

// 0x800CBBA0 (536 bytes): CActor::Hold(float)
void Hold__6CActorFf(Actor* self, float time) {
    int wasHeld = self->IsHeld();
    if (time == 0.0f) {
        self->Release();
    } else {
        self->EditTimers()->hold = time;
        self->DriveByMachine();
        if (self->ReadMover()) self->GetMover()->SetPosition(self->position);
        if (!wasHeld) self->HandleHold();
    }
}

// 0x800CBDB8 (260 bytes): Release__6CActorFv
void Release__6CActorFv(Actor* self) {
    if (self->IsHeld()) {
        self->EditTimers()->hold = 0.0f;
        if (self->physics) {
            self->physics->acceleration = m_ZeroVector__6CActor;
            self->physics->velocity.SetAll(0.0f);
        }
        if (self->HasTumbling()) self->tumbling->spin.SetAll(0.0f);
        self->HandleRelease();
    }
}

// 0x800CBEBC (280 bytes): CActor::Fall()
void Fall__6CActorFv(Actor* self) {
    if (!self->IsHeld()) {
        if (!(self->physics && self->physics->HasFiniteMass())) self->SetMass(100.0f);
        if (self->physics->gravity == 0.0f) self->physics->gravity = 1.0f;
        self->StartFalling(0);
    }
}

// 0x800CBFD4 (232 bytes): CActor::TurnOn()
void TurnOn__6CActorFv(Actor* self) {
    if (self->ReadCounters()) self->GetCounters()->Enable(0);
    if (self->ReadFollower()) self->GetFollower()->TurnOn();
    if (!self->isOn) {
        self->isOn = 1;
        self->HandleEvent(44, 0, 0);
    }
}

// CActor::SetActive(int), expanded.
inline void SetActive(Actor* actor, int active) {
    int before = actor->active;
    actor->active = active;
    if (active != before) {
        if (active) actor->SuppressParticles(0);
        else actor->SuppressParticles(1);
    }
    if (actor->HasTimers()) actor->EditTimers()->remaining = !active ? -1.0f : 0.0f;
    actor->SetUpdateGridPlacement();
    actor->SetRenderGridPlacement();
}

// 0x800CC0BC (804 bytes): CActor::Reset()
void Reset__6CActorFv(Actor* self) {
    if (self->pendingLinks) fn_8023EDA0(self->pendingLinks);
    if (self->ReadFollower()) self->GetFollower()->Reset(1);
    if (self->ReadMover()) {
        self->SetPosition(self->ReadMover()->start);
        if (self->ReadMover()->isHeld) self->Hold(-1.0f);
    } else {
        self->SetPosition(self->startPosition);
    }
    self->SetAngles(self->startAngles);
    self->ResetMachineParts();
    SetActive(self, 1);
    if (self->ReadCounters()) self->GetCounters()->Reset(0);
    if (self->tumbling) {
        self->tumbling->spin.SetAll(0.0f);
        self->tumbling->torque.SetAll(0.0f);
    }
    if (self->physics) {
        self->physics->velocity.SetAll(0.0f);
        self->physics->acceleration.SetAll(0.0f);
    }
    self->movement.SetAll(0.0f);
    self->field70 = 1;
    self->HandleEvent(38, 0, 0);
}

// 0x800CC3E0 (232 bytes): CActor::TurnOff()
void TurnOff__6CActorFv(Actor* self) {
    if (self->isOn) {
        self->isOn = 0;
        if (self->ReadCounters()) self->GetCounters()->Disable(0);
        self->HandleEvent(45, 0, 0);
    }
    if (self->ReadFollower()) self->GetFollower()->TurnOff();
}

// 0x800CC4C8 (312 bytes): SetModeFromInfo__6CActorFPC14CActorModeInfo
void SetModeFromInfo__6CActorFPC14CActorModeInfo(Actor* self, const ModeInfo* info) {
    int before = self->CurrentMode();
    if (self->HasMode()) self->mode->Reset();
    if (info) {
        self->EditMode()->current = info->id;
        self->mode->info = info;
        self->mode->details = 0;
        self->SetModeDetails(info->details);
        ModeAnimations* animations = 0;
        if (self->type) {
            const Range<ModeAnimations*>& list = self->type->modes;
            unsigned count = list.Count();
            for (unsigned i = 0; !animations && i < count; ++i)
                if (list[i]->mode == info->id) animations = list[i];
            if (animations) self->mode->details = animations->details;
        }
    }
    self->mode->previous = self->mode->current == before ? self->mode->previous : before;
}

// 0x800CC600 (344 bytes): GetModeAnimation__6CActorCFPC14CActorModeInfo
const ModeAnimation* GetModeAnimation__6CActorCFPC14CActorModeInfo(const Actor* self, const ModeInfo* info) {
    const ModeAnimation* result = 0;
    if (info && info->id && self->type && self->type->modes.IsFilled()) {
        const Range<ModeAnimations*>& list = self->type->modes;
        unsigned modeCount = list.Count();
        ModeAnimations* animations = 0;
        for (unsigned i = 0; !animations && i < modeCount; ++i)
            if (list[i]->mode == info->id) animations = list[i];
        if (animations) {
            const ModeAnimation* end = animations->animations.end();
            unsigned count = animations->animations.Count();
            if (count > 1) {
                const ModeAnimation* it;
                float total = 0.0f;
                for (it = animations->animations.begin(); it != end; ++it) total += it->weight;
                float choice = x_frand__Fff(0.0f, total);
                for (it = animations->animations.begin(); it != end && !result; ++it) {
                    choice -= it->weight;
                    if (choice <= 0.0f) result = it;
                }
            } else if (count == 1) {
                result = animations->animations.begin();
            }
        }
    }
    return result;
}

// 0x800CC758 (1008 bytes): SetMode__6CActorFii
int SetMode__6CActorFii(Actor* self, int mode, int checksPriority) {
    int isSet = 0;
    int isSame = 0;
    const char* previous = self->ModeName();
    ModeFunction leave = self->Leave();
    if (mode == self->CurrentMode()) {
        isSet = 1;
        isSame = 1;
    } else if (!self->IsModeLocked()) {
        if (mode == 0) {
            if (leave && self->CallsModeFunctions()) leave(self);
            SetModeFromInfo__6CActorFPC14CActorModeInfo(self, 0);
            isSet = 1;
        } else {
            const ModeInfo* info = self->FindMode(mode);
            int isFound = info ? 1 : 0;
            if (isFound) {
                if (!checksPriority || !self->CurrentModeInfo() || info->Priority() >= self->CurrentModeInfo()->Priority()) {
                    isSet = 1;
                    if (leave && self->CallsModeFunctions()) leave(self);
                    ParticleIterator it = beginParticles(self->particles);
                    while (it != endParticles(self->particles)) {
                        if ((*it).endsWithMode) {
                            Particle* particle = (*it).particle;
                            ++it;
                            particle->SetIsAlive(0);
                        } else {
                            ++it;
                        }
                    }
                    SetModeFromInfo__6CActorFPC14CActorModeInfo(self, info);
                    self->HandleNewMode();
                    ModeFunction enter = self->Enter();
                    if (enter && self->CallsModeFunctions()) enter(self);
                }
            }
        }
    }
    if (!isSet && !self->Modes()) {
        self->EditMode()->current = mode;
        isSet = 1;
    }
    if (isSet && !isSame) self->HandleModeChange(previous);
    return isSet;
}

// 0x800CCB48 (372 bytes): HandleModeChange__6CActorFPCc
void HandleModeChange__6CActorFPCc(Actor* self, const void* data) {
    self->HandleEvent(5, 0, data);
    ChildIterator it = self->children.begin();
    for (it = self->children.begin(); it != self->children.end(); it.node = static_cast<SiblingLinks*>(it.node)->next)
        it.node->HandleEvent(31, self, data);
    if (self->HasConnections() && self->connections->channels.IsFilled()) {
        for (CMachineConnection** it = self->connections->channels.begin(); it != self->connections->channels.end(); ++it) {
            Actor* other = (*it)->other;
            if (other) other->HandleEvent(31, self, data);
        }
    }
}

// CActor::FindMode, expanded.
inline ModeInfo* FindModeInfo(const Actor* actor, int id) {
    ModeInfo* result = 0;
    ModeTable* table = actor->ModeTables();
    ModeInfo* mode;
    if (!table) mode = actor->Modes();
    else mode = table->modes;
    while (!result && (mode || table)) {
        if (!mode->id) {
            mode = 0;
            if (table) {
                table = table->next;
                if (table) mode = table->modes;
            }
        } else {
            if (mode->id == id) result = mode;
            ++mode;
        }
    }
    if (result && result->Has(1)) result = 0;
    return result;
}

// 0x800CCCBC (260 bytes): fn_800CCCBC
const char* fn_800CCCBC(const Actor* self, int id) {
    const ModeInfo* info = FindModeInfo(self, id);
    if (info) return info->name;
    return lbl_80267608;
}

// 0x800CCDC0 (240 bytes): CActor::SetInventory(CInventory*)
void SetInventory__6CActorFP10CInventory(Actor* self, Inventory* inventory) {
    if (inventory != self->GetInventory()) {
        if (self->GetInventory()) self->EditSpecialties()->inventory.Set(0);
        if (inventory) self->EditSpecialties()->inventory.Set(inventory);
    }
}

// 0x800CCEB0 (220 bytes): CActor::AddCounters(int)
void AddCounters__6CActorFi(Actor* self, int count) {
    if (!count) {
        if (self->ReadCounters()) self->EditSpecialties()->counters.Set(0);
    } else {
        self->EditSpecialties()->counters.Set(new Counters(count));
    }
}

// 0x800CCF8C (224 bytes): CActor::AddToCounter(int, int)
void AddToCounter__6CActorFii(Actor* self, int index, int amount) {
    if (self->ReadCounters() && self->ReadCounters()->At(index).kind == 0) {
        int before = self->ReadCounters()->At(index).value;
        int after = before + amount;
        self->GetCounters()->At(index).value = after;
        CounterChange change(index, before, after);
        self->HandleEvent(18, 0, &change);
    }
}

// 0x800CD06C (232 bytes): CActor::SetCounter(int, int)
void SetCounter__6CActorFii(Actor* self, int index, int value) {
    if (self->ReadCounters() && self->ReadCounters()->At(index).kind == 0) {
        int before = self->ReadCounters()->At(index).value;
        self->GetCounters()->At(index).value = value;
        CounterChange change(index, before, value);
        self->HandleEvent(18, 0, &change);
    }
}

// 0x800CD154 (228 bytes): CActor::ToggleCounter(int)
void ToggleCounter__6CActorFi(Actor* self, int index) {
    if (self->ReadCounters() && self->ReadCounters()->At(index).kind == 0) {
        int before = self->ReadCounters()->At(index).value;
        int after = !before;
        self->GetCounters()->At(index).value = after;
        CounterChange change(index, before, after);
        self->HandleEvent(18, 0, &change);
    }
}

// 0x800CD238 (376 bytes): SetBehaviours__6CActorFv
CBehaviours* SetBehaviours__6CActorFv(Actor* self) {
    if (!self->GetBehaviours()) {
        self->EditSpecialties()->behaviours.Set(new CBehaviours);
        self->AddUpdateFunction(-10, UpdateBehaviours__6CActorFR6CActorf);
    }
    return self->EditSpecialties()->behaviours;
}

// 0x800CD3B0 (184 bytes): AddPassenger__6CActorFP6CActor
void AddPassenger__6CActorFP6CActor(Actor* self, Actor* actor) {
    if (actor) {
        int found = 0;
        Actor* passenger = self->FindPassenger();
        while (!found && passenger) {
            found = passenger == actor;
            passenger = passenger->FindNextPassenger();
        }
        if (!found) {
        Actor* first = self->Passenger();
        actor->EditAssociates()->nextPassenger = first;
        self->EditAssociates()->passenger = actor;
        }
    }
}

// 0x800CD468 (352 bytes): RemovePassenger__6CActorFP6CActor
void RemovePassenger__6CActorFP6CActor(Actor* self, Actor* actor) {
    if (actor) {
        int found = 0;
        Actor* next = actor->NextPassenger();
        Actor* previous = 0;
        if (actor == self->Passenger()) {
            found = 1;
        } else {
            Actor* passenger = self->FindPassenger();
            while (passenger) {
                if (passenger->FindNextPassenger() == actor) {
                    previous = passenger;
                    found = 1;
                }
                passenger = passenger->FindNextPassenger();
                if (found) break;
            }
        }
        if (found) {
            if (!previous) self->EditAssociates()->passenger = next;
            else previous->EditAssociates()->nextPassenger = next;
            actor->SetNextPassenger(0);
            Actor* machine = actor->associates ? static_cast<Actor*>(actor->associates->machine) : 0;
            if (machine == self) {
                if (!actor->associates) actor->AddAssociates();
                actor->associates->machine.Link(0);
            }
        }
    }
}

// 0x800CD5C8 (376 bytes): CActor::SetDrivingMachinePart(CActor*)
void SetDrivingMachinePart__6CActorFP6CActor(Actor* self, Actor* part) {
    self->EditConnections()->driver.Link(part);
    if (part) self->DriveByMachine();
}

ActorRef* fn_8023F010(ActorRef* first, ActorRef* last, Actor* const& actor);  // find

// 0x800CD740 (292 bytes): CActor::AddChannelConnection(CMachineConnection*)
void AddChannelConnection__6CActorFP18CMachineConnection(Actor* self, CMachineConnection* connection) {
    if (connection) {
        self->EditConnections()->formulas.push_back(connection);
        Actor* other = connection->other;
        if (other) {
            ActorRefVector& sources = other->EditConnections()->sources;
            ActorRef* first = sources.begin();
            ActorRef* last = sources.end();
            Actor* actor = self;
            int found = fn_8023F010(first, last, actor) != other->connections->sources.end() ? 1 : 0;
            if (!found) other->connections->sources.push_back(ActorRef(self));
        }
    }
}

void GetHotPoint__6CActorCFiR7matrix4(const Actor* self, int number, Matrix& matrix);
void RemoveFollowingParticle__6CActorFP5CEmit(Actor* self, Particle* particle);

// 0x800CD864 (2632 bytes): SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi
Particle* SpawnParticle__6CActorFPCcQ26CActor24ParticleRelationshipTypeiiiiRC7vector3RC7radian3iUi(
    Actor* self, const char* name, int type, int follows, int endsWithMode, int hasOffset, int isInWorld, const vector3& position,
    const vector3& angles, const int hotPoint, unsigned seed) {
    Matrix matrix;
    matrix.SetIdentity();
    if (hasOffset) {
        if (follows) {
            if (isInWorld) {
                matrix.SetAngles(angles);
                matrix.SetPosition(position);
            } else {
                matrix.SetAngles(angles);
                if (hotPoint == -1) {
                    matrix.SetPosition(position);
                } else {
                    Matrix place;
                    GetHotPoint__6CActorCFiR7matrix4(self, hotPoint, place);
                    matrix.SetPosition(place.Position());
                }
            }
        } else if (isInWorld) {
            matrix = self->CurrentMatrix();
            matrix.Turn(angles);
            const vector3& base = self->position;
            vector3 start = base + self->WorldDirection(position);
            matrix.SetPosition(start);
        } else if (hotPoint == -1) {
            matrix.SetAngles(angles);
            const vector3& base = self->position;
            vector3 start(base.x + position.x, base.y + position.y, base.z + position.z);
            matrix.SetPosition(start);
        } else {
            GetHotPoint__6CActorCFiR7matrix4(self, hotPoint, matrix);
        }
    } else if (!follows) {
        if (isInWorld) {
            if (hotPoint == -1) matrix = self->CurrentMatrix();
            else GetHotPoint__6CActorCFiR7matrix4(self, hotPoint, matrix);
        } else if (hotPoint == -1) {
            matrix.Place(self->position);
        } else {
            Matrix place;
            GetHotPoint__6CActorCFiR7matrix4(self, hotPoint, place);
            matrix.SetPosition(place.Position());
        }
    }
    SpawnVars vars;
    vars.actor.Link(self);
    vars.hotPoint = hotPoint;
    vars.follows = follows;
    vars.isLocal = isInWorld == 0;
    vars.colours = self->ParticleColours();
    vars.seed = seed;
    Particle* particle = self->level->m_particles->Spawn(name, 1, matrix, &vars);
    if (particle) {
        if (self->field71 && type != 1 && particle->Has(1)) particle->Suppress(1);
        int found = 0;
        for (ParticleIterator it = beginParticles(self->particles); !found && it != endParticles(self->particles); ++it) {
            if ((*it).particle == particle) {
                (*it).endsWithMode = endsWithMode;
                found = 1;
                (*it).whenReleased = type;
            }
        }
        if (type == 1) {
            particle->followed.Link(0);
            particle->flags &= ~0x800;
            if (particle->Has(0x1000)) particle->flags |= 0x400;
            else particle->flags &= ~0x400;
            RemoveFollowingParticle__6CActorFP5CEmit(self, particle);
        }
    }
    return particle;
}

// 0x800CE2AC (284 bytes): ConstrainByFormulaConnection(CActor&, CMachineConnection&, float)
void ConstrainByFormulaConnection__FR6CActorR18CMachineConnectionf(Actor& actor, CMachineConnection& connection, float time) {
    Actor* other = connection.other;
    Constraint& constraint = connection.constraint;
    constraint.Update(time);
    constraint.Read(actor, connection.position, connection.angles);
    constraint.Write(other, connection.otherPosition);
    if (constraint.kind != 2) {
        connection.otherPosition = other->position;
        connection.position = actor.position;
        connection.angles = actor.GetAngles();
    }
}

// 0x800CE3C8 (2304 bytes): GetHotPoint__6CActorCFiR7matrix4
void GetHotPoint__6CActorCFiR7matrix4(const Actor* self, int number, Matrix& matrix) {
    matrix.SetIdentity();
    if (number < self->type->HotPointCount() && number >= 0) {
        const HotPoint* point = self->type->GetHotPoint(number);
        if (point) {
            if (point->bone >= 0 && self->GetMesh() && self->GetMesh()->kind == 2 && self->IsAnimated()) {
                if (self->geometry) {
                    self->geometry->GetHotPoint(number, matrix);
                    const Matrix& toWorld = self->CurrentMatrix();
                    matrix = toWorld.Times(matrix);
                    matrix.Move(toWorld.Turned(vector3(0.0f, self->height, 0.0f)));
                }
            } else {
                vector3 position = self->position;
                matrix.Move(point->position);
                if (self->HasChanged(DirtyScale)) matrix.Scale(self->scale);
                if (self->HasChanged(DirtyRotation)) {
                    if (self->usesQuaternion) matrix.TurnFirst(self->rotation);
                    else matrix.Turn(self->GetAngles());
                }
                if (self->HasChanged(DirtyOrientation)) matrix.Turn(self->orientation);
                matrix.Move(position);
            }
        }
    }
}

// 0x800CECC8 (2280 bytes): GetCollisionHotPoint__6CActorCFiR7matrix4
void GetCollisionHotPoint__6CActorCFiR7matrix4(const Actor* self, int number, Matrix& matrix) {
    matrix.SetIdentity();
    if (number < self->type->HotPointCount() && number >= 0) {
        const HotPoint* point = self->type->GetHotPoint(number);
        if (point) {
            if (point->bone >= 0 && self->GetMesh() && self->GetMesh()->kind == 2 && self->IsAnimated()) {
                if (self->geometry) {
                    self->geometry->GetCollisionHotPoint(number, matrix);
                    const Matrix& toWorld = self->CurrentMatrix();
                    matrix = toWorld.Times(matrix);
                    matrix.Move(toWorld.Turned(vector3(0.0f, self->height, 0.0f)));
                }
            } else {
                vector3 position = self->position;
                matrix.Move(point->position);
                if (self->HasChanged(DirtyScale)) matrix.Scale(self->scale);
                if (self->HasChanged(DirtyRotation)) {
                    if (self->usesQuaternion) matrix.TurnFirst(self->rotation);
                    else matrix.Turn(self->angles);
                }
                if (self->HasChanged(DirtyOrientation)) matrix.Turn(self->orientation);
                matrix.Move(position);
            }
        }
    }
}

extern int lbl_80309C00;
void Print__7CDebugIFiPCce(void*, int, const char*, ...);

// 0x800CF5B0 (424 bytes): CreateModeTableLookup__6CActorFv
void CreateModeTableLookup__6CActorFv(Actor* self) {
    ActorTypeInfo* type = const_cast<ActorTypeInfo*>(self->type);
    ModeTable* table = self->ModeTables();
    ModeInfo* mode;
    if (!table) mode = self->Modes();
    else mode = table->modes;
    if (mode && type && !type->modesAreFound) {
        while (mode || table) {
            if (!mode->id) {
                mode = 0;
                if (table) {
                    table = table->next;
                    if (table) mode = table->modes;
                }
            } else if (mode->Has(1)) {
                ++mode;
            } else {
                ModeInfo* next = mode + 1;
                if (mode->name) {
                    Range<ModeAnimations*>& modes = type->modes;
                    int found = 0;
                    unsigned count = modes.Count();
                    for (unsigned i = 0; i < count && !found; ++i) {
                        ModeAnimations* animations = modes[i];
                        if (x_stricmp__FPCcT0(animations->name, mode->name) == 0) {
                            if (!animations->mode) animations->mode = mode->id;
                            found = 1;
                        }
                    }
                    if (!found) Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Actor '%s' Mode '%s' was not found\n", type->geometryName.c_str(), mode->name);
                }
                mode = next;
            }
        }
        type->modesAreFound = 1;
    }
}

// 0x800CF758 (436 bytes): CActor::CreateAnimationTransitions()
void CreateAnimationTransitions__6CActorFv(Actor* self) {
    ActorTypeInfo* type = const_cast<ActorTypeInfo*>(self->type);
    ModeTable* table = self->ModeTables();
    ModeInfo* mode;
    if (!table) mode = self->Modes();
    else mode = table->modes;
    if (mode && type && !type->transitionsAreFound) {
        while (mode || table) {
            if (!mode->id) {
                mode = 0;
                if (table) {
                    table = table->next;
                    if (table) mode = table->modes;
                }
            } else if (mode->Has(1)) {
                ++mode;
            } else {
                ModeInfo* next = mode + 1;
                if (mode->name) {
                    Range<ModeTransitions*>& transitions = type->transitions;
                    unsigned count = transitions.Count();
                    for (unsigned i = 0; i < count; ++i) {
                        ModeTransitions* transition = transitions[i];
                        if (x_stricmp__FPCcT0(transition->name, mode->name) == 0) {
                            if (!transition->source) transition->source = mode->id;
                        }
                        Range<TransitionEntry>& entries = transition->entries;
                        TransitionEntry* end = entries.end();
                        for (TransitionEntry* entry = entries.begin(); entry != end; ++entry) {
                            if (x_stricmp__FPCcT0(entry->name, mode->name) == 0) {
                                if (!entry->target) entry->target = mode->id;
                            }
                        }
                    }
                }
                mode = next;
            }
        }
        type->transitionsAreFound = 1;
    }
}


// 0x800CF90C (268 bytes): CActor::LoadMorphExpressions()
void LoadMorphExpressions__6CActorFv(Actor* self) {
    if (self->type) {
        int count = self->type->expressions.size();
        if (count && self->geometry && self->geometry->mesh) {
            MorphNames names(count);
            for (int i = 0; i < count; ++i) names.names[i].name = self->type->expressions[i]->name;
            self->geometry->mesh->LoadExpressions(names.names);
        }
    }
}

// 0x800CFA18 (288 bytes): CActor::ResetMachineParts()
void ResetMachineParts__6CActorFv(Actor* self) {
    if (self->HasConnections() && self->connections->formulas.IsFilled()) {
        CMachineConnection** end = self->connections->formulas.end();
        for (CMachineConnection** it = self->connections->formulas.begin(); it != end; ++it) {
            CMachineConnection* connection = *it;
            if (connection->constraint.kind != 2) {
                Actor* other = connection->other;
                connection->otherPosition = other->position;
                connection->position = self->position;
                connection->angles = self->GetAngles();
            }
        }
    }
}

inline void Destroy(CMachineConnection* connection) { delete connection; }

// 0x800CFB38 (428 bytes): CActor::DriveMachineParts(float)
void DriveMachineParts__6CActorFf(Actor* self, float time) {
    if (self->HasConnections() && self->connections->channels.IsFilled()) {
        CMachineConnection** it = self->connections->channels.begin();
        while (it != self->connections->channels.end()) {
            CMachineConnection* connection = *it;
            Actor* other = connection->other;
            if (!other) {
                Destroy(*it);
                it = self->connections->channels.erase(it);
            } else {
                self->DriveChannel(connection, time), ++it;
            }
        }
    }
    if (self->HasConnections() && self->connections->formulas.IsFilled()) {
        CMachineConnection** it = self->connections->formulas.begin();
        while (it != self->connections->formulas.end()) {
            CMachineConnection* connection = *it;
            int isDone = 0;
            Actor* other = connection->other;
            if (!other) {
                isDone = 1;
            } else {
                ConstrainByFormulaConnection__FR6CActorR18CMachineConnectionf(*self, *connection, time);
                if (connection->constraint.IsBroken()) isDone = 1;
            }
            if (isDone) {
                Destroy(connection);
                it = self->connections->formulas.erase(it);
            } else {
                ++it;
            }
        }
    }
}

// 0x800CFCE4 (968 bytes): SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii
int SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(Actor* self, int animation, float rate, int playMode, int blend, float duration) {
    int isNew = self->NeedsAnimation(animation, playMode);
    if (isNew) {
        int flags = 0;
        if (self->IsDetail(16)) flags |= 1;
        if (self->IsDetail(32)) flags |= 2;
        if (self->IsDetail(64)) flags |= 4;
        if (self->IsDetail(1)) flags |= 8;
        if (self->IsDetail(2)) flags |= 16;
        if (self->IsDetailOrNone(4)) flags |= 32;
        self->geometry->Play(AnimationRequest(animation, playMode, flags, rate, blend, duration, 0));
        self->field6C = 0;
        self->isLooping = playMode == 0;
    }
    return isNew;
}

// 0x800D00AC (272 bytes): fn_800D00AC
const ModeAnimation* fn_800D00AC(const Actor* self, int id) {
    const ModeAnimation* result = 0;
    const ModeInfo* info = FindModeInfo(self, id);
    if (info) result = self->ChooseAnimation(info);
    return result;
}

// 0x800D01BC (200 bytes): CActor::PlayAnyModeAnimation()
int PlayAnyModeAnimation__6CActorFv(Actor* self) {
    const ModeAnimation* animation = 0;
    if (self->CurrentModeInfo()) animation = self->ChooseAnimation(self->CurrentModeInfo());
    if (animation) {
        int blend, first, second;
        float duration;
        self->GetTransition(&blend, &duration, &first, &second);
        self->SetAnimation(animation->animation, animation->rate, animation->playMode, blend, duration, first, second);
    }
    return animation ? 1 : 0;
}

// 0x800D0284 (204 bytes): CActor::SetPath(const CPath*)
void SetPath__6CActorFPC5CPath(Actor* self, const Path* path) {
    if (!path) {
        if (self->HasSpecialties()) self->EditSpecialties()->path = path;
    } else {
        self->EditSpecialties()->path = path;
    }
    if (self->ReadFollower()) self->GetFollower()->SetPath(path);
}

// 0x800D0350 (260 bytes): CActor::SetPathFollower(CPathFollower*)
void SetPathFollower__6CActorFP13CPathFollower(Actor* self, PathFollower* follower) {
    if (!follower) {
        if (self->HasSpecialties()) self->EditSpecialties()->follower.Set(follower);
    } else {
        self->EditSpecialties()->follower.Set(follower);
    }
    if (self->ReadFollower()) self->GetFollower()->SetPath(self->specialties ? self->specialties->path : 0);
}

// 0x800D0454 (284 bytes): CActor::SetupPath(const CPath*)
void SetupPath__6CActorFPC5CPath(Actor* self, const Path* path) {
    self->HandleNewPath(path);
    if (path) {
        if (!self->ReadFollower()) self->EditSpecialties()->follower.Set(new DefaultPathFollower);
        self->GetFollower()->SetPath(path);
        self->GetFollower()->Start(self);
    }
}

inline void AddJoystick(Actor* self) {
    if (!self->joystick) {
        self->joystick = new JoystickState;
        self->AddUpdateFunction(-10, UpdateJoystick__6CActorFR6CActorf);
    }
}

// 0x800D0570 (392 bytes): CActor::SetJoystick(const CJoystick&)
void SetJoystick__6CActorFRC9CJoystick(Actor* self, const Joystick& joystick) {
    AddJoystick(self);
    self->joystick->SetNumber(joystick.number);
    self->ShowJoystickChange();
}

// 0x800D06F8 (384 bytes): fn_800D06F8
void fn_800D06F8(Actor* self) {
    AddJoystick(self);
    self->joystick->SetMultiple();
    self->ShowJoystickChange();
}

// 0x800D0878 (384 bytes): fn_800D0878
void fn_800D0878(Actor* self) {
    AddJoystick(self);
    self->joystick->SetAny();
    self->ShowJoystickChange();
}

// 0x800D09F8 (344 bytes): HandleRootTranslate__6CActorFRC7vector3
void HandleRootTranslate__6CActorFRC7vector3(Actor* self, const vector3& step) {
    if (self->FindMesh()) {
        vector3 worldStep = step;
        self->TurnToWorld(worldStep);
        self->movement.Add(worldStep);
    }
}


// 0x800D0B50 (172 bytes): ActivateRumble__6CActorFff
void ActivateRumble__6CActorFff(Actor* self, float strength) {
    if (self->J2() <= 7) {
        const GameClock* clock = _g_Game->clock;
        if (!clock->IsStopped(self->J2()))
            fn_8008646C(self->J2(), 0, _g_Game->clock->seconds * _g_Game->clock->scale * strength);
    }
}

// Strings of functions that the original linker removed; nothing here reads them.
extern const char lbl_80267AE0[] = "Actor placeholder not recognized: %s";
extern const char lbl_80267B08[] = "Particle placeholder not recognized: %s";

// 0x800D0BFC (268 bytes): SetUpdateGridPlacement__6CActorFv
void SetUpdateGridPlacement__6CActorFv(Actor* self) {
    if (self->level && (self->IsUpdated() || self->TimeLeft() > 0.0f) && !self->parent) {
        float radius;
        if (self->HasSetting(0x80000)) radius = 9.999999e+27f;
        else radius = self->updateRadius;
        AddActor__17CActorUpdateGridsFR6CActorfRPCv(self->level->m_updateGrids, *self, radius, self->updatePlace);
    } else if (self->updatePlace) {
        RemoveActor__17CActorUpdateGridsFR6CActorRPCv(self->level->m_updateGrids, *self, self->updatePlace);
    }
}

// 0x800D0D08 (284 bytes): SetGridPlacements__6CActorFv
void SetGridPlacements__6CActorFv(Actor* self) {
    self->PlaceInCollisionGrid();
    self->PlaceInRenderGrid();
    self->SetUpdateGridPlacement();
}

inline Quaternion operator*(const Quaternion& a, const Quaternion& b) {
    Quaternion product;
    product.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    product.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    product.y = a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z;
    product.z = a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x;
    return product;
}

// 0x800D0E24 (580 bytes): CActor::NetRotation() const
Quaternion NetRotation__6CActorCFv(const Actor* self) {
    Quaternion result;
    if (self->HasTransform(DirtyRotation)) result = self->GetRotation();
    else result.SetIdentity();
    if (self->HasTransform(DirtyOrientation)) {
        Quaternion orientation(self->orientation);
        result = orientation * result;
    }
    return result;
}

// 0x800D1068 (252 bytes): SetCollides__6CActorFi
void SetCollides__6CActorFi(Actor* self, int collides) {
    if (collides != self->Collides()) {
        if (collides) {
            self->AddPublicSetting(0x80);
            self->PlaceInCollisionGrid();
        } else {
            self->RemovePublicSetting(0x80);
        }
    }
}

// 0x800D1164 (148 bytes): RefreshWorldSphere__6CActorFv
void RefreshWorldSphere__6CActorFv(Actor* self) {
    if (!self->collision) {
        self->worldRadius = 0.0f;
    } else {
        self->worldRadius = self->collision->radius * self->scale.x;
        self->RefreshCollisionGrid();
    }
}

// 0x800D11F8 (240 bytes): CActor::RefreshCollisionGeometry()
void RefreshCollisionGeometry__6CActorFv(Actor* self) {
    if (self->HasCollision()) {
        self->collision->Refresh();
        if (self->IsPrivate(0x100000) && self->type) {
            const Bounds& bounds = self->type->bounds;
            const vector3& low = bounds.low;
            float highSquare = (bounds.high.x * bounds.high.x + bounds.high.y * bounds.high.y + bounds.high.z * bounds.high.z) * 0.25f;
            float lowSquare = low.x * low.x + low.y * low.y + low.z * low.z;
            float lowLength = x_sqrt__Ff(lowSquare);
            float radius = x_sqrt__Ff(highSquare) + lowLength;
            if (radius > self->collision->radius) self->collision->radius = radius;
        }
        self->RefreshWorldSphere();
    }
}

// 0x800D12E8 (348 bytes): CActor::SetMovementTowards(const vector3&)
void SetMovementTowards__6CActorFRC7vector3(Actor* self, const vector3& target) {
    if (self->active && !self->IsHeld()) {
        if (self->Collides()) {
            const vector3& from = self->position;
            vector3& movement = self->movement;
            movement.Add(target - from);
        }
        else self->SetPosition(target);
    }
}

inline int CanTurn(const Actor* self) {
    int result = 0;
    if (!self->IsHeld() && (self->settings & 0x8000)) result = 1;
    return result;
}

// 0x800D1444 (496 bytes): CActor::TurnTo(const radian3&)
void TurnTo__6CActorFRC7radian3(Actor* self, const vector3& angles) {
    if (self->active && CanTurn(self)) {
        if (self->Collides()) {
            vector3 change = angles;
            change -= self->GetAngles();
            self->Turn(0, &change, 0, 1, 0, 0);
        } else {
            self->SetAngles(angles);
        }
    }
}

// 0x800D1634 (300 bytes): CActor::TurnTo(const quaternion&)
void TurnTo__6CActorFRC10quaternion(Actor* self, const Quaternion& rotation) {
    if (self->active && CanTurn(self)) {
        if (self->Collides()) {
            self->Turn(&rotation, 0, 0, 1, 0, 0);
        } else {
            self->usesQuaternion = 1;
            self->rotation = rotation;
            self->dirty |= DirtyRotation;
        }
    }
}

// 0x800D1760 (320 bytes): AddTimers__6CActorFv
void AddTimers__6CActorFv(Actor* self) {
    if (!self->timers.object) {
        self->timers.Set(new CActorTimers);
        self->AddUpdateFunction(-10, UpdateTimers__6CActorFR6CActorf);
    }
}

// 0x800D18A0 (344 bytes): fn_800D18A0
void fn_800D18A0(Actor* self, Geometry* geometry) {
    if (self->geometry && self->geometry != geometry) {
        delete self->geometry;
        self->geometry = 0;
    }
    if (geometry && self->geometry != geometry) {
        self->geometry = geometry;
        self->AddUpdateFunction(-6, UpdateGeometry__6CActorFR6CActorf);
    }
}

// 0x800D19F8 (296 bytes): fn_800D19F8
void fn_800D19F8(Actor* self) {
    if (!self->mode.object) {
        self->mode.Set(new Mode);
        self->AddUpdateFunction(-10, UpdateActorMode__6CActorFR6CActorf);
    }
}

// 0x800D1B20 (264 bytes): SetActorTypeInfo__6CActorFPC14CActorTypeInfo
void SetActorTypeInfo__6CActorFPC14CActorTypeInfo(Actor* self, const ActorTypeInfo* type) {
    if (self->type != type) {
        if (self->type) {
            if (self->IsPrivate(0x10000)) {
                self->geometryName = self->type->geometryName;
                self->privateSettings &= ~0x10000;
            }
            self->type->RemoveReference();
            self->type = 0;
        }
        if (type) {
            self->type = type;
            type->AddReference();
            if (x_stricmp__FPCcT0(self->geometryName.c_str(), type->geometryName.c_str()) == 0) {
                self->privateSettings |= 0x10000;
                self->geometryName.clear();
                self->geometryName.reserve(0);
            }
            if (x_stricmp__FPCcT0(self->className.c_str(), type->className) == 0) {
                self->privateSettings |= 0x20000;
                self->className.clear();
                self->className.reserve(0);
            }
        }
    }
}

// 0x800D1C28 (476 bytes): CActor::HandleForceEvent(int, CActor*, const vector3&)
inline const vector3& Velocity(const Actor* actor) { return actor->physics ? actor->physics->velocity : m_ZeroVector__6CActor; }
void HandleForceEvent__6CActorFiP6CActorRC7vector3(Actor* self, int kind, Actor*, const vector3& force) {
    switch (kind) {
    case 0: {
        self->EditVelocity() = Velocity(self) + force;
        break;
    }
    case 1:
        self->movement += force;
        break;
    case 2:
        if (self->Mass() > 0.0f) {
            self->EditVelocity() = Velocity(self) + force * (1.0f / self->Mass());
        }
        break;
    }
}

// 0x800D1E04 (228 bytes): AddPublicSetting__6CActorFQ26CActor17PublicSettingType
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Actor* self, int mask) {
    self->settings |= mask;
    if (mask & 0x84000) self->SetUpdateGridPlacement();
    if (mask & 0x40) self->PlaceInRenderGrid();
}

// 0x800D1EE8 (228 bytes): fn_800D1EE8
void fn_800D1EE8(Actor* self, int settings) {
    int before = self->settings;
    self->settings = settings;
    if (((before ^ self->settings) & 0x84000) != 0) self->SetUpdateGridPlacement();
    if (((before ^ self->settings) & 0x40) != 0) self->PlaceInRenderGrid();
}

// 0x800D1FCC (228 bytes): RemovePublicSetting__6CActorFQ26CActor17PublicSettingType
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(Actor* self, int mask) {
    self->settings &= ~mask;
    if (mask & 0x84000) self->SetUpdateGridPlacement();
    if (mask & 0x40) self->PlaceInRenderGrid();
}

// A string of the inline functions in a resource header; nothing here reads it.
extern const char lbl_80267B60[] = "Blocking on an async load for CRC=%x.\n";

// 0x800D20B0 (364 bytes): __sinit_Actor.cpp
void fn_800D20B0(int isStart, int priority) {
    if (priority == 65535 && isStart) {
        m_XAxis__6CActor.Set(1.0f, 0.0f, 0.0f);
        m_YAxis__6CActor.Set(0.0f, 1.0f, 0.0f);
        m_ZAxis__6CActor.Set(0.0f, 0.0f, 1.0f);
        m_Forward__6CActor.Set(0.0f, 0.0f, -1.0f);
        m_Backward__6CActor.Set(0.0f, 0.0f, 1.0f);
        m_Rightward__6CActor.Set(1.0f, 0.0f, 0.0f);
        m_Leftward__6CActor.Set(-1.0f, 0.0f, 0.0f);
        m_Upward__6CActor.Set(0.0f, 1.0f, 0.0f);
        m_Downward__6CActor.Set(0.0f, -1.0f, 0.0f);
        const_cast<vector3&>(m_ZeroVector__6CActor).Set(0.0f, 0.0f, 0.0f);
        m_TotalCount__6CActor.Clear();
        lbl_8030A008.Set(0.0f, 0.0f, 0.0f);
        new (&lbl_8030A040) Cosine(x_cos__Ff(1.0471976f));
        new (&lbl_8030A044) Cosine(x_cos__Ff(2.6179938f));
    }
}
}
