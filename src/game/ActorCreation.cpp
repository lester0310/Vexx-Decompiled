// Vexx (GJXP51) - ActorCreation: finds the function that makes an actor
// Range: .text 0x800D6FF0 - 0x800D7084
extern "C" int x_stricmp__FPCcT0(const char*, const char*);

class ActorCreation {
public:
    // INFERRED: the names of the fields
    struct CCreationInfo {
        const char* m_name;  // 0
        void* m_create;      // 4: makes the actor
    };

    static const CCreationInfo* FindCreationInfo(const char* name, const CCreationInfo* infos, int count);
};

// The table is in the order of the names
const ActorCreation::CCreationInfo* ActorCreation::FindCreationInfo(const char* name, const CCreationInfo* infos, int count) {
    const CCreationInfo* result = 0;
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        int order = x_stricmp__FPCcT0(name, infos[middle].m_name);
        if (order < 0) high = middle - 1;
        else if (order > 0) low = middle + 1;
        else {
            result = &infos[middle];
            low = high + 1;
        }
    }
    return result;
}
