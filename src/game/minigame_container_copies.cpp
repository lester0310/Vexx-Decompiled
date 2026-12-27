// Vexx (GJXP51) - separate copies of the container members that the button bindings, the text messages and some minigames use, with a few of their behaviours
// Range: 0x80251E30 - 0x80254298. Each group stands where the first file that uses it comes in the link order.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"
#include "game/take_away_control_ai.hpp"

extern "C" {
// The constants stand with the files that first used these copies, so they are read by label.
extern const float lbl_8027D584, lbl_8027D93C, lbl_8027D940, lbl_80280FD4, lbl_80281010;    // all 0.0f
extern const float noLevel __asm__("lbl_80280FD4");      // the same 0.0f; with one name the compiler joins two loads that retail keeps apart
extern const char lbl_8027D734[];       // "MinigameShadowVexx"
int x_strcmp__FPCcT0(const char*, const char*);
extern char __vt__13CTextIterator[];
extern char __vt__24CInitialPositionBackDrop[];
extern char __vt__15CSkyColorSphere[];

void push_back__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FRCQ213CPlayerObject18PendingButtonPress(PairVector* self, const PairVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__FUi(self, self->size() + 1);
    self->append(value);
}

void erase__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUiUi(LinkedVector* self, unsigned int index, unsigned int count) { self->erase(index, count); }

// Name from the official library, identified by use; not in the PS2 symbols.
void reserve__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUi(LinkedVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* __ct__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FRCQ25x_std42allocator_Q214CRecentVictims11CVictimInfo_(IntVector* self) { return self->init(); }

void clear__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(LinkedVector* self) { erase__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUiUi(self, 0, self->size()); }

void __dt__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(LinkedVector* self, int flags) {
    erase__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void __dt__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__Fv(IntVector* self, int flags) {
    self->clear();
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void reserve__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUi(IntVector* self, unsigned int count) { self->reserve(count); }

void assign__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CState(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->clear();
    reserve__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUi(self, count);
    for (; count != 0; --count) {
        if (self->capacity <= self->last)
            reserve__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUi(self, self->size() + 1);
        self->append(value);
    }
}

}
// Name INFERRED (not recovered): describes what the code does.
TimedValue::TimedValue(int v, float t) : value(v), time(t), elapsed(lbl_8027D584), state(0) {}
extern "C" {

void push_back__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ211CBaseVexxAI14AIPlayerAction(ItemVector* self, const ItemVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FUi(self, self->size() + 1);
    self->append(value);
}

IntVector* __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(IntVector* self, unsigned int count, const IntVector::Item& value) {
    self->init();
    assign__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CState(self, count, value);
    return self;
}

x_std::vector<int>* __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_(IntVector* self) { return self->init(); }

DeleteObject for_each_PPQ213CStateMachine6CState_Q220_unnamed_VexxAI_cpp_8CDeleter___5x_stdFPPQ213CStateMachine6CStatePPQ213CStateMachine6CStateQ220_unnamed_VexxAI_cpp_8CDeleter(DeletableObject** first, DeletableObject** last, DeleteObject action) {
    for (; first != last; ++first)
        action(*first);
    return action;
}

void __dt__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(ItemVector* self, int flags) {
    clear__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

void fill_Pi_Q28CNavData19_enum_570VexxAI_cpp___5x_stdFPiPiRCQ28CNavData19_enum_570VexxAI_cpp(int* first, int* last, const int& value) { Fill(first, last, value); }

void erase__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FUiUi(NumberListVector* self, unsigned int index, unsigned int count) { self->erase(index, count); }

void reserve__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FUi(NumberListVector* self, unsigned int count) { self->reserve(count); }

x_std::vector<int>* __ct__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_(IntVector* self) { return self->init(); }

void push_back__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FRCQ48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform(NumberListVector* self, const NumberListVector::Item& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FUi(self, self->size() + 1);
    self->append(value);
}

void __dt__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__Fv(NumberListVector* self, int flags) {
    erase__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__FUiUi(self, 0, self->size());
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

}

// MiniGame::CTakeAwayUserControlAI: the opponents that hold a player. Referee.cpp makes them.
namespace MiniGame {

static inline CMiniGameReferee* RefereeOf(const CActor* actor) { return static_cast<CMiniGameReferee*>(static_cast<CJinxedLevel*>(actor->m_level)->m_referee); }
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }
static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= lbl_8027D93C; }
static inline CBasicPhysics* PhysicsOf(CActor* actor) {
    if (!actor->m_physics)
        actor->AddPhysics();
    return actor->m_physics;
}

// 0x80252AEC
// Name INFERRED (not recovered): describes what the code does.
template <> void CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::Setup() {
    CJinxedMiniGameAI::Setup();
    AddState(0, new CStateHold);
}

// 0x80252B3C
// Name INFERRED (not recovered): describes what the code does.
template <> CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::~CTakeAwayUserControlAI() {}

// 0x80252B6C
// Name INFERRED (not recovered): describes what the code does.
template <> int CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::ShouldUpdate() const { return 1; }

// 0x80252B74
// Name INFERRED (not recovered): describes what the code does.
template <> void CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::StartAI() { SetState(m_states.m_first[0]); }

// 0x80252B9C
template <> void CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::Setup() {
    CJinxedMiniGameAI::Setup();
    AddState(0, new CStateHold);
}

// 0x80252BEC
template <> CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::~CTakeAwayUserControlAI() {}

// 0x80252C1C
// Name INFERRED (not recovered): describes what the code does.
template <> int CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::ShouldUpdate() const { return 1; }

// 0x80252C24
template <> void CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::StartAI() { SetState(m_states.m_first[0]); }

// 0x80252C4C
template <> CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::CStateHold::~CStateHold() {}

// 0x80252C7C
template <> void CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::CStateHold::Setup(CStateMachine*) {}

// 0x80252C80
template <> CState* CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::CStateHold::Update(float, CStateMachine* machine) {
    if (RefereeOf(machine)->m_isPlaying) {
        static_cast<CPlayerObject*>(machine->m_body)->SetMiniGameAI(0);
        machine->End();
        machine->m_body = 0;
    }
    return 0;
}

// 0x80252CEC
template <> void CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::CStateHold::Exit(CStateMachine*) {}

// 0x80252CF0
// Name INFERRED (not recovered): describes what the code does.
template <> CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::CStateHold::~CStateHold() {}

// 0x80252D20
// Name INFERRED (not recovered): describes what the code does.
template <> void CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::CStateHold::Setup(CStateMachine* machine) {
    CPlayerObject* player = static_cast<CPlayerObject*>(machine->m_body);
    player->AddPublicSetting(static_cast<CActor::PublicSettingType>(8192));
    if (x_strcmp__FPCcT0(lbl_8027D734, player->m_name) == 0)
        machine->SetPosition(player->m_miniGameAI->m_position);
    else
        machine->SetPosition(player->m_startPosition);
    CMiniGameReferee* referee = RefereeOf(machine);
    if (referee->HasActorFallenOutOfArena(player))
        referee->RespawnPlayer(player);
    player->SetMiniGameAI(machine);
}

// Is the player gone, or the one at the controls?
static inline bool IsFinished(CPlayerObject* player, CMiniGameReferee* referee) {
    if (player->unknown2124) {
        if (!IsDead(player) && player == referee->m_worst) {
            if (player != referee->m_vexx)
                (player->m_associates.Get() ? player->m_associates->m_fingered.Get() : 0)->End();
            player->SetHealth(lbl_8027D93C, 1, 1);
        }
        bool done = false;
        if (referee->GameIsOver())
            done = player == referee->m_vexx;
        return done;
    }
    if (ModeOf(player) != 30)
        player->SetMode(30);
    return false;
}

// 0x80252DE4
// Name INFERRED (not recovered): describes what the code does.
template <> CState* CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::CStateHold::Update(float, CStateMachine* machine) {
    CPlayerObject* player = static_cast<CPlayerObject*>(machine->m_body);
    CMiniGameReferee* referee = RefereeOf(machine);
    PhysicsOf(player)->m_velocity.x = lbl_8027D93C;
    PhysicsOf(player)->m_velocity.z = lbl_8027D93C;
    if (IsFinished(player, referee)) {
        static_cast<CPlayerObject*>(machine->m_body)->SetMiniGameAI(0);
        machine->End();
        machine->m_body = 0;
    }
    return 0;
}

// 0x80252FA0
// Name INFERRED (not recovered): describes what the code does.
template <> void CTakeAwayUserControlAI<WaitForRespawnBehavior, DefaultOnReleasePolicy>::CStateHold::Exit(CStateMachine*) {}

// 0x80252FA4
template <> void CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::Setup() {
    CJinxedMiniGameAI::Setup();
    AddState(0, new CStateHold);
}

// 0x80252FF4
template <> CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::~CTakeAwayUserControlAI() {}

// 0x80253024
// Name INFERRED (not recovered): describes what the code does.
template <> int CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::ShouldUpdate() const { return 1; }

// 0x8025302C
template <> void CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::StartAI() { SetState(m_states.m_first[0]); }

// 0x80253054
template <> CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::CStateHold::~CStateHold() {}

// The old opponent of the player waits in the referee.
// 0x80253084
template <> void CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::CStateHold::Setup(CStateMachine* machine) {
    CPlayerObject* player = static_cast<CPlayerObject*>(machine->m_body);
    player->AddPublicSetting(static_cast<CActor::PublicSettingType>(8192));
    bool hasOpponent = player->m_miniGameAI != 0;
    if (hasOpponent) {
        CMiniGameReferee* referee = RefereeOf(machine);
        int number = player->m_playerIndex;
        referee->m_opponents[number] = player->GetMiniGameAI();
        player->GetMiniGameAI()->SetActive(0);
    }
    player->SetMiniGameAI(machine);
}

// 0x80253114
template <> CState* CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::CStateHold::Update(float, CStateMachine* machine) {
    CPlayerObject* player = static_cast<CPlayerObject*>(machine->m_body);
    PhysicsOf(player)->m_velocity.x = lbl_8027D940;
    PhysicsOf(player)->m_velocity.z = lbl_8027D940;
    if (ModeOf(player) != 30)
        player->SetMode(30);
    if (player->unknown2124) {
        static_cast<CPlayerObject*>(machine->m_body)->SetMiniGameAI(0);
        machine->End();
        CPlayerObject* released = static_cast<CPlayerObject*>(machine->m_body);
        CMiniGameReferee* referee = RefereeOf(machine);
        int number = released->m_playerIndex;
        released->RemovePublicSetting(static_cast<CActor::PublicSettingType>(8192));
        if (referee->m_opponents[number]) {
            released->SetMiniGameAI(referee->m_opponents[number]);
            released->GetMiniGameAI()->SetActive(1);
            referee->m_opponents[number] = 0;
        }
        machine->m_body = 0;
    }
    return 0;
}

// 0x80253244
template <> void CTakeAwayUserControlAI<CFallAwayGameReferee::NoControlWhileFallingBehavior, CFallAwayGameReferee::RestorePlayerControl>::CStateHold::Exit(CStateMachine*) {}

}

extern "C" {

// Name from the official library, identified by use; not in the PS2 symbols.
void fill_PP6CActor_P6CActor___5x_stdFPP6CActorPP6CActorRCP6CActor(int* first, int* last, const int& value) { Fill(first, last, value); }

// Name INFERRED (not recovered): describes what the code does.
void __dt__13CTextIteratorFv(RouteActor* self, int flags) {
    self->table = __vt__13CTextIterator;
    __dt__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(self->route, 2);
    __dt__6CActorFv(self, flags);
}

void reverse_PUi___5x_stdFPUiPUi(int* first, int* last) { Reverse(first, last); }

void random_shuffle_PUi_22CRandomNumberGenerator___5x_stdFPUiPUiR22CRandomNumberGenerator(int* first, int* last) {
    for (unsigned int count = last - first; count > 1; ++first) {
        --count;
        int* other = first + x_irand(0, count);
        Swap(*first, *other);
    }
}

void ReserveMessages(IntVector* self, unsigned int count) { self->reserve(count); }

int* erase__Q25x_std68vector_P16CVexxTextMessage_Q25x_std30allocator_P16CVexxTextMessage__FPP16CVexxTextMessage(IntVector* self, int* position) { return self->erase(position); }

int* find_PP16CVexxTextMessage_P16CVexxTextMessage___5x_stdFPP16CVexxTextMessagePP16CVexxTextMessageRCP16CVexxTextMessage(int* first, int* last, const int& value) { return Find(first, last, value); }

void PopBackMessage(IntVector* self) { self->pop_back(); }

x_std::vector<int>* ConstructMessages(IntVector* self) { return self->init(); }

void PushBackMessage(IntVector* self, const IntVector::Item& value) {
    if (self->capacity <= self->last)
        ReserveMessages(self, self->size() + 1);
    self->append(value);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__13CAsteroidBeltFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__14CCentralIslandFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__7CCloudsFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

void __dt__24CInitialPositionBackDropFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__7CMeteorFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__12COuterIslandFv(TableActor* self, int flags) {
    self->table = __vt__24CInitialPositionBackDrop;
    __dt__9CBackdropFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__15CSkyColorSphereFv(TableActor* self, int flags) {
    self->table = __vt__15CSkyColorSphere;
    __dt__9CBackdropFv(self, flags);
}

void clear__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(x_std::vector<Item16>* self) { self->clear(); }

void insert__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__FUiUiRCQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus(x_std::vector<Item16>* self, unsigned int index, unsigned int count, const Item16& value) { self->insert(index, count, value); }

void resize__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__FUiQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus(x_std::vector<Item16>* self, unsigned int count, const Item16& value) {
    unsigned int length = self->size();
    if (count == 0)
        clear__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(self);
    else if (count > length)
        insert__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__FUiUiRCQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus(self, length, count - length, value);
    else if (count < length)
        self->erase(count, length - count);
}

void UpdateObject__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_CFP13CJinxedCamera(Controls* self, Bindable* object) {
    self->stopped = 0;
    if (object) {
        int i;
        for (i = 0; !self->stopped && i < self->count; ++i) {
            const Binding& binding = self->bindings[i];
            BindingState& state = self->states.State(i);
            if (binding.flag)
                object->*binding.flag = state.down;
            if (binding.level)
                object->*binding.level = state.value;
        }
        for (i = 0; !self->stopped && i < self->count; ++i) {
            BindingState& state = self->states.State(i);
            const Binding& binding = self->bindings[i];
            if (state.down) {
                if (state.changed) {
                    if (binding.onPress)
                        (object->*binding.onPress)(state.time, state.value);
                } else {
                    if (binding.onHold)
                        (object->*binding.onHold)(state.time, state.value);
                }
            } else {
                if (state.changed) {
                    if (binding.onRelease)
                        (object->*binding.onRelease)(state.time);
                } else {
                    if (binding.onIdle)
                        (object->*binding.onIdle)(state.time);
                }
            }
        }
    }
    self->stopped = 0;
}

// INFERRED name.
static inline bool UsesAxis(const Binding& binding) {
    bool uses = true;
    if (binding.axis == kNoAxis)
        uses = false;
    return uses;
}

void Update__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_FfP13CJinxedCamera(Controls* self, Bindable* object, float seconds) {
    int held = self->pad.Held();
    int pressed = self->pad.Pressed();
    int available = self->pad.Available();
    for (int i = 0; i < self->count; ++i) {
        const Binding& binding = self->bindings[i];
        BindingState& state = self->states.State(i);
        int wasDown = state.down;
        int hadChanged = state.changed;
        const float zero = lbl_80280FD4;
        bool usesAxis = UsesAxis(binding);
        float level = usesAxis ? self->pad.Axis(binding.axis) : noLevel;
        int down = 0;
        int buttons = binding.buttons & held;
        if (buttons == binding.buttons && (buttons == 0 || state.down || (buttons & pressed))
            && (binding.required & available) == binding.required && (!usesAxis || level != zero))
            down = 1;
        state.down = down;
        state.changed = down != wasDown;
        if (down && state.changed)
            state.time = zero;
        else if (!down && hadChanged)
            state.time = zero;
        else
            state.time += seconds;
        state.value = zero;
        if (state.down) {
            int left = binding.valueButtons;
            for (int bit = 0; left && bit < 24; ++bit) {
                int button = 1 << bit;
                if (left & button) {
                    state.value += self->pad.Pressure(button);
                    left &= ~button;
                }
            }
            if (binding.valueAxis != kNoAxis)
                state.value += self->pad.Axis(binding.valueAxis);
        }
    }
    if (object)
        UpdateObject__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_CFP13CJinxedCamera(self, object);
}

void __dt__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(ItemVector* self, int flags) {
    clear__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__Fv(self);
    x_std::deallocate(self->first);
    if (flags & 1)
        __builtin_delete(self);
}

Controls* __ct__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_Fv(Controls* self) { return new (reinterpret_cast<InPlace*>(self)) Controls; }

void SetActions__57CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_FPCQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_7CActioni(Controls* self, const Binding* bindings, int count) {
    self->oldBindings = self->bindings;
    self->oldCount = self->count;
    self->bindings = bindings;
    if (bindings)
        self->count = count;
    else
        self->count = 0;
    EmptyState empty;
    resize__Q25x_std182vector_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus_Q25x_std87allocator_Q257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus__FUiQ257CJoystickHandler_13CJinxedCamera_19eJinxedCameraAction_i_13CActionStatus(&self->states, self->count, empty);
    for (int i = 0; i < self->count; ++i) {
        BindingState& state = self->states.State(i);
        state.down = 0;
        state.changed = 0;
        state.time = lbl_80281010;
        state.value = lbl_80281010;
    }
    self->stopped = 1;
}
}
