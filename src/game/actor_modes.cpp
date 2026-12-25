extern "C" const char lbl_80267608[];
// Actor mode state, transitions and lookup.
struct ModeEntry {
    int id;
    const char* name;
    char field8[16];
    unsigned flags;
    int field1C;
    int has(int mask) const {
        if (!(flags & mask)) return 0;
        return 1;
    }
};
struct ModeTable {
    ModeEntry* entries;
    ModeTable* next;
};
struct ModeState {
    char field0[8];
    ModeEntry* current;
    char fieldC[8];
    int first, second, enabled, option;
    const char* name() const { if (current) return current->name; return lbl_80267608; }
    int has(int mask) const {
        if (current) return current->has(mask);
        return 0;
    }
};
struct ModeMethods {
    char field0[592];
    short entriesOffset, field252;
    ModeEntry* (*entries)(void*);
    short tablesOffset, field25A;
    ModeTable* (*tables)(void*);
    char field260[16];
    short setOffset, field272;
    int (*set)(void*, int, int);
    short changeOffset, field27A;
    int (*change)(void*, int, int);
};
struct ModeActor {
    char field0[324];
    ModeState* mode;
    char field148[280];
    ModeMethods* methods;
    int hasMode() const { return mode ? 1 : 0; }
};

extern "C" {

void Reset__10CActorModeFv(ModeState*);
void fn_800D19F8(ModeActor*);
int x_stricmp__FPCcT0(const char*, const char*);
ModeEntry* ModeInfo__6CActorCFPCc(ModeActor*, const char*);

void ResetModeInfo__6CActorFv(ModeActor* a) {
    if (a->hasMode()) Reset__10CActorModeFv(a->mode);
}

const char* ModeName__6CActorCFv(const ModeActor* a) {
    const char* name;
    if (a->mode) name = a->mode->name();
    else name = lbl_80267608;
    return name;
}

int HasAnyModeFlags__6CActorCFi(const ModeActor* a, int mask) {
    if (a->mode) return a->mode->has(mask);
    return 0;
}

void SetModeUpdated__6CActorFi(ModeActor* a, int enabled) {
    ModeState* mode = a->mode;
    if (!mode) {
        if (enabled) return;
        fn_800D19F8(a);
        mode = a->mode;
    }
    mode->enabled = enabled;
}

void SetModeIsManaged__6CActorFi(ModeActor* a, int option) {
    ModeState* mode = a->mode;
    if (!mode) {
        if (option) return;
        fn_800D19F8(a);
        mode = a->mode;
    }
    mode->option = option;
}

void SetModeTaskList__6CActorFPCPFR6CActor_i(ModeActor* a, int id) {
    a->mode->first = id;
    a->mode->second = id;
}

int SetMode__6CActorFi(ModeActor* a, int id) {
    return a->methods->set(reinterpret_cast<char*>(a) + a->methods->setOffset, id, 0);
}

int SetMode__6CActorFPCc(ModeActor* a, int id) {
    return a->methods->change(reinterpret_cast<char*>(a) + a->methods->changeOffset, id, 0);
}

int SetMode__6CActorFPCci(ModeActor* a, const char* name, int option) {
    int result = 0;
    if (name) {
        ModeEntry* entry = ModeInfo__6CActorCFPCc(a, name);
        if (entry) result = a->methods->set(reinterpret_cast<char*>(a) + a->methods->setOffset, entry->id, option);
    }
    return result;
}

ModeEntry* ModeInfo__6CActorCFi(ModeActor* a, int id) {
    ModeEntry* result = 0;
    ModeTable* table = a->methods->tables(reinterpret_cast<char*>(a) + a->methods->tablesOffset);
    ModeEntry* entry;
    if (!table) entry = a->methods->entries(reinterpret_cast<char*>(a) + a->methods->entriesOffset);
    else entry = table->entries;
    while (!result && (entry || table)) {
        if (!entry->id) {
            entry = 0;
            if (table) {
                table = table->next;
                if (table) entry = table->entries;
            }
        } else {
            if (entry->id == id) result = entry;
            ++entry;
        }
    }
    if (result && result->has(1)) result = 0;
    return result;
}

ModeEntry* ModeInfo__6CActorCFPCc(ModeActor* a, const char* name) {
    ModeEntry* result = 0;
    ModeTable* table = a->methods->tables(reinterpret_cast<char*>(a) + a->methods->tablesOffset);
    ModeEntry* entry;
    if (!table) entry = a->methods->entries(reinterpret_cast<char*>(a) + a->methods->entriesOffset);
    else entry = table->entries;
    while (!result && (entry || table)) {
        if (!entry->id) {
            entry = 0;
            if (table) {
                table = table->next;
                if (table) entry = table->entries;
            }
        } else {
            if (!x_stricmp__FPCcT0(entry->name, name)) result = entry;
            ++entry;
        }
    }
    if (result && result->has(1)) result = 0;
    return result;
}
}
