// Vexx (GJXP51) - Span Area 1: fn_8015fb5c
// Address: 0x8015FB5C - 0x8015FB74 (size 0x18)
// Symbol: ConditionIsTrue__29CVexxMessageStateChangedCauseCFPC6CActorPC6CActorPCv (ConditionIsTrue__29CVexxMessageStateChangedCauseCFPC6CActorPC6CActorPCv)



extern "C" {
int ConditionIsTrue__29CVexxMessageStateChangedCauseCFPC6CActorPC6CActorPCv(void* object, void* actorA, void* actorB,
                const void* value) {
    const char* bytes = (const char*)object;
    const unsigned int* valueWord = (const unsigned int*)value;

    (void)actorA;
    (void)actorB;
    return *valueWord == *(const unsigned int*)(bytes + 0x14);
}
}
