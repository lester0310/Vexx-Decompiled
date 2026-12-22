// Vexx (GJXP51) - render_counter
// Address: 0x8012ECCC - 0x8012ECDC, 1 function.

extern "C" {
// 0x8012ECCC (16 bytes): retail symbol CRenderCounter::operatorplusequal —
// lwz r0,8(r3); add r0,r0,r4; stw r0,8(r3). Renamed by tools/symfix.py.
void platform_render_counter_plus_equal(void* self, int value) {
    int current = *(int*)((char*)self + 8);
    *(int*)((char*)self + 8) = current + value;
}
}
