extern "C" {
int fn_801983CC(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void HandleCreatureAttacked__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackTypeP9CCreaturei(char* self, int mode, char* actor, int flag) {
    switch (mode) {
    case 1: {
        *(int*)(self + 0x564) = mode;
        if (fn_801983CC(self) == 0) {
            void* sp = self + 0x578;
            char* target;
            if (flag == 0 || (*(int*)(actor + 0x268) & 0x100) == 0) {
                target = 0;
            } else {
                int b = 1;
                if ((*(unsigned int*)(actor + 0x34) & 0x40) == 0)
                    b = 0;
                if (b != 0)
                    target = 0;
                else
                    target = actor;
            }
            link__t8safe_ptr1Z6CActorP6CActor(sp, target);
        }
        break;
    }
    case 2:
        *(int*)(self + 0x568) = 1;
        break;
    case 3:
        *(int*)(self + 0x56c) = 1;
        break;
    }
}
}

