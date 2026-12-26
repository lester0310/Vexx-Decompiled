// Vexx (GJXP51) - Creatures: contact with the player and with other actors, damage
// Range: 0x801C8368 - 0x801CA1F4 (7820 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x80284020-0x802840B0, so the constants must stay literals.
#include "game/enemies_contact.hpp"

extern "C" {
// 0x801C8368 (312 bytes)
// The player lands on the head of this creature and jumps off it.
void sym_CCreature_PlayerBounceOffOfHeadEffect(Creature* self, PlayerActor* player) {
    if (!IsFlinching__13CPlayerObjectFv(player)) {
        if (Mode(player) != 56) {
            int jump = 29;
            bool held = true;
            if (!player->held3376)
                held = false;
            if (held)
                jump = 10;
            player->V76(jump);
            if (!player->physics)
                AddPhysics__6CActorFv(player);
            Vec3& velocity = player->physics->velocity;
            velocity.y *= 0.75f;
            NoHeightTuningOnJump__13CPlayerObject(player);
        }
        if (self->value1288 < 1.0f)
            self->value1284 = 0.0f;
        player->V13(6, self, lbl_802A7D14);
        self->V13(6, player, lbl_802A7D14);
    }
}

// 0x801C84A0 (1048 bytes)
// The player touches the creature: bounce off its head, be hurt, or be pushed away.
void HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(Creature* self, PlayerActor* player) {
    if (player->bounceKind == 2 && !IsKind(self, 64)) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
        return;
    }
    float feet = player->Position().y - DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(player);
    float top = self->Position().y;
    const Shape* shape = ShapeOf(self)->shape;
    if (shape)
        top += shape->height * 0.5f;
    bool collides = CanCollide(self, player);
    if (feet > top && !IsKind(self, 64))
        sym_CCreature_PlayerBounceOffOfHeadEffect(self, player);
    else if (self->V99() && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, player)) {
        BounceAndDamage__9CCreatureFR6CActor(self, reinterpret_cast<Attacker*>(player));
        self->V115(player);
    } else if (collides) {
        Vec3 way = player->Position();
        way.SubtractFlat(self->Position());
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        const float speed = 6.0f, time = 0.1f;
        if (!IsSet(self->settings620, 1) && !IsFlinching__13CPlayerObjectFv(player))
            SetVelocityOverride__13CPlayerObjectFRC7vector3fi(player, way * speed, 0, time);
    }
}

// 0x801C88B8 (2908 bytes)
// The creature hits another actor.
void HandleCollisionToActor__9CCreatureFR6CActorR10CCollisionR18CCollisionResponse(Creature* self, Creature* other, ActorContact* contact, void* response) {
    if (contact->surface && (contact->surface->flags & 8) && contact->surface->damage > 0.0f && !IsKind(self, 64)) {
        self->dying = 1;
        if (!IsDead(self))
            SetHealth__6CActorFfii(self, 1, 1, 0.0f);
        else
            self->V60();
        return;
    }
    if (IsKind(other, 8)) {
        HandleCollision(self, other, contact, response);
        AttackHit hit;
        if (!FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(&static_cast<PlayerActor*>(other)->attackRecord, hit, other, other->position, self))
            self->V114(other, reinterpret_cast<Collision*>(contact));
        return;
    }
    if (Mode(self) == 10 || Mode(self) == 9) {
        HandleCollision(self, other, contact, response);
        int state = AnimationState(self);
        bool changed = !(state & 1);
        if (changed && (state & 2) && (self->value1136 < 0.0f || self->value1136 > 0.2f) && ModeTime(self) > 0.2f) {
            const float speed = 5.0f;
            Vec3 way = contact->motion;
            const Vec3& normal = contact->normal;
            Vec3 along = normal * Dot(way, normal);
            way -= along * 2.0f;
            NormalizeUnit(way);
            way *= speed;
            ChangeVelocity(self) = way;
            self->value1136 = 0.0f;
        }
        return;
    }
    if (MovesOnlyAhead(self) && (IsKind(other, 2) || IsKind(other, 256)) && (contact->part92 >= 0 || contact->part88 >= 0)) {
        HandleCollision(self, other, contact, response);
        if (fn_801C9B84(self)) {
            Vec3 way = self->position;
            way.SubtractFlat(self->point196);
            if (!NormalizeOnly(way)) {
                way = m_Forward__6CActor;
                NormalizeFlat(way);
            }
            Vec3 normal = contact->normal;
            NormalizeFlat(normal);
            if (Mode(self) == 7 || Mode(self) == 6 || Dot(normal, way) >= -0.1) {
                if (fn_801C9C04(self, way, 1, 1, contact, 0))
                    HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(self, way, way);
            }
        }
        return;
    }
    if (self->movesOnlyAhead) {
        Creature* creature = AsCreature(other);
        if (creature && CanCollide(self, creature)) {
            const float kept = 0.3f;
            SlowAlong(ChangeVelocity(other), contact->normal, kept);
            SlowAlong(ChangeVelocity(self), contact->normal, kept);
            if (IsAbove(self, creature) && CurrentVelocity(self).SquaredLength() <= Square(3.0f)) {
                ChangeVelocity(self).y = 0.0f;
                Vec3 away = self->position;
                away -= creature->position;
                away.y = 0.0f;
                SetLength(away, 2.0f);
                ChangeVelocity(self) += away;
                ChangeVelocity(self).y = 2.0f;
            }
        }
    }
    HandleCollision(self, other, contact, response);
}

// 0x801C9414 (832 bytes)
// Touches the player: pushes both of them away.
void BounceThisAndPlayer__9CCreatureFR6CActor(Creature* self, Creature* other) {
    Toucher* player = static_cast<Toucher*>(other);
    bool ready = self->contactTimer <= 0.0f;
    if (ready && CanBeTouched(player) && player->value2100 <= 0.0f) {
        bool thrown = false;
        if (self->value796 * self->value788 != 0.0f || self->value804 != 0.0f) {
            Vec3 way = player->Position();
            way -= self->Position();
            way.y = 0.0f;
            if (NormalizeLevel(way)) {
                if (self->value796 * self->value788 != 0.0f) {
                    ChangeVelocity(player).y = 0.0f;
                    ChangeVelocity(player) = way;
                    ChangeVelocity(player) *= self->value796 * self->value788;
                    thrown = true;
                }
                way *= -self->value804;
                ChangeVelocity(self) += way;
            }
        }
        if (self->value800 * self->value792 != 0.0f) {
            ChangeVelocity(player).y = self->value800 * self->value792;
            thrown = true;
        }
        if (self->value808 != 0.0f)
            ChangeVelocity(self).y += self->value808;
        if (thrown)
            HandleKnocked__13CPlayerObjectFv(player);
        else
            HandleFlinch__13CPlayerObjectFRC7vector3(player, self->Position());
    }
}

// 0x801C9754 (764 bytes)
// Takes damage.
void HandleDamage__9CCreatureFR11CDamageInfoi(Creature* self, Hit* hit, int b) {
    int blocked = 0;
    Fighter* player;
    if (hit->attacker) {
        bool isPlayer = IsKind(hit->attacker, 8);
        player = 0;
        if (isPlayer)
            player = static_cast<Fighter*>(hit->attacker);
    } else {
        player = 0;
    }
    float damage = hit->damage;
    int kind = 0;
    if (player) {
        int number = player->attackNumber;
        bool repeated = blocked || self->lastAttack == number || !CanBeTouched(self);
        self->seenAttack = number;
        kind = m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
        self->lastAttack = number;
        if (!kind)
            kind = player->attackKind;
        if (!kind) {
            blocked = 1;
        } else {
            if (!repeated && fn_801983CC(player) && self != __opP6CActor__Ct8safe_ptr1Z6CActor(&player->held))
                return;
            damage *= self->damageFactors[kind];
            self->V112(player, kind, &damage);
            int stopped = repeated || damage == 0.0f;
            blocked = stopped;
            if (ModeNumber(self) == 9 || ModeNumber(self) == 10)
                self->stunCount++;
        }
    }
    bool hurt = false;
    if (!blocked && damage > 0.0f) {
        if (!self->dying)
            self->dying = self->HealthPoints() - damage <= 0.0f && !self->V211(kind);
        float before = self->HealthPoints();
        hit->damage = damage;
        HandleDamage__6CActorFR11CDamageInfoi(self, hit, b);
        hurt = self->HealthPoints() < before;
        if (hurt) {
            self->contactTimer = self->contactInterval;
            MarkHurt(self);
        }
    }
    if (player) {
        self->V113();
        HandleCreatureAttacked__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackTypeP9CCreaturei(player, kind, self, hurt);
    }
}

// 0x801C9A50 (308 bytes)
void HandleDeath__9CCreatureFv(Creature* self) {
    if (self->dying && !self->byte942) {
        SetModeFinished(self, 0);
        self->V141();
        HandleDeath__6CActorFv(self);
        self->byte942 = 1;
        if (!IsKind(self, 64) && IsKind(self, 32)) {
            Creature* listener = static_cast<Creature*>(__opP6CActor__Ct8safe_ptr1Z6CActor(&reinterpret_cast<const ListeningLevel*>(self->level)->listener));
            if (listener)
                listener->V13(6, self, const_cast<char*>("CreatureDied"));
        }
    } else {
        Creature* player = Player(self);
        if (player)
            player->V13(51, 0, self);
    }
}

// 0x801C9B84 (128 bytes)
int fn_801C9B84(Creature* self) {
    int ready = 0;
    if (self->byte943)
        ready = ModeNumber(self) != 8 && ModeNumber(self) != 9 && ModeNumber(self) != 10 && ModeNumber(self) != 11;
    return ready;
}

// 0x801C9C04 (388 bytes)
// Is there no ground in this direction?
int fn_801C9C04(Creature* self, const Vec3& direction, int, int, ActorContact*, int) {
    float speed = self->animation ? self->animation->value40 : 0.0f;
    float ahead = 0.3f;
    if (speed != 0.0f)
        ahead = speed;
    const float lift = 0.2f;
    float tall = 0.0f;
    if (self->value920 != 0.0f)
        tall = self->value920;
    else if (self->animation)
        tall = self->animation->value36;
    float height = 0.5f;
    if (tall != 0.0f)
        height = tall;
    Vec3 from = CopyOf(direction);
    from.x = from.x * ahead + self->Position().x;
    from.y = from.y * ahead + self->Position().y + lift;
    from.z = from.z * ahead + self->Position().z;
    float radius = self->value924;
    Vec3 way = CopyOf(YAxis__6CLevelFv());
    way *= -(height + lift);
    Collision collision;
    return !FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, radius);
}

// 0x801C9D88 (360 bytes)
void HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(Creature* self, const Vec3& a, const Vec3& b) {
    float cosine = Dot(a, b);
    Vec3 home = self->origin;
    // INFERRED: nothing uses this vector. Retail keeps 16 bytes of the stack for it, so a removed calculation or a leftover stood here.
    Vec3 unused;
    if (cosine >= 0.9f)
        self->V76(15);
    else if (!(cosine < -0.9f))
        self->V76(15);
    SetTargets__10CGeneralAiFRC7vector3(self, home);
    self->value1308 = 2.5f;
    if (Exists(self->target1368))
        ChangeAngles(self).y = WorldYawTo__6CActorCFRC7vector3(self, Position__Q210CGeneralAi7CTargetCFv(&self->target1368));
}

// 0x801C9EF0 (772 bytes)
// Something is in its way: it goes around it or gives up.
void HandleObstacle__9CCreatureFR6CActorRC10CCollision(Creature* self, Creature* other, const Obstruction& contact) {
    if (self->V154() || ModeNumber(self) == 8 || ModeNumber(self) == 9 || ModeNumber(self) == 10 || ModeNumber(self) == 11 || ModeNumber(self) == 16)
        return;
    if (!IsKind(other, 8) && ModeNumber(self) != 18 && !(ModeNumber(self) == 5 && AsCreature(other)) && self->avoidsObstacles) {
        Vec3 way;
        if (FindBestDirectionToMove__9CCreatureFR7vector3(self, way)) {
            self->V76(18);
            way *= 1.4f;
            way += self->Position();
            Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target, way);
            Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, way);
            self->point1228 = way;
            self->value1308 = 0.5f;
        } else if (self->ModeId() != 1) {
            self->value1308 = 0.5f;
            self->V126();
        }
    }
    self->velocity1168 += contact.push * 0.2f;
}
}
