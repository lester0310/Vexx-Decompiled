struct Vec3 {
    int x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E428;
void fn_80198ADC(void* self);
int GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(void*, int);
void fn_80198838(char* self);
}

void fn_80198838(char* self) {
    *(Vec3*)(self + 0x37E0) = lbl_8031E428;
    fn_80198ADC(self);
    char* sub = self + 0xF68;
    *(int*)(sub + 0x25EC) = GetClimbHandPosSlotFromMode__12CPlayerClimbF13eMascotAIMode(sub, 0x2D);
}
