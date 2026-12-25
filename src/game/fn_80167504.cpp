// Vexx (GJXP51) - Span Area 1: SetPlayer__17CVexxFireBallModeFP13CPlayerObject
// Address: 0x80167504 - 0x80167510 (size 0xC)
// Symbol: SetPlayer__17CVexxFireBallModeFP13CPlayerObject (SetPlayer__17CVexxFireBallModeFP13CPlayerObject)



extern "C" {
void SetPlayer__17CVexxFireBallModeFP13CPlayerObject(void* object, unsigned int value) {
    char* bytes = (char*)object;
    *(volatile unsigned int*)(bytes + 0x5C) = value;
    *(volatile unsigned int*)(bytes + 0x3C) = value;
}
}
