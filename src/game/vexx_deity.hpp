#ifndef GAME_VEXX_DEITY_HPP
#define GAME_VEXX_DEITY_HPP
// CVexxDeity: the actor that rules a level in this game. Class and function names are from the PS2 build.

#pragma interface  // VexxDeity.cpp writes the method table

#include "game/deity.hpp"
#include "game/property_parser.hpp"

// INFERRED: the name of the class
struct CByteColor {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    void Set(int newB0, int newB1, int newB2, int newB3);
    void SetFromU32(unsigned int raw);
};

class CVexxDeity : public CDeity {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;
    static const CProperty m_MemberProperties[];

    CVexxDeity(const char* name, const char* className);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;         // 1
    virtual void HandleCause(short cause, CActor* other, const void* data);  // 13
    virtual int ParseProperty(CTextFileParser& parser);                      // 46
    virtual ~CVexxDeity();                                                   // 91: in engine_bucket_allocator_bridge.cpp

    CByteColor m_color;  // 736: "gdfi" in the level files
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "vexx_deity_inlines"
// INFERRED: the opaque value is -1, not 255.
inline void CByteColor::Set(int newB0, int newB1, int newB2, int newB3) {
    b3 = newB3;
    b0 = newB0;
    b1 = newB1;
    b2 = newB2;
}
inline void CByteColor::SetFromU32(unsigned int raw) {
    b3 = raw >> 24;
    b2 = (raw & 0x00FF0000) >> 16;
    b1 = (raw & 0x0000FF00) >> 8;
    b0 = raw;
}
#pragma interface

#endif
