// Vexx (GJXP51) - groups of performances
// INFERRED: the file name, from the class.
// Range: 0x80079CE0 - 0x8007A734. Owns .rodata 0x80261540 - 0x80261684.
#include "game/scene_paths_physics_types.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_802614EC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261518[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261534[] = "Y";
extern const char lbl_80261538[] = "S";
extern const float lbl_8026153C = 0.0f;
}

extern "C" {
int sym_CPerformanceGroup_Load(PerformanceGroup* self, const char* name) {
    int isGood = 1;
    while (!self->IsEmpty()) {
        Performance* performance = self->Back();
        if (performance)
            __dt__12CPerformanceFv(performance, 3);
        pop_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(self);
    }
    CompiledParser parser;
    self->file = DataFileName__5CGameCFPCc(_g_Game, name);
    NormalizePath__5CGameFRQ25x_std6string(self->file);
    sym_OpenFile(&parser, self->file.data, 0);
    if (IsReady__23CCompiledTextFileParserCFv(&parser)) {
        GetNext__23CCompiledTextFileParserFv(&parser);
        while (!IsDone__23CCompiledTextFileParserCFv(&parser)) {
            Parser& words = parser;
            if (words.Is("Performance")) {
                Performance* performance = sym_CreatePerformance(&words);
                if (performance)
                    push_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__FRCP12CPerformance(self, performance);
            } else {
                isGood = 0;
                Print__7CDebugIFiPCce(lbl_80309C00, 0, "***ERROR*** Invalid performance group file, found '%s' expected 'Performance'\n", Name__23CCompiledTextFileParserCFv(&words));
                GetNext__23CCompiledTextFileParserFv(&words);
            }
        }
    }
    return isGood;
}

void Update__17CPerformanceGroupFf(PerformanceGroup* self, float dt) {
    float time = dt * self->speed;
    self->isPlaying = 0;
    self->isDone = 0;
    for (int i = 0; i < self->size(); ++i) {
        Performance* performance = (*self)[i];
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(performance->actor);
        if (Update__12CPerformanceFf(performance, time) == 1 && actor)
            Trigger__26CPerformanceEndedLinkCauseFR17CPerformanceGroupR6CActor(self, actor);
        self->isPlaying = self->isPlaying || performance->isRunning;
        self->isDone = self->isDone || performance->isDone;
    }
    if (self->isPlaying)
        self->time += time;
}

int LoadGroup__18CPerformanceGroupsFi(PerformanceGroups* self, int index) {
    int isLoaded = (*self)[index] != 0;
    if (!isLoaded) {
        PerformanceGroup* group = new PerformanceGroup(self->names[index]->data);
        const char* file = self->files[index]->data;
        isLoaded = sym_CPerformanceGroup_Load(group, file);
        if (isLoaded)
            (*self)[index] = group;
        else {
            delete group;
            LogWarning__5CGameFPCce(_g_Game, "Could not load perf. group from '%s'\n", file);
        }
    }
    return isLoaded;
}

// Constants of functions that the original linker removed; nothing here reads them.
extern const char lbl_802615CC[] = "Cannot save performances from this system.";
extern const char lbl_802615F8[] = " Performance group: '%s' -> '%s'\n";

int LoadIndex__18CPerformanceGroupsFPCc(PerformanceGroups* self, const char* file) {
    int count = 0;
    Clear(self);
    if (file && *file) {
        count = ReadKeyValuePairs__13TextKeyValuesFPCcRQ25x_std7stringsRQ25x_std7stringsi(file, &self->names, &self->files, 0);
        resize__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiP17CPerformanceGroup(self, count, 0);
        for (int i = 0; i < self->files.size(); ++i) {
            String& name = *self->files[i];
            name = DataFileName__5CGameCFPCc(_g_Game, name.data);
            NormalizePath__5CGameFRQ25x_std6string(*self->files[i]);
        }
        if (count <= 0)
            LogWarning__5CGameFPCce(_g_Game, "Performance group file was empty or could not be read: %s", file);
    }
    return count;
}

int PlayGroup__18CPerformanceGroupsFiR6CLevel(PerformanceGroups* self, int index, void* argument) {
    int isStarted = 0;
    if (Find(self->active, index) != self->active.End())
        LogWarning__5CGameFPCce(_g_Game, "Performance group '%s' already active.", self->names[index]->data);
    else if (LoadGroup__18CPerformanceGroupsFi(self, index)) {
        PerformanceGroup* group = (*self)[index];
        if (!group->isPlaying && group->Start(argument))
            isStarted = 1;
        if (isStarted)
            push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(&self->active, index);
    }
    return isStarted;
}

void Clear__17CPerformanceGroupFv(PerformanceGroup* self) {
    while (!self->IsEmpty()) {
        Performance* performance = self->Back();
        if (performance)
            __dt__12CPerformanceFv(performance, 3);
        pop_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(self);
    }
}

PerformanceGroups* sym_CPerformanceGroups___ct(PerformanceGroups* self) {
    Empty empty0;
    __ct__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FRCQ25x_std31allocator_P17CPerformanceGroup_(self, empty0);
    Empty empty1;
    __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(&self->names, empty1);
    Empty empty2;
    __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(&self->files, empty2);
    Empty empty3;
    __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(&self->active, empty3);
    return self;
}

void __dt__18CPerformanceGroupsFv(int argument0, int argument1) {
    Clear__18CPerformanceGroupsFv(reinterpret_cast<PerformanceGroups*>(argument0));
    __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(argument0 + 48, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 32, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 16, 2);
    __dt__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(argument0, 2);
    if ((argument1 & 1) != 0) {
        operator delete(reinterpret_cast<void*>(argument0));
    }
}

void Clear__18CPerformanceGroupsFv(PerformanceGroups* self) {
    Clear(self);
}

int FindFileName__18CPerformanceGroupsCFPCc(const PerformanceGroups* self, const char* file) {
    int index = -1;
    for (int i = 0; index < 0 && i < self->size(); ++i) {
        if (x_stricmp__FPCcT0(self->files[i]->data, file) == 0)
            index = i;
    }
    return index;
}

void StopGroup__18CPerformanceGroupsFi(PerformanceGroups* self, int index) {
    PerformanceGroup* group = (*self)[index];
    for (int i = 0; i < group->size(); ++i) {
        Performance* performance = (*group)[i];
        StopPlaying__12CPerformanceFv(performance);
        StopRecording__12CPerformanceFv(performance);
    }
    group->isPlaying = 0;
    group->isDone = 0;
}

void Update__18CPerformanceGroupsFf(PerformanceGroups* self, float dt) {
    for (int* it = self->active.Begin(); it != self->active.End();) {
        PerformanceGroup* group = (*self)[*it];
        Update__17CPerformanceGroupFf(group, dt);
        if (group->isPlaying || group->isDone)
            ++it;
        else
            it = erase__Q25x_std32vector_i_Q25x_std12allocator_i__FPi(&self->active, it);
    }
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_80261684 = 0.0f;
extern const float lbl_80261688 = 1.0f;
extern const float lbl_8026168C = 0.0f;
}
