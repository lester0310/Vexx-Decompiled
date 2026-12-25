extern "C" {
extern const float lbl_802815D8;
extern void* lbl_802BA9B8;

void* __nw__FUi(unsigned int);
void __ct__9CCreatureFPCcPCcPCc(void*, void*, void*, void*);

void* Make__Q26Bosses6CMummyFPCcPCcPCc(void* arg1, void* arg2, void* arg3) {
    char* obj = (char*)__nw__FUi(1440);
    __ct__9CCreatureFPCcPCcPCc(obj, arg1, arg2, arg3);

    obj[947] = 1;
    *(void**)(obj + 608) = &lbl_802BA9B8;
    *(float*)(obj + 1424) = lbl_802815D8;

    *(int*)(obj + 1408) = 0;
    *(int*)(obj + 1412) = 0;
    obj[946] = 0;
    *(int*)(obj + 1416) = 0;
    *(int*)(obj + 1420) = 0;
    *(int*)(obj + 1432) = 0;
    *(int*)(obj + 1428) = 0;

    return obj;
}
}
