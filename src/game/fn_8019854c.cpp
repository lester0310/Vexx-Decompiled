
extern "C" {
void fn_80168B1C(void*);
void UpdateDuringPerformance__6CActorFf(void*, float);


void UpdateDuringPerformance__13CPlayerObjectFf(void* self, float dt) {
    fn_80168B1C(self);
    UpdateDuringPerformance__6CActorFf(self, dt);
}

}
