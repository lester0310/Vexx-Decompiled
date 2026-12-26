#ifndef GAME_RESOURCE_PAK_HPP
#define GAME_RESOURCE_PAK_HPP

// Types and declarations shared by the units cut from resource_pak_manager.
#include "game/resource_table.hpp"

struct Item392 { int words[98]; };

// Weak pointer to an actor, linked into the list at the start of that actor.
struct ActorLink {
    ActorLink* previous;
    ActorLink* next;
    ActorLink* target;
    ActorLink(const ActorLink& other) : previous(0), next(0), target(other.target) {
        ActorLink* anchor = target;
        if (anchor) {
            ActorLink* before = anchor->previous;
            anchor->previous = this;
            previous = before;
            next = before->next;
            before->next = this;
        }
    }
};
struct ActorRecord {
    int word0;
    ActorLink actor;                // 4
    int word16, word20;
};
struct ActorOwner {
    int word0, word4;
    int actor[4];                   // 8
    int word24, word28;
};

extern "C" {
void reserve__Q25x_std68vector_Q26CLevel9CTaskInfo_Q25x_std30allocator_Q26CLevel9CTaskInfo__FUi(x_std::vector<ActorRecord>*, unsigned int);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void __dt__8x_bitmapFv(void*, int);
void __dt__18CGeometryResourcesFv(void*, int);
void __dt__Q24Anim15CSkeletonStreamFv(void*, int);
void ResourceSystem_CleanFileName__FPCcPc(const char*, char*);
void WaitForCompletion__42TResourceManager_Q24Anim15CSkeletonStream_FUi(ResourceTable*, unsigned int);
void WaitForCompletion__38TResourceManager_18CGeometryResources_FUi(ResourceTable*, unsigned int);
void reserve__Q25x_std48vector_P7CCamera_Q25x_std20allocator_P7CCamera__FUi(x_std::vector<int>*, unsigned int);
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(x_std::vector<int>*, unsigned int);
void __builtin_delete(void*);
void remove__Q25x_std58list_P12CPAKFileData_Q25x_std26allocator_P12CPAKFileData__FRCP12CPAKFileData(x_std::list<ResourcePak*>* self, ResourcePak* const& value);
}

#endif
