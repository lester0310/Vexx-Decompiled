// MATCHING
// NOTES: UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv matches 61/61 instructions; external relocations normalized via ALIASES.

struct MiniCamIterator { void* node; };

extern "C" {
extern const float lbl_802810B0;
extern const float lbl_802810B4;

int list_size_safe(void* list);
MiniCamIterator begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
MiniCamIterator end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
void* Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(void* iterator);
void* Info_safe(void* iterator);
void* Camera__15CCameraBehaviorCFv(void* self);
void NSC_safe(void* camera, float a, float b, void* position,
              float* outX, float* outY);

void UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(char* self);
}

extern "C" void UpdateActorsToKeepInViewScreenCoords__23CMiniGameCameraBehaviorFv(char* self)
{
    void* list = self + 0x2F8;
    if (list_size_safe(list) <= 0)
        return;

    float x = lbl_802810B0;
    float y = lbl_802810B0;

    MiniCamIterator it = begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(list);

    for (;;)
    {
        MiniCamIterator end = end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(self + 0x2F8);
        bool more = (it.node != end.node);
        if (!more)
            break;

        void* actor = Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(&it);
        NSC_safe(Camera__15CCameraBehaviorCFv(self), lbl_802810B4, lbl_802810B4,
                 static_cast<char*>(actor) + 0x48, &x, &y);

        float* info = static_cast<float*>(Info_safe(&it));
        info[0] = x;
        info[1] = y;

        it.node = *static_cast<void**>(it.node);
    }
}
