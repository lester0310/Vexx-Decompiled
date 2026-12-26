#ifndef GAME_ACTOR_TREE_HPP
#define GAME_ACTOR_TREE_HPP
#pragma interface
// CActorTree: the actors of a level, and two search trees for their names and their types. Class and method names are from the PS2 build;
// member names are descriptive.
#include "game/actor.hpp"
#include "game/named_item_search_tree.hpp"

inline CActorSiblings::iterator& CActorSiblings::iterator::operator++() {
    m_actor = static_cast<CActorSiblingLinks*>(m_actor)->m_next;
    return *this;
}

// CNamedTypedItemSearchTree<CActor>. The library has its functions.
class CActorSearchTree : public CNamedItemSearchTree {
public:
    typedef const char* (*ActorNameFunction)(const CActor* actor);

    CActorSearchTree(ActorNameFunction nameOf) __asm__("__ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc");
    ~CActorSearchTree();  // __dt__34CNamedTypedItemSearchTree_6CActor_Fv
    CActor** Find(const char* name) const __asm__("Find__34CNamedTypedItemSearchTree_6CActor_FPCc");
    CActor* Remove(const char* name) __asm__("Remove__34CNamedTypedItemSearchTree_6CActor_FPCc");
    CActor** Add(const char* name, bool& wasThere) __asm__("Add_pointer__20CNamedItemSearchTreeFPCcRb");

    ActorNameFunction m_actorNameOf;  // 12
};
// INFERRED: this class. The constructor of the library is called from another one in retail.
struct CActorNames : public CActorSearchTree {
    CActorNames(ActorNameFunction nameOf) : CActorSearchTree(nameOf) {}
};

// CInlineList<CActor, CActorSiblingLinks>. The library has its functions.
class CActorList : public CActorSiblings {
public:
    CActorList() {
        m_first = 0;
        m_last = 0;
        m_count = 0;
    }
    void push_back(CActor* actor) __asm__("safe_inline_list_push_back_actor");
    CActor* pop_back() __asm__("pop_back__41CInlineList_6CActor_18CActorSiblingLinks_Fv");
    iterator erase(iterator at, bool deletes) __asm__("erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb");
};

class CActorTree {
public:
    // Goes over an actor, its children and theirs, and then the next actor
    class CConstDeepIterator {
    public:
        void operator++();

        const CActor* m_actor;
    };

    // Goes over the actors with one name
    struct CNameIterator {
        CNameIterator(CActor* const* place) {
            if (place == 0)
                m_actor = 0;
            else
                m_actor = *place;
        }

        CActor* m_actor;
    };

    CActorTree();
    ~CActorTree();
    void AddActor(CActor* actor);
    void RemoveActor(CActor* actor);
    void AddActorNames(CActor* actor);
    void RemoveActorNames(CActor* actor);

    CNameIterator FirstActorByName(const char* name) const;

    CActorList m_actors;        // 0: those without a parent
    CActorNames* m_names;  // 12: the first actor of each name; m_nextOfSameName links the others
    CActorNames* m_types;  // 16: the same for the class names, with m_nextOfSameClass
};

#endif
