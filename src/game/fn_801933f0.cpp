extern "C" {
void SetJoystick__6CActorFRC9CJoystick(void*, void*);
void SetJoystickNumber__6CActorFi(void*, int);

struct Node {
    int a;
    int b;
};

void fn_801933F0(char* self, int val) {
    int v = val;
    char* s = self;
    Node arr[3];
    Node* p = arr;
    p->b = v;
    SetJoystick__6CActorFRC9CJoystick(s, p);
    arr[1].b = v;
    *(Node*)(s + 0x554) = arr[1];
    SetJoystickNumber__6CActorFi(s, v + 1);
    arr[2].b = v;
}
}
