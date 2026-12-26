extern "C" {
extern const float lbl_8027CFC4;

struct ActionDef {
    char unknown0[0x3C];
    int action;
};

struct ActionState {
    int active;
    int flags;
    float value1;
    float value2;
};

struct StateVector {
    void* allocator;
    ActionState* first;
    ActionState* last;
    ActionState* capacity;

    ActionState& operator[](int i) { return first[i]; }
};

struct ActionHandler {
    void* v0;
    ActionDef* defs;
    int count;
    void* vC;
    void* v10;
    StateVector states;
};

int JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const ActionHandler* handler, int action) {
    int i = 0;
    int idx = -1;
    if (i < handler->count) {
        const int* key = &handler->defs->action;
        do {
            int cur = *key;
            key += sizeof(ActionDef) / sizeof(int);
            if (cur == action) idx = i;
            ++i;
        } while (idx < 0 && i < handler->count);
    }
    if (idx >= 0) {
        int result = 0;
        ActionState* state = &handler->states.first[idx];
        if (state->active != 0 && state->flags != 0)
            result = 1;
        return result;
    }
    return 0;
}

static inline int remaining(unsigned n, int zero) { return n > zero; }

void* erase__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FPQ211CBaseVexxAI14AIPlayerAction(void* container, void* pos) {
    StateVector* vector = (StateVector*)container;
    unsigned index = (ActionState*)pos - vector->first;
    unsigned size = vector->last - vector->first;
    unsigned remove = 1;
    if (index < size) {
        unsigned available = size - index;
        if (index + remove > size)
            remove = available;
        unsigned offset = index * sizeof(ActionState);
        unsigned offset2 = (index + remove) * sizeof(ActionState);
        ActionState* dst = (ActionState*)(offset + (unsigned)vector->first);
        ActionState* src = (ActionState*)(offset2 + (unsigned)vector->first);
        for (unsigned count = available - remove; count != 0; --count) {
            *dst++ = *src++;
        }
        vector->last -= remove;
        for (unsigned n = remove; remaining(n, 0); --n)
            vector->last[n - 1].~ActionState();
    }
    return pos;
}

struct PairEntry { void* first; void* second; };
struct PairVector {
    void* allocator;
    PairEntry* first;
    PairEntry* last;
    PairEntry* capacity;
};

static inline void erase_pairs(PairVector* v, PairEntry* pos, PairEntry* end) {
    unsigned index = pos - v->first;
    unsigned size = v->last - v->first;
    unsigned remove = end - pos;
    if (index < size) {
        unsigned available = size - index;
        if (index + remove > size) remove = available;
        PairEntry* dst = v->first + index;
        PairEntry* src = v->first + (index + remove);
        for (unsigned count = available - remove; count != 0; --count) *dst++ = *src++;
        v->last -= remove;
        for (unsigned n = remove; remaining(n, 0); --n) v->last[n - 1].~PairEntry();
    }
}

void clear__Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__Fv(void* container) {
    PairVector* v = (PairVector*)container;
    erase_pairs(v, v->first, v->last);
}

void Reset__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_Fv(void* self) {
    ActionHandler* handler = (ActionHandler*)self;
    for (int i = 0; i < handler->count; ++i) {
        ActionState* state = &handler->states[i];
        state->active = 0;
        state->flags = 0;
        state->value1 = lbl_8027CFC4;
        state->value2 = lbl_8027CFC4;
    }
}
}
