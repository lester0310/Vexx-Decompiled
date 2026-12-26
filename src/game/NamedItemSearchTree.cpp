// Vexx (GJXP51) - named_item_search_tree
// INFERRED: the file name, from the class.
// Address: 0x8012ECF8 - 0x8012F758, 12 functions.

extern "C" {
extern void __builtin_delete(void*);
extern int x_stricmp__FPCcT0(const char*, const char*);
extern void* x_memcpy_pointer(void*, void*, int);
extern void* __nw__19CGameClassAllocatorUi(unsigned int);
extern void __dl__19CGameClassAllocatorPv(void*);
extern int x_memcpy__FPvPCvi(void*, const void*, int);
extern int FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
    void*, int*, const char*, const char* (*)(void*, const void*), const void*);

// 0x8012ECF8 (364 bytes): Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv
void* Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv(
        void* selfPtr, const char* key, void* getName, void* userData) {
    int found;
    int idx = FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
        selfPtr, &found, key, (const char* (*)(void*, const void*))getName, userData);
    char* self = (char*)selfPtr;
    void* slot = 0;
    int needInsert = 0;
    if (found != 0) {
        slot = self + (idx * 4 + 4);
    } else {
        if (*(int*)(self + 0x7c) > 0x1c) {
            char* left = (char*)__nw__19CGameClassAllocatorUi(0x88);
            *(int*)(left + 0x7c) = -1;
            *(void**)(left + 0x80) = 0;
            *(void**)(left + 0x84) = 0;
            char* right = (char*)__nw__19CGameClassAllocatorUi(0x88);
            *(int*)(right + 0x7c) = -1;
            *(void**)(right + 0x80) = 0;
            *(void**)(right + 0x84) = 0;
            *(void**)(left + 0x80) = *(void**)(self + 0x80);
            *(void**)(right + 0x84) = *(void**)(self + 0x84);
            *(void**)(self + 0x80) = left;
            *(void**)(self + 0x84) = right;
            x_memcpy_pointer(left + 4, self + 4, 0x28);
            x_memcpy_pointer(right + 4, self + 0x54, 0x28);
            x_memcpy__FPvPCvi(self + 4, self + 0x2c, 0x28);
            *(int*)(left + 0x7c) = 9;
            *(int*)(self + 0x7c) = 9;
            *(int*)(right + 0x7c) = 9;
            idx -= 10;
            if (idx <= 0) {
                self = left;
                idx += 10;
            } else if (idx > 10) {
                self = right;
                idx -= 10;
            }
        }
        needInsert = 1;
    }
    if (needInsert != 0) {
        int newMax = *(int*)(self + 0x7c) + 1;
        slot = self + (idx * 4 + 4);
        int moveCount = newMax - idx;
        *(int*)(self + 0x7c) = newMax;
        if (moveCount != 0) {
            x_memcpy__FPvPCvi((char*)slot + 4, slot, moveCount * 4);
        }
    }
    return slot;
}
extern void* RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(void*);
extern void* fn_8012F42C(void*);
extern void __dt__Q220CNamedItemSearchTree5CNodeFv(void*, int);

struct NamedTreeNodeRem {
    int pad;
    void* items[30];
    int lastIdx;
    NamedTreeNodeRem* left;
    NamedTreeNodeRem* right;
};

static inline void delete_named_tree_node(NamedTreeNodeRem* n) {
    if (n != 0) {
        if (n->left != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(n->left, 3);
        }
        if (n->right != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(n->right, 3);
        }
        __dl__19CGameClassAllocatorPv(n);
    }
}

// 0x8012EE64 (604 bytes): Remove__Q220CNamedItemSearchTree5CNodeFi
void* Remove__Q220CNamedItemSearchTree5CNodeFi(void* selfVoid, int idx) {
    NamedTreeNodeRem* self = (NamedTreeNodeRem*)selfVoid;
    void* removed = self->items[idx];
    int rem = self->lastIdx - idx;
    if (rem > 0) {
        x_memcpy__FPvPCvi(&self->items[idx], &self->items[idx + 1], rem * 4);
    }
    self->lastIdx--;
    if (self->lastIdx <= 14) {
        NamedTreeNodeRem* l = self->left;
        if (l != 0) {
            void* rep;
            if (l->right == 0) {
                rep = Remove__Q220CNamedItemSearchTree5CNodeFi(l, l->lastIdx);
            } else {
                rep = RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(l->right);
                if (l->right->lastIdx < 0) {
                    delete_named_tree_node(l->right);
                    l->right = 0;
                }
            }
            if (self->left->lastIdx < 0) {
                delete_named_tree_node(self->left);
                self->left = 0;
            }
            void** items = self->items;
            int cnt = ++self->lastIdx;
            if (cnt != 0) {
                x_memcpy__FPvPCvi(items + 1, items, cnt * 4);
            }
            self->items[0] = rep;
        }
        NamedTreeNodeRem* r = self->right;
        if (r != 0) {
            void* rep;
            if (r->left == 0) {
                rep = Remove__Q220CNamedItemSearchTree5CNodeFi(r, 0);
            } else {
                rep = fn_8012F42C(r->left);
                if (r->left->lastIdx < 0) {
                    delete_named_tree_node(r->left);
                    r->left = 0;
                }
            }
            if (self->right->lastIdx < 0) {
                delete_named_tree_node(self->right);
                self->right = 0;
            }
            int newIdx = ++self->lastIdx;
            unsigned int off = newIdx * 4 + 4;
            *(void**)(off + (char*)self) = rep;
        }
    }
    return removed;
}

struct SearchTreeNode {
    int pad;
    void* items[30];
    int maxIdx;
    SearchTreeNode* left;
    SearchTreeNode* right;
};

// 0x8012F0C0 (420 bytes): Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv
void* Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
        void* selfPtr, void* keyPtr, void* outSlotPtr, void* outParentPtr, void* getNamePtr, void* userData) {
    const char* key = (const char*)keyPtr;
    void** outSlot = (void**)outSlotPtr;
    void** outParent = (void**)outParentPtr;
    typedef const char* (*GetNameFn)(void*, const void*);
    int done = 0;
    *outParent = 0;
    *outSlot = 0;
    SearchTreeNode* cur = (SearchTreeNode*)selfPtr;
    while (!done) {
        if (cur->maxIdx < 0) {
            done = 1;
        } else {
            const char* firstName = ((GetNameFn)getNamePtr)(cur->items[0], userData);
            if (x_stricmp__FPCcT0(key, firstName) < 0) {
                if (cur->left == 0) {
                    done = 1;
                } else {
                    *outParent = cur;
                    cur = cur->left;
                }
            } else {
                const char* lastName = ((GetNameFn)getNamePtr)(cur->items[cur->maxIdx], userData);
                if (x_stricmp__FPCcT0(key, lastName) > 0) {
                    if (cur->right == 0) {
                        done = 1;
                    } else {
                        *outParent = cur;
                        cur = cur->right;
                    }
                } else {
                    int found = 0;
                    int lo = 0;
                    int hi = cur->maxIdx;
                    int idx;
                    done = 1;
                    int* pFound = &found;
                    *pFound = 0;
                    while (hi >= lo) {
                        int mid = (hi + lo) / 2;
                        const char* midName = ((GetNameFn)getNamePtr)(cur->items[mid], userData);
                        int cmp = midName ? x_stricmp__FPCcT0(key, midName) : 1;
                        if (cmp > 0) {
                            lo = mid + 1;
                        } else if (cmp < 0) {
                            hi = mid - 1;
                        } else {
                            *pFound = 1;
                            idx = mid;
                            goto got_idx;
                        }
                    }
                    idx = lo;
                got_idx:
                    if (found != 0) {
                        *outSlot = &cur->items[idx];
                    }
                }
            }
        }
    }
    return cur;
}
extern void* LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
    void*, const char*, void**, void**);

// 0x8012F264 (292 bytes): Remove__20CNamedItemSearchTreeFPCc — locate node,
// remove entry, and prune node from parent if it becomes empty.
void* Remove__20CNamedItemSearchTreeFPCc(void* self, const char* name) {
    void* slot = 0;
    void* removed = 0;
    void* parent = 0;
    char* node = (char*)LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &slot, &parent);
    if (slot != 0) {
        removed = *(void**)slot;
        char* base = (char*)slot - 4;
        int idx = (base - node) >> 2;
        Remove__Q220CNamedItemSearchTree5CNodeFi(node, idx);
        if (*(int*)(node + 124) < 0 && parent != 0) {
            if (*(char**)((char*)parent + 128) == node) {
                if (node != 0) {
                    void* l = *(void**)(node + 128);
                    if (l != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                    }
                    void* r = *(void**)(node + 132);
                    if (r != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                    }
                    __dl__19CGameClassAllocatorPv(node);
                }
                *(void**)((char*)parent + 128) = 0;
            } else if (*(char**)((char*)parent + 132) == node) {
                char* rnode = *(char**)((char*)parent + 132);
                if (rnode != 0) {
                    void* l = *(void**)(rnode + 128);
                    if (l != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                    }
                    void* r = *(void**)(rnode + 132);
                    if (r != 0) {
                        __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                    }
                    __dl__19CGameClassAllocatorPv(rnode);
                }
                *(void**)((char*)parent + 132) = 0;
            }
        }
    }
    return removed;
}

// 0x8012F388 (164 bytes): RemoveLargest__Q220CNamedItemSearchTree5CNodeFv —
// recurse down right child (+132); if leaf remove last entry, else prune empty
// right child on unwind.
void* RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(void* self) {
    char* right = *(char**)((char*)self + 132);
    void* res;
    if (right == 0) {
        res = Remove__Q220CNamedItemSearchTree5CNodeFi(self, *(int*)((char*)self + 124));
    } else {
        res = RemoveLargest__Q220CNamedItemSearchTree5CNodeFv(right);
        char* r2 = *(char**)((char*)self + 132);
        if (*(int*)(r2 + 124) < 0) {
            if (r2 != 0) {
                void* l = *(void**)(r2 + 128);
                if (l != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                }
                void* r = *(void**)(r2 + 132);
                if (r != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                }
                __dl__19CGameClassAllocatorPv(r2);
            }
            *(void**)((char*)self + 132) = 0;
        }
    }
    return res;
}

// 0x8012F42C (164 bytes): fn_8012F42C — RemoveSmallest: mirror of RemoveLargest
// on left child (+128) removing index 0.
void* fn_8012F42C(void* self) {
    char* left = *(char**)((char*)self + 128);
    void* res;
    if (left == 0) {
        res = Remove__Q220CNamedItemSearchTree5CNodeFi(self, 0);
    } else {
        res = fn_8012F42C(left);
        char* l2 = *(char**)((char*)self + 128);
        if (*(int*)(l2 + 124) < 0) {
            if (l2 != 0) {
                void* l = *(void**)(l2 + 128);
                if (l != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(l, 3);
                }
                void* r = *(void**)(l2 + 132);
                if (r != 0) {
                    __dt__Q220CNamedItemSearchTree5CNodeFv(r, 3);
                }
                __dl__19CGameClassAllocatorPv(l2);
            }
            *(void**)((char*)self + 128) = 0;
        }
    }
    return res;
}

// 0x8012F4D0 (192 bytes): FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv —
// binary search over sorted node entries [0..self[31]] using getName callback + x_stricmp.
int FindIndex__Q220CNamedItemSearchTree5CNodeCFRbPCcPFPvPCv_PCcPCv(
        void* self, int* found, const char* name,
        const char* (*getName)(void*, const void*), const void* ctx) {
    int hi = *(int*)((char*)self + 124);
    int lo = 0;
    *found = 0;
    if (hi >= 0) {
        void** entries = (void**)((char*)self + 4);
        do {
            int mid = (hi + lo) / 2;
            const char* entryName = getName(*(void**)((int)entries + (mid << 2)), ctx);
            int cmp = entryName ? x_stricmp__FPCcT0(name, entryName) : 1;
            if (cmp > 0) {
                lo = mid + 1;
            } else if (cmp < 0) {
                hi = mid - 1;
            } else {
                *found = 1;
                return mid;
            }
        } while (hi >= lo);
    }
    return lo;
}

// 0x8012F590 (96 bytes): __ct__20CNamedItemSearchTreeFPFPvPCv_PCcPCv — CNamedItemSearchTree ctor.
void* __ct__20CNamedItemSearchTreeFPFPvPCv_PCcPCv(void* self, void* a, void* b) {
    void* obj = __nw__19CGameClassAllocatorUi(136);
    *(int*)((char*)obj + 128) = 0;
    *(int*)((char*)obj + 124) = -1;
    *(int*)((char*)obj + 132) = 0;
    ((void**)self)[0] = obj;
    ((void**)self)[1] = a;
    ((void**)self)[2] = b;
    return self;
}

// 0x8012F5F0 (128 bytes): fn_8012F5F0 — tear down the children at
// node+128 / node+132 (if present), free the node, zero self[0], and
// delete self when flag & 1.
void fn_8012F5F0(void* self, unsigned int flag) {
    void* node = *(void**)self;
    if (node != 0) {
        void* child = *(void**)((char*)node + 128);
        if (child != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(child, 3);
        }
        child = *(void**)((char*)node + 132);
        if (child != 0) {
            __dt__Q220CNamedItemSearchTree5CNodeFv(child, 3);
        }
        __dl__19CGameClassAllocatorPv(node);
    }
    *(int*)self = 0;
    if (flag & 1) {
        __builtin_delete(self);
    }
}
extern const char lbl_802701E4[];

// 0x8012F670 (132 bytes): Add__20CNamedItemSearchTreeFPCcRb — default null name
// to "", locate node, set *existed = (slot != 0), insert if absent, return slot.
void* Add__20CNamedItemSearchTreeFPCcRb(void* self, const char* name, int* existed) {
    void* slot;
    void* node;
    if (name == 0) {
        name = lbl_802701E4;
    }
    void* ret = LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &slot, &node);
    *existed = (slot != 0);
    if (slot == 0) {
        slot = Insert__Q220CNamedItemSearchTree5CNodeFPCcPFPvPCv_PCcPCv(
            ret, name, ((void**)self)[1], ((void**)self)[2]);
    }
    return slot;
}

// 0x8012F6F4 (52 bytes): Find — stack-slot output params to LocateNode
// (slot 1 zeroed, slot 2 uninitialized), returns slot 1 (lwz r3,8(r1)).
void* Find__20CNamedItemSearchTreeFPCc(void* self, const char* name) {
    void* result = 0;
    void* node;
    LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        self, name, &result, &node);
    return result;
}
extern void* Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
    void*, void*, void*, void*, void*, void*);

// 0x8012F728 (48 bytes): LocateNode — loads ctx[0], ctx[1], ctx[2] and
// forwards to Locate with self as the seventh argument. NEAR-MISS (52/48):
// ProDG allocates the load base to r11 and copies it to r9 for the seventh
// arg (mr r11,r3; mr r9,r11); retail instead saves self straight into r9
// (mr r9,r3) and loads from it. Seven source formulations (direct deref,
// ctx local, reordered locals, void** param) all reproduce the r11+copy
// form — register-allocation wall, left stubbed for re-probe.
void* LocateNode__20CNamedItemSearchTreeCFPCcRPPvRPQ220CNamedItemSearchTree5CNode(
        void* self, const char* name, void** out1, void** out2) {
    return Locate__Q220CNamedItemSearchTree5CNodeFPCcRPPvRPQ220CNamedItemSearchTree5CNodePFPvPCv_PCcPCv(
        ((void**)self)[0], (void*)name, out1, out2,
        ((void**)self)[1], ((void**)self)[2]);
}
}
