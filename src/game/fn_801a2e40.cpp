class CPlayerObject;

extern "C" {
void Setup__6CActorFv(void* self);
void* Player__6CLevelCFi(void* self, int index);
int fn_800D2424(CPlayerObject*);
void* fn_800D5F8C(void*);
void fn_800D0570(void*, void*);

void Setup__19CTextMessageHandlerFv(char* self) {
    Setup__6CActorFv(self);
    *(unsigned char*)(self + 0x73) = 2;
    void* level = *(void**)(self + 0x58);
    if (level && Player__6CLevelCFi(level, 0)) {
        bool cond = false;
        CPlayerObject* player = (CPlayerObject*)Player__6CLevelCFi(
            *(void**)(self + 0x58), 0);
        if (*(void**)((char*)player + 0x228) != 0 && fn_800D2424(player)) {
            cond = true;
        }
        if (cond) {
            void* res = fn_800D5F8C(
                Player__6CLevelCFi(*(void**)(self + 0x58), 0));
            int val = *(int*)((char*)res + 4);
            char temp[8];
            *(int*)(temp + 4) = val;
            fn_800D0570(self, temp);
        }
    }
}
}
