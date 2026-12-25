extern "C" {
void* Player__6CLevelCFi(void*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
void BounceAndDamage__9CCreatureFR6CActor(void*, void*);
void fn_801B4AB0(void* self);
}

void fn_801B4AB0(void* self) {
    void* level = *(void**)((char*)self + 0x58);
    void* player = Player__6CLevelCFi(level, 0);
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);

    level = *(void**)((char*)self + 0x58);
    player = Player__6CLevelCFi(level, 0);
    BounceAndDamage__9CCreatureFR6CActor(self, player);

    level = *(void**)((char*)self + 0x58);
    player = Player__6CLevelCFi(level, 0);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);
}
