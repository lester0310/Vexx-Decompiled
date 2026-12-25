
extern "C" {
extern const float lbl_8027CE24;

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void* fn_802519C4(void*, void*);
void AddPendingButtonPress__13CPlayerObjectFQ213CPlayerObject13ePlayerAction(void*, unsigned int);

struct CVector { int unk; char* begin; char* end; };

void fn_80196814(void* actor)
{
    char* p = static_cast<char*>(actor);
    unsigned int selector = 0;

    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(p + 0x530, 7) != 0)
    {
        if (*reinterpret_cast<int*>(p + 0x84C) == 0)
        {
            void* physics = *reinterpret_cast<void**>(p + 0x144);
            unsigned int type = 0;
            if (physics != 0)
                type = *reinterpret_cast<unsigned int*>(physics);
            if (type != 0x50)
                goto end;
        }

        if (*reinterpret_cast<int*>(p + 0x8AC) != 2)
        {
            CVector* vector = reinterpret_cast<CVector*>(p + 0xA4C);
            if (((unsigned int)(vector->end - vector->begin) >> 3) != 0 &&
                *reinterpret_cast<int*>(vector->begin) == 7)
            {
                fn_802519C4(vector, vector->begin);
            }
            selector = 3;
        }
    }

end:
    AddPendingButtonPress__13CPlayerObjectFQ213CPlayerObject13ePlayerAction(actor, selector);
    *reinterpret_cast<float*>(p + 0xA74) = lbl_8027CE24;
}
}
