extern "C" {
extern void* __vt__Q28MiniGame20CFallAwayGameReferee;
void __dt__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__Fv(void*, int);
void __builtin_delete(void*);
void __dt__Q28MiniGame16CMiniGameRefereeFv(void*, int);
void __dt__Q28MiniGame20CFallAwayGameRefereeFv(void* self, int flags);
}

void __dt__Q28MiniGame20CFallAwayGameRefereeFv(void* self, int flags) {
    char* obj = (char*)self;
    char* sub = *(char**)(obj + 0x384);
    *(void**)(obj + 0x260) = &__vt__Q28MiniGame20CFallAwayGameReferee;
    if (sub != 0) {
        __dt__Q25x_std158vector_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform_Q25x_std75allocator_Q48MiniGame20CFallAwayGameReferee14CFallAwayArena13ArenaPlatform__Fv(sub + 4, 2);
        __builtin_delete(sub);
    }
    __dt__Q28MiniGame16CMiniGameRefereeFv(obj, flags);
}
