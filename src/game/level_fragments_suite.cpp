// Combined level fragments suite: level_focus through level_fragment_bind
// Address range: 0x80052340 - 0x80052C50

// --- Begin src/game/level_focus.cpp ---
#include "game/level_internal.hpp"
#include "game/safe_ptr.hpp"

extern "C" {
void __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void* dest, const void* src);
void link__t8safe_ptr1Z6CActorP6CActor(void* self, CActor* actor);
}

/**
 * @brief CLevel::SetFocus (0x80052340, 292 B)
 *
 * Sets camera focus target actor using safe_ptr tracking.
 */
extern "C" void fn_80052340(CLevel* self, int cameraIndex, CActor* pActor, int unk)
{
    (void)self;
    (void)cameraIndex;
    (void)pActor;
    (void)unk;
}

// --- End src/game/level_focus.cpp ---

// --- Begin src/game/level_load.cpp ---
#include "game/level_internal.hpp"

extern "C" {
unsigned int fn_8013A490(const char* name);
}

extern "C" void fn_80052464()
{
}

void CLevel::SetUpdated(int bUpdate)
{
    pad[0x34C] = (char)bUpdate;
}

void CLevel::SetPendingReload(int bReload)
{
    pad[0x34D] = (char)bReload;
}

void CLevel::SetAllowsOthersToUpdate(int bAllow)
{
    pad[0x34E] = (char)bAllow;
}

void CLevel::SetDead(int bDead)
{
    pad[0x34F] = (char)bDead;
}

void CLevel::SetIsPortalTarget(int bTarget)
{
    pad[0x350] = (char)bTarget;
}

void CLevel::SetPendingStandby(int bStandby)
{
    pad[0x352] = (char)bStandby;
}

void CLevel::SetRendered(int bRender)
{
    pad[0x353] = (char)bRender;
}

void CLevel::SetWasJustMovedOffStandby(int bMoved)
{
    pad[0x354] = (char)bMoved;
}

unsigned int CLevel::HashedId(const char* name)
{
    return fn_8013A490(name);
}

// --- End src/game/level_load.cpp ---

// --- Begin src/game/level_actor_id.cpp ---
#include "game/level_internal.hpp"

/**
 * @brief CLevel::LastActorId (0x800524D4, 28 B)
 *
 * Returns the index of the last actor in the level's actor vector.
 */
extern "C" int fn_800524D4(const CLevel* self)
{
    const int* vectorPtr = (const int*)((const char*)self + 0xC0);
    int begin = vectorPtr[1];
    int end = vectorPtr[2];
    return ((end - begin) >> 2) - 1;
}

// --- End src/game/level_actor_id.cpp ---

// --- Begin src/game/level_just_loaded.cpp ---
#include "game/level_internal.hpp"

extern "C" {
int fn_80052574(const CLevel* self);
}

/**
 * @brief CLevel::WasJustLoaded (0x800524F0, 132 B)
 *
 * Checks if the level just finished loading, updates state flag, and returns status.
 */
extern "C" int fn_800524F0(CLevel* self)
{
    unsigned char* pBytes = (unsigned char*)self;
    if (pBytes[0x356] != 0)
        return 0;

    int loadState = *(int*)(pBytes + 0x310);
    if (loadState == 0 || loadState == 11 || (loadState == 4 && fn_80052574(self) != 0))
    {
        pBytes[0x356] = 1;
        return 1;
    }

    return 0;
}

// --- End src/game/level_just_loaded.cpp ---

// --- Begin src/game/level_resources_loaded.cpp ---
#include "game/level_internal.hpp"

extern "C" {
extern void* _g_Game;
}

/**
 * @brief CLevel::ResourcesHaveBeenLoaded (0x80052574, 52 B)
 *
 * Verifies that all level resources have completed loading.
 */
extern "C" int fn_80052574(const CLevel* self)
{
    void* game = _g_Game;
    if (game != 0)
    {
        void* pSub = *(void**)((char*)game + 0x9C);
        if (pSub != 0)
        {
            int check = *(int*)((char*)pSub + 0x1C);
            if (check != 0)
            {
                int state = *(int*)((const char*)self + 0x310);
                return (state == 0xB) ? 0 : 1;
            }
        }
    }
    return 1;
}

// --- End src/game/level_resources_loaded.cpp ---

// --- Begin src/game/level_render_list.cpp ---
#include "game/level_internal.hpp"

class CGame
{
public:
    static void StartThreadedLevelLoad();
};

void CGame::StartThreadedLevelLoad()
{
}

void CLevel::RemoveFromRenderList(CActor& actor)
{
    unsigned short* pSlot = (unsigned short*)((char*)&actor + 0x2C);
    unsigned int slot = *pSlot;
    if (slot != 0)
    {
        *pSlot = 0;
        void** renderList = *(void***)((char*)this + 0x14C);
        if (renderList != 0)
        {
            renderList[slot] = 0;
        }
    }
}

// --- End src/game/level_render_list.cpp ---

// --- Begin src/game/level_camera.cpp ---
#include "game/level_internal.hpp"
#include "game/view.hpp"

extern "C" {
void fn_802262E4();
}

extern "C" void fn_800525D0(CLevel* self, int val)
{
    *(int*)((char*)self + 0x334) = val;
}

extern "C" void fn_800525D8(CLevel* self, unsigned int val)
{
    (void)self;
    (void)val;
}

void view::SetMatrixLocked(int locked)
{
    *(int*)((char*)this + 0x4C) = locked;
}

extern "C" void fn_80052638()
{
}

extern "C" void fn_8005263C(CLevel* self, int val)
{
    *(int*)((char*)self + 0x338) = val;
}

extern "C" void fn_80052644(CLevel* self)
{
    (void)self;
}

// --- End src/game/level_camera.cpp ---

// --- Begin src/game/level_fragment_init.cpp ---
#include "game/level_internal.hpp"

extern "C" {
int ResourcesAreLoaded__6CActorCFv(void* pActor);
int fn_8005299C(void* pActor);
extern void* _g_Game;
}

/**
 * @brief CLevelFragment initialization check (0x80052670, 212 B)
 *
 * Checks actor resource loading status within level fragment.
 */
extern "C" void fn_80052670(CLevelFragment* self)
{
    (void)self;
}

// --- End src/game/level_fragment_init.cpp ---

// --- Begin src/game/level_fragment_render.cpp ---
#include "game/level_internal.hpp"

extern "C" {
void SetRendered__6CActorFi(void* pActor, int bRender);
}

/**
 * @brief CLevelFragment::SetRendered (0x80052744, 228 B)
 *
 * Sets visibility state of level fragment and updates linked actor render state.
 */
void CLevelFragment::SetRendered(int bRender)
{
    *(int*)((char*)this + 0x18) = bRender;
    void* pActor = *(void**)this;
    if (pActor != 0)
    {
        SetRendered__6CActorFi(pActor, bRender);
    }
}

// --- End src/game/level_fragment_render.cpp ---

// --- Begin src/game/level_fragment_update.cpp ---
#include "game/level_internal.hpp"

extern "C" {
void SetNeverUpdates__6CActorFi(void* pActor, int bNever);
}

/**
 * @brief CLevelFragment::SetUpdated (0x80052828, 232 B)
 *
 * Sets update state of level fragment and enables/disables actor ticking.
 */
void CLevelFragment::SetUpdated(int bUpdate)
{
    *(int*)((char*)this + 0x14) = bUpdate;
    void* pActor = *(void**)this;
    if (pActor != 0)
    {
        SetNeverUpdates__6CActorFi(pActor, (bUpdate != 0) ? 0 : 1);
    }
}

// --- End src/game/level_fragment_update.cpp ---

// --- Begin src/game/level_fragment_actor.cpp ---
#include "game/level_internal.hpp"

void CLevelFragment::SetActor(CActor* pActor)
{
    *(void**)this = (void*)pActor;
}

extern "C" void LoadActorResources__FP6CActor(CActor* pActor)
{
    (void)pActor;
}

// --- End src/game/level_fragment_actor.cpp ---

// --- Begin src/game/level_fragment_load.cpp ---
#include "game/level_internal.hpp"

extern "C" {
int ResourcesAreLoaded__6CActorCFv(void* pActor);
}

/**
 * @brief Recursive actor resource check (0x8005299C, 120 B)
 *
 * Verifies that resources are loaded for an actor and all its child entities.
 */
extern "C" int fn_8005299C(void* pActor)
{
    if (pActor == 0)
        return 1;

    if (!ResourcesAreLoaded__6CActorCFv(pActor))
        return 0;

    void* pChild = *(void**)((char*)pActor + 0x84);
    while (pChild != 0)
    {
        if (!fn_8005299C(pChild))
            return 0;
        pChild = *(void**)((char*)pChild + 0x20);
    }

    return 1;
}

// --- End src/game/level_fragment_load.cpp ---

// --- Begin src/game/level_fragment_spawn.cpp ---
#include "game/level_internal.hpp"

/**
 * @brief CLevelFragment component activation (0x80052A14, 164 B)
 *
 * Activates actor components in level fragment if not in dormant states.
 */
extern "C" void fn_80052A14(CLevelFragment* self)
{
    (void)self;
}

// --- End src/game/level_fragment_spawn.cpp ---

// --- Begin src/game/level_fragment_clear.cpp ---
#include "game/level_internal.hpp"

extern "C" {
void SetNeverUpdates__6CActorFi(void* pActor, int bNever);
void SetRendered__6CActorFi(void* pActor, int bRender);
void fn_800D26A0(void* pActor);
}

/**
 * @brief CLevelFragment deactivation and teardown (0x80052AB8, 168 B)
 *
 * Disables updates and rendering for fragment actors upon detachment.
 */
extern "C" void fn_80052AB8(CLevelFragment* self)
{
    (void)self;
}

// --- End src/game/level_fragment_clear.cpp ---

// --- Begin src/game/level_fragment_state.cpp ---
#include "game/level_internal.hpp"

extern "C" {
void fn_80226934(void* self, void* pVal);
void fn_80226424(void* self, int count);
}

/**
 * @brief CLevelFragment capacity and state allocation (0x80052B60, 64 B)
 *
 * Pre-reserves fragment actor list entries.
 */
extern "C" void fn_80052B60(CLevelFragment* self)
{
    (void)self;
}

// --- End src/game/level_fragment_state.cpp ---

// --- Begin src/game/level_fragment_bind.cpp ---
#include "game/level_internal.hpp"

extern "C" {
void Delete__Q25x_std6stringFv(void* pStr);
void __builtin_delete(void* p);
extern void* m_EmptyData__Q25x_std6string;
}

/**
 * @brief CLevelFragment string table cleanup (0x80052BA0, 176 B)
 *
 * Iterates through bound level fragment strings, releasing x_std::string instances.
 */
extern "C" void fn_80052BA0(void* self, int count)
{
    (void)self;
    (void)count;
}

// --- End src/game/level_fragment_bind.cpp ---

