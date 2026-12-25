
extern "C" {
void ManageCamera__13CPlayerObjectFf(void*);
void UpdateDuringPerformance__6CActorFf(void*, float);


void UpdateDuringPerformance__13CPlayerObjectFf(void* self, float dt) {
    ManageCamera__13CPlayerObjectFf(self);
    UpdateDuringPerformance__6CActorFf(self, dt);
}

}
