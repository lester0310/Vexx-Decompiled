// The debug channels: one empty object for each developer or topic (0x800B17C8 - 0x800B17F8)
//
// The whole code is the empty static initializer. Names and order come from the PS2 build (DebugI.cpp), which keeps only the
// seven channels that are used. The GameCube build keeps all of them, one byte each.
// INFERRED: the place of DebugNarrative, which nothing uses here, and the number of channels. An unknownN is never used, and
// N is only its place in the list.

class CDebugIF {
public:
    CDebugIF() {}
};

CDebugIF Debug __asm__("lbl_80309C00");
CDebugIF Neil __asm__("lbl_80309C01");
CDebugIF unknown2;
CDebugIF unknown3;
CDebugIF unknown4;
CDebugIF unknown5;
CDebugIF unknown6;
CDebugIF unknown7;
CDebugIF unknown8;
CDebugIF Steve __asm__("lbl_80309C09");
CDebugIF unknown10;
CDebugIF unknown11;
CDebugIF Bruce __asm__("lbl_80309C0C");
CDebugIF unknown13;
CDebugIF unknown14;
CDebugIF unknown15;
CDebugIF unknown16;
CDebugIF unknown17;
CDebugIF unknown18;
CDebugIF unknown19;
CDebugIF unknown20;
CDebugIF unknown21;
CDebugIF DebugGameLoad __asm__("lbl_80309C16");
CDebugIF DebugGameLinks __asm__("lbl_80309C17");
CDebugIF DebugNarrative;
