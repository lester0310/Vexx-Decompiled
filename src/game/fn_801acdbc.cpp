// MATCHING

struct MiniCamIterator { void* node; };
struct vector3 {
    float x, y, z;
};

extern "C" {
MiniCamIterator begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
MiniCamIterator end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
void* Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(void* iterator);

void AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(char* self, vector3* minVec, vector3* maxVec);
}

extern "C" void AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(char* self, vector3* minVec, vector3* maxVec)
{
    MiniCamIterator it = begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(self + 0x2F8);
    vector3* pos = (vector3*)((char*)Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(&it) + 0x48);
    
    minVec->x = pos->x;
    minVec->z = pos->z;
    maxVec->x = pos->x;
    maxVec->z = pos->z;
    float y = pos->y;
    minVec->y = y;
    maxVec->y = y;

    for (;;)
    {
        MiniCamIterator end = end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(self + 0x2F8);
        bool more = (it.node != end.node);
        if (!more)
            break;

        pos = (vector3*)((char*)Actor__70CActorInfoList_6CActor_Q223CMiniGameCameraBehavior17ActorToFollowInfo_FRCQ35x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___8iterator(&it) + 0x48);

        minVec->x = (minVec->x <= pos->x) ? minVec->x : pos->x;
        minVec->z = (minVec->z <= pos->z) ? minVec->z : pos->z;
        maxVec->x = (maxVec->x >= pos->x) ? maxVec->x : pos->x;
        maxVec->z = (maxVec->z >= pos->z) ? maxVec->z : pos->z;

        it.node = *(void**)it.node;
    }
}
