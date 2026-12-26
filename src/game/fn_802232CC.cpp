// Vexx (GJXP51) - x_std::list::push_back for a file request that owns its name
// Range: 0x802232CC - 0x8022339C
#include "game/stl_containers.hpp"

// Owner of one object, which a copy takes over.
template <class T> struct auto_ptr {
    mutable T* object;
    T* release() const {
        T* released = object;
        object = 0;
        return released;
    }
    auto_ptr(const auto_ptr& other) : object(other.release()) {}
};

// Filled in at 0x8004535C. The names are guesses.
struct FileRequest {
    auto_ptr<Text> name;
    void* file;                     // 4
    int size;                       // 8
    int unknown12;
    int unknown16;
    int unknown20;
    void* data;                     // 24
    unsigned int nameHash;          // 28: x_crc32 of the name
};

extern "C" void push_back__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FRC7TF_FILE(x_std::list<FileRequest>* self, const FileRequest& value) {
    typedef x_std::list<FileRequest> List;
    List::node* entry = self->newNode();
    ::new (reinterpret_cast<x_std_PlacementNewDummy*>(&entry->value)) FileRequest(value);
    List::link* position = &self->root;
    List::link* previous = position->previous;
    previous->next = &entry->links;
    entry->links.previous = previous;
    position->previous = &entry->links;
    entry->links.next = position;
    ++self->count;
}
