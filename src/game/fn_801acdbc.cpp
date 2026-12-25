// MATCHING

struct MiniCamIterator { void* node; };
struct vector3 {
    float x, y, z;
};

extern "C" {
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* fn_80254614(void* iterator);

void AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(char* self, vector3* minVec, vector3* maxVec);
}

extern "C" void AABBAroundActorsToKeepInView__23CMiniGameCameraBehaviorFR7vector3R7vector3(char* self, vector3* minVec, vector3* maxVec)
{
    MiniCamIterator it = fn_802545F8(self + 0x2F8);
    vector3* pos = (vector3*)((char*)fn_80254614(&it) + 0x48);
    
    minVec->x = pos->x;
    minVec->z = pos->z;
    maxVec->x = pos->x;
    maxVec->z = pos->z;
    float y = pos->y;
    minVec->y = y;
    maxVec->y = y;

    for (;;)
    {
        MiniCamIterator end = fn_80254608(self + 0x2F8);
        bool more = (it.node != end.node);
        if (!more)
            break;

        pos = (vector3*)((char*)fn_80254614(&it) + 0x48);

        minVec->x = (minVec->x <= pos->x) ? minVec->x : pos->x;
        minVec->z = (minVec->z <= pos->z) ? minVec->z : pos->z;
        maxVec->x = (maxVec->x >= pos->x) ? maxVec->x : pos->x;
        maxVec->z = (maxVec->z >= pos->z) ? maxVec->z : pos->z;

        it.node = *(void**)it.node;
    }
}
