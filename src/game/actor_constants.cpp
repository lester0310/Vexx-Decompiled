// Vexx (GJXP51) - The constants of the last small functions of Actor.cpp
// Range: .rodata 0x80267C6C - 0x80267CCC (96 bytes), no code. In the original they are a part of Actor.cpp.
//
// The original linker removed functions that nothing calls, but it kept their constants. Those stand between the others, so
// Actor.cpp reads its constants here by their labels. A label with a comment is one that nothing reads.
extern "C" {
extern const float lbl_80267C6C = 0.0f;  // not read
extern const float lbl_80267C70 = 1e30f;  // not read
extern const float lbl_80267C74 = 0.0f;
extern const float lbl_80267C78 = 1.0f;
extern const float lbl_80267C7C = 1.0f;
extern const float lbl_80267C80 = 0.0f;  // not read
extern const float lbl_80267C84 = 0.0f;  // not read
extern const float lbl_80267C88 = 0.0f;  // not read
extern const float lbl_80267C8C = 0.0f;
extern const float lbl_80267C90 = 0.0f;
extern const float lbl_80267C94 = 0.0f;
extern const float lbl_80267C98 = 0.0f;
extern const float lbl_80267C9C = 0.0f;
extern const float lbl_80267CA0 = 0.0f;
extern const float lbl_80267CA4 = 0.0f;
extern const float lbl_80267CA8 = 0.0f;
extern const float lbl_80267CAC = 1.0f;
extern const float lbl_80267CB0 = 0.0f;
extern const float lbl_80267CB4 = 0.0f;  // not read
extern const float lbl_80267CB8 = 0.0f;
extern const float lbl_80267CBC = 1.0f;
extern const float lbl_80267CC0 = 1.0f;
extern const float lbl_80267CC4 = 0.0f;
extern const unsigned int lbl_80267CC8 = 0x100;  // the flag that the property "TurnOn" of CActor sets
}
