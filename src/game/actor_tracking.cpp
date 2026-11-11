extern "C" {
void AddSpecialties__6CActorFv(void* self);

void SetTrackingId__6CActorFPCv(void* self, const void* id)
{
    void* spec = *(void**)((char*)self + 0x20C);
    bool has_spec = (spec != 0);
    if (has_spec) {
        *(const void**)((char*)spec + 0x54) = id;
    } else if (id != 0) {
        bool no_spec = (spec == 0);
        if (no_spec) {
            AddSpecialties__6CActorFv(self);
        }
        spec = *(void**)((char*)self + 0x20C);
        *(const void**)((char*)spec + 0x54) = id;
    }
}
}
