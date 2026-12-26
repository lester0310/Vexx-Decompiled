extern "C" {
void __ct__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FRCQ25x_std42allocator_Q214CRecentVictims11CVictimInfo_(void*, char*);
void reserve__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUi(void*, int);

void* __ct__14CRecentVictimsFv(char* self) {
    char temp[2];
    char* second = self + 0x10;
    __ct__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FRCQ25x_std42allocator_Q214CRecentVictims11CVictimInfo_(self, &temp[0]);
    __ct__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FRCQ25x_std42allocator_Q214CRecentVictims11CVictimInfo_(second, &temp[1]);
    reserve__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUi(self, 10);
    reserve__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__FUi(second, 10);
    return self;
}
}
