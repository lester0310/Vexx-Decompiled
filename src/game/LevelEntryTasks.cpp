// Vexx (GJXP51) - CLevelEntryTask and CLevelEntryTasks: actors to spawn when a level is entered
// INFERRED: the file name, from the class.
// Range: 0x801582EC - 0x80158588 (668 bytes, 7 functions)

class CActor;
class CLevel;

extern char* m_EmptyData__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(void*);
extern "C" void __ct__12CHistoryItemFv(void*);

namespace x_std {
struct string {
    char* data;
    string() : data(m_EmptyData__Q25x_std6string) {}
    ~string() {
        if (data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this);
    }
};
}

struct CHistoryItem {
    int id;
    int unknown4;
    CHistoryItem() { __ct__12CHistoryItemFv(this); }
};
struct vector3 { float x, y, z; };
struct radian3 { float x, y, z; };

struct CLevelEntryTask {
    int level;
    x_std::string actorType;
    CHistoryItem history;
    vector3 position;
    radian3 rotations;
};

struct TaskAllocator { TaskAllocator() {} };
extern "C" {
CActor* CreateActor__6CLevelCFPCcPCc(CLevel*, const char*, const char*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void SetRotations__6CActorFRC7radian3(CActor*, const radian3&);
void CActor__SetDefaultHistory(CActor*, int);
void SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor*, CActor*);
}

// x_std::vector<CLevelEntryTask*>. Its members are out of line, in the container unit (tools/sym_fixups.json has their
// addresses).
struct TaskVector {
    TaskAllocator alloc;
    CLevelEntryTask** first;
    CLevelEntryTask** last;
    CLevelEntryTask** capacity;
    TaskVector(const TaskAllocator& a = TaskAllocator());
    ~TaskVector();
    CLevelEntryTask** begin() { return first; }
    CLevelEntryTask** end() { return last; }
    CLevelEntryTask*& back() { return *(end() - 1); }
    void push_back(CLevelEntryTask* const& task);
    void pop_back();
    void swap(TaskVector& other);
};
struct CLevelEntryTasks : TaskVector {};

struct CLevelFields { char unknown0[48]; int id; };

inline void* operator new(unsigned int, void* place) { return place; }

extern "C" {
void Clear__16CLevelEntryTasksFv(CLevelEntryTasks*);

// 0x801582EC (64 bytes): CLevelEntryTask::CLevelEntryTask
CLevelEntryTask* __ct__15CLevelEntryTaskFv(CLevelEntryTask* self) { return new (self) CLevelEntryTask; }

// 0x8015832C (88 bytes): CLevelEntryTask::~CLevelEntryTask
void __dt__15CLevelEntryTaskFv(CLevelEntryTask* self, int flags) {
    self->~CLevelEntryTask();
    if (flags & 1) operator delete(self);
}

// 0x80158384 (52 bytes): CLevelEntryTasks::CLevelEntryTasks
CLevelEntryTasks* __ct__16CLevelEntryTasksFv(CLevelEntryTasks* self) { return new (self) CLevelEntryTasks; }

// 0x801583B8 (76 bytes): CLevelEntryTasks::~CLevelEntryTasks
void __dt__16CLevelEntryTasksFv(CLevelEntryTasks* self, int flags) {
    Clear__16CLevelEntryTasksFv(self);
    self->~CLevelEntryTasks();
    if (flags & 1) operator delete(self);
}

// 0x80158404 (48 bytes): CLevelEntryTasks::Add
void Add__15CLevelEntryTasksFP15CLevelEntryTask(CLevelEntryTasks* self, CLevelEntryTask* task) {
    if (task) self->push_back(task);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802739F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80273A24[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80273A40[] = "Filename not saved in release builds.";
}

// 0x80158434 (168 bytes): CLevelEntryTasks::Execute
void CLevelEntryTask__Execute(CLevelEntryTasks* self, CLevel* level) {
    for (CLevelEntryTask** it = self->begin(); it != self->end(); ++it) {
        CLevelEntryTask* task = *it;
        if (task->level == reinterpret_cast<CLevelFields*>(level)->id) {
            CActor* actor = CreateActor__6CLevelCFPCcPCc(level, "<spawned>", task->actorType.data);
            SetPosition__6CActorFRC7vector3(actor, task->position);
            SetRotations__6CActorFRC7radian3(actor, task->rotations);
            CActor__SetDefaultHistory(actor, task->history.id);
            SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
        }
    }
}

// 0x801584DC (172 bytes): CLevelEntryTasks::Clear
void Clear__16CLevelEntryTasksFv(CLevelEntryTasks* self) {
    while (self->end() > self->begin()) {
        delete self->back();
        self->pop_back();
    }
    TaskVector().swap(*self);
}
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80273A74[] = "Blocking on an async load for CRC=%x.\n";
}
