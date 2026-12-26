// Vexx (GJXP51) - CShardPickup: a piece of an item that the player collects
// INFERRED: the file name, from the class.
// Range: 0x80164074 - 0x80164168 (244 bytes, 5 functions). Owns .rodata 0x80276D28-0x80276DC8.
#pragma implementation "shard_pickup.hpp"
#include "game/shard_pickup.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80276D28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80276D54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80276D70[] = "Filename not saved in release builds.";
extern const char lbl_80276D98[] = "";
// No code reads it
extern const float lbl_80276D9C = 2.0f;
extern const char lbl_80276DA0[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80164074 (72 bytes)
CActor* CShardPickup::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CShardPickup(name, className, geometryFileName);
}

// 0x801640BC (60 bytes)
// Name INFERRED (not recovered): describes what the code does.
CShardPickup::CShardPickup(const char* name, const char* className, const char* geometryFileName) : CPickup(name, className, geometryFileName) {}

// 0x801640F8 (48 bytes)
// Name INFERRED (not recovered): describes what the code does.
CShardPickup::~CShardPickup() {}

// 0x80164128 (32 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CShardPickup::Update(float time) { CActor::Update(time); }

// 0x80164148 (32 bytes)
// Name INFERRED (not recovered): describes what the code does.
int CShardPickup::HandleCollisionFromActor(CActor& other, const CCollision& collision) { return CActor::HandleCollisionFromActor(other, collision); }
