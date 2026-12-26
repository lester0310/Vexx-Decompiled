// CBitArray: an array of flags (0x800AF8E0-0x800AFA60). The names of the class and of Init are from the PS2 release.
// INFERRED: the file name, from the class.
void* x_memset(void* memory, int value, int size) __asm__("x_memset__FPvii");

#pragma implementation
#pragma interface

class CBitArray {
public:
    char* bits;
    int first;     // 4: INFERRED, the number of the first flag
    int count;     // 8
    int field12;

    void Init(int newFirst, int newCount) {
        int size = newCount / 8;
        if (newCount % 8)
            size++;
        delete[] bits;
        if (size) {
            bits = new char[size];
            x_memset(bits, 0, size);
        } else {
            bits = 0;
        }
        first = newFirst;
        count = newCount;
        field12 = 0;
    }
    CBitArray(int newCount) : bits(0) { Init(0, newCount); }
    ~CBitArray() { delete[] bits; }
};
