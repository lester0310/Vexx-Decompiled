// Vexx (GJXP51) - CNamedItemSearchTree: items sorted by their names
// INFERRED: the file name, from the class.
// Range: 0x8012ECF8 - 0x8012F758 (2656 bytes, 12 functions).
#include "game/game_allocator.hpp"
#include "game/x_memory.hpp"
#include "game/x_string.hpp"
#include "game/named_item_search_tree.hpp"

// 0x8012ECF8 (364 bytes)
void** CNamedItemSearchTree::CNode::Insert(const char* name, NameFunction nameOf, const void* data) {
    bool isFound;
    int index = FindIndex(isFound, name, nameOf, data);
    CNode* node = this;
    void** place = 0;
    int needsPlace = 0;
    if (isFound) {
        place = &node->m_items[index];
    } else {
        if (node->m_last > kCapacity - 2) {
            // Splits the full node into three with 10 items each.
            CNode* left = new CNode;
            CNode* right = new CNode;
            left->m_left = node->m_left;
            right->m_right = node->m_right;
            node->m_left = left;
            node->m_right = right;
            x_memcpy_pointer(left->m_items, node->m_items, 10 * sizeof(void*));
            x_memcpy_pointer(right->m_items, &node->m_items[20], 10 * sizeof(void*));
            x_memcpy(node->m_items, &node->m_items[10], 10 * sizeof(void*));
            left->m_last = 9;
            node->m_last = 9;
            right->m_last = 9;
            index -= 10;
            if (index <= 0) {
                node = left;
                index += 10;
            } else if (index > 10) {
                node = right;
                index -= 10;
            }
        }
        needsPlace = 1;
    }
    if (needsPlace) {
        int last = node->m_last + 1;
        place = &node->m_items[index];
        int moved = last - index;
        node->m_last = last;
        if (moved != 0) x_memcpy(place + 1, place, moved * sizeof(void*));
    }
    return place;
}

// 0x8012EE64 (604 bytes)
void* CNamedItemSearchTree::CNode::Remove(int index) {
    void* removed = m_items[index];
    int moved = m_last - index;
    if (moved > 0) x_memcpy(&m_items[index], &m_items[index + 1], moved * sizeof(void*));
    m_last--;
    if (m_last <= kHalf - 1) {
        // Takes one item from each side.
        CNode* left = m_left;
        if (left != 0) {
            void* largest;
            if (left->m_right == 0) {
                largest = left->Remove(left->m_last);
            } else {
                largest = left->m_right->RemoveLargest();
                if (left->m_right->IsEmpty()) {
                    delete left->m_right;
                    left->m_right = 0;
                }
            }
            if (m_left->IsEmpty()) {
                delete m_left;
                m_left = 0;
            }
            void** items = m_items;
            int count = ++m_last;
            if (count != 0) x_memcpy(items + 1, items, count * sizeof(void*));
            m_items[0] = largest;
        }
        CNode* right = m_right;
        if (right != 0) {
            void* smallest;
            if (right->m_left == 0) {
                smallest = right->Remove(0);
            } else {
                smallest = right->m_left->RemoveSmallest();
                if (right->m_left->IsEmpty()) {
                    delete right->m_left;
                    right->m_left = 0;
                }
            }
            if (m_right->IsEmpty()) {
                delete m_right;
                m_right = 0;
            }
            void*& place = m_items[++m_last];
            place = smallest;
        }
    }
    return removed;
}

// The inline functions of the class stand at the end of the file in retail.
#pragma implementation
#pragma interface

// 0x8012F388 (164 bytes)
inline void* CNamedItemSearchTree::CNode::RemoveLargest() {
    void* removed;
    if (m_right == 0) {
        removed = Remove(m_last);
    } else {
        removed = m_right->RemoveLargest();
        if (m_right->IsEmpty()) {
            delete m_right;
            m_right = 0;
        }
    }
    return removed;
}

// 0x8012F42C (164 bytes)
inline void* CNamedItemSearchTree::CNode::RemoveSmallest() {
    void* removed;
    if (m_left == 0) {
        removed = Remove(0);
    } else {
        removed = m_left->RemoveSmallest();
        if (m_left->IsEmpty()) {
            delete m_left;
            m_left = 0;
        }
    }
    return removed;
}

// 0x8012F4D0 (192 bytes)
// Gives the index of the item, or the index where it belongs.
inline int CNamedItemSearchTree::CNode::FindIndex(bool& isFound, const char* name, NameFunction nameOf, const void* data) const {
    int low = 0;
    int high = m_last;
    isFound = false;
    while (high >= low) {
        int middle = (high + low) / 2;
        const char* other = nameOf(m_items[middle], data);
        int order = other ? x_stricmp(name, other) : 1;
        if (order > 0) {
            low = middle + 1;
        } else if (order < 0) {
            high = middle - 1;
        } else {
            isFound = true;
            return middle;
        }
    }
    return low;
}

// 0x8012F0C0 (420 bytes)
// Gives the node with the name, or the one where it belongs. `place` is 0 if the name is not there.
CNamedItemSearchTree::CNode* CNamedItemSearchTree::CNode::Locate(const char* name, void**& place, CNode*& parent, NameFunction nameOf,
                                                                const void* data) {
    int isDone = 0;
    parent = 0;
    place = 0;
    CNode* node = this;
    while (!isDone) {
        if (node->m_last < 0) {
            isDone = 1;
        } else {
            const char* first = nameOf(node->m_items[0], data);
            if (x_stricmp(name, first) < 0) {
                if (node->m_left == 0) {
                    isDone = 1;
                } else {
                    parent = node;
                    node = node->m_left;
                }
            } else {
                const char* last = nameOf(node->m_items[node->m_last], data);
                if (x_stricmp(name, last) > 0) {
                    if (node->m_right == 0) {
                        isDone = 1;
                    } else {
                        parent = node;
                        node = node->m_right;
                    }
                } else {
                    bool isFound = false;
                    isDone = 1;
                    int index = node->FindIndex(isFound, name, nameOf, data);
                    if (isFound) place = &node->m_items[index];
                }
            }
        }
    }
    return node;
}

// 0x8012F264 (292 bytes)
void* CNamedItemSearchTree::Remove(const char* name) {
    void** place = 0;
    void* removed = 0;
    CNode* parent = 0;
    CNode* node = LocateNode(name, place, parent);
    if (place != 0) {
        removed = *place;
        node->Remove(place - node->m_items);
        if (node->IsEmpty() && parent != 0) {
            if (parent->m_left == node) {
                delete node;
                parent->m_left = 0;
            } else if (parent->m_right == node) {
                delete parent->m_right;
                parent->m_right = 0;
            }
        }
    }
    return removed;
}

// 0x8012F590 (96 bytes)
inline CNamedItemSearchTree::CNamedItemSearchTree(NameFunction nameOf, const void* data) {
    m_root = new CNode;
    m_nameOf = nameOf;
    m_data = data;
}

// 0x8012F5F0 (128 bytes)
inline CNamedItemSearchTree::~CNamedItemSearchTree() {
    delete m_root;
    m_root = 0;
}

// 0x8012F670 (132 bytes)
// Gives the place for the item. If the name was there already, it holds the old item.
inline void** CNamedItemSearchTree::Add(const char* name, bool& wasThere) {
    void** place;
    CNode* parent;
    if (name == 0) name = "";
    CNode* node = LocateNode(name, place, parent);
    wasThere = place != 0;
    if (place == 0) place = node->Insert(name, m_nameOf, m_data);
    return place;
}

// 0x8012F6F4 (52 bytes)
// Gives 0 if the name is not there.
inline void** CNamedItemSearchTree::Find(const char* name) {
    void** place = 0;
    CNode* parent;
    LocateNode(name, place, parent);
    return place;
}

// 0x8012F728 (48 bytes)
inline CNamedItemSearchTree::CNode* CNamedItemSearchTree::LocateNode(const char* name, void**& place, CNode*& parent) const {
    return m_root->Locate(name, place, parent, m_nameOf, m_data);
}

extern "C" {
// Texts of a debug function that is not in the game: it printed the tree
extern const char lbl_802701E8[] = "Less ----->";
extern const char lbl_802701F4[] = "Greater -->";
// Strings of the inline functions in x_debug.hpp, emitted by this file
extern const char lbl_80270200[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027022C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80270248[] = "Filename not saved in release builds.";
}
