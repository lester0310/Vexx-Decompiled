#ifndef GAME_MORPH_STREAM_HPP
#define GAME_MORPH_STREAM_HPP
// CMorph (Morph::CMorphStream in the PS2 build): the data of one morph. MorphResourceManager.cpp writes the class table; the destructor is in
// engine_quaternion_spline_trees.cpp. INFERRED: the names of the members.
#pragma interface

class CMorph {
public:
    short field0;
    short field2;
    float field4;
    int field8;
    int field12;
    int field16;
    int field20;
    int field24;
    MorphPart field28;
    MorphPart2 field32;
    float field36;
    short field40;
    short field42;
    int field44;
    int field48;

    CMorph();
    virtual ~CMorph();  // 52: table of virtual functions
    void Load(Iff* file) __asm__("Load__Q25Morph12CMorphStreamFR3Iff");
};

// Retail has no separate copies of these functions
#pragma interface "morph_stream_inlines"
inline CMorph::CMorph()
    : field0(0), field2(0), field4(0.0f), field8(0), field12(0), field16(0), field20(0), field24(0), field36(0.0f), field40(0), field42(0),
      field44(0), field48(0) {}
#pragma interface

#endif
