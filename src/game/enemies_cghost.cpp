// The modes of all creatures: how each one starts and what it does every frame.
#include "game/enemies_contact.hpp"

extern "C" {
// 0x801C8368 (312 bytes)
// The player lands on the head of this creature and jumps off it.
void sym_CCreature_PlayerBounceOffOfHeadEffect(Creature* self, PlayerActor* player) {
    if (!fn_80196720(player)) {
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
void fn_801C84A0(Creature* self, PlayerActor* player) {
    if (player->bounceKind == 2 && !IsKind(self, 64)) {
        self->dying = 1;
        fn_800CB864(self, 1, 1, 0.0f);
        return;
    }
    float feet = player->Position().y - fn_80196D34(player);
    float top = self->Position().y;
    const Shape* shape = ShapeOf(self)->shape;
    if (shape)
        top += shape->height * 0.5f;
    bool collides = CanCollide(self, player);
    if (feet > top && !IsKind(self, 64))
        sym_CCreature_PlayerBounceOffOfHeadEffect(self, player);
    else if (self->V99() && !fn_801C80E4(self, player)) {
        fn_801CE478(self, reinterpret_cast<Attacker*>(player));
        self->V115(player);
    } else if (collides) {
        Vec3 way = player->Position();
        way.SubtractFlat(self->Position());
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        const float speed = 6.0f, time = 0.1f;
        if (!IsSet(self->settings620, 1) && !fn_80196720(player))
            fn_8019945C(player, way * speed, 0, time);
    }
}

// 0x801C88B8 (2908 bytes)
// The creature hits another actor.
void fn_801C88B8(Creature* self, Creature* other, ActorContact* contact, void* response) {
    if (contact->surface && (contact->surface->flags & 8) && contact->surface->damage > 0.0f && !IsKind(self, 64)) {
        self->dying = 1;
        if (!IsDead(self))
            fn_800CB864(self, 1, 1, 0.0f);
        else
            self->V60();
        return;
    }
    if (IsKind(other, 8)) {
        HandleCollision(self, other, contact, response);
        AttackHit hit;
        if (!fn_80167288(&static_cast<PlayerActor*>(other)->attackRecord, hit, other, other->position, self))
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
                way = lbl_80309FAC;
                NormalizeFlat(way);
            }
            Vec3 normal = contact->normal;
            NormalizeFlat(normal);
            if (Mode(self) == 7 || Mode(self) == 6 || Dot(normal, way) >= -0.1) {
                if (fn_801C9C04(self, way, 1, 1, contact, 0))
                    fn_801C9D88(self, way, way);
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
void fn_801C9414(Creature* self, Creature* other) {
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
            fn_80182870(player);
        else
            fn_80176394(player, self->Position());
    }
}

// 0x801C9754 (764 bytes)
// Takes damage.
void fn_801C9754(Creature* self, Hit* hit, int b) {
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
        kind = lbl_802A79F8;
        self->lastAttack = number;
        if (!kind)
            kind = player->attackKind;
        if (!kind) {
            blocked = 1;
        } else {
            if (!repeated && fn_801983CC(player) && self != __opP6CActor(&player->held))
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
        fn_800CB9A0(self, hit, b);
        hurt = self->HealthPoints() < before;
        if (hurt) {
            self->contactTimer = self->contactInterval;
            MarkHurt(self);
        }
    }
    if (player) {
        self->V113();
        fn_80197D78(player, kind, self, hurt);
    }
}

// 0x801C9A50 (308 bytes)
void fn_801C9A50(Creature* self) {
    if (self->dying && !self->byte942) {
        SetModeFinished(self, 0);
        self->V141();
        fn_800D412C(self);
        self->byte942 = 1;
        if (!IsKind(self, 64) && IsKind(self, 32)) {
            Creature* listener = __opP6CActor(reinterpret_cast<char*>(self->level) + 960);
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
void fn_801C9D88(Creature* self, const Vec3& a, const Vec3& b) {
    float cosine = Dot(a, b);
    Vec3 home = self->origin;
    // INFERRED: nothing uses this vector. Retail keeps 16 bytes of the stack for it, so a removed calculation or a leftover stood here.
    Vec3 unused;
    if (cosine >= 0.9f)
        self->V76(15);
    else if (!(cosine < -0.9f))
        self->V76(15);
    fn_801CF8C8(self, home);
    self->value1308 = 2.5f;
    if (Exists(self->target1368))
        ChangeAngles(self).y = fn_800D5678(self, fn_801D345C(&self->target1368));
}

// 0x801C9EF0 (772 bytes)
// Something is in its way: it goes around it or gives up.
void fn_801C9EF0(Creature* self, Creature* other, const Obstruction& contact) {
    if (self->V154() || ModeNumber(self) == 8 || ModeNumber(self) == 9 || ModeNumber(self) == 10 || ModeNumber(self) == 11 || ModeNumber(self) == 16)
        return;
    if (!IsKind(other, 8) && ModeNumber(self) != 18 && !(ModeNumber(self) == 5 && AsCreature(other)) && self->avoidsObstacles) {
        Vec3 way;
        if (fn_801CA1F4(self, way)) {
            self->V76(18);
            way *= 1.4f;
            way += self->Position();
            fn_801D3550(&self->target, way);
            fn_801D3550(&self->target1368, way);
            self->point1228 = way;
            self->value1308 = 0.5f;
        } else if (self->ModeId() != 1) {
            self->value1308 = 0.5f;
            self->V126();
        }
    }
    self->velocity1168 += contact.push * 0.2f;
}

// 0x801CA1F4 (1204 bytes)
// Looks for a free way around: to the right, back or to the left, the one that leads best to the target.
int fn_801CA1F4(Creature* self, Vec3& result) {
    if (!sym_CGeneralAi_CTarget_operator(&self->target) && !Prey(self))
        return 0;
    const Vec3& goal = Prey(self) ? Prey(self)->Position() : fn_801D345C(&self->target);
    FreeWay ways[3];
    Vec3 from = self->Position();
    from.y += self->animation->value36;
    Collision collision;
    {
        Vec3 way = RightwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[0].direction = way;
        way *= 2.0f;
        ways[0].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    {
        Vec3 way = BackwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[1].direction = way;
        way *= 2.0f;
        ways[1].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    {
        Vec3 way = LeftwardInWorld__6CActorCFv(self);
        NormalizeWay(way);
        ways[2].direction = way;
        way *= 2.0f;
        ways[2].blocked = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, self->collisionKinds, from, way, 0.0f);
    }
    Vec3 way = goal;
    way.SubtractFlat(self->Position());
    NormalizeOnly(way);
    int best = -1;
    float bestCosine = -1.0f;
    for (int i = 0; i < 3; i++) {
        if (!ways[i].blocked) {
            float cosine = Dot(ways[i].direction, way);
            if (cosine > bestCosine) {
                bestCosine = cosine;
                best = i;
            }
        }
    }
    if (best >= 0) {
        result = ways[best].direction;
        return 1;
    }
    return 0;
}

// 0x801CA6A8 (232 bytes)
void fn_801CA6A8(Creature* self) {
    if (self->ModeId() != 10 && Velocity(self).y <= 0.0f) {
        float speed = maxFloat(self->animation ? self->animation->value20 : 0.0f, 1.0f);
        self->velocity1168.Set(0.0f, speed, 0.0f);
        self->velocity1180.Set(0.0f, speed * _g_JinxedGame->value132, 0.0f);
    }
}

// 0x801CA790 (216 bytes)
void fn_801CA790(Creature* self) {
    self->StartCountdown(self->searchTime.Pick());
    self->bodyScale = 1.0f;
    fn_801D3518(&self->target, 0);
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CA868 (228 bytes)
void fn_801CA868(Creature* self) {
    self->StartCountdown(self->range688.Pick());
    fn_801CF960(self);
    self->V147(0);
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CA94C (344 bytes)
void fn_801CA94C(Creature* self) {
    if (Prey(self) && !fn_801C80E4(self, Player(self))) {
        self->V102();
    } else if (IsNearHome(self) && fn_801C7A98(self, fn_801D345C(&self->target))) {
        self->V111();
    } else if (self->countdown.expired) {
        self->V76(0);
        self->V100();
    } else if (fn_801CC82C(self, 0.5f)) {
        self->V147(0);
    }
}

// 0x801CAAA4 (348 bytes)
void fn_801CAAA4(Creature* self) {
    self->StartCountdown(self->range704.Pick());
    CopyTarget(self->target, self->target1312);
    fn_800D4620(self, lbl_802843EC);
    self->bodyScale = 1.0f;
    void* effect = self->V153();
    if (effect)
        fn_801CF50C(self, effect, 1.0f, 0);
    self->pushScale = 0.0f;
    fn_801CF660(self, self->value812);
}

// 0x801CAC00 (668 bytes)
// The player hits it: it flies away from the player.
void fn_801CAC00(Creature* self) {
    Creature* player = Player(self);
    self->StartCountdown(self->range712.Pick());
    fn_801CF914(self, player);
    CopyTarget(self->target, self->target1312);
    fn_800D4620(self, lbl_80284400);
    self->bodyScale = 1.0f;
    void* effect = self->V151();
    if (effect)
        fn_801CF50C(self, effect, 1.0f, 1);
    if (player) {
        Vec3 away = self->Position() - player->Position();
        away.y *= 0.1f;
        SetLength(away, 2.0f);
        self->velocity1168 += away;
        Vec3& push = self->push;
        push += away * 0.2f;
    }
}

// 0x801CAE9C (760 bytes)
// Follows the prey, but keeps some distance.
void fn_801CAE9C(Creature* self) {
    Creature* prey = Prey(self);
    self->bodyScale = 1.0f;
    if (!prey || fn_801C80E4(self, prey)) {
        self->V111();
    } else if (self->countdown.expired) {
        self->V106();
    } else if (prey->InvulnerableTime() > 0.0f && self->state4096) {
        self->V109();
    } else {
        self->bodyScale = 1.0f;
        float near = self->value872;
        float far = near * 1.5f;
        float square = ActorDistanceSquared(self, prey);
        if (square < Square(near)) {
            Vec3 away = self->Position() - prey->Position();
            Vec3 direction = Normalized(away);
            if (Dot(Velocity(self), away) < 1.0f) {
                if (!self->physics)
                    AddPhysics__6CActorFv(self);
                self->physics->velocity += away * (1.0f - Dot(self->physics->velocity, away));
            }
            fn_801D3518(&self->target, 0);
        } else if (square > Square(far)) {
            fn_801D3518(&self->target, prey);
        }
    }
}

// 0x801CB194 (252 bytes)
void fn_801CB194(Creature* self) {
    self->StartCountdown(self->range720.Pick());
    self->bodyScale = 1.0f;
    void* effect = self->V152();
    if (effect)
        fn_801CF50C(self, effect, 1.0f, 1);
}

// 0x801CB290 (260 bytes)
void fn_801CB290(Creature* self) {
    Creature* prey = Prey(self);
    self->bodyScale = 1.0f;
    if (!prey || fn_801C80E4(self, prey))
        self->V111();
    else if (self->countdown.expired)
        self->V103();
    else if (prey->InvulnerableTime() > 0.0f && self->state4096 && !self->word828)
        self->V109();
    else
        fn_801C43E4(self);
}

// 0x801CB394 (332 bytes)
void fn_801CB394(Creature* self) {
    self->bodyScale = 1.0f;
    CopyTarget(self->target, self->target1312);
    self->StartCountdown(self->range728.Pick());
    self->word824++;
    self->word828 = 0;
    if (!self->V146()) {
        self->scale908 = 0.0f;
        self->scale904 = 0.0f;
    } else {
        self->pushScale = 0.0f;
        fn_801CF660(self, self->value816);
    }
}

// 0x801CB4E0 (528 bytes)
void fn_801CB4E0(Creature* self, float) {
    // Not Prey(self): the two tests below must read the same variable.
    Creature* prey = self->target1312.kind == 1 ? static_cast<Creature*>(__cl__Ct8safe_ptr1Z6CActor(&self->target1312.actor)) : 0;
    self->bodyScale = 1.0f;
    if (!prey || !(prey->flags & 0x40000)) {
        self->V100();
    } else if (self->range728.IsUnlimited()) {
        if (self->animationDone) {
            self->V76(0);
            if (!(prey->InvulnerableTime() > 0.0f && self->state4096 && self->V109()))
                self->V108();
        }
    } else if (prey->InvulnerableTime() > 0.0f && self->state4096) {
        self->V109();
    } else if (self->countdown.expired || !prey || fn_801C80E4(self, prey)) {
        self->V108();
    } else if (self->V146() && !self->V144(1.1f) && self->state8) {
        self->V103();
    }
}

// 0x801CB6F0 (308 bytes)
void fn_801CB6F0(Creature* self) {
    self->velocity1168.Zero();
    self->StartCountdown(self->stunTime.Pick());
    fn_801CF960(self);
    self->bodyScale = 1.0f;
    self->V117(0.0f);
    SetModeFinished(self, 1);
    fn_802552E4(&self->level->targets, self);
}

// 0x801CB824 (320 bytes)
void fn_801CB824(Creature* self, float time) {
    if (self->animationDone)
        fn_800D5944(self, 9);
    if (((self->byte105 | self->byte104) & 1) && self->ModeTime() > 0.2f) {
        SetModeFinished(self, 0);
        if (self->IsDead()) {
            self->dying = 1;
            self->V60();
        } else {
            self->V108();
        }
    } else if (self->value1136 >= 0.0f) {
        self->value1136 += time;
    }
}

// 0x801CB964 (236 bytes)
void fn_801CB964(Creature* self) {
    fn_801CB6F0(self);
    self->savedGravity = Gravity(self);
    SetGravityEffect__6CActorf(self, 1.0f);
    self->savedFriction = self->physics->friction;
    self->physics->friction = 1.5f;
    self->value1136 = -1.0f;
    ChangeAngles(self).y += fn_800D5650(self, Player(self));
}

// 0x801CBA50 (388 bytes)
void fn_801CBA50(Creature* self, float time) {
    if (self->animationDone)
        fn_800D5944(self, 10);
    if (((self->byte105 | self->byte104) & 1) && self->ModeTime() > 0.2f) {
        SetModeFinished(self, 0);
        if (self->IsDead()) {
            self->dying = 1;
            self->V60();
        } else if (self->AnimationHas(0x180)) {
            self->dying = 1;
            fn_800CB864(self, 1, 1, 0.0f);
        } else {
            self->V108();
        }
    } else if (self->value1136 >= 0.0f) {
        self->value1136 += time;
    }
}

// 0x801CBBD4 (548 bytes)
void fn_801CBBD4(Creature* self, float time) {
    if ((self->stunTime.IsUnlimited() && self->animationDone) || self->countdown.expired) {
        if (self->timer776 < 0.0f)
            self->timer776 = 0.0f;
        if (self->timer776 > 0.5f) {
            if (self->IsDead()) {
                self->dying = 1;
                self->V60();
            } else {
                self->V108();
            }
        } else {
            self->timer776 += time;
        }
    } else {
        const float ahead = 0.8f;
        Creature* player = Player(self);
        Vec3 point = ForwardInWorld__6CActorCFv(player);
        point *= ahead;
        point += player->Position();
        point.y += self->value780;
        fn_800D12E8(self, point);
        ChangeAngles(self).y = CurrentAngles(player).y - 3.1415927f;
    }
}

// 0x801CBDF8 (340 bytes)
void fn_801CBDF8(Creature* self) {
    self->StartCountdown(self->range760.Pick());
    self->value896 = self->value888 > 0.0f ? PickAround(self->value888, self->value892) : 1.0f;
    self->V148(0);
    self->bodyScale = 1.0f;
    self->word824 = 0;
    self->word828 = 0;
}

// 0x801CBF4C (428 bytes)
void fn_801CBF4C(Creature* self) {
    if ((self->value888 > 0.0f && PlayerDistanceSquared(self) >= Square(self->value896)) || self->countdown.expired) {
        self->V100();
    } else if (IsNearHome(self) || fn_801CC82C(self, 0.5f) || self->V142()) {
        self->V148(0);
    }
}

// 0x801CC0F8 (508 bytes)
// Goes back to its home.
void fn_801CC0F8(Creature* self) {
    if (self->hasHome) {
        fn_801D3550(&self->target, self->home);
        if (fn_801CC82C(self, 0.5f)) {
            SetModeFinished(self, 0);
            self->V100();
            self->hasHome = 0;
        }
    } else {
        Creature* prey = Prey(self);
        if (!(self->ModeTime() < 1.0f)) {
            if (prey && !fn_801C80E4(self, prey)) {
                self->V102();
            } else if (!IsNearHome(self)) {
                if (StandsStill(self)) {
                    if (fn_801CC82C(self, 0.5f)) {
                        ChangeAngles(self).y = self->value184;
                        self->V100();
                    }
                } else {
                    self->V101();
                }
            }
        }
    }
}

// 0x801CC2F4 (424 bytes)
// Stretches the body: it gets lower and wider in a wave.
const Matrix4& fn_801CC2F4(Creature* self, Matrix4& matrix) {
    if (self->value1284 <= 0.5f) {
        Matrix4 space;
        matrix = fn_800C8F28(self, space);
        float height = (x_cos__Ff(2.0f * self->value1284 * 6.2831855f) + 1.0f) * 0.5f * (1.0f - self->value1288) + self->value1288;
        float width = 1.0f - height + 1.0f;
        Vec3 scale(width, height, width);
        Stretch(matrix, scale);
        return matrix;
    } else {
        return fn_800C8F28(self, matrix);
    }
}
}
