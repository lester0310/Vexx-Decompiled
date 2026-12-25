// Vexx (GJXP51) - Dolphin OS font encoding
// Range: 0x800329BC - 0x80032A14
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

extern "C" {
unsigned short lbl_8031FF98 = 0xFFFF;  // font encoding, not known yet

// Name from the official library, identified by use; not in the PS2 symbols.
unsigned short OSGetFontEncode() {
    if (lbl_8031FF98 <= 1)
        return lbl_8031FF98;
    switch (*(int*)0x800000CC) {
    case 0:
        lbl_8031FF98 = ((volatile unsigned short*)0xCC002000)[55] & 2 ? 1 : 0;
        break;
    case 1:
    case 2:
    default:
        lbl_8031FF98 = 0;
        break;
    }
    return lbl_8031FF98;
}
}
