// Vexx (GJXP51) - Predator: head and modes
// Range: 0x801D8648 - 0x801D9DF8 (6064 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x8028561C-0x8028566C and .bss 0x8031EC4C-0x8031EC54, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D8648 (500 bytes)
// A message of the level.
void HandleHey__4CRexFR6CActorP6CActorPCcf(Predator* self, int, int, const char* message) {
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

// 0x801D883C (2536 bytes)
// Bone callback: remembers where the mouth is and turns the head to the player.
const Matrix4* HeadTrackCallBack__4CRexFPC7matrix4PC7matrix4RC7vector3iPv(const Matrix4* m1, const Matrix4* m2, const Vec3& unused, int bone, void* actor) {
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

// 0x801D9224 (320 bytes)
void TurnToGrowl__4CRexFf(Predator* self, float time) {
    const float enough = 0.5235988f;
    Creature* player = Player(self);
    Vec3 way(player->position.x - self->position.x, 0.0f, player->position.z - self->position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, CurrentAngles(self).y);
    if (turn < 0.0f ? -turn < enough : turn < enough) {
        self->mustTurn = 0;
        self->V76(22);
    } else {
        TurnTowardsPlayer__9CCreatureFf(self, time);
    }
}

// 0x801D9364 (536 bytes)
// Goes to the node of the player.
void ApproachPlayer__4CRexFf(Predator* self, float time) {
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
    TurnTowardsPlayer__9CCreatureFf(self, time);
}

// 0x801D957C (328 bytes)
void JumpAtPlayer__4CRexFf(Predator* self, float time) {
    self->idleTimer.Advance(time);
    if (self->OwnNode() != self->PlayerNode()) {
        self->chasing = 1;
        return;
    }
    if (self->ModeId() != 20 && self->idleTimer.IsOver()) {
        self->idleTimer.Restart();
        self->V76(20);
    }
    TurnTowardsPlayer__9CCreatureFf(self, time);
}

// 0x801D96C4 (308 bytes)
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
        ClearPathfindData__8CNavDataFv(self->nav);
        AddGoalNode__8CNavDataFi(self->nav, self->nextNode);
        DoAStarPathfind__8CNavDataFiP6CActor(self->nav, self->OwnNode(), self);
        FillPathfindList__8CNavDataFPii(self->nav, self->path, 4);
        self->lastNode = self->nextNode;
    }
}

// 0x801D97F8 (504 bytes)
// Walks from node to node by chance.
void Patrol__4CRexFv(Predator* self) {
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

// 0x801D99F0 (356 bytes)
void ChasePlayer__4CRexFf(Predator* self, float time) {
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
            TurnTowardsPlayer__9CCreatureFf(self, time);
    } else {
        fn_801D96C4(self);
    }
}

// 0x801D9B54 (280 bytes)
// Takes the player when it is near the mouth.
void AdvanceAttackMode__4CRexFf(Predator* self, float time) {
    TurnTowardsPlayer__9CCreatureFf(self, time);
    if (self->animationDone) {
        self->V76(2);
        return;
    }
    static float near = Square(7.56f);
    if (distanceSquared(Player(self)->Position(), self->mouth) < near) {
        SetHealth__6CActorFfii(Player(self), 1, 1, 0.0f);
        SetRendered__6CActorFi(Player(self), 0);
    }
}

// 0x801D9C6C (280 bytes)
// Turns a part of the way to a point.
void TurnTowardsPos__4CRexFff(Creature* self, float x, float z) {
    const float part = 0.4f;
    Vec3 way(x - self->position.x, 0.0f, z - self->position.z);
    float angle = Heading(way) + 3.1415927f;
    float turn = x_MinAngleDiff__Fff(angle, CurrentAngles(self).y) * part;
    ChangeAngles(self).y += turn;
}

// 0x801D9D84 (40 bytes)
void fn_801D9D84(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031EC58 = 0;
}

// 0x801D9DAC (72 bytes)
PredatorTable* Make__4CRexFPCcPCcPCc(int type, int name, int file) {
    return __ct__4CRexFPCcPCcPCc(static_cast<PredatorTable*>(operator new(1704)), type, name, file);
}

// 0x801D9DF4 (4 bytes)
void EnterRun__4CRexFR6CActor() {
}
}
