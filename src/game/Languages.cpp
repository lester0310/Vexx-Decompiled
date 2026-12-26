// Vexx (GJXP51) - Languages: the table of the languages
// INFERRED: the file name, from the class.
// Range: 0x80126BEC - 0x80126C00 (20 bytes, 1 function). Owns .rodata 0x8026EDCC-0x8026EEE4.
#include "game/languages.hpp"

extern const Languages::CInfo LanguageInfo[] = {
    {Languages::kNone, "None", 0},
    {Languages::kAmerican, "American", "American"},
    {Languages::kBritish, "British", "British"},
    {Languages::kFrench, "French", "French"},
    {Languages::kGerman, "German", "German"},
    {Languages::kJapanese, "Japanese", "Japanese"},
    {Languages::kSpanish, "Spanish", "Spanish"},
    {Languages::kItalian, "Italian", "Italian"},
};

const Languages::CInfo* Languages::Info(LanguageType type) { return &LanguageInfo[type]; }

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8026EE74[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026EEA0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026EEBC[] = "Filename not saved in release builds.";
}
