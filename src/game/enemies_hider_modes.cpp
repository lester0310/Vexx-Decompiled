// Vexx (GJXP51) - Enemy that hides: creation and modes
// Range: 0x801DFE1C - 0x801E0134 (792 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x80286098-0x802860B0, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DFE1C (56 bytes)
void Setup__6CSliphFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->flags68 |= 4096;
}

// 0x801DFE54 (204 bytes)
void HandleAllResourcesLoaded__6CSliphFP9CGeometry(Creature* self, int a) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, a);
    self->flags68 |= 0x100000;
    Bounds* bounds = reinterpret_cast<Bounded*>(self)->bounds;
    if (bounds)
        bounds->scale *= 1.1f;
    RefreshCollisionGeometry__6CActorFv(self);
    self->V76(19);
    fn_800D62B8(self, 5, HeadTrackCallBack__6CSliphFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 12, HeadTrackCallBack__6CSliphFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
}

// 0x801DFF20 (184 bytes)
HiderTable* Make__6CSliphFPCcPCcPCc(int type, int name, int file) {
    return ConstructHider(static_cast<HiderTable*>(operator new(sizeof(HiderTable))), type, name, file);
}

// 0x801DFFD8 (104 bytes)
int ParseProperty__6CSliphFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__6CSliph))
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801E0040 (8 bytes)
int BounceAndDamagePlayerOnCollision__6CSliphCFv() {
    return 0;
}

// 0x801E0048 (96 bytes)
void EnterStunnedOrNextBestMode__6CSliphFv(Creature* self) {
    self->V76(0);
    self->V76(21);
}

// 0x801E00A8 (140 bytes)
void AdvanceIdleMode__6CSliphFf(Creature* self) {
    if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self))) {
        self->V132();
    } else if (self->countdown.expired) {
        self->V76(21);
    }
}
}
