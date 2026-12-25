inline void* operator new(unsigned int, void* p) { return p; }
struct MiniCamIterator { void* node; };

template <class T> static inline T vmax(T a, T b) {
    return (a < b) ? b : a;
}

extern "C" {
extern const float lbl_802810B8;

int list_size_safe(void* list);
MiniCamIterator begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
MiniCamIterator end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(void* list);
void* Info_safe(void* iterator);

float MaxActorScreenCoord__23CMiniGameCameraBehaviorFv(char* self);
}

extern "C" float MaxActorScreenCoord__23CMiniGameCameraBehaviorFv(char* self)
{
    void* list = self + 0x2F8;
    float result = lbl_802810B8;

    void* endList = 0;
    if (list_size_safe(list) > 0)
    {
        MiniCamIterator it;
        MiniCamIterator end;
        MiniCamIterator* current;
        do { current = new (&it) MiniCamIterator(begin__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(list)); } while (0);
        do { endList = list; } while (0);

        for (;;)
        {
            MiniCamIterator* finish = new (&end) MiniCamIterator(end__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___Fv(endList));
            bool more = (it.node != end.node);
            if (!more)
                break;

            float* info = static_cast<float*>(Info_safe(current));

            float v = info[0];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            v = info[1];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            list = info;
            it.node = *static_cast<void**>(it.node);
        }
    }

    return result;
}
