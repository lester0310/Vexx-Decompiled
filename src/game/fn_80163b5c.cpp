// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3BF0;
extern void* m_EmptyData__Q25x_std6string;
void* __ct__10CLinkEventFv(void*);
void* __ct__12CHistoryItemFv(void*);

struct Base {
    char pad[0x28];
    void* vtable;
    void* str;
    char item[4];
};

void* __ct__28CSpawnOnLevelReloadLinkEventFv(Base* self) {
    __ct__10CLinkEventFv(self);
    self->str = m_EmptyData__Q25x_std6string;
    self->vtable = &lbl_802B3BF0;
    __ct__12CHistoryItemFv(&self->item);
    return self;
}
}
