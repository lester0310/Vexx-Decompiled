#include "game/stl_containers.hpp"

extern "C" {
bool fn_0x8022108C(const x_std::list<int>* self) { return self->count == 0; }

void fn_8022109C(x_std::list<Owned<Holder> >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* fn_80221168(ListHeader* self) { return self->init(); }

void fn_802211A0(x_std::list<NameValue >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* fn_8022126C(ListHeader* self) { return self->init(); }

x_std::list<int>::iterator fn_802212A4(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator fn_802212B4(x_std::list<int>* self) { return self->end(); }

x_std::list<Owned<Holder> >::iterator fn_802212C0(x_std::list<Owned<Holder> >* self, x_std::list<Owned<Holder> >::iterator position) {
    return self->eraseLink(position.position);
}

void fn_80221370(Row* rows, const Vec3& a, const Vec3& b, const Vec3& c) {
    rows[0].x = a.x;
    rows[0].y = a.y;
    rows[0].z = a.z;
    rows[1].x = b.x;
    rows[1].y = b.y;
    rows[1].z = b.z;
    rows[2].x = c.x;
    rows[2].y = c.y;
    rows[2].z = c.z;
}
}
