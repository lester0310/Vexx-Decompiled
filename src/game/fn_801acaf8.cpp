struct Pair {
    int a;
    int b;
};

extern "C" {
int fn_800D24B4(void*);
void fn_8011A0DC(void*, void*, void*);
void SetFocusActor__13CJinxedCameraFP6CActori(void* self, void* actor, void* arg3);
}

void SetFocusActor__13CJinxedCameraFP6CActori(void* self, void* actor, void* arg3) {
    if (actor != 0) {
        char* sub = (char*)self + 0x764;
        Pair p;
        p.b = fn_800D24B4(actor);
        *(Pair*)(sub + 0x24) = p;
    }
    fn_8011A0DC(self, actor, arg3);
}
