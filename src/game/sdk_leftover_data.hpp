// Vexx (GJXP51) - Dolphin SDK: constants that no function reads any more
// The original linker removed unused functions of the SDK, but not the constants that the compiler had made for them in .sdata2. Here they are defined by hand,
// so each one has to say that it belongs there: CodeWarrior would put a constant with external linkage into .sdata. A port can drop them.
#ifndef GAME_SDK_LEFTOVER_DATA_HPP
#define GAME_SDK_LEFTOVER_DATA_HPP

#ifdef __MWERKS__
#define SDK_CONSTANT __declspec(section ".sdata2") extern const
#else
#define SDK_CONSTANT extern const
#endif

#endif
