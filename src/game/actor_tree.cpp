// Vexx (GJXP51) - actor_tree
// Address: 0x80126BEC - 0x80127114, 11 functions.

extern "C" {
extern void* __nw__FUi(unsigned int);
extern void __builtin_delete(void*);
extern const char lbl_8026EE14[];

// 0x80126BEC (20 bytes): Info__9LanguagesFQ29Languages12LanguageType — mulli r0,r3,0xc; base lbl_8026EE14; add
void* Info__9LanguagesFQ29Languages12LanguageType(unsigned int index) {
    return (void*)((const char*)lbl_8026EE14 + index * 12);
}
extern void* fn_80248AA8(void*, void*);
extern void fn_80248AC8(void*, const char*);
extern const char* ClassName__6CActorCFv(const char*);

// 0x80126C00 (312 bytes): RemoveActorNames__10CActorTreeFP6CActor — unlink
// actor from both name tree (+12, chain +456) and class tree (+16, chain +460).
void RemoveActorNames__10CActorTreeFP6CActor(void* self, void* actor) {
    void* nameTree = *(void**)((char*)self + 12);
    if (actor != 0) {
        void** slot = (void**)fn_80248AA8(nameTree, *(void**)((char*)actor + 116));
        if (*slot == actor) {
            void* next = *(void**)((char*)actor + 456);
            if (next == 0) {
                fn_80248AC8(nameTree, *(const char**)((char*)actor + 116));
            } else {
                *slot = next;
            }
        } else {
            char* cur = (char*)*slot;
            for (; *(void**)(cur + 456) != 0 && *(void**)(cur + 456) != actor;
                 cur = *(char**)(cur + 456)) {
            }
            if (cur != 0) {
                *(void**)(cur + 456) = *(void**)((char*)actor + 456);
            }
        }
        *(void**)((char*)actor + 456) = 0;
    }
    void* classTree = *(void**)((char*)self + 16);
    if (actor != 0) {
        const char* cname = ClassName__6CActorCFv((const char*)actor);
        void** slot = (void**)fn_80248AA8(classTree, (void*)cname);
        if (*slot == actor) {
            void* next = *(void**)((char*)actor + 460);
            if (next == 0) {
                fn_80248AC8(classTree, ClassName__6CActorCFv((const char*)actor));
            } else {
                *slot = next;
            }
        } else {
            char* cur = (char*)*slot;
            for (; *(void**)(cur + 460) != 0 && *(void**)(cur + 460) != actor;
                 cur = *(char**)(cur + 460)) {
            }
            if (cur != 0) {
                *(void**)(cur + 460) = *(void**)((char*)actor + 460);
            }
        }
        *(void**)((char*)actor + 460) = 0;
    }
}
}

struct ActorTreeIter {
    void* node;
    void* tree;
};

struct DeepNode {
    char base[32];
    DeepNode* sibling;
    char field24[88];
    DeepNode* parent;
    DeepNode* altParent;
    DeepNode* firstChild;
    DeepNode* lastChild;
    int childCount;
};

struct DeepIterator {
    DeepNode* node;
};

static inline DeepNode* Parent(const DeepNode* n) {
    return n->parent ? n->parent : n->altParent;
}

static inline DeepNode* FirstChild(const DeepNode* n) {
    return n->childCount != 0 ? n->firstChild : 0;
}

extern "C" {
extern void erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb(void*, void*, const ActorTreeIter*, int, ...);

// 0x80126D38 (220 bytes): RemoveActor__10CActorTreeFP6CActor — walk sibling
// list starting at *(void**)self; remove matching actor via erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb.
void RemoveActor__10CActorTreeFP6CActor(void* self, void* actor) {
    int found = 0;
    // Keep the by-value erase argument separate from the current iterator.
    struct Iterators {
        ActorTreeIter arg, init, next, end, it;
    } walk;
    walk.init.node = *(void**)self;
    walk.init.tree = self;
    walk.it = walk.init;
    while (!found) {
        ActorTreeIter* end = &walk.end;
        end->tree = self;
        end->node = 0;
        int neq = 1;
        if (walk.it.node == end->node) {
            neq = 0;
        }
        if (!neq) {
            break;
        }
        if (walk.it.node == actor) {
            found = 1;
            walk.arg = walk.it;
            erase__41CInlineList_6CActor_18CActorSiblingLinks_FQ241CInlineList_6CActor_18CActorSiblingLinks_8iteratorb(&walk.next, self, &walk.arg, 0);
            walk.it = walk.next;
        } else {
            void* nextPtr = walk.it.node ? (char*)walk.it.node + 0x20 : 0;
            walk.it.node = *(void**)nextPtr;
        }
    }
}

// 0x80126E14 (152 bytes): __pp__Q210CActorTree18CConstDeepIteratorFv — advance
// deep iterator: first child if non-empty, else next sibling, else climb parent
// chain until a node with a next sibling is found.
void __pp__Q210CActorTree18CConstDeepIteratorFv(DeepIterator* self) {
    DeepNode* cur = self->node;
    DeepNode* child = FirstChild(cur);
    if (child != 0) {
        self->node = child;
        return;
    }
    DeepNode* sibling = cur->sibling;
    if (sibling != 0) {
        self->node = sibling;
        return;
    }
    DeepNode* parent = Parent(cur);
    self->node = sibling;
    while (self->node == 0 && parent != 0) {
        sibling = parent->sibling;
        if (sibling != 0) {
            self->node = sibling;
        } else {
            parent = Parent(parent);
        }
    }
}
extern void __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc(void*, void*);
extern int fn_801270EC(void*);
extern const char* fn_801270F4(const char*);

// CInlineList<CActor, CActorSiblingLinks>: the first member of CActorTree.
struct ActorList {
    void* head;
    void* tail;
    int count;
};

// 0x80126EAC (116 bytes): CActorTree::CActorTree — clear the actor list, allocate two
// 16-byte sub-objects via __nw__FUi and initialize each with __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc;
// store them at +12 and +16; return self.
void* __ct__10CActorTreeFv(void* self) {
    char* s = (char*)self;
    ActorList* list = (ActorList*)self;
    list->head = 0;
    list->tail = 0;
    list->count = 0;
    void* first = __nw__FUi(16);
    __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc(first, (void*)&fn_801270EC);
    *(void**)(s + 12) = first;
    void* second = __nw__FUi(16);
    __ct__34CNamedTypedItemSearchTree_6CActor_FPFPC6CActor_PCc(second, (void*)&fn_801270F4);
    *(void**)(s + 16) = second;
    return self;
}
extern void* pop_back__41CInlineList_6CActor_18CActorSiblingLinks_Fv(void*);
extern void fn_80248BD8(void*, int);

// 0x80126F20 (160 bytes): __dt__10CActorTreeFv — CActorTree dtor: pop and virtual-delete
// actors while self[8] != 0, delete child trees at +12 and +16, then
// conditionally __builtin_delete(self).
void __dt__10CActorTreeFv(void* self, int flags) {
    while (*(int*)((char*)self + 8) != 0) {
        char* actor = (char*)pop_back__41CInlineList_6CActor_18CActorSiblingLinks_Fv(self);
        if (actor != 0) {
            char* vt = *(char**)(actor + 608);
            short delta = *(short*)(vt + 728);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 732);
            fn(actor + delta, 3);
        }
    }
    void* c1 = *(void**)((char*)self + 12);
    if (c1 != 0) {
        fn_80248BD8(c1, 3);
    }
    void* c2 = *(void**)((char*)self + 16);
    if (c2 != 0) {
        fn_80248BD8(c2, 3);
    }
    if (flags & 1) {
        __builtin_delete(self);
    }
}
// 0x80126FC0 (32 bytes): AddActor__10CActorTreeFP6CActor — tail call to
// CInlineList<CActor,CActorSiblingLinks>::push_back (instantiated in
// actor_inlines; symfix renames the safe reference).
extern void safe_inline_list_push_back_actor(void* list, void* item);

void AddActor__10CActorTreeFP6CActor(void* self, void* actor) {
    safe_inline_list_push_back_actor(self, actor);
}
extern void** Add_pointer__20CNamedItemSearchTreeFPCcRb(void*, const char*, int*);

// 0x80126FE0 (188 bytes): AddActorNames__10CActorTreeFP6CActor — insert actor
// into name tree (+12) and class tree (+16), linking collisions at +456/+460.
void AddActorNames__10CActorTreeFP6CActor(void* self, void* actor) {
    void* nameTree = *(void**)((char*)self + 12);
    if (actor != 0) {
        const char* name = *(const char**)((char*)actor + 116);
        int existed = 0;
        void** slot = Add_pointer__20CNamedItemSearchTreeFPCcRb(
            nameTree, name, &existed);
        if (existed != 0) {
            *(void**)((char*)actor + 456) = *slot;
            *slot = actor;
        } else {
            *slot = actor;
            *(void**)((char*)actor + 456) = 0;
        }
    }
    void* classTree = *(void**)((char*)self + 16);
    if (actor != 0) {
        int existed = 0;
        const char* cname = ClassName__6CActorCFv((const char*)actor);
        void** slot = Add_pointer__20CNamedItemSearchTreeFPCcRb(classTree, cname, &existed);
        if (existed != 0) {
            *(void**)((char*)actor + 460) = *slot;
            *slot = actor;
        } else {
            *slot = actor;
            *(void**)((char*)actor + 460) = 0;
        }
    }
}

// 0x8012709C (80 bytes): FirstActorByName__10CActorTreeCFPCc — search via
// fn_80248AA8(((void**)arg2)[3], arg3); store the found actor's first word
// (result[0], or 0 when not found) at self[0]; returns self.
void* FirstActorByName__10CActorTreeCFPCc(void* self, void* arg2, void* arg3) {
    void* result = fn_80248AA8(((void**)arg2)[3], arg3);
    if (result == 0) {
        ((void**)self)[0] = 0;
    } else {
        ((void**)self)[0] = ((void**)result)[0];
    }
    return self;
}

// 0x801270EC (8 bytes): fn_801270EC — lwz r3, 0x74(r3)
int fn_801270EC(void* self) {
    return *(int*)((char*)self + 0x74);
}
// 0x801270F4 (32 bytes): fn_801270F4
extern "C" const char* ClassName__6CActorCFv(const char* self);

const char* fn_801270F4(const char* self) {
    return ClassName__6CActorCFv(self);
}
}
