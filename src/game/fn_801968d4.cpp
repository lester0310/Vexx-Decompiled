extern "C" {
extern const float lbl_8027CE28[20];

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void fn_801978E4(void*, unsigned int);

void fn_801968D4(void* actor)
{
    char* p = static_cast<char*>(actor);
    *reinterpret_cast<float*>(p + 0xA60) = lbl_8027CE28[0];

    unsigned int selector = 1;
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 7) != 0 &&
        *reinterpret_cast<int*>(p + 0x84C) != 0 &&
        *reinterpret_cast<int*>(p + 0x8AC) != 2)
    {
        selector = 2;
    }

    fn_801978E4(actor, selector);
}
}
