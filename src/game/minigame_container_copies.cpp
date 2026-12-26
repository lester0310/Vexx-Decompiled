// Vexx (GJXP51) - separate copies of the container members that the button bindings, the text messages and some minigames use, with a few of their behaviours
// Range: 0x80251E30 - 0x80254298. Each group stands where the first file that uses it comes in the link order.
#include "game/stl_containers.hpp"
#include "game/x_list.hpp"
#include "game/engine_runtime_tail_types.hpp"

// A state of an opponent in a mini game
class CMiniGameState {
public:
    // 0: table of virtual functions
    virtual ~CMiniGameState();                                                  // 1
    virtual void Setup(StageActor* actor) = 0;                                  // 2
    virtual int Update(float time, StageActor* actor) = 0;                      // 3: 0 to stay in this state
    virtual void Exit(StageActor* actor) = 0;                                   // 4
    virtual void HandleDamage(StageActor* actor, StageActor* other);            // 5
    virtual void HandleSuccessfulAttack(StageActor* actor, StageActor* other);  // 6
    virtual void HandleCollision(StageActor* actor, StageActor* other);         // 7
};

// CTakeAwayUserControlAI<WaitForRoundStartBehavior, DefaultOnReleasePolicy>::CStateHold: the opponent holds the player.
// The build compares its method table with the retail one (0x802B6C78).
class CStateHold : public CMiniGameState {
public:
    virtual ~CStateHold();
    virtual void Setup(StageActor* actor);
    virtual int Update(float time, StageActor* actor);
    virtual void Exit(StageActor* actor);
};

extern "C" {
// The constants stand with the files that first used these copies, so they are read by label.
extern const float lbl_8027D584, lbl_8027D93C, lbl_8027D940, lbl_80280FD4, lbl_80281010;    // all 0.0f
extern const float noLevel __asm__("lbl_80280FD4");      // the same 0.0f; with one name the compiler joins two loads that retail keeps apart
extern const char lbl_8027D734[];       // "MinigameShadowVexx"
extern char __vt__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_[];
extern char __vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_[];
extern char __vt__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHold[];
extern char __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_[];
extern char __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold[];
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

void fn_80252178(LinkedVector* self) { erase__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUiUi(self, 0, self->size()); }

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

DeleteObject fn_802525E8(DeletableObject** first, DeletableObject** last, DeleteObject action) {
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

void fn_802526CC(int* first, int* last, const int& value) { Fill(first, last, value); }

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

// Name INFERRED (not recovered): describes what the code does.
void Setup__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(WaitingActor* self) {
    Setup__Q28MiniGame17CJinxedMiniGameAIFv(self);
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, reinterpret_cast<StateOwner*>(new CStateHold));
}

// Name INFERRED (not recovered): describes what the code does.
void __dt__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(TableActor* self, int flags) {
    self->table = __vt__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
int ShouldUpdate__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_CFv() { return 1; }

// Name INFERRED (not recovered): describes what the code does.
void StartAI__Q28MiniGame95CTakeAwayUserControlAI_Q28MiniGame22WaitForRespawnBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(WaitingActor* self) { SetState__13CStateMachineFPQ213CStateMachine6CState(self, *self->pending); }

void Setup__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(WaitingActor* self) {
    Setup__Q28MiniGame17CJinxedMiniGameAIFv(self);
    StateOwner* state = static_cast<StateOwner*>(__nw__FUi(sizeof(StateOwner)));
    state->table = __vt__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHold;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, state);
}

void __dt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(TableActor* self, int flags) {
    self->table = __vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
int ShouldUpdate__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_CFv() { return 1; }

void StartAI__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_Fv(WaitingActor* self) { SetState__13CStateMachineFPQ213CStateMachine6CState(self, *self->pending); }

void __dt__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHoldFv(StateTable* self, int flags) {
    self->table = __vt__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHold;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, flags);
}

void Setup__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHoldFP13CStateMachine() {}

int Update__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHoldFfP13CStateMachine(void*, StageActor* actor) {
    if (actor->level->player->word708) {
        SetMiniGameAI__13CPlayerObjectFP6CActor(actor->held, 0);
        actor->V55();
        actor->held = 0;
    }
    return 0;
}

void Exit__Q38MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_10CStateHoldFP13CStateMachine() {}

}

// Name INFERRED (not recovered): describes what the code does.
CStateHold::~CStateHold() {}

// Name INFERRED (not recovered): describes what the code does.
void CStateHold::Setup(StageActor* actor) {
    StageActor* held = actor->held;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(held, 8192);
    if (x_strcmp__FPCcT0(lbl_8027D734, held->name) == 0)
        SetPosition__6CActorFRC7vector3(actor, held->spot->position);
    else
        SetPosition__6CActorFRC7vector3(actor, held->origin);
    StageActor* player = actor->level->player;
    if (player->V99(held))
        player->V106(held);
    SetMiniGameAI__13CPlayerObjectFP6CActor(held, actor);
}

// Is the held actor gone, or replaced by the player?
static inline bool IsFinished(StageActor* held, StageActor* player) {
    if (held->word2124) {
        if (!held->IsDead() && held == player->actor672) {
            if (held != player->actor856)
                held->Associate()->V55();
            SetHealth__6CActorFfii(held, 1, 1, lbl_8027D93C);
        }
        bool done = false;
        if (GameIsOver__Q28MiniGame16CMiniGameRefereeFv(player))
            done = held == player->actor856;
        return done;
    }
    if (held->ModeId() != 30)
        held->V76(30);
    return false;
}

// Name INFERRED (not recovered): describes what the code does.
int CStateHold::Update(float, StageActor* actor) {
    StageActor* held = actor->held;
    StageActor* player = actor->level->player;
    held->GetPhysics()->velocity.x = lbl_8027D93C;
    held->GetPhysics()->velocity.z = lbl_8027D93C;
    if (IsFinished(held, player)) {
        SetMiniGameAI__13CPlayerObjectFP6CActor(actor->held, 0);
        actor->V55();
        actor->held = 0;
    }
    return 0;
}

// Name INFERRED (not recovered): describes what the code does.
void CStateHold::Exit(StageActor*) {}

extern "C" {

void Setup__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(WaitingActor* self) {
    Setup__Q28MiniGame17CJinxedMiniGameAIFv(self);
    StateOwner* state = static_cast<StateOwner*>(__nw__FUi(sizeof(StateOwner)));
    state->table = __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, state);
}

void __dt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(TableActor* self, int flags) {
    self->table = __vt__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_;
    __dt__Q28MiniGame17CJinxedMiniGameAIFv(self, flags);
}

// Name INFERRED (not recovered): describes what the code does.
int ShouldUpdate__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_CFv() { return 1; }

void StartAI__Q28MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_Fv(WaitingActor* self) { SetState__13CStateMachineFPQ213CStateMachine6CState(self, *self->pending); }

void __dt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFv(StateTable* self, int flags) {
    self->table = __vt__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHold;
    __dt__Q38MiniGame17CJinxedMiniGameAI14CMiniGameStateFv(self, flags);
}

void Setup__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine(void*, StageActor* actor) {
    StageActor* held = actor->held;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(held, 8192);
    bool placed = held->spot != 0;
    if (placed) {
        StageActor* player = actor->level->player;
        int number = held->number;
        player->replaced[number] = GetMiniGameAI__13CPlayerObjectCFv(held);
        SetActive__6CActorFi(GetMiniGameAI__13CPlayerObjectCFv(held), 0);
    }
    SetMiniGameAI__13CPlayerObjectFP6CActor(held, actor);
}

int Update__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFfP13CStateMachine(void*, StageActor* actor) {
    StageActor* held = actor->held;
    held->GetPhysics()->velocity.x = lbl_8027D940;
    held->GetPhysics()->velocity.z = lbl_8027D940;
    if (held->ModeId() != 30)
        held->V76(30);
    if (held->word2124) {
        SetMiniGameAI__13CPlayerObjectFP6CActor(actor->held, 0);
        actor->V55();
        StageActor* released = actor->held;
        StageActor* player = actor->level->player;
        int number = released->number;
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(released, 8192);
        if (player->replaced[number]) {
            SetMiniGameAI__13CPlayerObjectFP6CActor(released, player->replaced[number]);
            SetActive__6CActorFi(GetMiniGameAI__13CPlayerObjectCFv(released), 1);
            player->replaced[number] = 0;
        }
        actor->held = 0;
    }
    return 0;
}

void Exit__Q38MiniGame144CTakeAwayUserControlAI_Q38MiniGame20CFallAwayGameReferee29NoControlWhileFallingBehavior_Q38MiniGame20CFallAwayGameReferee20RestorePlayerControl_10CStateHoldFP13CStateMachine() {}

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
        int* other = first + x_rand2(0, count);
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
