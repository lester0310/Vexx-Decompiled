struct CActor;

struct Candidate {
    CActor* actor;
    int data;
    float distance;
    int tail[3];
};

struct CandidateList {
    char pad[12];
    CActor* actors[10];
    unsigned int count;
};

struct SelectionState {
    Candidate best;
    CandidateList* list;
};

extern "C" {
extern const float lbl_80277070, lbl_80277074;
float fn_800D574C(void*, CActor*);
// Mapped to x_std::find<CActor**, CActor*> by tools/sym_fixups.json.
CActor** findActor(CActor**, CActor**, CActor* const&);

int EvaluateTarget__Q217CVexxFireBallMode27CFireballTargetSearchPolicyFPC6CActorRC11CTargetDataRC11CTargetData(SelectionState* state, void* referenceActor, const Candidate* current,
                const Candidate* candidate) {
    CActor* actor = candidate->actor;
    float angle = fn_800D574C(referenceActor, actor);
    if (angle < lbl_80277070)
        angle = -angle;
    if (angle <= lbl_80277074) {
        CandidateList* list = state->list;
        CActor** end = list->actors + list->count;
        CActor* key = actor;
        int found = findActor(list->actors, end, key) != end;
        if (found) {
            if (candidate->distance < state->best.distance)
                state->best = *candidate;
        } else if (candidate->distance < current->distance) {
            return 1;
        }
    }
    return 0;
}
}
