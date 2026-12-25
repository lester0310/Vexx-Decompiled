// Vexx (GJXP51) - Enemies: whisper/snicker creature and shared mode entry points
// Range: 0x801CC49C - 0x801CCDE0 (2372 bytes, 27 functions)
#include "game/creature.hpp"

extern "C" {
int MoveTowardsTarget__9CCreatureFf(Creature*, float);
void PitchTowardsTarget__9CCreatureFf(Creature*, float);
void Update__9CCreatureFf(Creature*, float);



void fn_801CC49C(Creature* self, float dt) {
    if (canReachPlayer(self)) {
        MoveTowardsTarget__9CCreatureFf(self, dt);
        self->V122(dt);
        if (self->animation && self->animation->weight > 0.0f)
            PitchTowardsTarget__9CCreatureFf(self, dt);
        Update__9CCreatureFf(self, dt);
    }
}

extern const Property lbl_802841D8;
const Property lbl_802841D8 = { { 0, 0, 0, 0 } };

bool fn_801CC5B0(Creature* self, TextFileParser* parser) {
    return GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802841D8)
        || parseCreature(self, parser);
}

struct CameraActor : ActorBase {};
struct FadeView {
    int words[13];
    float nearFade, farFade;
    void SetFade(float nearValue, float farValue) {
        nearFade = nearValue;
        farFade = farValue;
    }
};
struct Game { int words[39]; FadeView* view; };
struct Counter { int words[5]; };
extern Game* _g_Game;
extern int lbl_8030A8BC[];  // options object, 19 fields
extern Counter lbl_8030AB20, lbl_8030AB34;
float x_sqrt__Ff(float);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void Render__9CCreatureFv(Creature*);
CameraActor* Camera__6CLevelCFi(Level*, int);
int ApplyPosition__22CLinkEventToSpawnActorCFR7vector3PC6CActor(CameraActor*, const Vec3*);
void RenderShadow__6CActorFf(Creature*, float);
void addToCounter(Counter*, int);
}

struct Whisper : Creature {
    int glowing;                    // 1400
};

extern "C" {
// 0x801CC6C8: draw the glow pass when the camera can see this creature.
void fn_801CC6C8(Whisper* self) {
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x200000);
    Render__9CCreatureFv(self);
    if (self->glowing && self->IsVisible() && lbl_8030A8BC[9]) {
        const Vec3& position = self->position;
        bool rendered = false;
        CameraActor* camera = Camera__6CLevelCFi(self->level, 0);
        if (ApplyPosition__22CLinkEventToSpawnActorCFR7vector3PC6CActor(camera, &position)) {
            rendered = true;
            float length = x_sqrt__Ff(distanceSquared(position, camera->position));
            self->flags68 |= 0x10;
            AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x200000);
            FadeView* view = _g_Game->view;
            float nearFade = view->nearFade;
            float farFade = view->farFade;
            view->SetFade(1.0f, 1.0f);
            RenderShadow__6CActorFf(self, length);
            view->SetFade(nearFade, farFade);
        }
        addToCounter(&lbl_8030AB20, rendered);
        addToCounter(&lbl_8030AB34, !rendered);
    }
}

int targetIsSet(ActorTarget*);
const Vec3* Position__Q210CGeneralAi7CTargetCFv(ActorTarget*);

inline bool hasTarget(Creature* self) { return targetIsSet(&self->target) != 0; }

// 0x801CC82C: is the target within range? Height counts only while airborne.
bool HasReachedMoveTarget__10CGeneralAiCFf(Creature* self, float range) {
    if (hasTarget(self)) {
        float squared;
        if (self->MovesVertically()) {
            const Vec3& target = *Position__Q210CGeneralAi7CTargetCFv(&self->target);
            const Vec3& position = self->position;
            squared = distanceSquared(position, target);
        } else {
            const Vec3& target = *Position__Q210CGeneralAi7CTargetCFv(&self->target);
            squared = flatDistanceSquared(self->position, target);
        }
        return squared <= range * range;
    }
    return true;
}

extern int lbl_8031EBB0;
extern const char lbl_802A7D00[], lbl_802835A4[], lbl_802834E4[];

void fn_801CC948(int initialize, int priority) {
    if (priority == 0xFFFF && initialize)
        lbl_8031EBB0 = 0;
}

const char* fn_801CC970() { return lbl_802A7D00; }

void* __nw__FUi(unsigned int size);
Creature* fn_801CF7A0(void*, const char*, const char*, const char*);

Creature* fn_801CC97C(const char* name, const char* geometry, const char* animation) {
    return fn_801CF7A0(__nw__FUi(1400), name, geometry, animation);
}

float fn_801CC9C4(Creature* self) { return self->bodyScale; }

float GetDefaultNudgeBackMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int mode);
float GetDefaultNudgeUpMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(int mode);

float NudgeBackMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(Creature* self, int mode) {
    float speed;
    if (self->HasFixedSpeeds() || self->fixedSpeeds)
        speed = self->moveSpeeds[mode];
    else
        speed = GetDefaultNudgeBackMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(mode);
    return self->speedScale * speed;
}

float NudgeUpMultiplier__9CCreatureCFQ213CPlayerAttack16PlayerAttackType(Creature* self, int mode) {
    float speed;
    if (self->HasFixedSpeeds() || self->fixedSpeeds)
        speed = self->turnSpeeds[mode];
    else
        speed = GetDefaultNudgeUpMultiplier__22_unnamed_Creature_cpp_FQ213CPlayerAttack16PlayerAttackType(mode);
    return self->speedScale * speed;
}

int fn_801CCAB4(Creature* self) {
    self->V118();
    return 1;
}
const char* ModeTable__9CCreatureCFv() { return lbl_802835A4; }
const char* ModeHierarchy__9CCreatureCFv() { return lbl_802834E4; }
int fn_801CCB04(Creature* self) {
    self->V119();
    return 1;
}
void fn_801CCB3C(Creature* self) { self->V156(); }
void fn_801CCB70(Creature* self) { self->V157(); }
void fn_801CCBA4(Creature* self) { self->V158(); }
void fn_801CCBD8(Creature* self) { self->V159(); }
void fn_801CCC0C(Creature* self) { self->V160(); }
void fn_801CCC40(Creature* self) { self->V161(); }
void fn_801CCC74(Creature* self) { self->V162(); }
void fn_801CCCA8(Creature* self) { self->V163(); }
void fn_801CCCDC(Creature* self) { self->V164(); }
void fn_801CCD10(Creature* self) { self->V165(); }
void fn_801CCD44(Creature* self) { self->V166(); }
void fn_801CCD78(Creature* self) { self->V167(); }
void fn_801CCDAC(Creature* self) { self->V168(); }
}
