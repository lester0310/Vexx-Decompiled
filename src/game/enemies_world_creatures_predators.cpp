// Vexx (GJXP51): enemies_world_creatures_predators
// Two enemies that lunge at the player, and the watcher, which follows the navigation graph.
// Built with -mps-float.
#include "game/enemies_predators.hpp"

inline int EndOf(const NavLink* link) { return link->to; }
// The other end of a link picked by chance; not the way back, unless there is no other.
inline int NodeByChance(const Predator* self, const LinkList& links, int count) {
    while (true) {
        NavLink* link = CNavData_GetLink(self->nav, links.items[x_rand2(0, count - 1)]);
        if (((self->lastNode == link->from && self->nextNode == EndOf(link))
             || (self->nextNode == link->from && self->lastNode == link->to)) && count != 1)
            continue;
        if (self->nextNode == link->from)
            return link->to;
        return link->from;
    }
}

extern "C" {
int fn_801D6F94(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285144) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

void fn_801D6FFC() {
}

int fn_801D7000() {
    return 0;
}

CreatureTable* fn_801D7008(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = lbl_802C7810;
    return enemy;
}

// Attacks only a target that it looks at.
int fn_801D7064(Creature* self, float time) {
    if (HasTarget(self->target1312)) {
        const ActorPtr& actor = self->target1312.actor;
        bool isCreature = false;
        if (IsSet(actor) && HasActorKind8(__rf__17safe_ptrCFv(&actor)))
            isCreature = true;
        if (isCreature) {
            if (distance(fn_800D5650(self, static_cast<ActorBase*>(TargetActor(self->target1312)))) >= 0.34906584f)
                return 0;
        }
    }
    return fn_801C78E4(self, time);
}

void fn_801D7170(Creature* self, float time) {
    ActorBase* prey = static_cast<ActorBase*>(TargetActor(self->target1312));
    if (!prey || self->ModeTime() < 2.0f || fn_801C80E4(self, prey) || FlatDistanceSquared(self, prey) > 1.0f)
        fn_801CE968(self, time);
    else
        self->V104();
}

int fn_801D7264(Creature* self) {
    int changed = 0;
    if (ModeNumber(self) != 19) {
        if (ModeNumber(self) == 8 || ModeNumber(self) == 9 || ModeNumber(self) == 10)
            changed = self->V76(19);
        else
            changed = fn_801C64B8(self);
    }
    return changed;
}

void fn_801D7314(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031EC30 = 0;
}

CreatureTable* fn_801D733C(int type, int name, int file) {
    return fn_801D73FC(static_cast<CreatureTable*>(operator new(1400)), type, name, file);
}

const char* fn_801D7384() {
    return lbl_8028520C;
}

const char* fn_801D7390() {
    return lbl_802851F8;
}

void fn_801D739C() {
    fn_801D76D4();
}

void fn_801D73BC(Creature* self) {
    fn_801D76D8(self);
}

void fn_801D73DC() {
    fn_801D771C();
}

CreatureTable* fn_801D73FC(CreatureTable* self, int type, int name, int file) {
    fn_801C3840(self, type, name, file);
    self->table = lbl_802C7EB8;
    return self;
}

void fn_801D7438(CreatureTable* self) {
    self->table = lbl_802C7EB8;
    fn_801C3900(self);
}

int fn_801D7468() {
    return lbl_802852A0[x_rand2(0, 0)];
}

int fn_801D74A8() {
    return lbl_8028529C[x_rand2(0, 0)];
}

void fn_801D74E8(Creature* self, float time) {
    if (lbl_802A7D04 != 0) {
        self->V76(1);
        Update__6CActorFf(self, time);
    } else if (fn_801CD7E8(self)) {
        if (HasTurnSetting(self))
            fn_801C7148(self, time);
        if (self->ModeId() != 5)
            self->V122(time);
        fn_801C4A18(self, time);
    }
}

int fn_801D75D4(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028524C) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

int fn_801D763C(Creature* self, Creature* other) {
    if (self->ModeId() == 5 && other->InvulnerableTime() > 0.0f)
        return self->V76(13);
    return fn_801C8264(self, other);
}

int fn_801D76CC() {
    return 0;
}

void fn_801D76D4() {
}

void fn_801D76D8(Creature* self) {
    if (self->animationDone)
        self->V100();
}

void fn_801D771C() {
}

void fn_801D7720() {
    fn_801D7314(1, 65535);
}

void fn_801D774C(Creature* self, float time) {
    if (FlatDistanceSquared(self, Player(self)) < Square(1.5f)) {
        static float minimumCosine = x_cos__Ff(0.2617994f);
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            self->V76(19);
            return;
        }
    }
    fn_801CB4E0(self, time);
}

// Aims beyond the player.
void fn_801D796C(Creature* self) {
    const float beyond = 1.5f;
    Vec3 way = Player(self)->Position() - self->Position();
    Vec3 point(way.x * beyond + Player(self)->position.x, Player(self)->Position().y, way.z * beyond + Player(self)->position.z);
    AimAt(self, point);
}

void fn_801D7A58(Creature* self) {
    if (!IsAttackable(Player(self))) {
        self->V76(1);
        return;
    }
    if (fn_801CC82C(self, lbl_802831A4) || self->ModeTime() > 5.0f) {
        static float minimumCosine = x_cos__Ff(0.87266463f);
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) < minimumCosine)
            self->V76(20);
    }
}

void fn_801D7C98(Creature* self) {
    static float minimumCosine = x_cos__Ff(0.2617994f);
    Vec3 forward = ForwardInWorld__6CActorCFv(self);
    Vec3 way = Player(self)->position;
    way -= self->Position();
    NormalizeFlat(forward);
    NormalizeFlat(way);
    if (Dot(forward, way) > minimumCosine)
        self->V76(2);
}

const char* fn_801D7E5C() {
    return lbl_80285330;
}

const char* fn_801D7E68() {
    return lbl_80285318;
}

void fn_801D7E74(Creature* self) {
    fn_801D80A8(self);
}

void fn_801D7E94(Creature* self) {
    fn_801D7C98(self);
}

void fn_801D7EB4() {
}

void fn_801D7EB8(Creature* self) {
    fn_801D796C(self);
}

void fn_801D7ED8(Creature* self) {
    fn_801D7A58(self);
}

void fn_801D7EF8() {
}

void fn_801D7EFC(CreatureTable* self) {
    self->table = lbl_802C8560;
    fn_801C3900(self);
}

void fn_801D7F2C(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
    }
}

int fn_801D7FA0(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285390) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

int fn_801D8008(Creature* self) {
    return ModeNumber(self) == 19 || ModeNumber(self) == 5;
}

CreatureTable* fn_801D804C(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = lbl_802C8560;
    return enemy;
}

void fn_801D80A8(Creature* self) {
    fn_801CF960(self);
    fn_801D3518(&self->target1368, Player(self));
}

PredatorTable* fn_801D80F0(PredatorTable* self, int type, int name, int file) {
    fn_801CF80C(self, type, name, file);
    self->table = lbl_802C8C08;
    self->messageTime = -1.0f;
    self->mouth.Set(0.0f, 0.0f, 0.0f);
    self->look.lowest.Set(-0.87266463f, -1.0471976f, 0.0f);
    self->look.highest.Set(0.87266463f, 1.0471976f, 0.0f);
    self->look.current.Set(0.0f, 0.0f, 0.0f);
    fn_8020F000(&self->chain);
    self->nav = 0;
    self->nextNode = -1;
    self->lastNode = -1;
    self->playerNode = -1;
    self->ownNode = -1;
    self->callTimer.Clear();
    self->idleTimer.Clear();
    self->waiting = 1;
    self->chasing = 0;
    self->resting = 0;
    self->chaseAsked = 0;
    self->restAsked = 0;
    self->active = 0;
    self->mustTurn = 0;
    self->forced = 0;
    self->held = 0;
    self->toggled = 0;
    self->value1408 = 0.0f;
    self->asleep = 1;
    self->noticed = 0;
    fillWords(self->path, self->path + 4, -1);
    self->callTimer.base = 3.0f;
    self->callTimer.spread = 2.0f;
    self->idleTimer.base = 2.0f;
    self->idleTimer.spread = 1.0f;
    self->callTimer.Restart();
    self->idleTimer.Restart();
    return self;
}

inline const ModeSettings* SettingsOf(const Creature* self) {
    return LacksMode(self) ? 0 : reinterpret_cast<const ModeSettings*>(self->mode->words[2]);
}
inline bool UsesChain(const ModeSettings* settings) {
    bool uses = true;
    if (!(settings->flags & 8))
        uses = false;
    return uses;
}

void fn_801D82E0(Predator* self, float time) {
    if (!Player(self))
        return;
    if (lbl_802A7D04) {
        self->V76(1);
        Update__6CActorFf(self, time);
        return;
    }
    self->playerNode = -1;
    self->ownNode = -1;
    int mode = self->ModeId();
    bool near = false;
    if (mode == 19 && FlatDistanceSquared(self, Player(self)) < 7.0f)
        near = true;
    if (!near && ((SettingsOf(self) && UsesChain(SettingsOf(self))) || mode == 5)) {
        fn_8020EB00(&self->chain, time);
        fn_800D6328(self, 3);
    } else {
        fn_800D62F0(self, 3);
    }
    if (ModeNumber(self) == 19) {
        self->bodyScale = 1.0f;
        fn_801D3518(&self->target, Player(self));
        fn_801C7148(self, time);
    } else if (ModeNumber(self) == 15) {
        self->bodyScale = 1.0f;
    } else {
        self->bodyScale = 0.0f;
        fn_801CF960(self);
    }
    if (self->messageTime >= 0.0f) {
        self->messageTime += time;
        if (self->messageTime >= 2.0f) {
            self->active = 0;
            self->mustTurn = 0;
            self->nextNode = -1;
            self->noticed = 0;
            self->messageTime = -1.0f;
        }
    }
    fn_801C4A18(self, time);
    if (mode == 8 || mode == 5 || mode == 22)
        return;
    if (!self->forced) {
        if (self->asleep || !IsAttackable(Player(self))) {
            if (self->ModeId() != 1)
                self->V76(1);
            return;
        }
        if (self->mustTurn) {
            fn_801D9224(self, time);
            return;
        }
    }
    if (!self->chaseAsked && !self->restAsked)
        fn_801DA270(self, time);
    else if (self->chasing || self->chaseAsked)
        fn_801D9364(self, time);
    else if (self->resting)
        fn_801D957C(self, time);
}

// A message of the level.
void fn_801D8648(Predator* self, int, int, const char* message) {
    if (!message)
        return;
    if (!x_strcmp__FPCcT0(message, lbl_802A7DE0)) {
        self->chasing = 1;
        self->chaseAsked = 1;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DE4)) {
        self->chaseAsked = 0;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DE8)) {
        self->resting = 1;
        self->restAsked = 1;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DEC)) {
        self->resting = 0;
        self->restAsked = 0;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DDC)) {
        self->chaseAsked = 0;
        self->toggled = !self->toggled;
        if (!self->toggled) {
            self->messageTime = 0.0f;
        } else {
            self->active = 1;
            self->nextNode = -1;
            if (!self->noticed) {
                self->mustTurn = 1;
                self->noticed = 1;
            }
            self->messageTime = -1.0f;
        }
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DF0)) {
        self->asleep = 0;
        self->chasing = 1;
        self->chaseAsked = 1;
        self->forced = 1;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DF4)) {
        self->held = 1;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DF8)) {
        self->held = 0;
        const float low = 8.0f;
        if (Player(self)->position.y < low)
            self->mustTurn = self->active;
    } else if (!x_strcmp__FPCcT0(message, lbl_802A7DFC)) {
        self->asleep = 0;
    }
}

// Bone callback: remembers where the mouth is and turns the head to the player.
const Matrix4* fn_801D883C(const Matrix4* m1, const Matrix4* m2, const Vec3& unused, int bone, void* actor) {
    Predator* self = static_cast<Predator*>(actor);
    if (Player(self)->IsDead())
        return m2;

    Matrix4 world = Pose(self)->objectToWorld;
    world = world * *m1;
    world.Translate(Pose(self)->objectToWorld.TransformNoTranslate(Vec3(0.0f, Pose(self)->height, 0.0f)));
    self->mouth = world.GetTranslation();
    if (self->ModeId() == 5)
        return m2;
    Look& look = self->look;

    Matrix4 parent;
    Pose(self)->skeleton->GetBoneMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    Vec3 target = Player(self)->position;
    target -= self->mouth;

    Vec3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float yaw = Heading(forward) + R_180;
    float targetPitch = -Pitch(target);
    float targetYaw = Heading(target) + R_180;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.lowest.yaw, look.highest.yaw);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.lowest.pitch, look.highest.pitch);

    const float turnRate = 0.1f;
    look.current.pitch += turnRate * x_MinAngleDiff__Fff(pitch, look.current.pitch);
    look.current.yaw += turnRate * x_MinAngleDiff__Fff(yaw, look.current.yaw);

    Matrix4 local;
    Pose(self)->skeleton->GetBoneMatrix(bone, local);
    local.ClearTranslation();
    self->head = parent;
    self->head = self->head * local;
    RotateZ(self->head, -look.current.yaw);
    PreRotateY(self->head, -look.current.pitch);
    return &self->head;
}

void fn_801D9224(Predator* self, float time) {
    const float enough = 0.5235988f;
    Creature* player = Player(self);
    Vec3 way(player->position.x - self->position.x, 0.0f, player->position.z - self->position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, CurrentAngles(self).y);
    if (turn < 0.0f ? -turn < enough : turn < enough) {
        self->mustTurn = 0;
        self->V76(22);
    } else {
        fn_801C7020(self, time);
    }
}

// Goes to the node of the player.
void fn_801D9364(Predator* self, float time) {
    self->nextNode = self->PlayerNode();
    NavNode* node = CNavData_GetNode(self->nav, self->nextNode);
    float reach = Square(node->radius);
    if (FlatDistanceSquared(self, *CNavNode_Position(node)) <= reach) {
        if (self->chasing) {
            self->forced = 0;
            self->chasing = 0;
            self->nextNode = -1;
            self->lastNode = -1;
            fillWords(self->path, self->path + 4, -1);
        }
        if (!self->resting) {
            self->callTimer.Advance(time);
            if (ModeNumber(self) != 21) {
                if (self->callTimer.IsOver()) {
                    self->callTimer.Restart();
                    self->V76(21);
                } else if (ModeNumber(self) != 1) {
                    self->V76(1);
                }
            }
        }
    } else if (self->chasing) {
        fn_801D96C4(self);
        if (self->ModeId() != 2)
            self->V76(2);
    }
    fn_801C7020(self, time);
}

void fn_801D957C(Predator* self, float time) {
    self->idleTimer.Advance(time);
    if (self->OwnNode() != self->PlayerNode()) {
        self->chasing = 1;
        return;
    }
    if (self->ModeId() != 20 && self->idleTimer.IsOver()) {
        self->idleTimer.Restart();
        self->V76(20);
    }
    fn_801C7020(self, time);
}

// Follows the path to the next node, or looks for a new path.
void fn_801D96C4(Predator* self) {
    if (self->path[0] != -1 && self->lastNode == self->nextNode) {
        NavNode* node = CNavData_GetNode(self->nav, self->path[0]);
        TurnTo(self, node);
        float reach = Square(node->radius);
        if (FlatDistanceSquared(self, *CNavNode_Position(node)) <= reach) {
            for (int i = 1; i < 4; ++i)
                self->path[i - 1] = self->path[i];
            self->path[3] = -1;
        }
    } else {
        fn_80076654(self->nav);
        fn_80076604(self->nav, self->nextNode);
        fn_800756FC(self->nav, self->OwnNode(), self);
        fn_80075C0C(self->nav, self->path, 4);
        self->lastNode = self->nextNode;
    }
}

// Walks from node to node by chance.
void fn_801D97F8(Predator* self) {
    Player(self);
    if (self->nextNode == -1) {
        self->lastNode = self->nextNode;
        self->nextNode = self->OwnNode();
    }
    NavNode* node = CNavData_GetNode(self->nav, self->nextNode);
    TurnTo(self, node);
    float reach = Square(node->radius);
    if (FlatDistanceSquared(self, *CNavNode_Position(node)) <= reach) {
        LinkList links;
        int count = 0;
        NavNode* from = CNavData_GetNode(self->nav, self->nextNode);
        for (int i = 0; i < 12; ++i) {
            int link = CNavNode_GetConnection(from, i);
            if (link != -1)
                links.items[count++] = link;
        }
        int next = NodeByChance(self, links, count);
        self->lastNode = self->nextNode;
        self->nextNode = next;
    }
    if (self->ModeId() != 2)
        self->V76(2);
}

void fn_801D99F0(Predator* self, float time) {
    Creature* player = Player(self);
    if (!self->held) {
        if (self->ModeId() != 19)
            self->V76(19);
        if (FlatDistanceSquared(player, self) < Square(10.0f)) {
            self->V76(5);
            return;
        }
    }
    self->nextNode = self->PlayerNode();
    if (self->OwnNode() == self->nextNode) {
        if (self->held)
            self->V76(1);
        else
            fn_801C7020(self, time);
    } else {
        fn_801D96C4(self);
    }
}

// Takes the player when it is near the mouth.
void fn_801D9B54(Predator* self, float time) {
    fn_801C7020(self, time);
    if (self->animationDone) {
        self->V76(2);
        return;
    }
    static float near = Square(7.56f);
    if (distanceSquared(Player(self)->Position(), self->mouth) < near) {
        fn_800CB864(Player(self), 1, 1, 0.0f);
        SetRendered__6CActorFi(Player(self), 0);
    }
}

// Turns a part of the way to a point.
void fn_801D9C6C(Creature* self, float x, float z) {
    const float part = 0.4f;
    Vec3 way(x - self->position.x, 0.0f, z - self->position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, CurrentAngles(self).y) * part;
    ChangeAngles(self).y += turn;
}

void fn_801D9D84(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031EC58 = 0;
}

PredatorTable* fn_801D9DAC(int type, int name, int file) {
    return fn_801D80F0(static_cast<PredatorTable*>(operator new(1704)), type, name, file);
}

void fn_801D9DF4() {
}

void fn_801D9DF8(Creature* self) {
    self->bodyScale = 1.0f;
}

void fn_801D9E08() {
}

void fn_801D9E0C() {
}

void fn_801D9E10(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

void fn_801D9E58() {
}

void fn_801D9E5C() {
}

void fn_801D9E60(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

void fn_801D9EA8() {
}

void fn_801D9EAC() {
}

void fn_801D9EB0(Creature* self) {
    if (self->animationDone)
        self->V76(19);
}

void fn_801D9EF8() {
}

const char* fn_801D9EFC() {
    return lbl_802854C0;
}

const char* fn_801D9F08() {
    return lbl_8028549C;
}

void fn_801D9F14(PredatorTable* self, int flags) {
    self->table = lbl_802C8C08;
    fn_8020F08C(&self->chain, 2);
    fn_801CF850(self, flags);
}

void fn_801D9F64(Predator* self) {
    fn_801C3A0C(self);
    Reach reach;
    reach.nearest = 90.0f;
    reach.farthest = 140.0f;
    self->byte943 = 0;
    fn_8020EA20(&self->chain, self, 1, reach, 1);
    self->nav = reinterpret_cast<NavLevel*>(self->level)->nav;
    self->value1192 = -1.0f;
    self->byte944 = 1;
    self->fixedSpeeds = 1;
}

int fn_801D9FFC(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028547C) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

void fn_801DA064(Creature* self, int geometry) {
    fn_801CD598(self, geometry);
    fn_800D62B8(self, 3, fn_801D883C, self, 0);
}

void fn_801DA0AC(Predator* self, Creature* other, int kind) {
    if ((ModeNumber(other) == 30 || PreviousMode(other) == 30) && self->waiting) {
        self->V76(8);
        self->waiting = 0;
    }
    takeHit(self, other, kind);
}

// A hit does no damage; one on a certain part of the body makes it flinch.
void fn_801DA154(Creature* self, Hit* hit, int kind) {
    if (hit->part && hit->part->bone >= 0) {
        if (!x_strcmp__FPCcT0(lbl_802A7DD8, (*reinterpret_cast<BodyParts*>(self)->bones)[hit->part->bone]->name))
            self->V76(8);
    }
    hit->damage = 0.0f;
    takeDamage(self, hit, kind);
}

void fn_801DA1FC() {
}

void fn_801DA200(Creature* self, int kind, int value, float* damage) {
    *damage = 0.0f;
    fn_801CE574(self, kind, value, damage);
}

void fn_801DA230() {
}

int fn_801DA234() {
    return 0;
}
}
