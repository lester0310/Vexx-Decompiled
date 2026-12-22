#ifndef GAME_X_TREE_HPP
#define GAME_X_TREE_HPP

// The x_std red-black tree (under x_std::map) as an inline template (see x_vector.hpp for the convention).
// Links that lead nowhere point to `nil`, a node inside the tree.
#include "game/x_vector.hpp"

// Storage of an object that is constructed in place.
namespace x_std { class InPlace; }
inline void* operator new(unsigned int, x_std::InPlace* place) { return place; }

namespace x_std {
enum { kBlack = 0, kRed = 1 };

struct tree_allocator {
    char unused;
};

// CStringHash: the key of every tree here.
struct StringHash {
    unsigned int value;
    bool operator==(const StringHash& other) const { return value == other.value; }
    bool operator<(const StringHash& other) const { return value < other.value; }
};

struct less_key {
    bool operator()(const StringHash& left, const StringHash& right) const { return left < right; }
};

// Value: has a member `key`, a StringHash.
template <class Value> struct tree {
    struct node {
        node* left;
        node* right;                // 4
        node* parent;               // 8
        Value value;                // 12
        int color;
        ~node() { value.~Value(); }
        node(const Value& source) : left(0), right(0), parent(0), value(source), color(kBlack) {}
    };
    // The nil node: a node without a constructed value.
    struct nil_node {
        int words[sizeof(node) / 4];
        nil_node() {}
        void blacken() { reinterpret_cast<node*>(this)->color = kBlack; }
    };
    // A position without a copy constructor of its own: lookups build one before the iterator.
    struct iterator;
    struct cursor {
        node* position;
        tree* owner;
        cursor(node* position_, tree* owner_) : position(position_), owner(owner_) {}
        inline cursor& operator=(const iterator& other);
        cursor& operator++() {
            if (position->right != owner->nil) {
                position = position->right;
                while (position->left != owner->nil)
                    position = position->left;
            } else {
                node* above = position->parent;
                while (above != owner->nil && position == above->right) {
                    position = above;
                    above = above->parent;
                }
                position = above;
            }
            return *this;
        }
        cursor& operator--() {
            if (position == owner->past.position) {
                position = owner->last.position;
            } else if (position->left != owner->nil) {
                position = position->left;
                while (position->right != owner->nil)
                    position = position->right;
            } else {
                node* above = position->parent;
                while (above != owner->nil && position == above->left) {
                    position = above;
                    above = above->parent;
                }
                position = above;
            }
            return *this;
        }
    };
    struct outer_iterator;
    struct iterator {
        node* position;
        tree* owner;
        iterator() : position(0), owner(0) {}
        iterator(node* position_, tree* owner_) : position(position_), owner(owner_) {}
        iterator(const iterator& other) : position(other.position), owner(other.owner) {}
        inline iterator(const outer_iterator& other);
        iterator& operator=(const cursor& other) {
            position = other.position;
            owner = other.owner;
            return *this;
        }
        bool operator==(const iterator& other) const { return position == other.position; }
        bool operator!=(const iterator& other) const { return position != other.position; }
        iterator& operator++() {
            if (position->right != owner->nil) {
                position = position->right;
                while (position->left != owner->nil)
                    position = position->left;
            } else {
                node* above = position->parent;
                while (above != owner->nil && position == above->right) {
                    position = above;
                    above = above->parent;
                }
                position = above;
            }
            return *this;
        }
        iterator& operator--() {
            if (position == owner->past.position) {
                position = owner->last.position;
            } else if (position->left != owner->nil) {
                position = position->left;
                while (position->right != owner->nil)
                    position = position->right;
            } else {
                node* above = position->parent;
                while (above != owner->nil && position == above->left) {
                    position = above;
                    above = above->parent;
                }
                position = above;
            }
            return *this;
        }
    };

    // The iterator of the map around the tree.
    struct outer_iterator {
        node* position;
        tree* owner;
        outer_iterator(const iterator& other) : position(other.position), owner(other.owner) {}
        outer_iterator(const outer_iterator& other) : position(other.position), owner(other.owner) {}
    };

    tree_allocator alloc;
    less_key less;
    node* root;                     // 4
    node* nil;                      // 8
    nil_node nilNode;               // 12
    iterator first, past, last;
    unsigned int count;

    tree(const tree_allocator& source) : alloc(source), less(less_key()) {
        nil = reinterpret_cast<node*>(&nilNode);
        count = 0;
        nilNode.blacken();
        nil->left = 0;
        nil->right = 0;
        nil->parent = nil;
        first.owner = this;
        root = nil;
        first.position = nil;
        past = first;
        last = past;
    }

    inline const iterator& begin() const { return first; }
    inline const iterator& end() const { return past; }

    inline void rotateLeft(node* low) {
        node* high = low->right;
        low->right = high->left;
        if (high->left != nil)
            high->left->parent = low;
        high->parent = low->parent;
        if (low->parent == nil)
            root = high;
        else if (low == low->parent->left)
            low->parent->left = high;
        else
            low->parent->right = high;
        high->left = low;
        low->parent = high;
    }
    inline void rotateRight(node* low) {
        node* high = low->left;
        low->left = high->right;
        if (high->right != nil)
            high->right->parent = low;
        high->parent = low->parent;
        if (low->parent == nil)
            root = high;
        else if (low == low->parent->right)
            low->parent->right = high;
        else
            low->parent->left = high;
        high->right = low;
        low->parent = high;
    }

    // Restores the black heights after a black node was unlinked above `at`.
    inline void balanceErase(node* at) {
        while (at != root && at->color == kBlack) {
            if (at == at->parent->left) {
                node* other = at->parent->right;
                if (other->color == kRed) {
                    other->color = kBlack;
                    at->parent->color = kRed;
                    rotateLeft(at->parent);
                    other = at->parent->right;
                }
                if (other->left->color == kBlack && other->right->color == kBlack) {
                    other->color = kRed;
                    at = at->parent;
                } else {
                    if (other->right->color == kBlack) {
                        other->left->color = kBlack;
                        other->color = kRed;
                        rotateRight(other);
                        other = at->parent->right;
                    }
                    other->color = at->parent->color;
                    at->parent->color = kBlack;
                    other->right->color = kBlack;
                    rotateLeft(at->parent);
                    at = root;
                }
            } else {
                node* other = at->parent->left;
                if (other->color == kRed) {
                    other->color = kBlack;
                    at->parent->color = kRed;
                    rotateRight(at->parent);
                    other = at->parent->left;
                }
                if (other->right->color == kBlack && other->left->color == kBlack) {
                    other->color = kRed;
                    at = at->parent;
                } else {
                    if (other->left->color == kBlack) {
                        other->right->color = kBlack;
                        other->color = kRed;
                        rotateLeft(other);
                        other = at->parent->left;
                    }
                    other->color = at->parent->color;
                    at->parent->color = kBlack;
                    other->left->color = kBlack;
                    rotateRight(at->parent);
                    at = root;
                }
            }
        }
        at->color = kBlack;
    }

    static inline void swapColors(int& one, int& other) {
        int held = one;
        one = other;
        other = held;
    }

    // Takes `at` out of the tree and returns it. `next` gets its successor.
    template <void (*balance)(tree*, node*)> inline node* unlink(node*& at, node*& next) {
        node* removed = at;
        node* child;
        cursor it(removed, this);
        ++it;
        next = it.position;
        if (removed->left == nil) {
            child = removed->right;
        } else if (removed->right == nil) {
            child = removed->left;
        } else {
            node* low = removed->right;
            while (low->left != nil)
                low = low->left;
            removed = low;
            child = removed->right;
        }
        if (removed != at) {
            at->left->parent = removed;
            removed->left = at->left;
            if (removed == at->right) {
                child->parent = removed;
            } else {
                child->parent = removed->parent;
                removed->parent->left = child;
                removed->right = at->right;
                at->right->parent = removed;
            }
            if (root == at)
                root = removed;
            else if (at->parent->left == at)
                at->parent->left = removed;
            else
                at->parent->right = removed;
            removed->parent = at->parent;
            swapColors(removed->color, at->color);
            removed = at;
        } else {
            child->parent = removed->parent;
            if (root == at)
                root = child;
            else if (at->parent->left == at)
                at->parent->left = child;
            else
                at->parent->right = child;
        }
        if (removed == first.position) {
            it.position = next;
            it.owner = this;
            first = it;
        }
        if (removed == last.position)
            --last;
        if (removed->color == kBlack)
            balance(this, child);
        return removed;
    }

    template <node* (*take)(tree*, node*&, node*&)> inline iterator erase(const iterator& position) {
        if (past == position)
            return past;
        node* at = position.position;
        if (at == nil)
            return past;
        node* next;
        node* removed = take(this, at, next);
        removed->~node();
        deallocate(removed);
        --count;
        return iterator(next, this);
    }

    // The node with `key`, or the leaf that a new node with `key` goes under.
    inline iterator findNearest(const StringHash& key, bool& exists) {
        exists = false;
        if (root == nil)
            return past;
        node* at = root;
        node* below = at;
        for (;;) {
            const StringHash& have = at->value.key;
            if (have == key) {
                exists = true;
                break;
            }
            if (less(key, have))
                below = below->left;
            else
                below = below->right;
            if (below == nil)
                break;
            at = below;
        }
        cursor found(at, this);
        return iterator(found.position, found.owner);
    }
    // The same lookup as part of insert.
    inline iterator lookUpNearest(const StringHash& key, bool& exists) {
        exists = false;
        if (root == nil)
            return past;
        node* at = root;
        node* below = at;
        for (;;) {
            const StringHash& have = at->value.key;
            if (have == key) {
                exists = true;
                break;
            }
            if (less(key, have))
                below = below->left;
            else
                below = below->right;
            if (below == nil)
                break;
            at = below;
        }
        iterator found(at, this);
        return found;
    }
    inline iterator find(const StringHash& key) {
        node* at = root;
        while (at != nil) {
            if (at->value.key == key)
                break;
            if (key < at->value.key)
                at = at->left;
            else
                at = at->right;
        }
        cursor found(at, this);
        return iterator(found.position, found.owner);
    }
    inline iterator lookUp(const StringHash& key) {
        node* at = root;
        while (at != nil) {
            if (at->value.key == key)
                break;
            if (key < at->value.key)
                at = at->left;
            else
                at = at->right;
        }
        iterator found(at, this);
        return found;
    }
};

template <class Value> inline tree<Value>::cursor& tree<Value>::cursor::operator=(const iterator& other) {
    position = other.position;
    owner = other.owner;
    return *this;
}
template <class Value>
inline tree<Value>::iterator::iterator(const outer_iterator& other) : position(other.position), owner(other.owner) {}
}

// Members that call other out-of-line members of the same tree. Retail holds one set per tree type.
#define DEFINE_TREE_UNLINK(Tree, unlinkNode, balance) \
Tree::node* unlinkNode(Tree* self, Tree::node*& at, Tree::node*& next) { return self->unlink<balance>(at, next); }

// Links `entry` in below `above`, or where its key belongs, and restores the red-black rules.
// Key: how the parent's key is taken, by value or by reference.
#define DEFINE_TREE_INSERT(Tree, Key, insert) \
void insert(Tree* self, Tree::node* entry, Tree::node* above) { \
    if (!above) { \
        Tree::iterator where; \
        bool exists = false; \
        const Tree::iterator& nearest = self->lookUpNearest(entry->value.key, exists); \
        where = nearest; \
        above = where.position; \
    } \
    entry->color = x_std::kRed; \
    entry->left = self->nil; \
    entry->right = self->nil; \
    entry->parent = above; \
    if (above != self->nil) { \
        Key aboveKey = above->value.key; \
        if (entry->value.key < aboveKey) { \
            above->left = entry; \
            if (above == self->first.position) \
                self->first.position = entry; \
        } else { \
            above->right = entry; \
            if (self->last.position->value.key < entry->value.key) \
                self->last.position = entry; \
        } \
    } else { \
        self->root = entry; \
        self->first.position = entry; \
        self->last.position = entry; \
    } \
    while (entry != self->root && entry->parent->color == x_std::kRed) { \
        if (entry->parent == entry->parent->parent->left) { \
            Tree::node* other = entry->parent->parent->right; \
            if (other->color == x_std::kRed) { \
                entry->parent->color = x_std::kBlack; \
                other->color = x_std::kBlack; \
                entry->parent->parent->color = x_std::kRed; \
                entry = entry->parent->parent; \
            } else { \
                if (entry == entry->parent->right) { \
                    entry = entry->parent; \
                    self->rotateLeft(entry); \
                } \
                entry->parent->color = x_std::kBlack; \
                entry->parent->parent->color = x_std::kRed; \
                self->rotateRight(entry->parent->parent); \
            } \
        } else { \
            Tree::node* other = entry->parent->parent->left; \
            if (other->color == x_std::kRed) { \
                entry->parent->color = x_std::kBlack; \
                other->color = x_std::kBlack; \
                entry->parent->parent->color = x_std::kRed; \
                entry = entry->parent->parent; \
            } else { \
                if (entry == entry->parent->left) { \
                    entry = entry->parent; \
                    self->rotateRight(entry); \
                } \
                entry->parent->color = x_std::kBlack; \
                entry->parent->parent->color = x_std::kRed; \
                self->rotateLeft(entry->parent->parent); \
            } \
        } \
    } \
    self->root->color = x_std::kBlack; \
}

#define DEFINE_TREE_ERASE(Tree, eraseAt, unlinkNode) \
Tree::iterator eraseAt(Tree* self, Tree::iterator position) { return self->erase<unlinkNode>(position); }

#define TREE_CLEAR(Tree, erase) \
    Tree::iterator unusedIterator; \
    while (self->past != self->first) \
        erase(self, self->first); \
    self->last = self->first;

#define DEFINE_TREE_CLEAR(Tree, clear, erase) \
void clear(Tree* self) { TREE_CLEAR(Tree, erase) }

#define DEFINE_TREE_DESTROY(Tree, destroy, erase) \
void destroy(Tree* self, int flags) { \
    if (self->count != 0) { \
        TREE_CLEAR(Tree, erase) \
    } \
    if (flags & 1) \
        __builtin_delete(self); \
}

#endif
