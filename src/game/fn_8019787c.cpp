#include "game/player.hpp"

extern const char MemberProperties__13CPlayerObject[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
}

int CPlayerObject::ParseProperty(CTextFileParser& parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__13CPlayerObject)) {
        res = 1;
    } else if (CActor::ParseProperty(parser)) {
        res = 1;
    }
    return res;
}
