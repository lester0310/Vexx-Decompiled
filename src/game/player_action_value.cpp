// Vexx (GJXP51) - Player action value lookup (0x80251A60)
// Action definition and state array lookup handler

extern "C" {
extern const float lbl_8027CFBC;

struct ActionDef {
    char unknown0[0x3C];
    int action;
};

struct ActionState {
    char unknown0[0x0C];
    float value;
};

struct ActionHandler {
    void* v0;
    ActionDef* defs;
    int count;
    void* vC;
    void* v10;
    void* v14;
    ActionState* states;
};

float Measure__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(const ActionHandler* handler, int action)
{
    int idx = -1;
    int i = 0;
    while (idx < 0 && i < handler->count)
    {
        if (handler->defs[i].action == action)
            idx = i;
        i++;
    }
    if (idx < 0) return lbl_8027CFBC;
    ActionState* s = &handler->states[idx];
    return s->value;
}
}
