// Vexx (GJXP51) - Span Area 1: cplayerobject_handlefirstpersontoggle
// Address: 0x80196990 - 0x80196A20 (size 0x90)
// Symbol: CPlayerObject::HandleFirstPersonToggle (HandleFirstPersonToggle)

extern "C" {
void FirstPersonOff__13CPlayerObject(void*);
int CanGoToFirstPersonMode__13CPlayerObjectFv(void*);
void FirstPersonOn__13CPlayerObjectFv(void*);

void HandleFirstPersonToggle__13CPlayerObject(void* self) {
    void* p = *(void**)((char*)self + 0x144);
    void* q = p;
    bool isNull = (p == 0);
    int t1 = 0;
    int t2;
    if (!isNull) t1 = *(int*)q;
    if (t1 == 26) goto off;
    t2 = 0;
    if (!isNull) t2 = *(int*)q;
    if (t2 == 215) goto off;
    if (*(int*)((char*)self + 0xBDC) == 0) goto cont;
off:
    FirstPersonOff__13CPlayerObject(self);
    goto end;
cont:
    if (CanGoToFirstPersonMode__13CPlayerObjectFv(self)) FirstPersonOn__13CPlayerObjectFv(self);
end:
    ;
}
}
