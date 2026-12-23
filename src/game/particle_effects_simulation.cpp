// Vexx (GJXP51) - members of the lists of GC_DVD: open files and asynchronous requests
// Range: 0x80220E60 - 0x8022108C
// The unit's name is an early guess and wrong; the lists are declared in GC_DVD.hpp.
#include "game/stl_containers.hpp"

// Pointer to an object that belongs to the holder. A copy takes the object over.
struct OwnedFile {
    mutable Holder* object;
    Holder* release() const {
        Holder* value = object;
        object = 0;
        return value;
    }
    OwnedFile(const OwnedFile& other) : object(other.release()) {}
};
// Asynchronous read: file name, callback, its argument, offset and size.
struct ReadRequest {
    NameText filename;
    void (*callback)(const void*, unsigned int, void*);
    void* userData;
    int offset;
    int bytes;
};

typedef x_std::list<OwnedFile> FileList;
typedef x_std::list<ReadRequest> RequestList;

extern "C" {
// Result check of the disc reads, empty in this build
void fn_80220E60(const int&) {}

void fn_80220E64(FileList* self, const OwnedFile& value) { self->push_back(value); }

FileList::iterator fn_80220EFC(FileList* self) { return FileList::iterator(self->root.previous); }

// Written out, because the inline push_back() orders the new links after the copy.
void fn_80220F0C(RequestList* self, const ReadRequest& value) {
    RequestList::node* entry = RequestList::newNode();
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) ReadRequest(value);
    RequestList::link* position = &self->root;
    RequestList::link* previous = position->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    position->previous = &entry->links;
    entry->links.next = position;
    ++self->count;
}

RequestList::iterator fn_80220FC0(RequestList* self) { return self->begin(); }

RequestList::iterator fn_80220FD0(RequestList* self, RequestList::iterator position) {
    return self->eraseLink(position.position);
}

RequestList::iterator fn_80221080(RequestList* self) { return self->end(); }
}
