extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void* fn_800D00AC(void* player, int value);
void SetAnimation__6CActorFRC19CAnimationVariationQ25CMesh10eBlendTypefii(void* self, void* object, int a, float b, int c, int d);

typedef void (*Callback)(void*, int, int, int*, float*, int*, int*);

int PlayAnyModeAnimation__12CPlayerProxyFv(void* self) {
    char* p;
    int result;
    void* player;
    char* obj;
    int value;
    void* sub;
    char* vtable;
    int a;
    char* obj2;
    int thisOffset;
    char* descriptor;
    int isNull;
    void* adjThis;
    int b;
    Callback callback;
    int out1;
    float out2;
    int out3;
    int out4;
    p = (char*)self;
    result = 0;
    player = Player__6CLevelCFi(*((void**)(p + 0x58)), 0);
    if (player != 0) {
        obj = *((char**)(p + 0x144));
        value = 0;
        if (obj != 0) {
            value = *((int*)(obj + 0));
        }
        sub = fn_800D00AC(player, value);
        if (sub != 0) {
            vtable = *((char**)(((char*)player) + 0x260));
            a = 0;
            obj2 = *((char**)(p + 0x144));
            thisOffset = *((short*)(vtable + 0x288));
            descriptor = vtable + 0x288;
            isNull = obj2 == 0;
            obj = obj2;
            adjThis = ((char*)player) + thisOffset;
            obj2 = *((char**)(p + 0x144));
            if (!isNull) {
                a = *((int*)(obj + 4));
            }
            b = 0;
            obj = (char*)b;
            if (!isNull) {
                b = *((int*)(obj2 + 0));
            }
            obj = (char*)a;
            callback = *((Callback*)(descriptor + 4));
            result = 1;
            callback(adjThis, a, b, &out1, &out2, &out3, &out4);
            SetAnimation__6CActorFRC19CAnimationVariationQ25CMesh10eBlendTypefii(self, sub, out1, out2, out3, out4);
        }
    }
    return result;
}
}
