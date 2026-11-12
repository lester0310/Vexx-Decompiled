// NONMATCHING: 220/224 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_8019a1c0 | 16/56 (220/224 B) | one short: retail copies obj to a second register (`mr r9,r10`) and schedule

extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void* fn_800D00AC(void* player, int value);
void fn_800D5830(void* self, void* object, int a, float b, int c, int d);

int fn_8019A1C0(void* self) {
    char* p = static_cast<char*>(self);
    int result = 0;
    void* player = Player__6CLevelCFi(*reinterpret_cast<void**>(p + 0x58), 0);
    if (player != 0) {
        char* obj = *reinterpret_cast<char**>(p + 0x144);
        int value = 0;
        if (obj != 0) {
            value = *reinterpret_cast<int*>(obj + 0);
        }

        void* sub = fn_800D00AC(player, value);
        if (sub != 0) {
            char* vtable =
                *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
            short thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
            char* descriptor = vtable + 0x288;

            obj = *reinterpret_cast<char**>(p + 0x144);
            int isNull = obj == 0;
            char* objCopy = obj;
            int a = 0;
            if (!isNull) {
                a = *reinterpret_cast<int*>(objCopy + 4);
            }
            int b = 0;
            if (!isNull) {
                b = *reinterpret_cast<int*>(obj + 0);
            }

            typedef void (*Callback)(void*, int, int, int*, float*, int*, int*);
            Callback callback =
                *reinterpret_cast<Callback*>(descriptor + 4);

            int out1;
            float out2;
            int out3;
            int out4;
            result = 1;
            callback(static_cast<char*>(player) + thisOffset, a, b,
                     &out1, &out2, &out3, &out4);

            fn_800D5830(self, sub, out1, out2, out3, out4);
        }
    }
    return result;
}
}
