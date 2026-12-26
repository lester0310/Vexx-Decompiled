#include "game/stl_containers.hpp"

extern "C" {
bool empty__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__CFv(const x_std::list<int>* self) { return self->count == 0; }

void __dt__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv(x_std::list<Owned<Holder> >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FRCQ25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile__(ListHeader* self) { return self->init(); }

void __dt__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv(x_std::list<NameValue >* self, int flags) {
    self->clear();
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

ListHeader* __ct__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FRCQ25x_std26allocator_13CAsyncRequest_(ListHeader* self) { return self->init(); }

x_std::list<int>::iterator begin__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv(x_std::list<int>* self) { return self->begin(); }

x_std::list<int>::iterator end__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv(x_std::list<int>* self) { return self->end(); }

x_std::list<Owned<Holder> >::iterator erase__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FQ35x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___8iterator(x_std::list<Owned<Holder> >* self, x_std::list<Owned<Holder> >::iterator position) {
    return self->eraseLink(position.position);
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void SetColumns__7matrix4FRC7vector3RC7vector3RC7vector3(Row* rows, const Vec3& a, const Vec3& b, const Vec3& c) {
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
