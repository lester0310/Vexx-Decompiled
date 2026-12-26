// Vexx (GJXP51): the folders and the extensions of the particle files
// Owns .rodata 0x8026FA78-0x8026FB28 .data 0x802A65E0-0x802A6608 and .bss 0x8030AC28-0x8030AC2C. A file of its own in the original: its constants begin with
// the strings of the shared headers. It has no code. The file name is INFERRED.

extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_8026FA78[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FAA4[] = "OS HALTED in DebugHalt()\n";

const char* TEX_DIR = "\\data\\textures\\particle\\";
const char* MESH_DIR = "\\data\\particle\\meshes\\";
const char* lbl_802A65E8 = "\\data\\particle\\";  // nothing reads it: the folder of the files with the extension .par
const char* PARTDEF_DIR = "\\data\\particle\\";
const char* EMITDEF_DIR = "\\data\\particle\\";
const char* EFFECT_DIR = "\\data\\particle\\";
const char* lbl_802A65F8 = ".par";  // nothing reads it
const char* PARTDEF_EXT = ".parx";
const char* EMITDEF_EXT = ".emi";
const char* EFFECT_EXT = ".eff";

// Not 0 while the size of an effect is measured: then particles leave no swooshes. Only CParticle::Advance reads it, and nothing in the game sets it.
// INFERRED: that it belongs to this file. Its neighbours in the memory of both builds leave only this file, Effect, EmitDef and EmitSimple.
int g_CalculatingAutoBounds;
}
