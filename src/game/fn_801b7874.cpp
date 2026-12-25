// Vexx (GJXP51) - Span Area 1: fn_801b7874
struct ActorIterator { void* node; };

extern "C" {
extern const float lbl_80282388;
extern const float lbl_8028238C;

ActorIterator begin_list_safe(void* list);
ActorIterator end_list_safe(void* list);
void* Actor_safe(void* iterator);
void* Info_safe(void* iterator);
float x_frand__Fff(float min, float max);

void ExitSummonWraithsMode__Q26Bosses15CBaseNormalYabuFv(char* self);
}

extern "C" void ExitSummonWraithsMode__Q26Bosses15CBaseNormalYabuFv(char* self)
{
    if (*reinterpret_cast<unsigned char*>(self + 0x6C) == 0)
    {
        void* list = self + 0x5D4;

        ActorIterator it = begin_list_safe(list);
        ActorIterator end = end_list_safe(list);

        for (;;)
        {
            bool more = (it.node != end.node);
            if (!more)
                break;

            char* actor = static_cast<char*>(Actor_safe(&it));
            if (actor != 0 && *reinterpret_cast<int*>(actor + 0x5A4) != 0)
            {
                *reinterpret_cast<int*>(actor + 0x5A4) = 0;
                float* info = static_cast<float*>(Info_safe(&it));
                *info = x_frand__Fff(lbl_80282388, lbl_8028238C);
            }

            it.node = *static_cast<void**>(it.node);
        }
    }

    if (*reinterpret_cast<int*>(self + 0x5E8) == 0)
    {
        char* descriptor = *reinterpret_cast<char**>(self + 0x260);
        short thisOffset = *reinterpret_cast<short*>(descriptor + 0x778);
        typedef void (*Callback)(void*);
        Callback callback = *reinterpret_cast<Callback*>(descriptor + 0x77C);
        callback(self + thisOffset);
        *reinterpret_cast<int*>(self + 0x5E8) = -1;
    }
}
