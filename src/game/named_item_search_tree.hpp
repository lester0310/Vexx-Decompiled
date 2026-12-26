#ifndef GAME_NAMED_ITEM_SEARCH_TREE_HPP
#define GAME_NAMED_ITEM_SEARCH_TREE_HPP
#pragma interface
// CNamedItemSearchTree: items sorted by their names, in a tree of nodes with up to 30 items each. It does not own the items.
// Class, method and argument types are from the PS2 build; member names are descriptive. Include it after CGameClassAllocator.

class CNamedItemSearchTree {
public:
    typedef const char* (*NameFunction)(void* item, const void* data);

    // Everything in the left node comes before the items, everything in the right one after them.
    class CNode : public CGameClassAllocator {
    public:
        enum { kCapacity = 30, kHalf = kCapacity / 2 };

        CNode() : m_last(-1), m_left(0), m_right(0) {}
        ~CNode() {
            delete m_left;
            delete m_right;
        }
        // Gives the place of the item with the name; makes one if there is none
        void** Insert(const char* name, NameFunction nameOf, const void* data);
        void* Remove(int index);
        void* RemoveLargest();
        void* RemoveSmallest();
        CNode* Locate(const char* name, void**& place, CNode*& parent, NameFunction nameOf, const void* data);
        int FindIndex(bool& isFound, const char* name, NameFunction nameOf, const void* data) const;
        bool IsEmpty() const { return m_last < 0; }

        void* m_items[kCapacity];  // 4: the class allocator takes the first word
        int m_last;                // 124: the index of the last item, or -1
        CNode* m_left;             // 128
        CNode* m_right;            // 132
    };

    CNamedItemSearchTree(NameFunction nameOf, const void* data);
    ~CNamedItemSearchTree();
    void** Add(const char* name, bool& wasThere);
    void* Remove(const char* name);
    void** Find(const char* name);
    CNode* LocateNode(const char* name, void**& place, CNode*& parent) const;

    CNode* m_root;          // 0
    NameFunction m_nameOf;  // 4
    const void* m_data;     // 8: for m_nameOf
};

#endif
