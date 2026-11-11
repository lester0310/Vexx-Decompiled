extern "C" {
void* __nw__FUi(unsigned int);
void* __ct__16CMascotInventoryFv(void*);
void fn_800CCDC0(void*, void*);
}

class CPlayerObject {
public:
    void InitializeInventory();
};

void CPlayerObject::InitializeInventory() {
    void* mem = __nw__FUi(0x14);
    void* inv = __ct__16CMascotInventoryFv(mem);
    fn_800CCDC0(this, inv);
}
