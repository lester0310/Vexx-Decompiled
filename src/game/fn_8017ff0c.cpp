extern "C" {
bool fn_80180F88(void*);
bool fn_80180660(void*);
bool fn_80180020(void*);
bool fn_8018023C(void*);
bool fn_8017738C(void*);
bool fn_80197920(void*);
bool fn_80197980(void*);
void fn_80180E90(void*);
}

class CPlayerObject {
public:
    bool AttemptToHandleMightyGauntlets();
};

extern "C" {
bool fn_8017FF0C(void* self, int action) {
    bool ret = false;
    bool enabled = (*(unsigned int*)((char*)self + 0xA5C) & (1 << action)) != 0;
    if (enabled) {
        switch (action) {
        case 0:
            ret = fn_80180F88(self);
            break;
        case 1:
            ret = fn_80180660(self);
            break;
        case 2:
            ret = fn_80180020(self);
            break;
        case 3:
            ret = fn_8018023C(self);
            break;
        case 7:
            ret = fn_8017738C(self);
            break;
        case 9:
            ret = fn_80197920(self);
            break;
        case 10:
            ret = fn_80197980(self);
            break;
        case 13:
            ret = ((CPlayerObject*)self)->AttemptToHandleMightyGauntlets();
            break;
        case 11:
            fn_80180E90(self);
            ret = true;
            break;
        }
    }
    return ret;
}
}
