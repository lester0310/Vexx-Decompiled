#include "game/player.hpp"

extern const char lbl_8027B5E0[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
}

int CPlayerObject::ParseProperty(CTextFileParser& parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, lbl_8027B5E0)) {
        res = 1;
    } else if (CActor::ParseProperty(parser)) {
        res = 1;
    }
    return res;
}
