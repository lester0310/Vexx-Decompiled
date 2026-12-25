extern "C" void Fall__13CPlayerObjectFi(void*, int);

class CPlayerObject {
public:
    void FlinchAdvance();
};

void CPlayerObject::FlinchAdvance() {
    char* p = (char*)this;
    if (*(int*)(p + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(this, 1);
    } else if (*(unsigned char*)(p + 0x6C) != 0) {
        char* vtable = *(char**)(p + 0x260);
        short thisOffset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *(Callback*)(vtable + 0x264);
        callback(p + thisOffset, 1);
    }
}
