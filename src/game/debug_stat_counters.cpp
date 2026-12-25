// Vexx (GJXP51) - debug_stat_counters
// Address: 0x801236B8 - 0x80123B10, 3 functions.

extern "C" {
extern void* __ct__13CEventCounterFPCcP13CEventCounter(void*, void*, void*);
extern void __dt__13CEventCounterFv(void*, unsigned int);
extern char lbl_8030A468[], lbl_8030A490[], RegionPointTests__18DebugEventCounters[], lbl_8030A4E0[];
extern char lbl_8030A508[], lbl_8030A530[], lbl_8030A558[], lbl_8030A580[];
extern char lbl_8030A5A8[], ActorRegionTests__18DebugEventCounters[], lbl_8030A5F8[], lbl_8030A620[];
extern char ActorRenderChecks__18DebugEventCounters[], lbl_8030A670[], lbl_8030A698[], lbl_8030A6C0[];
extern char lbl_8030A6E8[], lbl_8030A710[], ParticleSystems__18DebugEventCounters[], lbl_8030A760[];
extern char lbl_8030A788[], lbl_8030A7B0[], lbl_8030A7D8[], lbl_8030A800[];
extern char lbl_8026E48C[], lbl_8026E498[], lbl_8026E4A4[], lbl_8026E4B8[];
extern char lbl_8026E4C8[], lbl_8026E4E0[], lbl_8026E4F0[], lbl_8026E4FC[];
extern char lbl_8026E510[], lbl_8026E518[], lbl_8026E530[], lbl_8026E544[];
extern char lbl_8026E554[], lbl_8026E568[], lbl_8026E578[], lbl_8026E590[];
extern char lbl_8026E5A4[], lbl_8026E5B4[], lbl_8026E5C0[], lbl_8026E5D4[];
extern char lbl_8026E5E4[], lbl_8026E5F4[], lbl_8026E604[], lbl_8026E614[];

// 0x801236B8 (1024 bytes): fn_801236B8 — static init/dtor for 24 debug menu nodes.
void fn_801236B8(int init, int prio) {
    if ((unsigned int)prio != 0xFFFFu) {
        return;
    }
    if (init != 0) {
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A468, lbl_8026E48C, 0);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A490, lbl_8026E498, lbl_8030A468);
        __ct__13CEventCounterFPCcP13CEventCounter(RegionPointTests__18DebugEventCounters, lbl_8026E4A4, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A4E0, lbl_8026E4B8, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A508, lbl_8026E4C8, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A530, lbl_8026E4E0, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A558, lbl_8026E4F0, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A580, lbl_8026E4FC, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A5A8, lbl_8026E510, lbl_8030A468);
        __ct__13CEventCounterFPCcP13CEventCounter(ActorRegionTests__18DebugEventCounters, lbl_8026E518, lbl_8030A490);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A5F8, lbl_8026E530, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A620, lbl_8026E544, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(ActorRenderChecks__18DebugEventCounters, lbl_8026E554, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A670, lbl_8026E568, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A698, lbl_8026E578, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A6C0, lbl_8026E590, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A6E8, lbl_8026E5A4, lbl_8030A5A8);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A710, lbl_8026E5B4, lbl_8030A468);
        __ct__13CEventCounterFPCcP13CEventCounter(ParticleSystems__18DebugEventCounters, lbl_8026E5C0, lbl_8030A710);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A760, lbl_8026E5D4, lbl_8030A710);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A788, lbl_8026E5E4, lbl_8030A710);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A7B0, lbl_8026E5F4, lbl_8030A710);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A7D8, lbl_8026E604, lbl_8030A710);
        __ct__13CEventCounterFPCcP13CEventCounter(lbl_8030A800, lbl_8026E614, lbl_8030A710);
    } else {
        __dt__13CEventCounterFv(lbl_8030A800, 2);
        __dt__13CEventCounterFv(lbl_8030A7D8, 2);
        __dt__13CEventCounterFv(lbl_8030A7B0, 2);
        __dt__13CEventCounterFv(lbl_8030A788, 2);
        __dt__13CEventCounterFv(lbl_8030A760, 2);
        __dt__13CEventCounterFv(ParticleSystems__18DebugEventCounters, 2);
        __dt__13CEventCounterFv(lbl_8030A710, 2);
        __dt__13CEventCounterFv(lbl_8030A6E8, 2);
        __dt__13CEventCounterFv(lbl_8030A6C0, 2);
        __dt__13CEventCounterFv(lbl_8030A698, 2);
        __dt__13CEventCounterFv(lbl_8030A670, 2);
        __dt__13CEventCounterFv(ActorRenderChecks__18DebugEventCounters, 2);
        __dt__13CEventCounterFv(lbl_8030A620, 2);
        __dt__13CEventCounterFv(lbl_8030A5F8, 2);
        __dt__13CEventCounterFv(ActorRegionTests__18DebugEventCounters, 2);
        __dt__13CEventCounterFv(lbl_8030A5A8, 2);
        __dt__13CEventCounterFv(lbl_8030A580, 2);
        __dt__13CEventCounterFv(lbl_8030A558, 2);
        __dt__13CEventCounterFv(lbl_8030A530, 2);
        __dt__13CEventCounterFv(lbl_8030A508, 2);
        __dt__13CEventCounterFv(lbl_8030A4E0, 2);
        __dt__13CEventCounterFv(RegionPointTests__18DebugEventCounters, 2);
        __dt__13CEventCounterFv(lbl_8030A490, 2);
        __dt__13CEventCounterFv(lbl_8030A468, 2);
    }
}

// 0x80123AB8 (44 bytes): fn_80123AB8 — wrapper: fn_801236B8(1, 0xFFFF). The
// unsigned 0xFFFF constant materializes as li r4,0 + ori r4,r4,0xffff (retail).
void fn_80123AB8() {
    fn_801236B8(1, 0xFFFF);
}

// 0x80123AE4 (44 bytes): fn_80123AE4 — wrapper: fn_801236B8(0, 0xFFFF).
void fn_80123AE4() {
    fn_801236B8(0, 0xFFFF);
}
}
