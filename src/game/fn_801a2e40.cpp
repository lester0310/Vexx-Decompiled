class CPlayerObject;
class CLevel {
public:
    CPlayerObject* Player(int) const;
};

class CActor {
public:
    void Setup();
};

extern "C" {
int fn_800D2424(CPlayerObject*);
void* fn_800D5F8C(CPlayerObject*);
void fn_800D0570(void*, void*);

void fn_801A2E40(char* self) {
    reinterpret_cast<CActor*>(self)->Setup();
    *(unsigned char*)(self + 0x73) = 2;
    CLevel* level = *(CLevel**)(self + 0x58);
    if (level && level->Player(0)) {
        bool cond = false;
        CPlayerObject* player = (*(CLevel**)(self + 0x58))->Player(0);
        if (*(void**)((char*)player + 0x228) != 0 && fn_800D2424(player)) {
            cond = true;
        }
        if (cond) {
            void* res = fn_800D5F8C((*(CLevel**)(self + 0x58))->Player(0));
            int val = *(int*)((char*)res + 4);
            char temp[8];
            *(int*)(temp + 4) = val;
            fn_800D0570(self, temp);
        }
    }
}
}

