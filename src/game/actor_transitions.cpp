// Mode animation selection and transition parameters.
template<class T> struct TransitionList {
    int allocator;
    T* begin;
    T* end;
    int capacity;
    int populated() const { return end > begin; }
    int size() const { return end - begin; }
    T* first() const { return begin; }
    T* last() const { return end; }
};
struct TransitionEntry {
    int target;
    int kind;
    float duration;
    int first, second;
    int field14, field18;
};
struct ModeTransitions {
    int field0, source;
    TransitionList<TransitionEntry> entries;
};
struct TransitionType {
    char field0[116];
    int kind;
    float duration;
    int first, second;
    int custom;
    TransitionList<ModeTransitions*> groups;
    int field98;
    TransitionList<void*> animations;
};
struct TransitionMode { int current, previous; };
struct TransitionAnimation { int id, first, second; float speed; };
struct TransitionMeshMethods {
    char field0[288];
    short offset, reserved;
    int (*lookup)(void*, const TransitionAnimation*);
};
struct TransitionMesh { char field0[88]; TransitionMeshMethods* methods; };
struct TransitionGeometry { int field0; TransitionMesh* mesh; };
struct TransitionMethod {
    short offset, reserved;
    void (*get)(void*, int, int, int*, float*, int*, int*);
};
struct TransitionActor {
    char field0[144];
    TransitionGeometry* geometry;
    char field94[176];
    TransitionMode* mode;
    char field148[180];
    TransitionType* type;
    char field200[96];
    char* methods;
    int current() const { return mode ? mode->current : 0; }
    int previous() const { return mode ? mode->previous : 0; }
    TransitionMethod* transition() { return reinterpret_cast<TransitionMethod*>(methods + 648); }
};

extern "C" {
void SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(TransitionActor*, int, float, int, int, float, int, int);
TransitionAnimation* fn_800D00AC(TransitionActor*, int);
int GetMorphIndex__14CActorTypeInfoCFPCc(TransitionType*);
extern const float lbl_80267CA8;

void SetAnimation__6CActorFRC19CAnimationVariationQ25CMesh10eBlendTypefii(TransitionActor* a, const TransitionAnimation& anim, int kind, float duration, int first, int second) {
    SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(a, anim.first, anim.speed, anim.second, kind, duration, first, second);
}

int PlayMorph__6CActorFRC20CMorphExpressionData(const TransitionActor* a, const TransitionAnimation& anim) {
    int result = 0;
    if (a->geometry && a->geometry->mesh && anim.id >= 0 && anim.id < a->type->animations.size()) {
        TransitionMesh* mesh = a->geometry->mesh;
        result = mesh->methods->lookup(reinterpret_cast<char*>(mesh) + mesh->methods->offset, &anim) != -1 ? 1 : 0;
    }
    return result;
}

int GetMorphIndex__6CActorCFPCc(const TransitionActor* a) {
    int result = -1;
    if (a->type) result = GetMorphIndex__14CActorTypeInfoCFPCc(a->type);
    return result;
}

int PlayAnyModeAnimationFrom__6CActorFi(TransitionActor* a, int id) {
    TransitionAnimation* anim = fn_800D00AC(a, id);
    if (anim) {
        int kind, first, second;
        float duration;
        TransitionMethod* method = a->transition();
        method->get(reinterpret_cast<char*>(a) + method->offset, a->current(), id,
                    &kind, &duration, &first, &second);
        SetAnimation__6CActorFifQ24Anim9ePlayModeQ25CMesh10eBlendTypefii(a, anim->first, anim->speed, anim->second, kind, duration, first, second);
    }
    return anim ? 1 : 0;
}

void GetAnimationTransitionInfo__6CActorCFiiRQ25CMesh10eBlendTypeRfRiRi(TransitionActor* a, int source, int target, int* kind, float* duration, int* first, int* second) {
    if (a->type->custom) {
        *kind = a->type->kind;
        *duration = a->type->duration;
        *first = a->type->first;
        *second = a->type->second;
    } else {
        *kind = 0;
        *duration = lbl_80267CA8;
        *first = 0;
        *second = 0;
    }
    if (a->type && a->type->groups.populated()) {
        ModeTransitions** groupsEnd = a->type->groups.last();
        int found = 0;
        for (ModeTransitions** group = a->type->groups.first(); group != groupsEnd && !found; ++group) {
            if ((*group)->source == source) {
                TransitionEntry* entriesEnd = (*group)->entries.last();
                for (TransitionEntry* entry = (*group)->entries.first(); entry != entriesEnd && !found; ++entry) {
                    if (entry->target == target) {
                        *kind = entry->kind;
                        *duration = entry->duration;
                        *first = entry->first;
                        *second = entry->second;
                        found = 1;
                    }
                }
            }
        }
    }
}

void GetTransitionDataBasedOnModeChange__6CActorCFRQ25CMesh10eBlendTypeRfRiRi(TransitionActor* a, int* kind, float* duration, int* first, int* second) {
    int missing = a->mode == 0;
    TransitionMethod* method = a->transition();
    method->get(reinterpret_cast<char*>(a) + method->offset, missing ? 0 : a->mode->previous, missing ? 0 : a->mode->current,
                kind, duration, first, second);
}
}
