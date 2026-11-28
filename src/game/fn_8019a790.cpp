// Vexx (GJXP51) - Span Area 1: fn_8019a790
// Address: 0x8019A790 - 0x8019AA64 (size 0x2D4)
// Symbol: fn_8019A790 (fn_8019A790)

struct vector3 {
    float X, Y, Z;
};

extern "C" {
    int fn_800767E4(void* navData, const vector3* pos);
    void* CNavData_GetNode(void* navData, int nodeIdx);
    const vector3* CNavNode_Position(void* navNode);
    float x_1oversqrt__Ff(float);
    void fn_80076654(void* navData);
    void fn_80076604(void* navData, int targetNode);
    void fn_800756FC(void* navData, int currNode, void* obj);
    void fn_80075C0C(void* navData, int* path, int count);

    void fn_8019A790(void* self, const vector3* targetPos);
}

extern "C" void fn_8019A790(void* self, const vector3* targetPos) {
    char* obj = (char*)self;
    void* navData = *(void**)(*(char**)(obj + 88) + 260);

    int currNode = fn_800767E4(navData, (const vector3*)(*(char**)(obj + 616) + 72));
    int targetNode = *(int*)(obj + 716);

    if (currNode == targetNode) {
        vector3* dir = (vector3*)(obj + 648);
        const vector3* actorPos = (const vector3*)(*(char**)(obj + 616) + 72);
        float dx = targetPos->X - actorPos->X;
        float dz = targetPos->Z - actorPos->Z;
        dir->X = dx;
        dir->Y = 0.0f;
        dir->Z = dz;
        float lenSq = (0.0f + dx * dx) + dz * dz;
        if ((lenSq >= 1.0e-25f) != 0) {
            float inv = x_1oversqrt__Ff(lenSq);
            dir->X *= inv;
            dir->Y *= inv;
            dir->Z *= inv;
        }
        return;
    }

    int* path = (int*)(obj + 724);
    if (path[0] != -1 && *(int*)(obj + 720) == targetNode) {
        void* navNode = CNavData_GetNode(navData, path[0]);
        vector3* dir = (vector3*)(obj + 648);
        const vector3* nodePos = CNavNode_Position(navNode);
        const vector3* actorPos = (const vector3*)(*(char**)(obj + 616) + 72);
        float dx = nodePos->X - actorPos->X;
        float dz = nodePos->Z - actorPos->Z;
        dir->X = dx;
        dir->Y = 0.0f;
        dir->Z = dz;
        float lenSq = (0.0f + dx * dx) + dz * dz;
        if ((lenSq >= 1.0e-25f) != 0) {
            float inv = x_1oversqrt__Ff(lenSq);
            dir->X *= inv;
            dir->Y *= inv;
            dir->Z *= inv;
        }

        float rad = *(float*)((char*)navNode + 104);
        float radSq = rad * rad;
        const vector3* actorPos2 = (const vector3*)(*(char**)(obj + 616) + 72);
        const vector3* nPos = CNavNode_Position(navNode);
        float dz2 = actorPos2->Z - nPos->Z;
        float dx2 = actorPos2->X - nPos->X;
        float distSq = dz2 * dz2 + dx2 * dx2;
        if (distSq <= radSq) {
            for (int i = 0; i < 3; ++i) {
                path[i] = path[i + 1];
            }
            path[3] = -1;
        }
        return;
    }

    vector3* dir = (vector3*)(obj + 648);
    fn_80076654(navData);
    fn_80076604(navData, targetNode);
    fn_800756FC(navData, currNode, self);
    fn_80075C0C(navData, (int*)(obj + 724), 4);

    *(int*)(obj + 720) = targetNode;

    void* navNode = CNavData_GetNode(navData, *(int*)(obj + 724));
    const vector3* nodePos = CNavNode_Position(navNode);
    const vector3* actorPos = (const vector3*)(*(char**)(obj + 616) + 72);
    float dx = nodePos->X - actorPos->X;
    float dz = nodePos->Z - actorPos->Z;
    dir->X = dx;
    dir->Y = 0.0f;
    dir->Z = dz;
    float lenSq = (0.0f + dx * dx) + dz * dz;
    if ((lenSq >= 1.0e-25f) != 0) {
        float inv = x_1oversqrt__Ff(lenSq);
        dir->X *= inv;
        dir->Y *= inv;
        dir->Z *= inv;
    }
}
