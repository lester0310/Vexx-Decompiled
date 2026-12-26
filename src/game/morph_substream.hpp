#ifndef GAME_MORPH_SUBSTREAM_HPP
#define GAME_MORPH_SUBSTREAM_HPP

// In a header of its own, because GCC would write out the inline functions of morph.hpp.
#pragma interface

namespace Morph {
// The weight of one target in a stream
class CMorphSubstream {
public:
    CMorphSubstream() : m_target(-1), unknown4(0), m_keys(0), unknown12(0) {}
    ~CMorphSubstream() {}

    int m_target;
    int unknown4;
    float* m_keys;        // in the file: the number of the first key
    int unknown12;
};
}

#endif
