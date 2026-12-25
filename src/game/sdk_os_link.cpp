// Vexx (GJXP51) - Dolphin OS: relocatable module list
// Range: 0x80033280 - 0x80033298
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

struct ModuleList {
    void* first;
    void* last;
};

extern "C" {
extern ModuleList moduleList : 0x800030C8;
extern void* moduleNames : 0x800030D0;

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSModuleInit() {
    moduleList.first = moduleList.last = 0;
    moduleNames = 0;
}
}
