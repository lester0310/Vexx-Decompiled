extern "C" {
void* __nw__FUi(unsigned int);
void* __ct__16CMascotInventoryFv(void*);
void SetInventory__6CActorFP10CInventory(void*, void*);
}

class CPlayerObject {
public:
    void InitializeInventory();
};

void CPlayerObject::InitializeInventory() {
    void* mem = __nw__FUi(0x14);
    void* inv = __ct__16CMascotInventoryFv(mem);
    SetInventory__6CActorFP10CInventory(this, inv);
}
