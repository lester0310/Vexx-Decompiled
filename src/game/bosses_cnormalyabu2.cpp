extern const char* lbl_802A7CA4;
extern const char* lbl_802A7CA8;
extern const char* lbl_802A7CAC;
extern const char* lbl_802A7CB0;
extern const char* lbl_802A7CB4;
extern const char* lbl_802A7CB8;
extern const char* lbl_802A7CBC;
extern const char* lbl_802A7CC0;
extern const char* lbl_802A7CC4;
extern const char* lbl_802A7CC8;
extern const char* lbl_802A7CCC;
extern const char* lbl_802A7CD0;
extern const char* lbl_802A7CD4;

extern "C" {
void Begin__Q26Bosses9CBaseYabuFv(void*);
int x_strcmp__FPCcT0(const char*, const char*);
void fn_802256C0(void*);

struct SafePtr {
    void* ptr;
    operator bool() const { return ptr != 0; }
};

struct ConfigPair {
    void* first;
    void* second;
};

namespace Bosses {
class CNormalYabu2 {
public:
    void Begin();
};
}

void Bosses::CNormalYabu2::Begin() {
    char* self = (char*)this;
    Begin__Q26Bosses9CBaseYabuFv(self);

    char* level = *(char**)(self + 0x58);
    char* container = *(char**)(level + 0xac);
    void* node = 0;
    if (*(void**)(container + 8) != 0) {
        node = *(void**)container;
    }
    SafePtr iter;
    iter.ptr = node;
    SafePtr* piter = &iter;
    while (iter) {
        if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CD4) == 0) {
            *(void**)(self + 0x624) = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CA4) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[0].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CA8) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[1].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CAC) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[2].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CB0) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[3].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CB4) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[4].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CB8) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[5].first = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CBC) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[0].second = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CC0) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[1].second = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CC4) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[2].second = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CC8) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[3].second = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CCC) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[4].second = iter.ptr;
        } else if (x_strcmp__FPCcT0(*(char**)((char*)iter.ptr + 0x74), lbl_802A7CD0) == 0) {
            ((ConfigPair*)*(void**)(self + 0x614))[5].second = iter.ptr;
        }
        fn_802256C0(piter);
    }
}
}
