// Vexx (GJXP51) - Electricute: search for a partner
// Range: 0x801C1720 - 0x801C1AE8 (968 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80282EF0-0x80282EF4, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C1720 (324 bytes)
void DetectAndTargetPlayer__9CBlastBugFv(Electricute* self) {
    if (!m_AllCreaturesAreBrainDead__9CCreature) {
        if (self->V120()) {
            self->V121(0);
        } else {
            bool done = false;
            if (IsSet(self->partner) && PartnerOf(self)->V120()) {
                done = true;
                self->V121(0);
            }
            if (!done) {
                bool other = false;
                if (IsSet(self->target1312.actor) && HasKind8(__rf__17safe_ptrCFv(&self->target1312.actor)))
                    other = true;
                if (other)
                    fn_801D3518(&self->target1312, 0);
            }
        }
    }
}

// 0x801C1864 (644 bytes)
void AttemptToFormCircuit__9CBlastBugFv(Electricute* self) {
    if (ModeNumber(self) != 8 && ModeNumber(self) != 10) {
        ActorList* others = Electricutes(self->level);
        if (static_cast<unsigned>(size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(others)) > 1) {
            for (ActorIterator it = begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(others),
                               end = SetThickness__4CFogPc(others); it != end; ++it) {
                Electricute* other = static_cast<Electricute*>(__cl__Ct8safe_ptr1Z6CActor(&*it));
                if (other && !other->IsDead() && self != other && IsEmpty(other->partner) && ModeNumber(other) != 8 && ModeNumber(other) != 10
                    && ActorDistanceSquared(self, other) < lbl_8031EB94) {
                    linkPointer(&AddAssociatesIntermediate(self)->last, other);
                    self->V13(6, self, lbl_802A7CF0);
                    linkPointer(&self->partner, other);
                    linkPointer(&other->partner, self);
                    linkPointer(&self->lightning, FindFirstInstance__10CLightningFPC6CActor(self));
                    copyPointer(&other->lightning, &self->lightning);
                    self->leads = 1;
                    other->leads = 0;
                    other->V76(4);
                    self->V76(4);
                    break;
                }
            }
        }
    }
}
}
