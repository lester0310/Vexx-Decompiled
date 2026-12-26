// Vexx (GJXP51) - CActorTree: the actors of a level, with two search trees for their names and types
// Range: 0x80126C00 - 0x80127114 (1300 bytes, 10 functions). Owns .rodata 0x8026EEE4-0x8026EFB8.
#include "game/actor_tree.hpp"

// The two orders of the search trees. INFERRED: the names.
struct ByName {
    static const char* Of(const CActor* actor) { return actor->m_name; }
    static CActor*& Next(CActor* actor) { return actor->m_nextOfSameName; }
};
struct ByType {
    static const char* Of(const CActor* actor) { return actor->ClassName(); }
    static CActor*& Next(CActor* actor) { return actor->m_nextOfSameClass; }
};

template <class Order>
static inline void RemoveFrom(CActorSearchTree* tree, CActor* actor, const Order&) {
    if (actor != 0) {
        CActor** place = tree->Find(Order::Of(actor));
        if (*place == actor) {
            CActor* next = Order::Next(actor);
            if (next == 0) {
                tree->Remove(Order::Of(actor));
            } else {
                *place = next;
            }
        } else {
            CActor* at = *place;
            while (Order::Next(at) != 0 && Order::Next(at) != actor) at = Order::Next(at);
            if (at != 0) Order::Next(at) = Order::Next(actor);
        }
        Order::Next(actor) = 0;
    }
}

template <class Order>
static inline void AddTo(CActorSearchTree* tree, CActor* actor, const Order&) {
    if (actor != 0) {
        bool wasThere = false;
        CActor** place = tree->Add(Order::Of(actor), wasThere);
        if (wasThere) {
            Order::Next(actor) = *place;
            *place = actor;
        } else {
            *place = actor;
            Order::Next(actor) = 0;
        }
    }
}

// 0x80126C00 (312 bytes)
void CActorTree::RemoveActorNames(CActor* actor) {
    RemoveFrom(m_names, actor, ByName());
    RemoveFrom(m_types, actor, ByType());
}

extern "C" void erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb(
    CActorSiblings::iterator* next, CActorList* list, const CActorSiblings::iterator* at, ...);

// INFERRED: that the iterators of RemoveActor stand in one struct. Only this gives their order on the stack in retail; ordinary variables give
// the same code with two of them the other way round.
struct CWalk {
    CWalk() {}
    CActorSiblings::iterator erased, first, next, end, it;
};

// 0x80126D38 (220 bytes)
void CActorTree::RemoveActor(CActor* actor) {
    int isFound = 0;
    CWalk walk;
    walk.first.m_actor = m_actors.m_first;
    walk.first.m_siblings = &m_actors;
    walk.it = walk.first;
    while (!isFound) {
        CActorSiblings::iterator* end = &walk.end;
        end->m_siblings = &m_actors;
        end->m_actor = 0;
        if (!(walk.it != *end)) break;
        if (walk.it.m_actor == actor) {
            isFound = 1;
            walk.erased = walk.it;
            erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb(&walk.next, &m_actors, &walk.erased,
                                                                                                                       0);
            walk.it = walk.next;
        } else {
            ++walk.it;
        }
    }
}

static inline const CActor* ParentOf(const CActor* actor) { return actor->m_parent ? actor->m_parent : actor->m_administrativeParent; }
static inline const CActor* FirstChildOf(const CActor* actor) { return actor->m_children.m_count != 0 ? actor->m_children.m_first : 0; }

// 0x80126E14 (152 bytes)
void CActorTree::CConstDeepIterator::operator++() {
    const CActor* actor = m_actor;
    const CActor* child = FirstChildOf(actor);
    if (child != 0) {
        m_actor = child;
        return;
    }
    const CActor* sibling = actor->CActorSiblingLinks::m_next;
    if (sibling != 0) {
        m_actor = sibling;
        return;
    }
    const CActor* parent = ParentOf(actor);
    m_actor = sibling;
    while (m_actor == 0 && parent != 0) {
        sibling = parent->CActorSiblingLinks::m_next;
        if (sibling != 0) {
            m_actor = sibling;
        } else {
            parent = ParentOf(parent);
        }
    }
}

const char* NameOfActor(const CActor* actor);
const char* TypeOfActor(const CActor* actor);

// 0x80126EAC (116 bytes)
CActorTree::CActorTree() {
    m_names = new CActorNames(NameOfActor);
    m_types = new CActorNames(TypeOfActor);
}

// 0x80126F20 (160 bytes)
CActorTree::~CActorTree() {
    while (m_actors.m_count != 0) delete m_actors.pop_back();
    delete m_names;
    delete m_types;
}

// 0x80126FC0 (32 bytes)
void CActorTree::AddActor(CActor* actor) { m_actors.push_back(actor); }

// 0x80126FE0 (188 bytes)
void CActorTree::AddActorNames(CActor* actor) {
    AddTo(m_names, actor, ByName());
    AddTo(m_types, actor, ByType());
}

// 0x8012709C (80 bytes)
CActorTree::CNameIterator CActorTree::FirstActorByName(const char* name) const {
    return CNameIterator(m_names->Find(name));
}

// 0x801270EC (8 bytes)
const char* NameOfActor(const CActor* actor) { return actor->m_name; }

// 0x801270F4 (32 bytes)
const char* TypeOfActor(const CActor* actor) { return actor->ClassName(); }

extern "C" {
// Texts of a debug function that is not in the game: it printed the tree
extern const char lbl_8026EEE4[] = "  '%s': [%i actors]\n";
extern const char lbl_8026EEFC[] = "      %s\n";
extern const char lbl_8026EF08[] = "       %s\n";
extern const char lbl_8026EF14[] = "%s\n";
extern const char lbl_8026EF18[] = " Actors by name:";
extern const char lbl_8026EF2C[] = " Actors by type:";
extern const char lbl_8026EF40[] = "Actors:";
// Strings of the inline functions in x_debug.hpp, emitted by this file
extern const char lbl_8026EF48[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026EF70[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026EF9C[] = "OS HALTED in DebugHalt()\n";
}
