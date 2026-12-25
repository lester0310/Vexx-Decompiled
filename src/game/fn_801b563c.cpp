// Vexx (GJXP51)
extern "C" {
void InitializeData__Q26Bosses5CSumoFv(void* self);

void InitializeData__Q26Bosses6CSumo2Fv(char* self) {
    InitializeData__Q26Bosses5CSumoFv(self);
    *(volatile int*)(self + 0x64C) = 0;
    *(volatile int*)(self + 0x648) = 0;
}
}
