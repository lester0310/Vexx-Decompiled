// Vexx (GJXP51)
// INFERRED: the file name, from the class.
extern "C" {
void __dt__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(void*, int);
void __builtin_delete(void*);

void __dt__14CRecentVictimsFv(char* self, int flags) {
    __dt__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(self + 0x10, 2);
    __dt__Q25x_std92vector_Q214CRecentVictims11CVictimInfo_Q25x_std42allocator_Q214CRecentVictims11CVictimInfo__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}
