extern "C" {
void fn_80252150(void*, char*);
void fn_80251FCC(void*, int);

void* __ct__14CRecentVictimsFv(char* self) {
    char temp[2];
    char* second = self + 0x10;
    fn_80252150(self, &temp[0]);
    fn_80252150(second, &temp[1]);
    fn_80251FCC(self, 10);
    fn_80251FCC(second, 10);
    return self;
}
}
