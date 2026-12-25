// Vexx (GJXP51) - material_changes
// Address: 0x8012757C - 0x801275B8, 1 function.

extern "C" {
// 0x8012757C (60 bytes): Find__16CMaterialChangesFi — CMaterialChanges::Find(int): scans
// the 8-byte entries between self[4] and self[8] for a first word == i.
// Retail rotates the loop (b into the condition) and reloads the tail
// pointer from self[8] each iteration; the found check follows the pointer
// increment (retail: addi then cmpwi/bne).
void* Find__16CMaterialChangesFi(void* self, int i) {
    char** p = (char**)((unsigned int*)self)[1];
    void* found = 0;
    if (p != (char**)((unsigned int*)self)[2]) {
        do {
            if (*(int*)p == i) {
                found = p;
            }
            p = (char**)((char*)p + 8);
            if (found) {
                break;
            }
        } while (p != (char**)((unsigned int*)self)[2]);
    }
    return found;
}
}
