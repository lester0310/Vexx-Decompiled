// Vexx (GJXP51) - Span Area 1: fn_80167510
// Address: 0x80167510 - 0x80167614 (size 0x104)
// Selects a candidate actor within the angular window and updates the best record.

extern "C" float fn_800D574C(void* referenceActor, void* candidateActor);

extern "C" {
int fn_80167510(void* state, void* referenceActor, void* currentRecord,
                void* candidateRecord) {
    unsigned int candidateActor;
    float angleDifference;
    float threshold = 0.6981316804885864f;
    char* stateBytes = (char*)state;
    char* currentBytes = (char*)currentRecord;
    char* candidateBytes = (char*)candidateRecord;
    char* candidateActorList;
    char* listEnd;
    unsigned int count;
    unsigned int i;

    candidateActor = *(unsigned int*)candidateBytes;
    angleDifference = fn_800D574C(referenceActor, (void*)candidateActor);
    if (angleDifference < 0.0f) {
        angleDifference = -angleDifference;
    }

    if (angleDifference >= threshold) {
        return 0;
    }

    candidateActorList = (char*)(*(unsigned int*)(stateBytes + 0x18));
    count = *(unsigned int*)(candidateActorList + 0x34);
    candidateActorList += 0x0C;
    listEnd = candidateActorList + count * 4;

    for (i = 0; candidateActorList + i * 4 != listEnd; ++i) {
        if (*(unsigned int*)(candidateActorList + i * 4) == candidateActor) {
            if (*(float*)(candidateBytes + 0x08) <
                *(float*)(stateBytes + 0x08)) {
                *(unsigned int*)(stateBytes + 0x00) =
                    *(unsigned int*)(candidateBytes + 0x00);
                *(unsigned int*)(stateBytes + 0x04) =
                    *(unsigned int*)(candidateBytes + 0x04);
                *(unsigned int*)(stateBytes + 0x08) =
                    *(unsigned int*)(candidateBytes + 0x08);
                *(unsigned int*)(stateBytes + 0x0C) =
                    *(unsigned int*)(candidateBytes + 0x0C);
                *(unsigned int*)(stateBytes + 0x14) =
                    *(unsigned int*)(candidateBytes + 0x14);
                *(unsigned int*)(stateBytes + 0x10) =
                    *(unsigned int*)(candidateBytes + 0x10);
            }
            return 0;
        }
    }

    if (*(float*)(candidateBytes + 0x08) <
        *(float*)(currentBytes + 0x08)) {
        return 1;
    }
    return 0;
}
}
