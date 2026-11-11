extern "C" {
int fn_8019ECF0(void*, void*);

void fn_8019D8D8(void* self) {
    char* p = (char*)self;
    void* best1 = 0;
    int maxScore = 0;
    int count = *(int*)(p + 0x2A4);
    int score358 = fn_8019ECF0(self, *(void**)(p + 0x358));

    int i;
    void* actor;
    int flag;
    int score;

    for (i = 0; i < count; i++) {
        actor = *(void**)(p + 0x314 + i * 4);
        flag = 1;
        if (*(int*)((char*)actor + 0x288) == 0) {
            flag = 0;
        }
        if (flag != 0) {
            score = fn_8019ECF0(self, actor);
            if (best1 == 0 || score > maxScore) {
                maxScore = score;
                best1 = actor;
            }
        }
    }

    void* best2 = 0;
    int minScore = 0;

    for (i = 0; i < count; i++) {
        actor = *(void**)(p + 0x314 + i * 4);
        flag = 1;
        if (*(int*)((char*)actor + 0x288) == 0) {
            flag = 0;
        }
        if (flag != 0) {
            score = fn_8019ECF0(self, actor);
            if (best2 == 0 || score < minScore) {
                minScore = score;
                best2 = actor;
            }
        }
    }

    if (score358 >= maxScore) {
        best1 = *(void**)(p + 0x358);
    } else if (score358 < minScore) {
        best2 = *(void**)(p + 0x358);
    }

    *(void**)(p + 0x2A0) = best2;
    *(void**)(p + 0x29C) = best1;
}
}
