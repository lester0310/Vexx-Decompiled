struct Pair {
    int a;
    int b;
};

extern "C" {
int LastJoystickId__6CActorCFv(void*);
void SetFocusActor__18CThirdPersonCameraFP6CActori(void*, void*, void*);
void SetFocusActor__13CJinxedCameraFP6CActori(void* self, void* actor, void* arg3);
}

void SetFocusActor__13CJinxedCameraFP6CActori(void* self, void* actor, void* arg3) {
    if (actor != 0) {
        char* sub = (char*)self + 0x764;
        Pair p;
        p.b = LastJoystickId__6CActorCFv(actor);
        *(Pair*)(sub + 0x24) = p;
    }
    SetFocusActor__18CThirdPersonCameraFP6CActori(self, actor, arg3);
}
