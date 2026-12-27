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
// Name INFERRED (not recovered): describes what the code does.
void CheckDVDResult__FRCi(const int&) {}

void push_back__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FRCQ25x_std26owner_ptr_13CBufferedFile_(FileList* self, const OwnedFile& value) { self->push_back(value); }

FileList::iterator rbegin__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv(FileList* self) { return FileList::iterator(self->root.previous); }

// Written out, because the inline push_back() orders the new links after the copy.
void push_back__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FRC13CAsyncRequest(RequestList* self, const ReadRequest& value) {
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

RequestList::iterator begin__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv(RequestList* self) { return self->begin(); }

RequestList::iterator erase__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FQ35x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__8iterator(RequestList* self, RequestList::iterator position) {
    return self->eraseLink(position.position);
}

RequestList::iterator end__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv(RequestList* self) { return self->end(); }
}
