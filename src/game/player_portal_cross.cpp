// CPlayerObject::HandlePortalCrossed (0x8018348C): the player has walked through a portal into another level.

#include "game/player_types.hpp"

extern "C" {
extern const dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
extern const char lbl_802770E8[];  // ""
extern CRange fPLAYER_INTEREST_FOV;

void HandlePortalCrossed__6CActorFP7CPortalP6CActor(CActor*, CPortal*, CActor*);
void clear__Q25x_std6stringFv(CString*);
const vector3& fn_800D22F4(CActor*);
CActor* Camera__6CLevelCFi(const CLevel*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type*, const dynamic_cast_info_type*);
int link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
CActor* get__17safe_ptrCFv(const safe_ptr*);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
void fn_800E6308(CPortal*, CActor*, float);
CActor* fn_801E6D8C(CLevel*);
void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(CActor*, const char*, color, CActor*, int, int, int, float, const color*, int);
void RemoveActor__6CLevelFP6CActor(CLevel*, CActor*);
int SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
void InitializePoleActorList__13CPlayerObjectFv(CPlayerObject*);
void UpdateCameraTrackingYCoordinate__13CPlayerObjectFff(CPlayerObject*, float, float);  // UpdateCameraTrackingYCoordinate
vector3 GetLiftActorPositionForTime__13CPlayerObjectFf(CPlayerObject*, float);      // GetLiftActorPositionForTime
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void* __nw__FUi(unsigned);
CActor* fn_801A0C3C(void*);                      // CTextMessageHandler::CTextMessageHandler
CActor* fn_800D2A54(CActor*, int);
void SetGridPlacements__6CActorFv(CActor*);
CMicrophone* Microphone__6CLevelCFi(const CLevel*, int);
void RemoveMicrophone__6CLevelFP11CMicrophone(CLevel*, CMicrophone*);
void SetupMicrophone__12CJinxedLevelFv(CLevel*);                       // CJinxedLevel::SetupMicrophone
void Initialize__16CInterestManagerFP6CActori7vector2i(void*, CPlayerObject*, int, CRange, int);  // CInterestManager::Initialize
const char* x_strstr__FPCcT0(const char*, const char*);
vector3 UnscaledWorldPosition__6CActorCFRC7vector3(const CActor*, const vector3&);
CCinemaAI* MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(CPlayerObject*, const vector3&);     // CVexxCinemaAI::MakeAI
}

template <const dynamic_cast_info_type* target> inline CActor* ActorCast(CActor* actor) {
    if (actor) {
        bool same = false;
        const dynamic_cast_info_type* type = actor->DynamicType();
        const dynamic_cast_info_type* wanted = target;
        if (wanted == type || (type &&
            dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, type->parent)))
            same = true;
        if (same) return actor;
    }
    return 0;
}

extern "C" void HandlePortalCrossed__13CPlayerObjectFP7CPortalP6CActor(CPlayerObject* self, CPortal* portal, CActor* target) {
    CLevel* oldLevel = self->level;
    CLevel* newLevel = target ? target->level : 0;
    CLevel* portalLevel = portal ? portal->level : 0;
    HandlePortalCrossed__6CActorFP7CPortalP6CActor(self, portal, target);
    clear__Q25x_std6stringFv(&self->entrance);
    self->field2104 = 0.1f;
    self->heading.RotateY(portal->turn);
    self->moveDirection.RotateY(portal->turn);
    self->direction.RotateY(portal->turn);
    self->field196 = fn_800D22F4(self);
    if (self->camera.IsNull())
        link__t8safe_ptr1Z6CActorP6CActor(&self->camera, ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(Camera__6CLevelCFi(self->level, 0)));
    fn_800E6308(portal, __opP6CActor__Ct8safe_ptr1Z6CActor(&self->camera), 0.5f);
    CActor* owner = fn_801E6D8C(portalLevel);
    if (owner) owner->Finish();
    if (newLevel != portalLevel && __opP6CActor__Ct8safe_ptr1Z6CActor(&self->message)) {
        CActor* message = get__17safe_ptrCFv(&self->message);
        Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0, 0, 0, 0), 0, 0, 0, 0, -1.0f, 0, 0);
        if (message->level) RemoveActor__6CLevelFP6CActor(message->level, message);
    }
    InitializePoleActorList__13CPlayerObjectFv(self);
    self->field2484->SetLevel(self->Level());
    self->field2488->SetLevel(self->Level());
    UpdateCameraTrackingYCoordinate__13CPlayerObjectFff(self, 0.0f, 1.0f / 60.0f);
    if (self->carried) {
        RemoveActor__6CLevelFP6CActor(portalLevel, self->carried);
        SpawnActor__6CLevelFP6CActorP6CActor(oldLevel, self->carried, 0);
        SetPosition__6CActorFRC7vector3(self->carried, GetLiftActorPositionForTime__13CPlayerObjectFf(self, 3.0f));
    }
    CActor* message = get__17safe_ptrCFv(&self->message);
    if (!message) {
        message = fn_801A0C3C(__nw__FUi(696));
        link__t8safe_ptr1Z6CActorP6CActor(&self->message, message);
    } else {
        message->Reset();
        for (int i = 0; i < message->Children().count; i++) fn_800D2A54(message, i)->Finish();
    }
    Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(message, lbl_802770E8, color(0, 0, 0, 0), 0, 0, 0, 0, -1.0f, 0, 0);
    SpawnActor__6CLevelFP6CActorP6CActor(oldLevel, __opP6CActor__Ct8safe_ptr1Z6CActor(&self->message), 0);
    SetGridPlacements__6CActorFv(__rf__17safe_ptrCFv(&self->message));
    if (newLevel != portalLevel) {
        CMicrophone* microphone = Microphone__6CLevelCFi(portalLevel, 0);
        if (microphone) RemoveMicrophone__6CLevelFP11CMicrophone(portalLevel, microphone);
        if (!Microphone__6CLevelCFi(newLevel, 0)) SetupMicrophone__12CJinxedLevelFv(newLevel);
    }
    Initialize__16CInterestManagerFP6CActori7vector2i(self->interest, self, 1, fPLAYER_INTEREST_FOV, 0);
    self->Physics()->velocity.x *= 0.4f;
    vector3& velocity = self->Physics()->velocity;
    velocity.z *= 0.4f;
    float distance = 3.5f;
    if (x_strstr__FPCcT0(oldLevel->m_name, "ac2_exterior_dry") || x_strstr__FPCcT0(oldLevel->m_name, "minaret_portal")) distance += 1.7f;
    MakeAI__13CVexxCinemaAIFP13CPlayerObjectRC7vector3(self, UnscaledWorldPosition__6CActorCFRC7vector3(target, vector3(0.0f, 0.0f, distance)))->duration = 4.0f;
}
