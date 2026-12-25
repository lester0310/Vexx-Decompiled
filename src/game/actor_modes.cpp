// CActor: the current mode (what the actor is doing) and the tables of its modes.
#include "game/actor.hpp"

extern const char lbl_80267608[];  // ""
extern "C" int x_stricmp__FPCcT0(const char*, const char*);

inline const char* CActorMode::Name() const {
    if (m_info) return m_info->m_name;
    return lbl_80267608;
}

void CActor::ResetModeInfo() {
    if (m_mode.IsSet()) m_mode->Reset();
}

const char* CActor::ModeName() const {
    const char* name;
    if (m_mode.Get()) name = m_mode->Name();
    else name = lbl_80267608;
    return name;
}

int CActor::HasAnyModeFlags(int flags) const {
    if (m_mode.Get()) return m_mode->HasFlag(flags);
    return 0;
}

void CActor::SetModeUpdated(int isUpdated) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isUpdated) return;
        fn_800D19F8();
        mode = m_mode.Get();
    }
    mode->m_isUpdated = isUpdated;
}

void CActor::SetModeIsManaged(int isManaged) {
    CActorMode* mode = m_mode.Get();
    if (!mode) {
        if (isManaged) return;
        fn_800D19F8();
        mode = m_mode.Get();
    }
    mode->m_isManaged = isManaged;
}

void CActor::SetModeTaskList(const ModeTask* tasks) {
    m_mode->m_firstTask = tasks;
    m_mode->m_task = tasks;
}

int CActor::SetMode(int id) {
    return SetMode(id, 0);
}

int CActor::SetMode(const char* name) {
    return SetMode(name, 0);
}

int CActor::SetMode(const char* name, int option) {
    int result = 0;
    if (name) {
        const CActorModeInfo* info = ModeInfo(name);
        if (info) result = SetMode(info->m_id, option);
    }
    return result;
}

const CActorModeInfo* CActor::ModeInfo(int id) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (info->m_id == id) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}

const CActorModeInfo* CActor::ModeInfo(const char* name) const {
    const CActorModeInfo* result = 0;
    const CActorModeInfoList* list = ModeHierarchy();
    const CActorModeInfo* info;
    if (!list) info = ModeTable();
    else info = list->m_infos;
    while (!result && (info || list)) {
        if (!info->m_id) {
            info = 0;
            if (list) {
                list = list->m_next;
                if (list) info = list->m_infos;
            }
        } else {
            if (!x_stricmp__FPCcT0(info->m_name, name)) result = info;
            ++info;
        }
    }
    if (result && result->HasFlag(1)) result = 0;
    return result;
}
