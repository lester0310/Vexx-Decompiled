// CActor: the update functions of its parts, and its reactions to a change of state.
#include "game/actor.hpp"

extern "C" {
void appendUpdate(VectorOf<CActor::UpdateEntry>*, const CActor::UpdateEntry&);
CActor::UpdateEntry* insertUpdate(VectorOf<CActor::UpdateEntry>*, CActor::UpdateEntry*, const CActor::UpdateEntry&);
void updateEvents(CTimeEvents*, CActor&, float);
void unsuppressSound(CSounds*);
extern float lbl_8030A040, lbl_8030A044;
}

static inline CPlatformBehaviour* PlatformOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Platform();
}
static inline CBounceBehaviour* BouncerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Bouncer();
}
static inline CDamageBehaviour* DamagerOf(CActor& actor) {
    if (!actor.m_specialties.Get()) return 0;
    return actor.m_specialties->Damager();
}
static inline int KeepsParticles(const CActor* actor) {
    if (!(actor->m_privateSettings & CActor::kParticlesAreIndependent)) return 0;
    return 1;
}
static inline float larger(float x, float y) { return x >= y ? x : y; }

void CActor::AddUpdateFunction(int priority, UpdateFunction function) {
    UpdateEntry* place = m_updateFunctions.First();
    int isFound = 0;
    for (UpdateEntry* it = place; !isFound && it != m_updateFunctions.Last(); ++it) {
        if (it->m_function == function) isFound = 1;
        else if (priority > it->m_priority) place = it + 1;
    }
    if (!isFound) {
        if (place == m_updateFunctions.Last()) {
            UpdateEntry empty = {0, 0};
            appendUpdate(&m_updateFunctions, empty);
            place = m_updateFunctions.Last() - 1;
        } else {
            UpdateEntry empty = {0, 0};
            place = insertUpdate(&m_updateFunctions, place, empty);
        }
        place->m_function = function;
        place->m_priority = priority;
    }
}

void CActor::UpdateHealth(CActor& actor, float time) {
    float& timer = actor.m_health->m_hitStunLeft;
    if (timer > 0.0f) {
        timer -= time;
        if (timer < 0.0f) timer = 0.0f;
    }
}

void CActor::UpdateActorMode(CActor& actor, float time) {
    int runs = 0;
    if (actor.m_mode.IsSet() && actor.m_mode->m_isUpdated && actor.fn_800D239C()) runs = 1;
    if (runs) actor.UpdateMode(time);
}

void CActor::UpdateBehaviours(CActor& actor, float time) {
    actor.SetBehaviours()->Update(time);
}

void CActor::UpdatePlatformBehaviour(CActor& actor, float time) {
    CPlatformBehaviour* platform = PlatformOf(actor);
    int sagWasReached = platform->SagWasReached();
    int hasReturned = platform->HasReturned();
    platform->Update(actor, time);
    int changes = 0;
    if (!sagWasReached && platform->SagWasReached()) changes |= 1;
    if (!hasReturned && platform->HasReturned()) changes |= 2;
    if (changes) actor.HandleCause(35, 0, &changes);
}

void CActor::UpdateBouncer(CActor& actor, float time) {
    CBounceBehaviour* bouncer = BouncerOf(actor);
    if (bouncer->m_timeLeft > 0.0f) bouncer->m_timeLeft = larger(0.0f, bouncer->m_timeLeft - time);
}

void CActor::UpdateDamager(CActor& actor, float time) {
    CDamageBehaviour* damager = DamagerOf(actor);
    if (damager->m_timeLeft > 0.0f) damager->m_timeLeft = larger(0.0f, damager->m_timeLeft - time);
}

void CActor::UpdateTimeEvents(CActor& actor, float time) {
    if (actor.m_timeEvents.IsSet()) updateEvents(actor.m_timeEvents.Get(), actor, time);
}

void CActor::HandleChangeInUpdateStatus(int isUpdated) {
    if (isUpdated) {
        if (m_sounds.IsSet()) unsuppressSound(m_sounds.Get());
        int change = 1;
        HandleCause(8, 0, &change);
    } else {
        if (m_sounds.IsSet()) m_sounds->SuppressSound(CSounds::kSuppressedByUpdate);
        int change = 2;
        HandleCause(8, 0, &change);
    }
}

void CActor::HandleChangeInRenderStatus(int isRendered) {
    int isSuppressed = 0;
    if (!isRendered && !KeepsParticles(this)) isSuppressed = 1;
    SuppressParticles(isSuppressed);
}

static inline int ContactKind(const CActor& actor, int special, int normal) {
    return actor.HasSetting(256) ? special : normal;
}

int CActor::DetermineCollisionStatus(const CActor& from, const CActor& to, const CCollision& collision) {
    int result = 0;
    float y = collision.m_contact.m_normal.y;
    float faceY = collision.FaceNormal().y;
    if (y >= lbl_8030A040 || faceY >= lbl_8030A040)
        result = static_cast<unsigned char>(ContactKind(to, 3, 2));
    else if (y >= lbl_8030A044 || faceY >= lbl_8030A044)
        result = static_cast<unsigned char>(ContactKind(to, 12, 8));
    return result;
}
