class CPlayerObject;

extern "C" {
void Setup__6CActorFv(void* self);
void* Player__6CLevelCFi(void* self, int index);
int JoystickIsActive__6CActorCFv(CPlayerObject*);
void* Joystick__6CActorFv(void*);
void SetJoystick__6CActorFRC9CJoystick(void*, void*);

void Setup__19CTextMessageHandlerFv(char* self) {
    Setup__6CActorFv(self);
    *(unsigned char*)(self + 0x73) = 2;
    void* level = *(void**)(self + 0x58);
    if (level && Player__6CLevelCFi(level, 0)) {
        bool cond = false;
        CPlayerObject* player = (CPlayerObject*)Player__6CLevelCFi(
            *(void**)(self + 0x58), 0);
        if (*(void**)((char*)player + 0x228) != 0 && JoystickIsActive__6CActorCFv(player)) {
            cond = true;
        }
        if (cond) {
            void* res = Joystick__6CActorFv(
                Player__6CLevelCFi(*(void**)(self + 0x58), 0));
            int val = *(int*)((char*)res + 4);
            char temp[8];
            *(int*)(temp + 4) = val;
            SetJoystick__6CActorFRC9CJoystick(self, temp);
        }
    }
}
}
